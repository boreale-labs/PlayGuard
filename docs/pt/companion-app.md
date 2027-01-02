<!-- translated from docs/companion-app.md, sha256 f60e26483fb5 -->
# O PlayGuard e a aplicação móvel

O PlayGuard traz estas definições para uma Nintendo Switch modificada (Atmosphère), sem telemóvel e sem Conta Nintendo: um limite diário de tempo de jogo e um PIN, definidos na consola. Vem da aplicação da Nintendo? Comece pelo [guia curto](nintendo-app.md).

O PlayGuard traz as definições da aplicação móvel da Nintendo,
**Controlo Parental Nintendo Switch**
([App Store](https://apps.apple.com/app/id1190074407),
[Google Play](https://play.google.com/store/apps/details?id=com.nintendo.znma)),
para a própria consola. Uma consola com Atmosphère costuma ser mantida longe
dos servidores da Nintendo, por isso a aplicação móvel já não consegue chegar
até ela: todas as definições que a aplicação oferece devem estar acessíveis no
PlayGuard, offline.

Esta página enumera o que a aplicação móvel faz (versão 2.6.0, setembro de
2026, a partir da página da loja e das notas de versão), o que o PlayGuard já
cobre e o que ainda falta. É a lista de tarefas para a paridade: quando uma
lacuna for preenchida, passa para a primeira tabela.

A forma como as definições são guardadas na consola está descrita em
[parental-controls.md](parental-controls.md).

## Já coberto

| Aplicação móvel | PlayGuard | Notas |
|---|---|---|
| Limite diário de tempo de jogo, igual todos os dias ou um por dia | *Tempo de jogo* | Mais perfis guardados, e o gráfico da semana como editor |
| «Prolongar o tempo de jogo de hoje» (+5 min … +1 h, adicionado na 2.4.0 para +1 h); anular as alterações de hoje | *Tempo extra hoje*, *Terminar o jogo por hoje*; o limite habitual regressa no dia seguinte | Quantidades em *Tempo de jogo › Tempo extra*, incluindo +5/+10/+15 |
| Só alarme, ou suspender o software, quando o tempo acaba | *Tempo de jogo › Quando o tempo acabar* | Mostrado depois de definido um limite ou uma hora de dormir (ver lacuna 1) |
| Alarme de hora de dormir e a hora a partir da qual se volta a poder jogar (2.1.0) | *Tempo de jogo › Alarme de hora de dormir* | Todos os dias, ou por dia da semana; a hora a partir da qual se volta a poder jogar é uma só para todos os dias (ver lacuna 2) |
| Nível de restrição, classificação etária, organismo de classificação, publicar em redes sociais, comunicar com outros jogadores, modo RV (1.10.0) | *Restrições* | |
| Histórico de jogo por jogo | *Atividade* | Mais por conta de utilizador, totais desde sempre e exportação (CSV, JSON, XLSX, PDF) |
| PIN do controlo parental | *Segurança* | Mais mostrar o PIN (pergunta primeiro) e um PIN para abrir o próprio PlayGuard; para um PIN esquecido, o sysmodule de recuperação |
| Associar a aplicação a uma consola | *Segurança › Desvincular a aplicação móvel* | O PlayGuard só pode desvincular, que é o que uma consola mantida offline precisa |

## Em falta

Os mais úteis primeiro. Cada um indica o que o bloqueia.

### 1. Só alarme, ou suspender o software

**Coberto** por *Tempo de jogo › Quando o tempo acabar*; mantido aqui para que
os números das lacunas abaixo não mudem.

- Na API da aplicação é `restrictionMode`: `ALARM` ou `FORCED_TERMINATION`.
- Na consola é o byte `01` do cabeçalho do bloco do temporizador de jogo (`0`
  `ALARM`, `1` `FORCED_TERMINATION`), tal como obtido por engenharia inversa do
  sysmodule `pctl` da 22.5.0 (ver [o cabeçalho](parental-controls.md#o-cabeçalho-são-os-modos-mais-uma-regra-diária)).
- Verificado numa consola (2026-10-14): definida pelo PlayGuard apenas para
  avisar, a consola avisou ao atingir o limite e o jogo continuou, com o tempo
  em excesso contado (1454 abaixo de 0).

### 2. Hora de dormir e hora de início por dia da semana

Desde a 2.4.0, a aplicação móvel define uma hora de início diferente para cada
dia (*Definições detalhadas de fim de dia*), e a regra de cada dia tem a sua
própria hora de dormir. O PlayGuard define o alarme de hora de dormir para todos
os dias ou por dia da semana (segunda a sexta, o fim de semana, ou um só dia);
a hora a partir da qual se volta a poder jogar é uma só para todos os dias.

- Os bytes da hora de dormir por dia estão **verificados** na 22.0.0
  (2026-10-14: uma hora de dormir definida pelo PlayGuard, relida do bloco e
  dos comandos 1954–1959); o PlayGuard continua a conferir cada escrita da hora
  de dormir com o que a consola comunica e, caso contrário, reverte-a.
- **Falta:** uma verificação numa consola: um bloco com horas de dormir
  diferentes em dois dias (definidas pelo PlayGuard ou pela aplicação móvel)
  confirmaria que a consola toca a de cada dia; e código para uma hora de
  início por dia.

### 3. Exceções para software específico

A aplicação móvel pode deixar passar um determinado jogo pelo nível de
restrição (por exemplo, permitir a comunicação num só jogo). O PlayGuard mostra
quantos jogos estão na lista de comunicação livre (comando 1039), mas não
quais.

- O formato das entradas da lista só é parcialmente conhecido (um ID de
  aplicação, depois um byte `01` cujo significado está em aberto); a lista em
  bruto está no relatório de diagnóstico.
- **Falta:** um relatório com uma lista conhecida (um ou dois jogos adicionados
  a partir da aplicação), para descodificar as entradas. Depois, mostrá-las por
  nome e, a seguir, adicionar e remover.

### 4. Histórico das introduções do PIN

Desde a 2.5.0, a aplicação móvel mostra quando o PIN foi introduzido na consola
e pode notificar o pai ou a mãe.

- **Desconhece-se** se a consola regista isto num sítio que o PlayGuard possa
  ler: o registo de eventos de jogo (`pdm:qry`, já lido para a *Atividade*) ou
  o próprio serviço de controlo parental.
- **Falta:** uma cópia do registo de eventos de jogo de uma consola onde o PIN
  tenha sido introduzido, à procura de um evento a essa hora.
- O que o PlayGuard já tem: o seu próprio histórico de alterações
  (*Preferências › Histórico de alterações*) regista os seus desbloqueios
  temporários, não os feitos a partir do menu HOME.

### 5. Relatório mensal

A aplicação móvel envia um relatório de atividade mensal.

- Nada o bloqueia: a *Atividade* já lê todo o registo de eventos de jogo.
  Precisa de uma vista mensal (por jogo, por conta, por dia) e da mesma
  exportação.

## Fora do âmbito

| Aplicação móvel | Porque não |
|---|---|
| Notificações push, controlo remoto, um segundo pai ou mãe, até oito consolas | O PlayGuard corre na consola, offline, e nada dele fica a correr em segundo plano |
| Definições do GameChat | Só na Nintendo Switch 2, na qual o Atmosphère não corre |
| Restrições de compra | Definições da Conta Nintendo, nos servidores da Nintendo, não na consola |

## Pedidos nas avaliações da loja

Também não existem na aplicação móvel; são indicados aqui porque os pais os
pedem.

| Pedido | Estado |
|---|---|
| Um limite por conta de utilizador | Impossível com o temporizador de jogo da consola: um só limite para toda a consola. Um sysmodule de substituição fá-lo ([comparação](compatibility.md)) |
| Um aviso alguns minutos antes do fim, na consola | Os avisos são os da própria consola; o PlayGuard não os altera |
| Uma hora antes da qual a consola não pode ser usada | Coberto pela hora em que se volta a poder jogar, depois da hora de dormir; por dia é a lacuna 2 |
| Definições alteradas com a consola desligada, aplicadas mais tarde | Não se aplica: o PlayGuard altera a consola diretamente |
