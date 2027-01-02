<!-- translated from docs/nintendo-app.md, sha256 17f0af417941 -->
# Vem da aplicação da Nintendo?

O PlayGuard é controlo parental para uma Nintendo Switch modificada (Atmosphère), sem telemóvel e sem Conta Nintendo: um limite diário de tempo de jogo e um PIN, definidos na própria consola.

Uma consola modificada costuma ser mantida longe dos servidores da Nintendo, por isso a aplicação [Controlo Parental Nintendo Switch](https://apps.apple.com/app/id1190074407) já não consegue chegar até ela. O PlayGuard comanda o mesmo controlo parental, o que está integrado na consola, por isso é a própria consola que aplica o limite e o PIN, e nada fica a correr em segundo plano. Esta página é sobre o PlayGuard 1.4.0 e uma consola com Atmosphère; não há versão para a Switch 2.

## Antes de começar

Se a consola ainda estiver associada à aplicação da Nintendo, desvincule-a com *Segurança › Desvincular a aplicação móvel*. Caso contrário, a próxima sincronização substitui o que definir no PlayGuard.

Uma consola comprada em segunda mão pode ainda ter um PIN que não conhece: veja [Consola bloqueada?](troubleshooting.md#consola-bloqueada).

## O que volta a encontrar

| Na aplicação da Nintendo | No PlayGuard |
|---|---|
| Um limite diário de tempo de jogo, igual todos os dias ou um por dia | *Tempo de jogo* |
| Mais tempo hoje, ou acabou o jogo por hoje | *Tempo extra hoje* e *Terminar o jogo por hoje* |
| Só alarme, ou suspender o jogo, quando o tempo acaba | *Tempo de jogo › Quando o tempo acabar* |
| Alarme de hora de dormir | *Tempo de jogo*, todos os dias ou por dia da semana |
| Classificação etária, nível de restrição, publicações e comunicação | *Restrições* |
| Que jogos foram jogados, e durante quanto tempo | *Atividade*, por jogo e por utilizador, com exportação |
| O PIN do controlo parental | *Segurança* |

## O que é diferente

- Tudo se define na consola, com o comando. O PlayGuard não tem aplicação própria para o telemóvel.
- O [Home Assistant](../home-assistant.md) é opcional: na sua rede doméstica, pode mostrar o tempo de jogo e enviar tempo extra ou novos limites.
- A hora a partir da qual se volta a poder jogar, depois da hora de dormir, é a mesma todos os dias.
- O PlayGuard não oferece exceções para um jogo em particular, nem um histórico das introduções do PIN, nem um relatório mensal.

## Como configurar

1. [Instale o PlayGuard](install.md) a partir da Homebrew App Store ou manualmente.
2. Abra-o sobre um jogo, com o utilizador de um dos pais, e siga os [primeiros passos](getting-started.md).
3. Verifique o relógio de rede quando o PlayGuard pedir: o temporizador de jogo precisa da hora certa para contar.
