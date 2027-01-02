<!-- translated from docs/companion-app.md, sha256 f60e26483fb5 -->
# O PlayGuard e o app do celular

O PlayGuard traz estas configurações para um Nintendo Switch desbloqueado (Atmosphère), sem celular e sem Conta Nintendo: um limite diário de tempo de jogo e um PIN, definidos no console. Vindo do app da Nintendo? Comece pelo [guia curto](nintendo-app.md).

O PlayGuard traz as configurações do app de celular da Nintendo,
**Controle dos pais do Nintendo Switch**
([App Store](https://apps.apple.com/app/id1190074407),
[Google Play](https://play.google.com/store/apps/details?id=com.nintendo.znma)),
para o próprio console. Um console rodando o Atmosphère costuma ficar longe
dos servidores da Nintendo, então o app do celular não consegue mais chegar até
ele: toda configuração que o app oferece deve estar acessível pelo PlayGuard,
offline.

Esta página lista o que o app do celular faz (versão 2.6.0, setembro de 2026,
a partir da página na loja e das notas de versão), o que o PlayGuard já cobre e
o que ainda falta. É a lista de pendências para a paridade: quando uma lacuna
for resolvida, ela passa para a primeira tabela.

Como as configurações são armazenadas no console está descrito em
[parental-controls.md](parental-controls.md).

## Já coberto

| App do celular | PlayGuard | Observações |
|---|---|---|
| Limite diário de tempo de jogo, igual todos os dias ou um por dia | *Tempo de jogo* | Mais perfis salvos, e o gráfico da semana como editor |
| “Estender o tempo de jogo de hoje” (+5 min … +1 h, adicionado na 2.4.0 para +1 h); desfazer as alterações de hoje | *Tempo extra hoje*, *Encerrar o jogo por hoje*; o limite de sempre volta no dia seguinte | Quantidades em *Tempo de jogo › Tempo extra*, incluindo +5/+10/+15 |
| Só alarme, ou suspender o software, quando o tempo acaba | *Tempo de jogo › Quando o tempo acabar* | Aparece depois de definido um limite ou uma hora de dormir (veja a lacuna 1) |
| Alarme de hora de dormir e o horário em que se pode voltar a jogar (2.1.0) | *Tempo de jogo › Alarme de hora de dormir* | Todos os dias, ou por dia da semana; o horário de voltar a jogar é um só para todos os dias (veja a lacuna 2) |
| Nível de restrição, classificação etária, órgão de classificação, publicar em redes sociais, comunicar-se com outros jogadores, modo RV (1.10.0) | *Restrições* | |
| Histórico de jogo por jogo | *Atividade* | Mais por conta de usuário, totais de todo o período e exportação (CSV, JSON, XLSX, PDF) |
| PIN do controle dos pais | *Segurança* | Mais mostrar o PIN (pergunta antes) e um PIN para abrir o próprio PlayGuard; para um PIN esquecido, o sysmodule de recuperação |
| Vincular o app a um console | *Segurança › Desvincular o app do celular* | O PlayGuard só pode desvincular, que é o que um console mantido offline precisa |

## O que falta

Os mais úteis primeiro. Cada um diz o que o impede.

### 1. Só alarme, ou suspender o software

**Coberto** por *Tempo de jogo › Quando o tempo acabar*; mantido aqui para que
os números das lacunas abaixo não mudem.

- Na API do app é o `restrictionMode`: `ALARM` ou `FORCED_TERMINATION`.
- No console é o byte `01` do cabeçalho do bloco do temporizador (`0` `ALARM`,
  `1` `FORCED_TERMINATION`), conforme obtido por engenharia reversa do
  sysmodule `pctl` da 22.5.0 (veja [o cabeçalho](parental-controls.md#o-cabeçalho-são-os-modos-mais-uma-regra-diária)).
- Verificado em um console (2026-10-14): configurado pelo PlayGuard apenas para
  avisar, o console avisou ao atingir o limite e o jogo continuou, com o tempo
  excedente contado (1454 abaixo de 0).

### 2. Hora de dormir e horário de início por dia da semana

Desde a 2.4.0, o app do celular define um horário de início diferente para cada
dia (*Configurações detalhadas de fim do dia*), e a regra de cada dia tem a sua
própria hora de dormir. O PlayGuard define o alarme de hora de dormir para todos
os dias ou por dia da semana (segunda a sexta, o fim de semana, ou um único
dia); o horário de voltar a jogar é um só para todos os dias.

- Os bytes da hora de dormir por dia estão **verificados** na 22.0.0
  (2026-10-14: uma hora de dormir definida pelo PlayGuard, relida do bloco e
  dos comandos 1954–1959); o PlayGuard ainda confere cada gravação da hora de
  dormir com o que o console informa e, se não bater, a reverte.
- **Falta:** uma verificação em console: um bloco com horas de dormir
  diferentes em dois dias (definidas pelo PlayGuard ou pelo app do celular)
  confirmaria que o console toca a de cada dia; e código para um horário de
  início por dia.

### 3. Exceções para softwares específicos

O app do celular pode liberar um determinado jogo do nível de restrição (por
exemplo, permitir a comunicação em um só jogo). O PlayGuard mostra quantos
jogos estão na lista de comunicação livre (comando 1039), mas não quais.

- O formato das entradas da lista só é parcialmente conhecido (um ID de
  aplicativo, depois um byte `01` cujo significado está em aberto); a lista
  bruta está no relatório de diagnóstico.
- **Falta:** um relatório com uma lista conhecida (um ou dois jogos adicionados
  pelo app), para decodificar as entradas. Depois, mostrá-las por nome e, em
  seguida, adicionar e remover.

### 4. Histórico das vezes em que o PIN foi digitado

Desde a 2.5.0, o app do celular mostra quando o PIN foi digitado no console e
pode notificar o responsável.

- **Não se sabe** se o console registra isso em um lugar que o PlayGuard possa
  ler: o registro de eventos de jogo (`pdm:qry`, já lido para a *Atividade*) ou
  o próprio serviço de controle parental.
- **Falta:** um dump do registro de eventos de jogo de um console em que o PIN
  tenha sido digitado, procurando um evento naquele horário.
- O que o PlayGuard já tem: o próprio histórico de alterações
  (*Preferências › Histórico de alterações*) registra os desbloqueios
  temporários dele, não os feitos pelo menu HOME.

### 5. Relatório mensal

O app do celular envia um relatório mensal de atividade.

- Nada o impede: a *Atividade* já lê todo o registro de eventos de jogo. Falta
  uma visão mensal (por jogo, por conta, por dia) e a mesma exportação.

## Fora do escopo

| App do celular | Por que não |
|---|---|
| Notificações push, controle remoto, um segundo responsável, até oito consoles | O PlayGuard roda no console, offline, e nada dele fica rodando em segundo plano |
| Configurações do GameChat | Só no Nintendo Switch 2, no qual o Atmosphère não roda |
| Restrições de compra | Configurações da Conta Nintendo, nos servidores da Nintendo, não no console |

## Pedidos nas avaliações da loja

Também não existem no app do celular; estão aqui porque os pais pedem.

| Pedido | Situação |
|---|---|
| Um limite por conta de usuário | Não é possível com o temporizador do console: um único limite para o console inteiro. Um sysmodule substituto faz isso ([comparação](compatibility.md)) |
| Um aviso alguns minutos antes do fim, no console | Os avisos são os do próprio console; o PlayGuard não os altera |
| Um horário antes do qual o console não pode ser usado | Coberto pelo horário de voltar a jogar depois da hora de dormir; por dia é a lacuna 2 |
| Configurações alteradas com o console desligado, aplicadas depois | Não se aplica: o PlayGuard altera o console diretamente |
