<!-- translated from docs/nintendo-app.md, sha256 17f0af417941 -->
# Vindo do app da Nintendo

O PlayGuard é um controle dos pais para um Nintendo Switch desbloqueado (Atmosphère), sem celular e sem Conta Nintendo: um limite diário de tempo de jogo e um PIN, definidos no próprio console.

Um console desbloqueado costuma ficar longe dos servidores da Nintendo, então o app [Controle dos pais do Nintendo Switch](https://apps.apple.com/app/id1190074407) não consegue mais chegar até ele. O PlayGuard comanda o mesmo controle parental, o que já vem no console, então é o próprio console que aplica o limite e o PIN, e nada fica rodando em segundo plano. Esta página é sobre o PlayGuard 1.4.0 e um console com Atmosphère; não há versão para o Switch 2.

## Antes de começar

Se o console ainda estiver vinculado ao app da Nintendo, desvincule com *Segurança › Desvincular o app do celular*. Senão, a próxima sincronização substitui o que você definir no PlayGuard.

Um console comprado usado pode ainda ter um PIN que você não conhece: veja [Console bloqueado?](troubleshooting.md#console-bloqueado).

## O que você encontra de novo

| No app da Nintendo | No PlayGuard |
|---|---|
| Um limite diário de tempo de jogo, igual todos os dias ou um por dia | *Tempo de jogo* |
| Mais tempo hoje, ou chega de jogar por hoje | *Tempo extra hoje* e *Encerrar o jogo por hoje* |
| Só alarme, ou suspender o jogo, quando o tempo acaba | *Tempo de jogo › Quando o tempo acabar* |
| Alarme de hora de dormir | *Tempo de jogo*, todos os dias ou por dia da semana |
| Classificação etária, nível de restrição, publicações e comunicação | *Restrições* |
| Quais jogos foram jogados, e por quanto tempo | *Atividade*, por jogo e por usuário, com exportação |
| O PIN do controle dos pais | *Segurança* |

## O que é diferente

- Tudo é definido no console, com o controle. O PlayGuard não tem um app próprio para celular.
- O [Home Assistant](../home-assistant.md) é opcional: na sua rede doméstica, ele pode mostrar o tempo de jogo e enviar tempo extra ou novos limites.
- O horário em que se pode voltar a jogar depois da hora de dormir é o mesmo todos os dias.
- O PlayGuard não oferece exceções para um jogo específico, nem um histórico das vezes em que o PIN foi digitado, nem um relatório mensal.

## Como configurar

1. [Instale o PlayGuard](install.md) pela Homebrew App Store ou manualmente.
2. Abra-o por cima de um jogo, com o usuário de um dos pais, e siga os [primeiros passos](getting-started.md).
3. Confira o relógio de rede quando o PlayGuard pedir: o temporizador precisa da hora certa para contar.
