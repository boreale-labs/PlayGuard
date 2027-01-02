<!-- translated from docs/parental-controls.md, sha256 01167f7a9516 -->
# Como funciona o controle dos pais do Switch

O PlayGuard é um controle dos pais para um Nintendo Switch desbloqueado (Atmosphère), sem celular e sem Conta Nintendo: um limite diário de tempo de jogo e um PIN, definidos no console. Esta página é a referência técnica por trás dele.

O que o PlayGuard sabe sobre o serviço de controle parental do console
(`pctl`), o temporizador e os relógios ao redor dele: o que dizem as
referências públicas e o que foi descoberto em hardware durante o
desenvolvimento do PlayGuard. A ideia é que ela cresça: todo relatório de
diagnóstico que ensinar algo novo deve acabar aqui.

Cada fato diz o grau de certeza:

- **verificado**: visto em um console, com o firmware em que foi visto;
- **observado**: visto em relatórios de diagnóstico, consistente, mas não testado de todas as formas;
- **inferido**: deduzido da estrutura ou de outros fatos, não testado diretamente;
- **desconhecido**: ainda em aberto. Um relatório de diagnóstico que responda é bem-vindo.

O código é a referência para os detalhes: `library/boreale-link/modules/playguard/core/pctl_ops.c` (tabela de
comandos, tratamento da sessão), `library/boreale-link/modules/playguard/core/pure.h` (o bloco do temporizador),
`library/boreale-link/modules/playguard/core/time_ops.h` (relógios), `sysmodule/rescue/source/main.c` (recuperação).
Referência pública: [switchbrew, Parental Control services](https://switchbrew.org/wiki/Parental_Control_services).

## O serviço e a sua sessão

- O PlayGuard roda sob o Atmosphère, onde o `pctlInitialize` da libnx abre uma
  sessão privilegiada `pctl:a` / `pctl:s`. Os comandos privilegiados
  (configurações, PIN, gravações do temporizador) só funcionam ali.
- O `pctl:a` aceita **uma única sessão**. Mantê-la enquanto o sistema a quer (o
  pedido de PIN do menu HOME, o applet `pctlauth`) deixou o Atmosphère instável
  (verificado, 22.5.0). Por isso, o PlayGuard abre uma sessão, faz uma tarefa e
  a fecha, sempre, inclusive em caso de erro.
- O applet do PIN (`pctlauth`, usado para cadastrar, alterar ou pedir o PIN)
  abre a própria sessão privilegiada: a do PlayGuard precisa ser fechada antes.
- Uma requisição malformada faz o serviço descartar a sessão (`0xF601`): o
  próximo comando precisa de uma nova (`pctl_ops_reinit`).

## Restrições

| Comando | O quê | Observações |
|---|---|---|
| 1031 `IsRestrictionEnabled` | controle dos pais ativado | `false` enquanto não há PIN definido (observado, 22.0.0) |
| 1032 / 1033 `Get/SetSafetyLevel` | 0 nenhum, 1 personalizado, 2 criança pequena, 3 criança, 4 adolescente | |
| 1034 `GetSafetyLevelSettings(level)` | o que uma predefinição restringe | 22.0.0: nível 2 → idade 7, sns 1, comm 1; nível 3 → 12, 1, 1; nível 4 → 16, 0, 0 (observado) |
| 1035 / 1036 `GetCurrentSettings` / `SetCustomSafetyLevelSettings` | 3 bytes: idade de classificação, publicação em redes sociais restrita, comunicação livre restrita | o 1036 só se aplica no nível personalizado |
| 1037 / 1038 `Get/SetDefaultRatingOrganization` | órgão de classificação, < 13 | 6 é PEGI em um console europeu (observado) |
| 1039 / 1044 lista de aplicativos com comunicação livre | contagem, depois entradas de 16 bytes | entrada: ID do aplicativo (u64, LE), depois `01` e sete zeros (observado); o significado do `01` é desconhecido |
| 1062 / 1063 restrição da visão estereoscópica (3D) | bool | acompanha o desbloqueio temporário: `false` enquanto desbloqueado, `true` depois de bloqueado de novo (observado, 22.0.0) |
| 1903 / 1904 lista de aplicativos isentos (depuração) | contagem, depois entradas | sempre vazia até agora |
| 1406 `GetSettingsLastUpdated` | tempo POSIX | **sempre falha com `0x0001188E`** no console de teste (observado, 22.0.0 e 23.0.1); a causa é desconhecida |
| 1403 `IsPairingActive` | app do celular vinculado | |
| 1043 `DeleteSettings` | apaga o PIN e todas as restrições | **não pode ser desfeito** |
| 1941 `DeletePairing` | desvincula o app do celular | |
| 1601 / 1602 / 1603 | | retornam `0x00010A8E` em um console normal: não utilizáveis (o sysmodule da 22.5.0 retorna esse código quando falta à sessão um bit de capacidade, conforme obtido por engenharia reversa pelo [NX-Pctl-Manager](https://github.com/tailiang2008/NX-Pctl-Manager/blob/main/docs/pctl-reverse-engineering.md)) |

## PIN e desbloqueio temporário

- 1206 `GetPinCodeLength`: 0 significa sem PIN.
- 1208 `GetPinCode`: o PIN volta em um **buffer de ponteiro HIPC**
  (`SfBufferAttr_HipcPointer`), terminado em NUL. O PlayGuard nunca registra nem
  relata o conteúdo dele.
- 1201 `UnlockRestrictionTemporarily` (verificado, 22.1.0), duas armadilhas:
  - o buffer precisa ser um buffer de ponteiro HIPC; um buffer map-alias, ou
    nenhum buffer, faz o serviço descartar a sessão (`0xF601`);
  - o PIN precisa ser passado terminado em NUL (`length + 1` bytes); os dígitos
    sozinhos são recusados com `0xF80E`.
  - Segundo o sysmodule da 22.5.0, conforme obtido por engenharia reversa pelo
    [NX-Pctl-Manager](https://github.com/tailiang2008/NX-Pctl-Manager/blob/main/docs/pctl-reverse-engineering.md):
    a verificação de PIN dele responde `0x0000F08E` (2142-0120) para um PIN
    errado ou que não tenha de 4 a 8 dígitos, e `0x0001088E` (2142-0132) quando
    não há PIN cadastrado. O PlayGuard identifica os dois, ainda não
    verificados em um console.
- 1006 `IsRestrictionTemporaryUnlocked` confirma o desbloqueio. O 1201 pode ter
  sucesso enquanto o 1006 ainda lê `false`: o PlayGuard confere e bloqueia de
  novo com o 1007 `RevertRestrictionTemporaryUnlocked` quando não consegue
  saber.
- Enquanto desbloqueado temporariamente, o 1453 `IsPlayTimerEnabled` lê `false`
  (observado, 22.0.0).
- Reiniciar o console encerra um desbloqueio temporário: o console volta
  bloqueado, com ou sem PlayGuard (observado, 23.0.1).
- Cadastrar ou alterar o PIN passa pelo applet `pctlauth`; o comando direto
  `SetPinCode` é recusado.
- O sysmodule de recuperação usa a mesma sequência 1208 → 1201 na
  inicialização, sem applet e sem tela, então continua funcionando enquanto o
  temporizador bloqueia todos os programas.

## O temporizador

### Comandos

| Comando | O quê | Observações |
|---|---|---|
| 1453 `IsPlayTimerEnabled` | temporizador ativado | `true` mesmo com um bloco só de zeros e sem PIN; `false` enquanto desbloqueado temporariamente (observado, 22.0.0) |
| 1455 `IsRestrictedByPlayTimer` | o temporizador está bloqueando o jogo agora | continua `false` além do limite enquanto o console só avisa (`ALARM`); `true` além dele quando suspende, mesmo desbloqueado temporariamente (observado, 2026-10-14) |
| 1454 `GetPlayTimerRemainingTime` | TimeSpan, **nanossegundos**, com sinal | o limite de hoje menos o tempo gasto; 0 quando hoje não há limite; **abaixo de 0** quando se jogou mais que o limite (o console só avisando, ou o controle dos pais desbloqueado): menos o tempo excedente, com 1454 + 1952 ainda igual ao limite (observado, 22.0.0, 2026-10-14: -224 s e 224 s em um dia de 0 minuto) |
| 1952 `GetPlayTimerSpentTimeForTest` | TimeSpan, nanossegundos | tempo gasto hoje, veja abaixo |
| 1459 `GetPlayTimerRemainingTimeDisplayInfo` [20.0.0+] | 0x20 bytes | estrutura parcialmente conhecida, veja abaixo |
| 1458 / 1953 alarme desativado (obter / definir para depuração) | bool | enquanto definido, o alarme de tempo esgotado não aparece |
| 1451 / 1452 `Start/StopPlayTimer` | | |
| 1954 `IsBedtimeAlarmEnabled` [18.0.0+] | bool | a hora de dormir de hoje |
| 1956 / 1957 hora / minuto do alarme de hora de dormir [18.0.0+] | u8 cada | |
| 1958 / 1959 hora / minuto de voltar a jogar [20.0.0+] | u8 cada | |
| 1960 `GetExtraPlayingTimeForDebug` [20.0.0+] | | sempre 0 até agora |
| 145601 `GetPlayTimerSettings` | 0x44 bytes [tamanho 21.0.0+] | o bloco abaixo |
| 195101 `SetPlayTimerSettingsForDebug` | 0x44 bytes | grava o bloco |
| 1460 `GetWatcherStatusDisplayInfo` [23.0.0+] | entra 1 byte, saem 0x18 bytes | com 0: os primeiros 0x18 bytes do 1459 (observado, 23.0.1); o resto da estrutura e a entrada são desconhecidos |

**Nunca chame o 1456 ou o 1951**: são as variantes “antigas” da 18.0.0–20.5.0 e
fecham a sessão na 21.0.0+.

### Gravando com segurança

Gravar as configurações enquanto o temporizador está em contagem regressiva
desestabiliza o Atmosphère. Toda gravação do temporizador feita pelo PlayGuard
relê o 1453 / 1455 / 1006 na própria sessão logo antes de gravar, e se recusa
enquanto o temporizador estiver ativado ou restringindo e não desbloqueado
temporariamente.

Sem PIN cadastrado, o 195101 não grava nada e mesmo assim responde OK (o
sysmodule da 22.5.0, conforme obtido por engenharia reversa pelo
[NX-Pctl-Manager](https://github.com/tailiang2008/NX-Pctl-Manager/blob/main/docs/pctl-reverse-engineering.md)):
as gravações do limite, da hora de dormir e de “quando o tempo acabar” leem o
1206 primeiro e se recusam com “sem PIN” (um 1206 que não pode ser lido deixa a
gravação prosseguir; a releitura ainda pega uma gravação ignorada). O mesmo
sysmodule responde `0x00010E8E` (2142-0135) enquanto o gerenciador de
configurações dele ainda não está pronto.

### O bloco de configurações (145601 / 195101)

0x44 bytes: quatro bytes de modo, a regra diária e sete dias de 8 bytes, de
domingo a sábado.

```
offset  size  field
0x00     4    modes
0x04     8    daily rule (timerMode DAILY)
0x0C     8    Sunday
0x14     8    Monday
 ...
0x3C     8    Saturday
```

O cabeçalho, a partir do sysmodule `pctl` da 22.5.0, conforme obtido por
engenharia reversa pelo
[NX-Pctl-Manager](https://github.com/tailiang2008/NX-Pctl-Manager/blob/main/docs/pctl-reverse-engineering.md)
(a tabela de campos do próprio arquivo de configurações dele, `enabled`,
`mode`, `weekUsed`, depois as regras, e os nomes dos bytes 1 e 2 no
serializador da sincronização com o servidor). Ele bate com todos os blocos que
o PlayGuard já viu (`01 01 01 00`); o byte `01` em `0` (`ALARM`) foi verificado
em um console (2026-10-14), `DAILY` ainda não:

| Byte | Observado | Significado |
|---|---|---|
| `00` | `01` | `enabled`: o pctl o zera em uma gravação 195101 e só o define de novo quando o relógio de rede fornece a hora |
| `01` | `01` | `restrictionMode`: `0` `ALARM` (só um aviso), `1` `FORCED_TERMINATION` (o software é suspenso) |
| `02` | `01` | `timerMode`: `0` `DAILY` (a regra diária, todos os dias), `1` `EACH_DAY_OF_THE_WEEK` (os sete dias) |
| `03` | `00` | reservado |
| `04..0B` | `00 00 00 06 00 00 00 00` | a regra diária, no formato de um dia. O `06` dela (byte `07`) permanece no bloco “desligado”, mas já foi visto virar `00` com os limites mantidos (observado, 22.0.0, entre 20:10 e 20:44 de 2026-10-09; não se sabe o que o alterou) |

O que o PlayGuard faz com eles (`library/boreale-link/modules/playguard/core/pure.c`): no modo `DAILY`, os
limites e horas de dormir mostrados são os da regra diária, para todos os dias
(os sete dias são ignorados pelo console). Uma gravação que altera um bloco
assim o passa primeiro para `EACH_DAY_OF_THE_WEEK`, dando a cada dia a regra
diária (dias só de zeros quando ela não tem nada ativado), para que o console
faça o mesmo de antes, exceto pela alteração; gravar de volta o que foi lido o
deixa como está. O `restrictionMode` é mantido como foi lido por essas
gravações; *Tempo de jogo › Quando o tempo acabar* o mostra e o altera, só o
byte `01`, depois de definido um limite ou uma hora de dormir (o bloco
“desligado” é todo de zeros, e o próximo limite dá a ele o `01 01 01 00`
observado). A gravação é relida, e o bloco é restaurado quando o console não o
mantém.

A leitura byte a byte de um bloco real está em
[Lendo um relatório de diagnóstico](#lendo-um-relatório-de-diagnóstico).

Um dia (8 bytes):

| Byte | Campo | Situação |
|---|---|---|
| +0 | hora de dormir ativada | **verificado, 22.0.0** |
| +1, +2 | hora e minuto do alarme de hora de dormir | **verificado, 22.0.0** |
| +3, +4 | volta a poder jogar, hora e minuto (06:00 por padrão) | **verificado, 22.0.0** |
| +5 | sinalizador “este dia tem um limite” | verificado |
| +6, +7 | o limite daquele dia em minutos, u16 LE | **verificado, 22.0.0** |

- Um dia sem limite: sinalizador 0, minutos 0. Um dia com o sinalizador ativado
  e 0 minuto é um **limite de 0 minuto** de verdade: sem jogar nesse dia. O
  PlayGuard o grava para um dia definido como 0.
- Tudo zerado exceto o byte `07` do cabeçalho (`06`): sem limite e sem hora de
  dormir. O PlayGuard grava tudo zerado para “sem limite em nenhum dia”, o
  único bloco “desligado” já visto funcionando. O 1453 ainda lê `true` com esse
  bloco (observado, 22.0.0).
- Os bytes da hora de dormir correspondem às configurações diárias do app do
  celular (`timeToPlayInOneDay`, `bedtime.enabled`, `endingTime`,
  `startingTime`). Verificado na 22.0.0 (2026-10-14): com 22:30 e voltar a
  jogar às 09:00, definidos pelo PlayGuard, todos os dias leem `01 16 1E 09 00`
  (ativado, 22, 30, 9, 0) e o 1954 / 1956 / 1957 / 1958 / 1959 informam
  ativado, 22:30 e 09:00. Uma gravação da hora de dormir ainda é conferida com
  o 1954 / 1956 / 1957 e desfeita quando o console discorda.

O que o PlayGuard aceita como essa estrutura (`pt_plausible`, `library/boreale-link/modules/playguard/core/pure.c`):
em cada dia e na regra diária `04..0B`, os interruptores da hora de dormir e do
limite `0` ou `1`, horas abaixo de 24, minutos abaixo de 60, o limite de 0 a
1440 minutos (ou `FFFF`). Os quatro bytes de modo não são verificados, então
qualquer valor passa ali (um modo diferente de zero é lido como `1`). Só é
recusado o que a estrutura não comporta, para que uma configuração do app do
celular nunca vista não bloqueie o PlayGuard. Um bloco que falha (um firmware
que mudou a estrutura, ou lixo) não é mostrado, e toda gravação do temporizador
o recusa sem gravar (*as configurações do temporizador do console estão em um
formato que o PlayGuard não entende*); o relatório de diagnóstico ainda o tem,
byte por byte.

Como o campo dos minutos foi confirmado (22.0.0, 2026-10-09): o bloco foi salvo
como referência (Desenvolvedor › Comparar bloco do tempo de jogo), domingo e
sábado foram alterados de 120 para 180 minutos no PlayGuard e então o bloco foi
lido de novo. Só dois bytes mudaram: `0x12` e `0x42`, ambos `78` → `B4`. O
cabeçalho, os sinalizadores e os bytes da hora de dormir ficaram como estavam.

### O cabeçalho são os modos mais uma regra “diária”

Isso era uma hipótese, agora confirmada pelo sysmodule (acima). A API do app do
celular, conforme reproduzida por clientes de código aberto
([pynintendoparental](https://github.com/pantherale0/pynintendoparental), usado
pelo Home Assistant, e
[switch-parental-controls](https://github.com/udondan/switch-parental-controls)),
descreve o temporizador com:

- `restrictionMode`: `ALARM` (só um alarme) ou `FORCED_TERMINATION` (o software
  é suspenso);
- `timerMode`: `DAILY` (uma regra para todos os dias) ou `EACH_DAY_OF_THE_WEEK`;
- `dailyRegulations`: essa única regra, e `eachDayOfTheWeekRegulations`: sete,
  cada uma com um limite e uma hora de dormir.

São exatamente oito regras e alguns modos, e o bloco contém:

- 12 bytes de cabeçalho = **4 bytes de modo + uma regra de 8 bytes**;
- os bytes `04..0B` seguem o formato de um dia byte a byte, até o `06` do
  horário padrão de 06:00 para voltar a jogar na posição +3, que nenhum outro
  campo do cabeçalho explicaria;
- esse `06` permanece quando todo o resto é limpo, como um valor padrão. Ele
  também foi visto virar `00` enquanto todos os limites continuavam: um valor
  que pode mudar, como poderia mudar o horário de voltar a jogar de uma regra
  que ninguém usa.

Então o palpite era: os bytes `00..03` guardam os modos e os bytes `04..0B` a
regra `DAILY`. O sysmodule os posiciona: o byte `01` é o `restrictionMode`, o
byte `02` o `timerMode`.

Ainda vale verificar em um console (com o bloco salvo antes e restaurado
depois): coloque um limite na regra `04..0B`, defina o byte `02` como 0 e leia
o 1454 / 1459: o tempo restante deve seguir a regra diária. Para o
`restrictionMode`, deixe o tempo acabar uma vez com cada valor do byte `01` e
anote se o software é suspenso.

### Tempo gasto e tempo restante

Observado na 22.0.0, 2026-10-09 (uma sexta-feira, limite de 120 minutos):

- 1454 + 1952 = o limite de hoje, todas as vezes: 1645 + 5555, 1560 + 5640 e
  1428 + 5772 segundos, todos 7200 s = 120 min.
- Alterar os limites de outros dias não mexe no tempo restante de hoje.
- O 1952 avança em tempo real enquanto um aplicativo está rodando, **PlayGuard
  incluído**: +85 s entre dois relatórios separados por 85 s, +132 s em 132 s.
- Ele também conta sem limite definido e sem PIN (+370 s em 370 s, todos os
  dias vazios).
- Ele só cresceu 354 s ao longo de duas horas, parte delas desbloqueado
  temporariamente: o tempo fora de aplicativos, ou desbloqueado, parece não
  contar (inferido; não medido separadamente).

**Mudar o relógio zera o tempo gasto** (observado, 22.0.0, 2026-10-09,
relatórios da noite):

| Quando (relógio do usuário, local) | O que aconteceu | 1952 gasto | 1454 restante |
|---|---|---|---|
| 20:10 | | 5772 s | 1428 s |
| nesse meio-tempo | correção automática ativada: o relógio do usuário salta 1411 s **para a frente**, para o relógio de rede | | |
| 21:08 | | **54 s** | 7146 s |
| 21:08 → 20:45 | o PlayGuard ajusta o relógio de rede por NTP: o relógio do usuário acompanha, 1387 s **para trás** | | |
| 20:45:14 | | **0 s** | 7200 s |
| 20:45:27 | | 0 s | 7200 s |
| 20:46:22 | PlayGuard aberto o tempo todo | **0 s** | 7200 s |

- Depois do salto para a frente, o dia recomeçou: 54 s contados desde então, em
  mais de 1900 s de intervalo entre relatórios. Se foi o próprio salto ou outra
  coisa nesse meio-tempo que o zerou é inferido, não é certo.
- O salto para trás o zerou na hora, e o tempo então **parou de contar** (55 s
  com o PlayGuard aberto, ainda 0). Explicação provável, a confirmar: o console
  conta a partir de um horário de referência que agora está no futuro (21:08) e
  espera o relógio passar dele.
- Os dois restauram o tempo restante para o limite inteiro: mudar o relógio é um
  jeito de contornar o temporizador, e o próprio *Tempo de jogo › Relógio de
  rede* do PlayGuard faz isso.

Quando o tempo gasto é zerado sozinho (meia-noite no horário local, ou o
horário de voltar a jogar) ainda não está confirmado.

O que o PlayGuard faz com isso:

- **Saúde do temporizador** (`source/action/timer_health_logic.cpp`): como o
  próprio tempo dele conta enquanto ele roda como aplicativo, o tempo restante
  precisa diminuir enquanto ele está na tela. Com o temporizador ativado, um
  limite acima de 0 hoje, não atingido, sem desbloqueio temporário e com o
  PlayGuard não aberto pelo álbum, um tempo restante que não se moveu 5 s ao
  longo de cerca de 90 s na tela faz *Hoje* e o temporizador dizerem que o
  console não está contando. As causas prováveis que ele aponta vêm do que está
  acima (um relógio atrasado) e de usuários de outras ferramentas
  ([NX-Pctl-Manager #2](https://github.com/tailiang2008/NX-Pctl-Manager/issues/2),
  um relógio de rede nunca ajustado; #3 e #7, um limite recém-gravado). Ainda
  não visto em um console: inferido da tabela acima.
- **Alterações feitas fora do PlayGuard** ([config.md](../config.md#watchjson)):
  o tempo gasto, calculado como o limite de hoje menos o tempo restante (os dois
  somam o limite), diminuindo no mesmo dia; o relógio do usuário se movendo em
  relação ao relógio estável; limites diferentes dos que o PlayGuard viu por
  último.

### Quando o tempo acaba

**Um limite gravado pelo PlayGuard é aplicado pelo console** (verificado,
22.0.0, 2026-10-09): quando o tempo de hoje acabou, o sistema exibiu sua
mensagem em tela cheia de “limite de tempo atingido, chega de jogar por hoje”
(em francês: *Vous avez atteint la limite de temps de jeu et ne pouvez plus
jouer aujourd'hui*), com apenas duas opções: *Modo de espera* e *Desativar o
controle dos pais* (a segunda pede o PIN).

- Nenhuma opção de “continuar”: o comportamento de suspensão
  (`FORCED_TERMINATION`), que é o que o byte `01` desse bloco (`01`) indica.
- Por isso, o PlayGuard diz o que o console faz no limite a partir desse byte:
  sempre “Tempo esgotado”, depois o jogo suspenso, ou só um aviso quando
  definido como “só alarme” (no app do celular, ou em *Quando o tempo acabar*;
  um limite abaixo do tempo já jogado avisa então que não haverá suspensão).
  `ALARM` verificado em um console (2026-10-14): no limite, o console avisou e o
  jogo continuou; o 1455 continuou `false` e o 1454 ficou abaixo de 0, pelo
  tempo além do limite, que *Hoje* e a aba do temporizador mostram. Suspender
  pode fazer perder o progresso não salvo (Nintendo:
  [configurações de limite de tempo](https://www.nintendo.com/sg/parents/switch/time/settings.html)),
  por isso as confirmações avisam disso, e *Encerrar o jogo por hoje* pode
  esperar 5 minutos.
- O pedido de PIN por trás de *Desativar o controle dos pais* é o do sistema:
  uma criança que sabe o PIN passa do limite ali.

### 1459 `GetPlayTimerRemainingTimeDisplayInfo`

0x20 bytes. Observado na 22.0.0:

| Offset | Tamanho | Valor |
|---|---|---|
| 0x00 | 1 | `02` enquanto hoje tem um limite, `00` sem limite |
| 0x01..0x0F | | zeros |
| 0x10 | 8 | o tempo restante em nanossegundos, o mesmo valor do 1454 |
| 0x18..0x1F | | zeros |

Sem nenhum limite, todos os 0x20 bytes são zero. O que o primeiro byte
significa (um estado de exibição? qual mensagem o menu HOME mostra?) é
**desconhecido**: um relatório tirado com o tempo esgotado, ou alguns minutos
antes, deve esclarecer.

## Relógios

O temporizador conta por dia, então os relógios do console importam.

- O serviço `time:s` fornece o relógio do usuário (o que o menu HOME mostra), o
  relógio de rede e o relógio local, em segundos POSIX UTC.
- 100 `IsStandardUserSystemClockAutomaticCorrectionEnabled`: quando está
  desativada, o relógio do usuário não segue o relógio de rede. O PlayGuard
  então se recusa a gravar um horário medido no relógio de rede, para que a
  configuração do próprio sistema continue mandando. A exceção é um console a
  que nenhum servidor de horário responde: *Ajustar o relógio de rede pelo
  relógio do console* (`time_clock_set_to_user`, decidido por
  `source/action/offline_clock_logic.cpp`) grava o relógio do usuário, lido na
  mesma sessão, no relógio de rede, mesmo com a correção desativada. O relógio
  do usuário é a fonte e não se move; ativar a correção depois deve então
  deixá-lo no lugar, já que os dois relógios são iguais (inferido do salto
  abaixo; ainda não testado em um console).
- 200 `IsStandardNetworkSystemClockAccuracySufficient`.
- No console de teste, o relógio de rede estava 1411 s (23,5 min) adiantado em
  relação ao relógio do usuário, com a correção automática desativada e a
  precisão insuficiente (observado, 22.0.0, 2026-10-09). O errado era o relógio
  de rede: quando a correção automática foi ativada, o relógio do usuário
  saltou para ele, e ajustar o relógio de rede por NTP (europe.pool.ntp.org,
  depois fr.pool.ntp.org) atrasou os dois em 1387 s, verificado relendo-o. O
  200 então passou a ler `true`.
- Com a correção automática ativada, o relógio do usuário segue imediatamente um
  relógio de rede gravado pelo PlayGuard (mesmo valor no relatório tirado logo
  depois).

## Lendo um relatório de diagnóstico

O relatório imprime o que cada comando retorna, em estado bruto. Três hábitos o
tornam legível:

- **Little-endian.** Todo número que o console envia é armazenado com o byte
  menos significativo primeiro. `78 00` é `0x0078` = 120; `00 C8 6E 7B 4C 01
  00 00` é `0x0000014C7B6EC800`.
- **TimeSpan é em nanossegundos.** Divida por 1 000 000 000:
  `0x0000014C7B6EC800` = 1 428 000 000 000 ns = 1428 s = 23 min 48 s.
- **`rc=0x00000000` é sucesso.** Qualquer outra coisa é um código de resultado
  do Horizon; o valor depois dele então não significa nada (o relatório imprime
  `-`).

### Uma entrada da lista de comunicação livre (1044)

O relatório imprime uma linha por entrada: o ID do aplicativo, depois os oito
bytes seguintes como retornados (`0100C9A00ECE6000  01 00 00 00 00 00 00 00`).
Byte a byte:

```
00 60 CE 0E A0 C9 00 01   01   00 00 00 00 00 00 00
└──────── u64 LE ───────┘  │   └─────── zeros ─────┘
 application 0100C9A00ECE6000  unknown, always 01
```

### O bloco do temporizador, byte a byte

O bloco do relatório das 20:10 (22.0.0, 2026-10-09), como o relatório o
imprime:

```
01 01 01 00 00 00 00 06 00 00 00 00 00 00 00 06
00 01 B4 00 00 00 00 06 00 01 00 00 00 00 00 06
00 01 00 00 00 00 00 06 00 01 00 00 00 00 00 06
00 01 00 00 00 00 00 06 00 01 78 00 00 00 00 06
00 01 B4 00
```

Dividido em campos em vez de linhas de 16:

```
offset  bytes                     campo
0x00    01 01 01 00               modos: enabled, FORCED_TERMINATION, EACH_DAY_OF_THE_WEEK
0x04    00 00 00 06 00 00 00 00   a regra diária (não usada neste modo)
0x0C    00 00 00 06 00 01 B4 00   domingo        limite ativado, 0x00B4 = 180 min
0x14    00 00 00 06 00 01 00 00   segunda-feira  limite ativado, 0 min: sem jogar
0x1C    00 00 00 06 00 01 00 00   terça-feira    limite ativado, 0 min
0x24    00 00 00 06 00 01 00 00   quarta-feira   limite ativado, 0 min
0x2C    00 00 00 06 00 01 00 00   quinta-feira   limite ativado, 0 min
0x34    00 00 00 06 00 01 78 00   sexta-feira    limite ativado, 0x0078 = 120 min
0x3C    00 00 00 06 00 01 B4 00   sábado         limite ativado, 0x00B4 = 180 min
```

Um dia, campo a campo (o domingo acima):

```
00   00   00   06   00   01   B4 00
│    │    │    │    │    │    └───┴── limite, minutos, u16 LE: 0x00B4 = 180   verificado
│    │    │    │    │    └─────────── sinalizador de limite: 1 = este dia tem limite  verificado
│    │    │    │    └──────────────── volta a poder jogar, minuto: 00         verificado
│    │    │    └───────────────────── volta a poder jogar, hora: 06           verificado
│    │    └────────────────────────── alarme de hora de dormir, minuto        verificado
│    └─────────────────────────────── alarme de hora de dormir, hora          verificado
└──────────────────────────────────── hora de dormir ativada                  verificado
```

O código (`library/boreale-link/modules/playguard/core/pure.h`) lê o mesmo bloco como 34 u16 em vez de
bytes. O `header=0101 0001` do relatório são os dois primeiros: bytes `01 01`,
depois `01 00`. Como o cabeçalho tem 12 bytes, os u16 de um dia atravessam os
campos dele: o `[+0]` = `0x0600` de um dia são os bytes +2 e +3 (minuto do
alarme, hora de voltar a jogar), o `[+1]` = `0x0100` os bytes +4 e +5 (minuto de
voltar a jogar, sinalizador de limite), o `[+2]` os minutos.

Os relatórios da manhã (sem PIN, sem limite) mostram o bloco “tudo desligado”:

```
0x00    00 00 00 00               cabeçalho: tudo zero
0x04    00 00 00 06 00 00 00 00   só resta o 06
0x0C    00 00 00 00 00 00 00 00   domingo … sábado: tudo zero
 …
```

### 1459, byte a byte

Do mesmo relatório das 20:10:

```
0x00  02 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
      └ 02: hoje tem um limite (00 sem limite; outros valores desconhecidos)
0x10  00 C8 6E 7B 4C 01 00 00 00 00 00 00 00 00 00 00
      └──────── u64 LE ───────┘
       0x0000014C7B6EC800 ns = 1428 s, o valor que o 1454 retornou
```

## Ainda em aberto

- O 1406 `GetSettingsLastUpdated` falha com `0x0001188E`: por quê?
- Um console no modo `DAILY`, para confirmar o byte `02` em hardware (ele vem
  do sysmodule, não de um bloco que o PlayGuard tenha visto).
- Horas de dormir diferentes de um dia para outro, definidas pelo app do
  celular (a resposta do console só foi conferida para a de hoje).
- O primeiro byte do 1459; a entrada do 1460 e o que difere do 1459 (23.0.0+).
- Quando o tempo gasto é zerado sozinho; por quanto tempo ele fica parado depois
  que o relógio volta (até o relógio passar do horário antigo?).
- O que fez o byte `07` do cabeçalho passar de `06` para `00`.
- O byte `01` de cada entrada da lista de comunicação livre.
- Se o tempo gasto conta enquanto desbloqueado temporariamente (o app diz que
  *pode* não contar). A pausa do PlayGuard enquanto o responsável está nele
  depende de não contar: compare o 1454 antes e depois de alguns minutos em
  pausa.
- Se um jogo deixado aberto no menu HOME conta (há pais que relatam que sim;
  combina com “enquanto um aplicativo está aberto”) e o modo de espera não: não
  medido pelo PlayGuard.
- Se um PIN digitado pelo menu HOME é registrado em algum lugar que o PlayGuard
  possa ler (o app do celular o mostra desde a 2.5.0; veja
  [companion-app.md](companion-app.md)).

## Como adicionar uma descoberta

1. Ative as ferramentas de desenvolvedor, tire um relatório de diagnóstico, mude
   uma coisa e tire outro. Para o bloco do temporizador, salve primeiro a
   referência (Desenvolvedor › Comparar bloco do tempo de jogo): o próximo
   relatório lista todos os bytes que mudaram.
   Para o que muda ao longo do tempo (o tempo gasto, o 1459, um zeramento à
   meia-noite), ative em vez disso *Desenvolvedor › Registrar o limite de tempo
   de jogo*: uma linha CSV a cada 30 s em `logs/play_timer/log.csv` enquanto o
   PlayGuard está aberto (o próprio tempo dele conta, então o tempo diminui só
   com o PlayGuard). As duas colunas em hexadecimal só são gravadas quando
   mudam. A última coluna, `event`, diz por que uma linha foi gravada fora do
   ciclo de 30 s: `recording started`, cada alteração que o PlayGuard faz, do
   jeito que o histórico de alterações dele a descreve (`limits per_day [120 …]
   -> [180 …]`, `clock`, `unlock` …), gravada logo depois dela, e
   `play not counted for 1800 s` quando o tempo gasto (1952) avançou pelo menos
   60 s menos que o relógio do usuário desde a linha anterior: o console em modo
   de espera, o jogo fechado ou o menu HOME no meio, já que o próprio PlayGuard
   não está rodando nesses momentos. As duas leituras que vêm depois do
   intervalo são a prova. Um relógio adiantado nas Configurações do console é
   lido do mesmo jeito. Para testar que o modo de espera não conta: anote o
   1952, coloque o console em modo de espera por alguns minutos, abra o
   PlayGuard de novo e leia a primeira linha depois disso. Não há linha para o
   zeramento do dia (o 1952 diminuindo). O que é feito fora do PlayGuard
   (Configurações do console, o PIN digitado no menu HOME) não é identificado:
   anote. Os últimos 48 KB vão junto com *Enviar um relatório online*. O
   PlayGuard não roda em segundo plano: o registro para enquanto um jogo está
   aberto e enquanto o console está em modo de espera.
2. Anote o firmware, a data e exatamente o que foi alterado entre os dois.
3. Adicione o fato aqui com a sua situação e atualize o comentário ao lado do
   código que o usa.
