<!-- translated from docs/parental-controls.md, sha256 01167f7a9516 -->
# Como funciona o controlo parental da Switch

O PlayGuard é controlo parental para uma Nintendo Switch modificada (Atmosphère), sem telemóvel e sem Conta Nintendo: um limite diário de tempo de jogo e um PIN, definidos na consola. Esta página é a referência técnica por trás dele.

O que o PlayGuard sabe sobre o serviço de controlo parental da consola
(`pctl`), o temporizador de jogo e os relógios à sua volta: o que dizem as
referências públicas e o que foi descoberto em hardware durante o
desenvolvimento do PlayGuard. É suposto crescer: cada relatório de diagnóstico
que ensine algo novo deve acabar aqui.

Cada facto indica o grau de certeza:

- **verificado**: visto numa consola, com o firmware em que foi visto;
- **observado**: visto em relatórios de diagnóstico, consistente, mas não testado de todas as formas;
- **inferido**: deduzido da estrutura ou de outros factos, não testado diretamente;
- **desconhecido**: ainda em aberto. Um relatório de diagnóstico que responda é bem-vindo.

O código é a referência para os detalhes: `library/boreale-link/modules/playguard/core/pctl_ops.c` (tabela de
comandos, gestão da sessão), `library/boreale-link/modules/playguard/core/pure.h` (o bloco do temporizador de jogo),
`library/boreale-link/modules/playguard/core/time_ops.h` (relógios), `sysmodule/rescue/source/main.c` (recuperação).
Referência pública: [switchbrew, Parental Control services](https://switchbrew.org/wiki/Parental_Control_services).

## O serviço e a sua sessão

- O PlayGuard corre sob o Atmosphère, onde o `pctlInitialize` da libnx abre uma
  sessão privilegiada `pctl:a` / `pctl:s`. Os comandos privilegiados
  (definições, PIN, escritas do temporizador de jogo) só funcionam aí.
- O `pctl:a` aceita **uma única sessão**. Mantê-la enquanto o sistema a quer
  (o pedido de PIN do menu HOME, o applet `pctlauth`) tornou o Atmosphère
  instável (verificado, 22.5.0). Por isso, o PlayGuard abre uma sessão, faz uma
  tarefa e fecha-a, sempre, incluindo em caso de erro.
- O applet do PIN (`pctlauth`, usado para registar, alterar ou pedir o PIN)
  abre a sua própria sessão privilegiada: a do PlayGuard tem de ser fechada
  primeiro.
- Um pedido malformado faz o serviço descartar a sessão (`0xF601`): o comando
  seguinte precisa de uma nova (`pctl_ops_reinit`).

## Restrições

| Comando | O quê | Notas |
|---|---|---|
| 1031 `IsRestrictionEnabled` | controlo parental ativo | `false` enquanto não houver PIN definido (observado, 22.0.0) |
| 1032 / 1033 `Get/SetSafetyLevel` | 0 nenhum, 1 personalizado, 2 criança pequena, 3 criança, 4 adolescente | |
| 1034 `GetSafetyLevelSettings(level)` | o que uma predefinição restringe | 22.0.0: nível 2 → idade 7, sns 1, comm 1; nível 3 → 12, 1, 1; nível 4 → 16, 0, 0 (observado) |
| 1035 / 1036 `GetCurrentSettings` / `SetCustomSafetyLevelSettings` | 3 bytes: idade de classificação, publicação em redes sociais restringida, comunicação livre restringida | o 1036 só se aplica no nível personalizado |
| 1037 / 1038 `Get/SetDefaultRatingOrganization` | organismo de classificação, < 13 | 6 é PEGI numa consola europeia (observado) |
| 1039 / 1044 lista de aplicações com comunicação livre | contagem, depois entradas de 16 bytes | entrada: ID da aplicação (u64, LE), depois `01` e sete zeros (observado); o significado do `01` é desconhecido |
| 1062 / 1063 restrição da visão estereoscópica (3D) | bool | segue o desbloqueio temporário: `false` enquanto desbloqueada, `true` depois de voltar a bloquear (observado, 22.0.0) |
| 1903 / 1904 lista de aplicações isentas (depuração) | contagem, depois entradas | sempre vazia até agora |
| 1406 `GetSettingsLastUpdated` | tempo POSIX | **falha sempre com `0x0001188E`** na consola de teste (observado, 22.0.0 e 23.0.1); a causa é desconhecida |
| 1403 `IsPairingActive` | aplicação móvel associada | |
| 1043 `DeleteSettings` | apaga o PIN e todas as restrições | **não pode ser anulado** |
| 1941 `DeletePairing` | desvincula a aplicação móvel | |
| 1601 / 1602 / 1603 | | devolvem `0x00010A8E` numa consola normal: não utilizáveis (o sysmodule da 22.5.0 devolve esse código quando à sessão falta um bit de capacidade, tal como obtido por engenharia inversa pelo [NX-Pctl-Manager](https://github.com/tailiang2008/NX-Pctl-Manager/blob/main/docs/pctl-reverse-engineering.md)) |

## PIN e desbloqueio temporário

- 1206 `GetPinCodeLength`: 0 significa sem PIN.
- 1208 `GetPinCode`: o PIN é devolvido num **buffer de ponteiro HIPC**
  (`SfBufferAttr_HipcPointer`), terminado em NUL. O PlayGuard nunca regista nem
  comunica o seu conteúdo.
- 1201 `UnlockRestrictionTemporarily` (verificado, 22.1.0), duas armadilhas:
  - o buffer tem de ser um buffer de ponteiro HIPC; um buffer map-alias, ou
    nenhum buffer, faz o serviço descartar a sessão (`0xF601`);
  - o PIN tem de ser passado terminado em NUL (`length + 1` bytes); os dígitos
    sozinhos são recusados com `0xF80E`.
  - Segundo o sysmodule da 22.5.0, tal como obtido por engenharia inversa pelo
    [NX-Pctl-Manager](https://github.com/tailiang2008/NX-Pctl-Manager/blob/main/docs/pctl-reverse-engineering.md):
    a sua verificação do PIN responde `0x0000F08E` (2142-0120) para um PIN
    errado ou que não tenha de 4 a 8 dígitos, e `0x0001088E` (2142-0132) quando
    não há PIN registado. O PlayGuard identifica ambos, ainda não verificados
    numa consola.
- 1006 `IsRestrictionTemporaryUnlocked` confirma o desbloqueio. O 1201 pode ter
  êxito enquanto o 1006 ainda lê `false`: o PlayGuard verifica e volta a
  bloquear com o 1007 `RevertRestrictionTemporaryUnlocked` quando não consegue
  saber.
- Enquanto temporariamente desbloqueada, o 1453 `IsPlayTimerEnabled` lê `false`
  (observado, 22.0.0).
- Reiniciar a consola termina um desbloqueio temporário: a consola volta
  bloqueada, com ou sem PlayGuard (observado, 23.0.1).
- Registar ou alterar o PIN passa pelo applet `pctlauth`; o comando direto
  `SetPinCode` é recusado.
- O sysmodule de recuperação usa a mesma sequência 1208 → 1201 no arranque, sem
  applet nem ecrã, por isso continua a funcionar enquanto o temporizador de
  jogo bloqueia todos os programas.

## O temporizador de jogo

### Comandos

| Comando | O quê | Notas |
|---|---|---|
| 1453 `IsPlayTimerEnabled` | temporizador ativo | `true` mesmo com um bloco só de zeros e sem PIN; `false` enquanto temporariamente desbloqueada (observado, 22.0.0) |
| 1455 `IsRestrictedByPlayTimer` | o temporizador está a bloquear o jogo neste momento | continua `false` para lá do limite enquanto a consola apenas avisa (`ALARM`); `true` para lá dele quando suspende, mesmo temporariamente desbloqueada (observado, 2026-10-14) |
| 1454 `GetPlayTimerRemainingTime` | TimeSpan, **nanossegundos**, com sinal | o limite de hoje menos o tempo gasto; 0 quando hoje não há limite; **abaixo de 0** quando se jogou mais do que o limite (a consola apenas a avisar, ou o controlo parental desbloqueado): menos o tempo em excesso, sendo 1454 + 1952 ainda o limite (observado, 22.0.0, 2026-10-14: -224 s e 224 s num dia de 0 minutos) |
| 1952 `GetPlayTimerSpentTimeForTest` | TimeSpan, nanossegundos | tempo gasto hoje, ver abaixo |
| 1459 `GetPlayTimerRemainingTimeDisplayInfo` [20.0.0+] | 0x20 bytes | estrutura parcialmente conhecida, ver abaixo |
| 1458 / 1953 alarme desativado (obter / definir para depuração) | bool | enquanto definido, o alarme de tempo esgotado não aparece |
| 1451 / 1452 `Start/StopPlayTimer` | | |
| 1954 `IsBedtimeAlarmEnabled` [18.0.0+] | bool | a hora de dormir de hoje |
| 1956 / 1957 hora / minuto do alarme de hora de dormir [18.0.0+] | u8 cada | |
| 1958 / 1959 hora / minuto em que se volta a poder jogar [20.0.0+] | u8 cada | |
| 1960 `GetExtraPlayingTimeForDebug` [20.0.0+] | | sempre 0 até agora |
| 145601 `GetPlayTimerSettings` | 0x44 bytes [tamanho 21.0.0+] | o bloco abaixo |
| 195101 `SetPlayTimerSettingsForDebug` | 0x44 bytes | escreve o bloco |
| 1460 `GetWatcherStatusDisplayInfo` [23.0.0+] | entra 1 byte, saem 0x18 bytes | com 0: os primeiros 0x18 bytes do 1459 (observado, 23.0.1); o resto da sua estrutura e a sua entrada são desconhecidos |

**Nunca chamar o 1456 ou o 1951**: são as variantes «antigas» da 18.0.0–20.5.0
e fecham a sessão na 21.0.0+.

### Escrever em segurança

Escrever as definições enquanto o temporizador está em contagem decrescente
desestabiliza o Atmosphère. Cada escrita do temporizador de jogo pelo PlayGuard
relê o 1453 / 1455 / 1006 na sua própria sessão imediatamente antes de
escrever, e recusa enquanto o temporizador estiver ativo ou a restringir e não
temporariamente desbloqueado.

Sem PIN registado, o 195101 não escreve nada e mesmo assim responde OK (o
sysmodule da 22.5.0, tal como obtido por engenharia inversa pelo
[NX-Pctl-Manager](https://github.com/tailiang2008/NX-Pctl-Manager/blob/main/docs/pctl-reverse-engineering.md)):
as escritas do limite, da hora de dormir e de «quando o tempo acabar» leem
primeiro o 1206 e recusam com «sem PIN» (um 1206 que não possa ser lido deixa a
escrita avançar; a releitura continua a detetar uma escrita ignorada). O mesmo
sysmodule responde `0x00010E8E` (2142-0135) enquanto o seu gestor de definições
ainda não está configurado.

### O bloco de definições (145601 / 195101)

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

O cabeçalho, a partir do sysmodule `pctl` da 22.5.0, tal como obtido por
engenharia inversa pelo
[NX-Pctl-Manager](https://github.com/tailiang2008/NX-Pctl-Manager/blob/main/docs/pctl-reverse-engineering.md)
(a tabela de campos do seu próprio ficheiro de definições, `enabled`, `mode`,
`weekUsed`, depois as regras, e os nomes dos bytes 1 e 2 no serializador da
sincronização com o servidor). Corresponde a todos os blocos que o PlayGuard já
viu (`01 01 01 00`); o byte `01` a `0` (`ALARM`) foi verificado numa consola
(2026-10-14), `DAILY` ainda não:

| Byte | Observado | Significado |
|---|---|---|
| `00` | `01` | `enabled`: o pctl limpa-o numa escrita 195101 e só o volta a definir quando o relógio de rede fornece a hora |
| `01` | `01` | `restrictionMode`: `0` `ALARM` (apenas um aviso), `1` `FORCED_TERMINATION` (o software é suspenso) |
| `02` | `01` | `timerMode`: `0` `DAILY` (a regra diária, todos os dias), `1` `EACH_DAY_OF_THE_WEEK` (os sete dias) |
| `03` | `00` | reservado |
| `04..0B` | `00 00 00 06 00 00 00 00` | a regra diária, no formato de um dia. O seu `06` (byte `07`) permanece no bloco «desligado», mas já foi visto passar a `00` com os limites mantidos (observado, 22.0.0, entre as 20:10 e as 20:44 de 2026-10-09; não se sabe o que o alterou) |

O que o PlayGuard faz com eles (`library/boreale-link/modules/playguard/core/pure.c`): no modo `DAILY`, os
limites e horas de dormir mostrados são os da regra diária, para todos os dias
(os sete dias são ignorados pela consola). Uma escrita que altere um bloco
assim passa-o primeiro para `EACH_DAY_OF_THE_WEEK`, dando a cada dia a regra
diária (dias só de zeros quando não tem nada ativo), para que a consola faça o
mesmo que antes, exceto a alteração; voltar a escrever o que foi lido deixa-o
como está. O `restrictionMode` é mantido como foi lido por essas escritas;
*Tempo de jogo › Quando o tempo acabar* mostra-o e altera-o, apenas o byte
`01`, depois de definido um limite ou uma hora de dormir (o bloco «desligado»
é só zeros, e o limite seguinte dá-lhe o `01 01 01 00` observado).
A escrita é relida, e o bloco reposto quando a consola não o mantém.

A leitura byte a byte de um bloco real está em
[Ler um relatório de diagnóstico](#ler-um-relatório-de-diagnóstico).

Um dia (8 bytes):

| Byte | Campo | Estado |
|---|---|---|
| +0 | hora de dormir ativa | **verificado, 22.0.0** |
| +1, +2 | hora e minuto do alarme de hora de dormir | **verificado, 22.0.0** |
| +3, +4 | volta a poder jogar, hora e minuto (06:00 por predefinição) | **verificado, 22.0.0** |
| +5 | indicador «este dia tem um limite» | verificado |
| +6, +7 | o limite desse dia em minutos, u16 LE | **verificado, 22.0.0** |

- Um dia sem limite: indicador 0, minutos 0. Um dia com o indicador ativo e
  0 minutos é um verdadeiro **limite de 0 minutos**: sem jogo nesse dia. O
  PlayGuard escreve-o para um dia definido como 0.
- Tudo a zero exceto o byte `07` do cabeçalho (`06`): sem limite e sem hora de
  dormir. O PlayGuard escreve tudo a zeros para «sem limite em nenhum dia», o
  único bloco «desligado» visto a funcionar. O 1453 continua a ler `true` com
  esse bloco (observado, 22.0.0).
- Os bytes da hora de dormir correspondem às definições diárias da aplicação
  móvel (`timeToPlayInOneDay`, `bedtime.enabled`, `endingTime`,
  `startingTime`). Verificado na 22.0.0 (2026-10-14): com 22:30 e voltar a
  poder jogar às 09:00, definidos pelo PlayGuard, todos os dias leem
  `01 16 1E 09 00` (ativo, 22, 30, 9, 0) e o 1954 / 1956 / 1957 / 1958 / 1959
  comunicam ativo, 22:30 e 09:00. Uma escrita da hora de dormir continua a ser
  conferida com o 1954 / 1956 / 1957 e anulada quando a consola discorda.

O que o PlayGuard aceita como esta estrutura (`pt_plausible`, `library/boreale-link/modules/playguard/core/pure.c`):
em cada dia e na regra diária `04..0B`, os interruptores da hora de dormir e do
limite `0` ou `1`, horas abaixo de 24, minutos abaixo de 60, o limite de 0 a
1440 minutos (ou `FFFF`). Os quatro bytes de modo não são verificados, por isso
qualquer valor passa aí (um modo diferente de zero é lido como `1`). Só é
recusado o que a estrutura não consegue conter, para que uma definição da
aplicação móvel nunca vista não bloqueie o PlayGuard. Um bloco que falhe (um
firmware que alterou a estrutura, ou lixo) não é mostrado, e todas as escritas
do temporizador de jogo o recusam sem escrever (*as definições do temporizador
de jogo da consola estão num formato que o PlayGuard não compreende*); o
relatório de diagnóstico continua a tê-lo, byte por byte.

Como foi confirmado o campo dos minutos (22.0.0, 2026-10-09): o bloco foi
guardado como referência (Programador › Comparar o bloco do temporizador), o
domingo e o sábado foram alterados de 120 para 180 minutos no PlayGuard e
depois o bloco foi lido de novo. Só mudaram dois bytes: `0x12` e `0x42`, ambos
de `78` → `B4`. O cabeçalho, os indicadores e os bytes da hora de dormir
ficaram como estavam.

### O cabeçalho são os modos mais uma regra «diária»

Isto era uma hipótese, agora confirmada pelo sysmodule (acima). A API da
aplicação móvel, tal como reproduzida por clientes de código aberto
([pynintendoparental](https://github.com/pantherale0/pynintendoparental), usado
pelo Home Assistant, e
[switch-parental-controls](https://github.com/udondan/switch-parental-controls)),
descreve o temporizador de jogo com:

- `restrictionMode`: `ALARM` (apenas um alarme) ou `FORCED_TERMINATION` (o
  software é suspenso);
- `timerMode`: `DAILY` (uma regra para todos os dias) ou `EACH_DAY_OF_THE_WEEK`;
- `dailyRegulations`: essa única regra, e `eachDayOfTheWeekRegulations`: sete,
  cada uma com um limite e uma hora de dormir.

São exatamente oito regras e alguns modos, e o bloco contém:

- 12 bytes de cabeçalho = **4 bytes de modo + uma regra de 8 bytes**;
- os bytes `04..0B` seguem o formato de um dia ao byte, até ao `06` da hora
  predefinida de 06:00 para voltar a jogar na posição +3, que nenhum outro
  campo do cabeçalho explicaria;
- esse `06` permanece quando tudo o resto é limpo, como um valor predefinido.
  Também foi visto passar a `00` enquanto todos os limites se mantinham: um
  valor que pode mudar, como poderia mudar a hora de voltar a jogar de uma
  regra que ninguém usa.

Portanto, a suposição era: os bytes `00..03` contêm os modos e os bytes
`04..0B` a regra `DAILY`. O sysmodule situa-os: o byte `01` é o
`restrictionMode`, o byte `02` o `timerMode`.

Ainda vale a pena verificar numa consola (com o bloco guardado antes e reposto
depois): pôr um limite na regra `04..0B`, definir o byte `02` como 0 e depois
ler o 1454 / 1459: o tempo restante deve seguir a regra diária. Para o
`restrictionMode`, deixar o tempo esgotar uma vez com cada valor do byte `01` e
registar se o software é suspenso.

### Tempo gasto e tempo restante

Observado na 22.0.0, 2026-10-09 (uma sexta-feira, limite de 120 minutos):

- 1454 + 1952 = o limite de hoje, sempre: 1645 + 5555, 1560 + 5640 e
  1428 + 5772 segundos, todos 7200 s = 120 min.
- Alterar os limites de outros dias não mexe no tempo restante de hoje.
- O 1952 avança em tempo real enquanto uma aplicação está a correr, **PlayGuard
  incluído**: +85 s entre dois relatórios separados por 85 s, +132 s em 132 s.
- Também conta sem limite definido e sem PIN (+370 s em 370 s, todos os dias
  vazios).
- Só cresceu 354 s ao longo de duas horas, parte delas temporariamente
  desbloqueada: o tempo fora de aplicações, ou desbloqueado, não parece contar
  (inferido; não medido em separado).

**Mudar o relógio repõe a zero o tempo gasto** (observado, 22.0.0,
2026-10-09, relatórios da noite):

| Quando (relógio do utilizador, local) | O que aconteceu | 1952 gasto | 1454 restante |
|---|---|---|---|
| 20:10 | | 5772 s | 1428 s |
| entretanto | correção automática ativada: o relógio do utilizador salta 1411 s **para a frente**, para o relógio de rede | | |
| 21:08 | | **54 s** | 7146 s |
| 21:08 → 20:45 | o PlayGuard acerta o relógio de rede por NTP: o relógio do utilizador acompanha, 1387 s **para trás** | | |
| 20:45:14 | | **0 s** | 7200 s |
| 20:45:27 | | 0 s | 7200 s |
| 20:46:22 | PlayGuard aberto o tempo todo | **0 s** | 7200 s |

- Depois do salto para a frente, o dia recomeçou: 54 s contados desde então,
  em mais de 1900 s de intervalo entre relatórios. Se foi o próprio salto ou
  outra coisa entretanto que o repôs é inferido, não é certo.
- O salto para trás repô-lo de imediato e o tempo **deixou de contar** (55 s
  com o PlayGuard aberto, ainda 0). Explicação provável, a confirmar: a consola
  conta a partir de uma hora de referência que agora está no futuro (21:08) e
  espera que o relógio a ultrapasse.
- Ambos repõem o tempo restante no limite completo: mudar o relógio é uma forma
  de contornar o temporizador de jogo, e o próprio *Tempo de jogo › Relógio de
  rede* do PlayGuard fá-lo.

Quando o tempo gasto se repõe sozinho (meia-noite na hora local, ou a hora de
voltar a poder jogar) ainda não está confirmado.

O que o PlayGuard faz com isto:

- **Estado do temporizador** (`source/action/timer_health_logic.cpp`): como o
  seu próprio tempo conta enquanto corre como aplicação, o tempo restante tem
  de descer enquanto está no ecrã. Com o temporizador ativo, um limite acima de
  0 hoje, não atingido, sem desbloqueio temporário e com o PlayGuard não aberto
  a partir do álbum, um tempo restante que não se tenha movido 5 s ao longo de
  cerca de 90 s no ecrã faz com que *Hoje* e o temporizador de jogo digam que a
  consola não está a contar. As causas prováveis que indica vêm do que está
  acima (um relógio atrasado) e de utilizadores de outras ferramentas
  ([NX-Pctl-Manager #2](https://github.com/tailiang2008/NX-Pctl-Manager/issues/2),
  um relógio de rede nunca acertado; #3 e #7, um limite acabado de escrever).
  Ainda não visto numa consola: inferido da tabela acima.
- **Alterações feitas fora do PlayGuard** ([config.md](../config.md#watchjson)):
  o tempo gasto, calculado como o limite de hoje menos o tempo restante (somam
  o limite), a descer no mesmo dia; o relógio do utilizador a mover-se em
  relação ao relógio estável; limites diferentes dos que o PlayGuard viu por
  último.

### Quando o tempo acaba

**Um limite escrito pelo PlayGuard é aplicado pela consola** (verificado,
22.0.0, 2026-10-09): esgotado o tempo de hoje, o sistema apresentou a sua
mensagem em ecrã inteiro «limite de tempo atingido, sem mais jogo hoje» (em
francês: *Vous avez atteint la limite de temps de jeu et ne pouvez plus jouer
aujourd'hui*), com apenas duas opções: *Modo de repouso* e *Desativar o
controlo parental* (a segunda pede o PIN).

- Nenhuma opção «continuar»: o comportamento de suspensão
  (`FORCED_TERMINATION`), que é o que o byte `01` desse bloco (`01`) indica.
- Por isso, o PlayGuard diz o que a consola faz no limite a partir desse byte:
  sempre «Tempo esgotado», depois o jogo suspenso, ou apenas um aviso quando
  definido como «só alarme» (na aplicação do telemóvel, ou em *Quando o tempo
  acabar*; um limite abaixo do tempo já jogado avisa então que não haverá
  suspensão). `ALARM` verificado numa consola (2026-10-14): no limite, a
  consola avisou e o jogo continuou; o 1455 continuou `false` e o 1454 desceu
  abaixo de 0, pelo tempo para além do limite, que *Hoje* e o separador
  Temporizador de jogo mostram. A suspensão pode fazer perder progresso não
  guardado (Nintendo: [definições do limite de tempo](https://www.nintendo.com/sg/parents/switch/time/settings.html)),
  por isso as confirmações avisam disso, e *Terminar o jogo por hoje* pode
  esperar 5 minutos.
- O pedido de PIN por trás de *Desativar o controlo parental* é o do sistema:
  uma criança que saiba o PIN ultrapassa aí o limite.

### 1459 `GetPlayTimerRemainingTimeDisplayInfo`

0x20 bytes. Observado na 22.0.0:

| Offset | Tamanho | Valor |
|---|---|---|
| 0x00 | 1 | `02` enquanto hoje tem um limite, `00` sem limite |
| 0x01..0x0F | | zeros |
| 0x10 | 8 | o tempo restante em nanossegundos, o mesmo valor do 1454 |
| 0x18..0x1F | | zeros |

Sem qualquer limite, os 0x20 bytes são todos zero. O que o primeiro byte
significa (um estado de apresentação? que mensagem mostra o menu HOME?) é
**desconhecido**: um relatório tirado com o tempo esgotado, ou alguns minutos
antes, deverá esclarecê-lo.

## Relógios

O temporizador de jogo conta por dia, por isso os relógios da consola
importam.

- O serviço `time:s` fornece o relógio do utilizador (o que o menu HOME
  mostra), o relógio de rede e o relógio local, em segundos POSIX UTC.
- 100 `IsStandardUserSystemClockAutomaticCorrectionEnabled`: quando está
  desativada, o relógio do utilizador não segue o relógio de rede. O PlayGuard
  recusa então escrever uma hora medida no relógio de rede, para que a
  definição do próprio sistema continue a mandar. A exceção é uma consola a que
  nenhum servidor de hora responde: *Acertar o relógio de rede pelo relógio da
  consola* (`time_clock_set_to_user`, decidido por
  `source/action/offline_clock_logic.cpp`) escreve o relógio do utilizador,
  lido na mesma sessão, no relógio de rede, também com a correção desativada.
  O relógio do utilizador é a fonte e não se move; ativar a correção depois
  deverá então deixá-lo no lugar, por ambos os relógios serem iguais (inferido
  do salto abaixo; ainda não experimentado numa consola).
- 200 `IsStandardNetworkSystemClockAccuracySufficient`.
- Na consola de teste, o relógio de rede estava 1411 s (23,5 min) adiantado em
  relação ao relógio do utilizador, com a correção automática desativada e a
  precisão insuficiente (observado, 22.0.0, 2026-10-09). O errado era o relógio
  de rede: quando a correção automática foi ativada, o relógio do utilizador
  saltou para ele, e acertar o relógio de rede por NTP (europe.pool.ntp.org,
  depois fr.pool.ntp.org) atrasou ambos 1387 s, verificado relendo-o. O 200
  passou então a ler `true`.
- Com a correção automática ativada, o relógio do utilizador segue de imediato
  um relógio de rede escrito pelo PlayGuard (mesmo valor no relatório tirado
  logo a seguir).

## Ler um relatório de diagnóstico

O relatório imprime o que cada comando devolve, em bruto. Três hábitos tornam-no
legível:

- **Little-endian.** Cada número que a consola envia é guardado com o byte
  menos significativo primeiro. `78 00` é `0x0078` = 120; `00 C8 6E 7B 4C 01
  00 00` é `0x0000014C7B6EC800`.
- **TimeSpan é em nanossegundos.** Divida por 1 000 000 000:
  `0x0000014C7B6EC800` = 1 428 000 000 000 ns = 1428 s = 23 min 48 s.
- **`rc=0x00000000` é êxito.** Qualquer outro valor é um código de resultado do
  Horizon; o valor que se lhe segue não tem então significado (o relatório
  imprime `-`).

### Uma entrada da lista de comunicação livre (1044)

O relatório imprime uma linha por entrada: o ID da aplicação, depois os oito
bytes seguintes tal como devolvidos (`0100C9A00ECE6000  01 00 00 00 00 00 00 00`).
Byte a byte:

```
00 60 CE 0E A0 C9 00 01   01   00 00 00 00 00 00 00
└──────── u64 LE ───────┘  │   └─────── zeros ─────┘
 application 0100C9A00ECE6000  unknown, always 01
```

### O bloco do temporizador de jogo, byte a byte

O bloco do relatório das 20:10 (22.0.0, 2026-10-09), tal como o relatório o
imprime:

```
01 01 01 00 00 00 00 06 00 00 00 00 00 00 00 06
00 01 B4 00 00 00 00 06 00 01 00 00 00 00 00 06
00 01 00 00 00 00 00 06 00 01 00 00 00 00 00 06
00 01 00 00 00 00 00 06 00 01 78 00 00 00 00 06
00 01 B4 00
```

Dividido nos seus campos em vez de linhas de 16:

```
offset  bytes                     campo
0x00    01 01 01 00               modos: enabled, FORCED_TERMINATION, EACH_DAY_OF_THE_WEEK
0x04    00 00 00 06 00 00 00 00   a regra diária (não usada neste modo)
0x0C    00 00 00 06 00 01 B4 00   domingo        limite ativo, 0x00B4 = 180 min
0x14    00 00 00 06 00 01 00 00   segunda-feira  limite ativo, 0 min: sem jogo
0x1C    00 00 00 06 00 01 00 00   terça-feira    limite ativo, 0 min
0x24    00 00 00 06 00 01 00 00   quarta-feira   limite ativo, 0 min
0x2C    00 00 00 06 00 01 00 00   quinta-feira   limite ativo, 0 min
0x34    00 00 00 06 00 01 78 00   sexta-feira    limite ativo, 0x0078 = 120 min
0x3C    00 00 00 06 00 01 B4 00   sábado         limite ativo, 0x00B4 = 180 min
```

Um dia, campo a campo (o domingo acima):

```
00   00   00   06   00   01   B4 00
│    │    │    │    │    │    └───┴── limite, minutos, u16 LE: 0x00B4 = 180   verificado
│    │    │    │    │    └─────────── indicador de limite: 1 = este dia tem limite  verificado
│    │    │    │    └──────────────── volta a poder jogar, minuto: 00         verificado
│    │    │    └───────────────────── volta a poder jogar, hora: 06           verificado
│    │    └────────────────────────── alarme de hora de dormir, minuto        verificado
│    └─────────────────────────────── alarme de hora de dormir, hora          verificado
└──────────────────────────────────── hora de dormir ativa                    verificado
```

O código (`library/boreale-link/modules/playguard/core/pure.h`) lê o mesmo bloco como 34 u16 em vez de
bytes. O `header=0101 0001` do relatório são os dois primeiros: bytes `01 01`,
depois `01 00`. Como o cabeçalho tem 12 bytes, os u16 de um dia atravessam os
seus campos: o `[+0]` = `0x0600` de um dia são os seus bytes +2 e +3 (minuto do
alarme, hora de voltar a jogar), o `[+1]` = `0x0100` os seus bytes +4 e +5
(minuto de voltar a jogar, indicador de limite), o `[+2]` os seus minutos.

Os relatórios da manhã (sem PIN, sem limite) mostram o bloco «tudo desligado»:

```
0x00    00 00 00 00               cabeçalho: tudo a zero
0x04    00 00 00 06 00 00 00 00   só resta o 06
0x0C    00 00 00 00 00 00 00 00   domingo … sábado: tudo a zero
 …
```

### 1459, byte a byte

Do mesmo relatório das 20:10:

```
0x00  02 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
      └ 02: hoje tem um limite (00 sem limite; outros valores desconhecidos)
0x10  00 C8 6E 7B 4C 01 00 00 00 00 00 00 00 00 00 00
      └──────── u64 LE ───────┘
       0x0000014C7B6EC800 ns = 1428 s, o valor que o 1454 devolveu
```

## Ainda em aberto

- O 1406 `GetSettingsLastUpdated` falha com `0x0001188E`: porquê?
- Uma consola no modo `DAILY`, para confirmar o byte `02` em hardware (vem do
  sysmodule, não de um bloco que o PlayGuard tenha visto).
- Horas de dormir que diferem de dia para dia, definidas na aplicação móvel (a
  resposta da consola só foi verificada para a de hoje).
- O primeiro byte do 1459; a entrada do 1460 e o que difere do 1459 (23.0.0+).
- Quando o tempo gasto se repõe sozinho; durante quanto tempo fica parado
  depois de o relógio ser atrasado (até o relógio ultrapassar a hora antiga?).
- O que fez o byte `07` do cabeçalho passar de `06` para `00`.
- O byte `01` de cada entrada da lista de comunicação livre.
- Se o tempo gasto conta enquanto temporariamente desbloqueada (a aplicação diz
  que *pode* não contar). A pausa do PlayGuard enquanto o pai ou a mãe está
  nele depende de não contar: comparar o 1454 antes e depois de alguns minutos
  em pausa.
- Se um jogo deixado aberto no menu HOME conta (há pais que dizem que sim;
  encaixa em «enquanto uma aplicação está aberta») e o modo de repouso não:
  não medido pelo PlayGuard.
- Se um PIN introduzido a partir do menu HOME é registado num sítio que o
  PlayGuard possa ler (a aplicação móvel mostra-o desde a 2.5.0; ver
  [companion-app.md](companion-app.md)).

## Como acrescentar uma descoberta

1. Ative as ferramentas de programador, tire um relatório de diagnóstico, mude
   uma coisa e tire outro. Para o bloco do temporizador de jogo, guarde
   primeiro a referência (Programador › Comparar o bloco do temporizador): o
   relatório seguinte enumera todos os bytes que mudaram.
   Para o que muda ao longo do tempo (o tempo gasto, o 1459, uma reposição à
   meia-noite), ative antes *Programador › Registar o temporizador de jogo*: uma
   linha CSV a cada 30 s em `logs/play_timer/log.csv` enquanto o PlayGuard está
   aberto (o seu próprio tempo conta, por isso o tempo desce só com o
   PlayGuard). As duas colunas em hexadecimal só são escritas quando mudam. A
   última coluna, `event`, diz porque foi escrita uma linha fora do ciclo de
   30 s: `recording started`, cada alteração que o PlayGuard faz, tal como o
   seu histórico de alterações a descreve (`limits per_day [120 …]
   -> [180 …]`, `clock`, `unlock` …), escrita logo a seguir, e
   `play not counted for 1800 s` quando o tempo gasto (1952) avançou pelo menos
   60 s menos do que o relógio do utilizador desde a linha anterior: a consola
   em repouso, o jogo fechado ou o menu HOME pelo meio, já que o próprio
   PlayGuard não está a correr nessas alturas. As duas leituras que se seguem
   ao intervalo são a prova. Um relógio adiantado nas Definições da consola
   lê-se da mesma forma. Para testar que o repouso não conta: anote o 1952,
   ponha a consola em repouso durante alguns minutos, abra o PlayGuard de novo
   e leia a primeira linha a seguir. Não há linha para a reposição do dia (o
   1952 a descer). O que é feito fora do PlayGuard (Definições da consola, o
   PIN escrito no menu HOME) não é identificado: anote-o. Os últimos 48 KB
   seguem com *Enviar um relatório online*. O PlayGuard não corre em segundo
   plano: o registo para enquanto um jogo está aberto e enquanto a consola
   está em repouso.
2. Anote o firmware, a data e exatamente o que foi alterado entre os dois.
3. Acrescente aqui o facto com o seu estado e atualize o comentário junto ao
   código que o usa.
