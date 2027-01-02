<!-- translated from docs/features.md, sha256 f518afffe442 -->
# Funcionalidades

O que faz cada separador, como o PlayGuard escreve em segurança e o que a consola conta como tempo de jogo. Novo no PlayGuard? Comece por [como começar](getting-started.md). Voltar ao [README](../../README.md).

<!-- github-only: the website shows each language's screenshots, in the page's theme -->

As capturas de ecrã mostram o tema escuro, o predefinido do PlayGuard (em inglês).

| Hoje | Consola |
|---|---|
| ![Hoje](../../images/screenshots/dashboard.png) | ![Consola](../../images/screenshots/console.png) |
| **Tempo de jogo** | **Tempo de jogo › um dia em edição** |
| ![Tempo de jogo](../../images/screenshots/play_timer.png) | ![Um dia em edição](../../images/screenshots/per_day.png) |
| **Atividade** | **Um jogo** |
| ![Atividade](../../images/screenshots/activity.png) | ![Um jogo](../../images/screenshots/activity_game.png) |
| **Proteção › Restrições de idade** | **Tempo de jogo › Relógio de rede** |
| ![Restrições de idade](../../images/screenshots/restrictions.png) | ![Relógio de rede](../../images/screenshots/clock.png) |
| **Proteção** | **Preferências** |
| ![Proteção](../../images/screenshots/protection.png) | ![Preferências](../../images/screenshots/preferences.png) |

## Comandos

| Botão | O que faz |
|---|---|
| ↑/↓ | Mover |
| Ⓐ | Confirmar |
| Ⓑ | Voltar ou cancelar (duas vezes na barra lateral para sair) |
| Ⓧ | Atualizar (nos separadores que leem a consola) |
| Ⓨ | Notificações, a partir de qualquer separador |
| **−** | *Preferências*, a partir de qualquer separador (no rodapé, omitidos primeiro quando os botões do próprio ecrã precisam do espaço) |
| **L** / **R** | O separador anterior ou seguinte em cima, do último de volta ao primeiro |
| **L3** | Grelha ou lista, nos ecrãs de jogos |
| **ZL**, **ZR** | Em *Todos os jogos*: o que se vê e por que ordem |
| **+** | Guarda os limites por dia (e a semana editada em *Tempo de jogo*) |
| **ZL** | *Ajuda* sobre uma definição com um **?** junto ao nome |
| **ZR** | *Anular*, durante alguns segundos depois de guardada uma alteração |

A aplicação está organizada em separadores, como as Definições da consola; cada um tem a sua secção abaixo.

- **O que falhou é dito numa caixa de diálogo, o que correu bem numa mensagem breve.** Uma caixa de diálogo só diz o que se aplica a esta consola neste momento: que o jogo em curso seria suspenso, só enquanto há um jogo aberto; que a aplicação móvel poderia substituir uma alteração, só enquanto está associada e consegue sincronizar.
- **O cabeçalho** mostra o estado do controlo parental num ícone ao lado do sino: um escudo enquanto está ativo, um cadeado aberto enquanto está desbloqueado temporariamente, um triângulo de aviso enquanto está desativado, um sinal de pausa enquanto é o PlayGuard que o suspende (o aspeto *Mosaico*, que não tem sino, di-lo por palavras). Tocar-lhe leva ao sítio onde isso se desfaz ou se define. Um desbloqueio temporário não é uma notificação. Quando a aplicação está só de leitura, a etiqueta do cabeçalho diz *Só de leitura*, e as ações que escreveriam ficam a cinzento e são recusadas, indicando onde se desativa; tocar-lhe leva ao ecrã do firmware ou a *Programador*. O rodapé indica os botões que os abrem a partir de qualquer separador: ⊖ para as *Preferências*, Ⓨ para as notificações (com o seu número).
- **No modo só de leitura**, as ações ficam no lugar, a cinzento, e dizem porquê quando são premidas.

## O aspeto: Cadran

O aspeto do PlayGuard chama-se Cadran: uma barra de ícones para os separadores, uma paleta azul-marinho ou branco frio (consoante o tema), cartões em vez de listas. O cabeçalho mostra o nome e a versão da aplicação, e a barra lateral nomeia o separador aberto. Cada separador abre no que mais importa (um anel, mosaicos, cartões, botões), com as outras definições por baixo.

- **A etiqueta do cabeçalho** diz de que trata o separador (*Controlo parental ativo*, *Temporizador ativo*…); enquanto o controlo parental está desbloqueado, di-lo em todos os separadores, e tocar-lhe abre *Hoje › Reativar*; enquanto está em pausa para si (veja [abaixo](#o-pin-põe-o-controlo-parental-em-pausa-enquanto-está-no-playguard)), diz *Controlo parental em pausa*, com calma, e tocar-lhe explica o que isso é. O texto secundário nunca fica abaixo de 15 px, para se ler do sofá numa TV. O relógio do rodapé mostra as horas e os minutos (*16:00*).
- **As caixas de diálogo** são cartões com os botões em forma de pílula, a confirmação a verde-azulado (a coral quando remove ou interrompe alguma coisa).
  - As escolhas abrem-se num cartão por cima das indicações dos botões, a atual sobre um verde-azulado suave com a sua marca de verificação. O contorno verde-azulado é só do foco, em todo o lado: um nível, uma conta, uma escolha em vigor mantém o fundo suave.
  - Uma caixa de diálogo longa esbate-se em baixo enquanto há mais a seguir, e o seu aviso (um jogo prestes a ser suspenso) vem primeiro, num cartão âmbar.
  - Uma falha tem como título o que falhou, o código de erro em pequeno por baixo do motivo, e propõe *Enviar um relatório* quando ajuda.
  - As mensagens aparecem como cartões por baixo do cabeçalho, com uma marca de verificação verde-azulada para o que foi feito e uma marca âmbar para o que foi recusado.
- **Os outros ecrãs** ganham o mesmo aspeto: o editor por dia de um perfil mostra a semana como em *Tempo de jogo* (editada da mesma forma, com os preenchimentos rápidos em mosaicos); *Jogos instalados* e *Todos os jogos* põem as suas linhas em cartões; *Perfis* e *Ajuda e diagnóstico* dão a cada linha o seu ícone.
- **Tamanho do texto** (*Preferências*, ou **AA** no cabeçalho):
  - *Automático*, a predefinição, aumenta todos os textos em 25 % enquanto a consola está na base, na TV, e repõe-nos no modo portátil; *Maior* mantém-nos maiores, *Muito grande* aumenta-os 50 %, *Normal* nunca.
  - Os nomes dos separadores da barra lateral também crescem, igualmente 25 %; o título, a etiqueta e a data do cabeçalho e as indicações dos botões e o relógio do rodapé crescem um pouco menos (15 a 20 %), pois as suas linhas já estão cheias. Um nome demasiado longo para o seu espaço numa língua é desenhado um pouco mais pequeno, nunca menos do que no tamanho normal, em vez de ser cortado. Os nomes dos níveis de restrição mantêm o seu tamanho, que já é grande.
  - A mudança é imediata, em todos os ecrãs, sem reiniciar.
  - Os 25 % vêm de uma TV de 55" em 4K: o texto mais pequeno (15 px) tem então 14,6 mm de altura em maiúsculas, 20′ de arco a 2,5 m, onde a leitura é confortável (16′ no tamanho normal, o mínimo indispensável).
- **Efeitos visuais** (*Preferências › Aspeto*): *Automático: completos na TV* mantém o halo de fundo e todos os movimentos do visual enquanto a consola está na base: os ecrãs e as suas linhas a subir para o lugar, o anel a desenhar-se e a deslizar até um novo valor, a pulsação do anel do ecrã da criança nos últimos minutos, as pequenas respostas a um toque num botão. Na mão (modo portátil ou de mesa, a carregar ou não) deixa-os todos de fora, e voltar a pôr a consola na base trá-los de volta. *Sempre completos*, a predefinição, mantém-nos também na mão. *Menos movimento* deixa de fora todos os movimentos decorativos, também na base, e mantém o halo: para quem se cansa com o movimento.
- **Barra lateral** (*Preferências*): *Automático: aberta ao escolher um separador*, a predefinição, mantém a barra lateral recolhida nos seus ícones enquanto um separador tem o foco, para que o separador tenha o espaço; de volta à barra (Ⓑ ou ← a partir de um separador, ou um toque num ícone), abre-se por cima do separador com os nomes, e volta a recolher-se assim que se entra num separador (→, Ⓐ ou um toque no separador). O separador mantém a sua largura em ambos os casos: nada se mexe por baixo. *Sempre aberta* mantém os nomes ao lado dos ícones, como antes; *Só ícones* mantém apenas os ícones, com os separadores mais largos. Recolhida, o distintivo âmbar de um separador fica no canto do seu ícone.
- **Registos e relatórios** (*Ajuda e sobre*): *Abrir o registo da app* abre o registo como um terminal (o do agente ou o da app: hora, nível, módulo, texto; percorrer, filtrar por nível, módulo ou pesquisa, exportar). *Nível registado* é Erro, Aviso, Info, Depuração ou Detalhado (Depuração e Detalhado só enquanto o modo de programador está ativo): Erro e Aviso dizem o que falhou ou foi recusado, Info cada alteração feita a uma definição, um perfil, uma cópia de segurança ou um forwarder, Depuração as decisões (que jogos foram verificados, que ficheiro foi mantido ou posto de lado), Detalhado cada leitura e escrita; *Tamanho de um ficheiro de registo* e *Ficheiros anteriores guardados* definem a rotação dos ficheiros de registo da app e do agente. *Relatórios mantidos*, *Apagar relatórios após* e *Espaço para relatórios* definem quantos relatórios guardados, ficheiros de falha, registos de sessão e ligações de relatórios enviados online são mantidos.
- **Ajuda sobre uma definição:** um **?** junto ao nome de uma definição indica que há mais para ler. **ZL** (*Ajuda* no rodapé) ou um toque na marca abre-a: o que a definição faz, o que muda na prática, um conselho e o que é bom saber. Abri-la não altera nada; ZL, Ⓑ ou *OK* fecha-a. As definições cujo nome diz tudo não a têm.
- **Anular:** depois de guardada uma alteração, **ZR** *Anular* fica no rodapé durante alguns segundos: abre essa alteração no histórico de alterações, para repor o valor anterior. Um histórico de alterações vazio di-lo num cartão.

## Notificações — o que precisa de si, a partir de qualquer separador

Um sino no cabeçalho, à esquerda da versão, reúne o que precisa da intervenção do pai ou da mãe; Ⓨ abre a lista a partir de qualquer separador. O seu contador conta todas as entradas da lista, a fazer ou de informação (*5* para duas coisas a fazer e três versões mais recentes): âmbar enquanto há uma a fazer, cinzento quando há só informação. Marcar uma entrada como lida, ou ignorá-la, tira-a da contagem. Os distintivos dos separadores contam apenas as entradas a fazer que pertencem a um separador, por isso a sua soma pode ser inferior ao número do sino: a lista di-lo na primeira linha (*7 notificações, 4 delas em separadores*).

À esquerda do sino, o idioma (o seu código, *FR*, *EN*…) e o tema (um sol para claro, uma lua para escuro, um círculo meio preenchido quando segue a consola), depois o tamanho do texto (**AA**, com o A grande a verde-azulado enquanto o texto está maior): um toque abre a mesma lista que em *Preferências*, e **−** abre as *Preferências* a partir de qualquer separador. Um novo tema ou uma nova paleta tem efeito de imediato em todos os ecrãs, sem nada ser refeito; um novo idioma também, com cada ecrã refeito no mesmo separador e o foco na mesma linha, chinês e o seu próprio tipo de letra incluídos. A lista de temas termina com a paleta ([mais abaixo](#preferências)).

### A fazer

Cada um com um sinal de aviso âmbar, contado a âmbar no sino; fica até ser resolvido:

- ainda sem PIN, ou um PIN que qualquer pessoa experimentaria primeiro (0000, 1234, 1212, 2580…: avaliado na consola, nunca mostrado);
- um PIN na consola enquanto o próprio PlayGuard abre sem ele (*Proteger o PlayGuard com o PIN* em *Nunca*);
- o controlo parental desbloqueado temporariamente (*Reativar*);
- tempo extra de um dia anterior ainda por retirar;
- o alarme "Tempo esgotado" desativado;
- alterações feitas fora do PlayGuard;
- a consola a não contar o tempo de jogo;
- um relógio de rede impreciso.

### Para informação

Cada um com um "i", contado no sino; pode ser marcado como lido:

- um limite ainda reduzido por *Terminar o jogo por hoje* num dia anterior (*Repor*);
- uma nova versão instalada (*Novidades*; depois de uma atualização no lugar, a compilação anterior mantida), ou uma versão mais recente do PlayGuard;
- um relatório enviado online (*Mostrar a ligação*), ou o PlayGuard fechado inesperadamente da última vez (*Enviar um relatório*);
- o tempo de jogo da semana (a cada 7 dias até ser lido; com a comparação, por dia, com a semana anterior), e um limite ultrapassado em dois ou mais dos últimos 7 dias quando a consola só avisa;
- uma cópia de segurança das definições por fazer (nenhuma ainda, ou nenhuma há 30 dias);
- todos os jogos bloqueados há uma semana;
- uma nova conta de utilizador;
- a aplicação móvel associada;
- o relógio de rede encontrado desacertado ao arrancar.

### Consola

As entradas sobre a consola, e não sobre o controlo parental, vêm no fim, numa linha que Ⓐ abre (aberta logo quando não há mais nada). São contadas no sino como as outras (o distintivo do separador Consola conta apenas as que são a fazer):

- jogos instalados que não arrancam (*Verificar os jogos instalados*), patches de jogos a rever;
- o cartão SD quase cheio (menos de 500 MB);
- um dos ficheiros do próprio PlayGuard que não pôde ser posto de lado ou escrito no cartão SD;
- um componente com algo a fazer: um agente ou módulo de recuperação mais recente para instalar, ou a consola a reiniciar para o módulo de recuperação, até ser reiniciada (*Abrir* mostra-o em *Ligações › Componentes*);
- uma compilação que não acabou de arrancar e da qual se voltou atrás (*Enviar um relatório*).

As de informação: uma compilação da qual se voltou atrás, um firmware não testado com esta versão, uma versão mais recente do Atmosphère, do hekate ou do firmware (lida das verificações do agente quando ele as faz (ativas por predefinição, *Ligações › Componentes*), senão verificada pelo PlayGuard em segundo plano ao arrancar quando a última verificação tem mais de um dia; a entrada do firmware diz para esperar até o Atmosphère o suportar), uma versão mais recente da integração do Home Assistant (depois de esta ter indicado que versão o Home Assistant tem: *Novidades* mostra o que mudou desde então e o código QR que a abre no Marketplace), o número de série não ocultado no emuMMC, o controlo parental próprio do outro sistema, um dos ficheiros do próprio PlayGuard encontrado danificado e posto de lado (uma mensagem breve ao arrancar remete para ela). Também aqui: o agente Boréale desaparecido do cartão SD sem ter sido removido a partir do PlayGuard (voltar a extrair os ficheiros do Atmosphère pode retirá-lo), com o último dia em que foi visto; Ⓐ abre o separador *Ligações* para o instalar novamente. Se outro homebrew ou o próprio utilizador o removeu de propósito, marque-a como lida.

### Os outros homebrews Boréale

Por baixo das entradas do próprio PlayGuard, cada outro homebrew Boréale instalado na consola que tenha algo a dizer tem uma secção com o seu nome: o que está a transferir, o que falhou, o que espera por si lá (a fazer ou falhado a âmbar). Ⓐ numa entrada inicia esse homebrew no ecrã que ela indica depois de o PlayGuard fechar; quando o PlayGuard não foi iniciado a partir do menu homebrew, uma mensagem diz para o abrir a partir daí. Nada do outro homebrew corre no PlayGuard. O que lá está a fazer ou falhou é contado no sino com as entradas do próprio PlayGuard, lido de novo a cada minuto enquanto o ecrã principal está aberto; *Preferências › Notificações › As notificações dos outros homebrews Boréale* desativa as secções e a sua contagem. Em troca, as entradas do próprio PlayGuard aparecem nos sinos deles, e abrir uma lá inicia o PlayGuard no separador onde é tratada. Uma vez por dia, a procura de atualizações do próprio PlayGuard procura também uma versão mais recente de cada outro homebrew Boréale instalado, e guarda a resposta em `config/boreale/updates.conf`: um homebrew com uma versão mais recente tem uma linha própria nessa lista (*Pulka 1.4 está disponível*), e Ⓐ nela abre *Ajuda e sobre*. Os homebrews leem esse ficheiro em vez de cada um perguntar à rede; uma verificação que não consiga chegar à rede deixa a última resposta.

### Como se comportam as entradas

- Cada secção lista as suas entradas por uma ordem fixa, seja qual for a verificação que terminou primeiro.
- **Na barra lateral**, um distintivo âmbar junto do nome de um separador conta as suas entradas a fazer, onde se resolvem: o separador Proteção (sem PIN, um PIN fraco, o PlayGuard sem o seu PIN, desbloqueado temporariamente), o Tempo de jogo (o alarme desativado, a consola a não contar, o relógio de rede), *Hoje* (alterações feitas fora do PlayGuard, tempo extra por retirar), a Consola (as suas entradas acima). As entradas ignoradas e as de informação não são contadas.
- No separador, o mesmo distintivo está na linha onde cada uma se resolve (*Relógio de rede*, *Jogos instalados*, *Armazenamento*, *Patches de jogos*; *PIN ›* (em Proteção: abre *Definir ou alterar o PIN*, *Proteger o PlayGuard com o PIN*); *Avançado* do Tempo de jogo para o alarme), e o separador abre na primeira delas. Uma linha sem valor próprio diz antes, a âmbar, para que serve o distintivo (*Fácil de adivinhar*, *Impreciso*).
- **Ⓐ** numa entrada faz a correção (*Ligá-lo*, *Acertá-lo*, *Atualizar*…) ou abre o separador onde ela se faz. Uma entrada desaparece sozinha assim que o que ela indica fica resolvido.
- **Ⓧ** marca uma entrada de informação como lida; **Ⓨ** marca-as todas. Uma entrada marcada como lida continua lida no arranque seguinte, até o seu texto mudar.
- **Ignorar:** algumas entradas a fazer podem ser ignoradas com Ⓧ, depois de uma confirmação e do PIN: um PIN que qualquer pessoa experimentaria primeiro, o PlayGuard a abrir sem o PIN, o alarme "Tempo esgotado" desativado, o cartão SD quase cheio (nunca a falta de PIN, o controlo desbloqueado, o relógio, o temporizador a não contar nem os ficheiros do próprio PlayGuard). Uma entrada ignorada deixa de ser contada e aparece no fim em *Ignorados*, onde Ⓐ a volta a contar. Regressa sozinha 30 dias depois (a menos que *Voltar a contar os avisos ignorados após 30 dias* esteja desativado), quando o que ela indica fica resolvido e depois volta a acontecer, ou, para o PIN, com um novo PIN de outro comprimento.
- **Mensagens recentes**, no fim da lista: as últimas dez mensagens que o PlayGuard mostrou por um momento desde que arrancou, cada uma com a sua hora; Ⓐ volta a mostrar uma. Nunca são contadas, e a lista volta a ficar vazia no arranque seguinte.
- *Preferências › Notificações* desativa três tipos: versões do Atmosphère, do hekate e do firmware; o tempo de jogo da semana; avisos (cópias, segundo sistema da consola, jogos bloqueados).
- O estado por trás disto é lido quando o PlayGuard arranca, a cada minuto no ecrã principal e a cada 5 s enquanto *Hoje* é mostrado.

## Hoje — o dia num relance

*[Experimentar no simulador ›](https://guard.boreale.dev/simulator/?utm_source=github&utm_medium=docs)*

### O anel e a linha

**O tempo restante** num anel: um dia sem jogo diz *Sem jogar*, não *0 min*; o tempo extra dado hoje aparece como um segmento mais claro no fim, e o anel desloca-se até cada novo valor.

Por baixo, o que interrompe o jogo primeiro:

- antes do fim do tempo ou do alarme de hora de dormir, o resto do dia como uma linha, com o momento atual à esquerda, cada um deles uma marca com a sua hora (*16:40 tempo esgotado*, *21:00 hora de dormir*), a verde-azulado até à primeira, a âmbar nos seus últimos 15 minutos;
- caso contrário, por palavras: o alarme de hora de dormir depois de esgotado o tempo do dia, a hora a partir da qual se pode voltar a jogar; enquanto o controlo parental está desbloqueado, o limite de hoje em pausa e porquê.

### As ações

- **Tempo extra**, as suas quantidades numa fila (+15 min, +30 min, +1 h), cada uma à distância de um toque, depois **…** para qualquer outra (uma duração, outro dia): uma quantidade selecionada desloca na linha o fim do tempo (*com mais 15 min*), ou diz na marca do alarme de hora de dormir que este continua a vir primeiro; a primeira destaca-se a verde-azulado quando restam 15 min ou menos, ou nada. O tempo extra de um dia anterior que nunca foi retirado é retirado pelo próximo tempo extra ou *Terminar o jogo por hoje*, na mesma escrita, para que não fique aumentado.
- **Terminar por hoje**, **Mostrar à criança**.
- **Limite de hoje…**: o limite de hoje escolhido ali mesmo, escrito depois de uma confirmação.
- **O perfil em vigor**, pelo seu nome, depois de guardado um perfil (*Perfis…* quando nenhum corresponde): Ⓐ lista-os, com o que está em vigor assinalado, para aplicar outro depois de uma confirmação (os dias que mudam), ou *Gerir os perfis…*.
- Enquanto o controlo parental está desbloqueado, **Reativar** vem primeiro, a toda a largura da fila, e *Tempo extra* sai do caminho.
- Sem limite em nenhum dia, **Definir os limites da semana** abre a semana em *Tempo de jogo*.

### Os cartões e as etiquetas

- O **alarme de hora de dormir** (a hora a partir da qual se pode voltar a jogar, ou daqui a quanto tempo toca quando a consola não o diz; desativado, *Desativado* em grande e Ⓐ *Defini-lo*), o **controlo parental** e o **relógio de rede**, em cartões.
- O estado da consola em **etiquetas**:
  - uma diz se o redirecionamento DNS do Atmosphère bloqueia os servidores da Nintendo, e Ⓐ nela diz quais e o que isso muda: sem sincronização para a aplicação móvel, um relógio de rede que já não se acerta sozinho;
  - outra, quando aberto como aplicação, que o tempo passado no PlayGuard conta: como esse jogo quando aberto sobre um jogo (*Aberto a partir de um jogo*), com o nome do seu ícone quando iniciado a partir de um forwarder no menu HOME (*Aberto pelo seu ícone HOME*), com Ⓐ a explicar como;
  - um jogo deixado aberto no menu HOME aparece como uma etiqueta âmbar (*continua a contar*, com Ⓐ a explicar porquê), quando a etiqueta sobre o tempo do próprio PlayGuard ainda não o diz;
  - nenhuma das duas enquanto o controlo parental está em pausa para si: o tempo passado aqui não é então o da criança.
- As etiquetas põem primeiro o que precisa do pai ou da mãe (âmbar, com um triângulo), depois o que está ativo (verde-azulado, com uma marca de verificação), depois o resto (cinzento, com um ponto): a forma diz o mesmo que a cor.
- O que está bem e o que é só informado juntam-se numa única etiqueta depois das que precisam do pai ou da mãe (*✓ 3 verificações em ordem*); Ⓐ sobre ela mostra-os, enquanto o separador estiver aberto.
- Por baixo das etiquetas, o tempo extra ainda por retirar (Ⓐ retira-o) e o alarme "Tempo esgotado" enquanto está desativado (Ⓐ volta a ativá-lo).

### O visual para começar

O primeiro arranque pergunta que visual usar: *Horizonte* (já escolhido), *Boréale* ou *Mosaico*, cada um com uma imagem do seu ecrã principal, no tema em uso. Ⓐ escolhe o que tem o foco e depois abre-se *Primeiros passos*; Ⓑ deixa a escolha para mais tarde, com Horizonte. O visual nativo da Switch continua em *Preferências › Aspeto*, com os outros três.

Depois de uma atualização a partir de uma versão que não perguntava (1.4.0 ou anterior), o mesmo ecrã aparece uma vez, a seguir a *Novidades*: o visual em uso está assinalado, *Horizonte* aparece como novo, e Ⓑ mantém o visual e as cores como estavam. Quando vários destes ecrãs se sucedem, uma linha no topo mostra os passos e aquele em que está.

### Primeiros passos

Até o PIN e os limites da semana estarem definidos, um cartão por cima dos cartões lista os três passos (o PIN, um limite diário, o relógio de rede), cada um assinalado a verde-azulado quando feito ou rodeado a âmbar, com quantos estão feitos (*1 de 3*); Ⓐ num deles fá-lo ali mesmo.

### A consola está a contar?

O tempo do próprio PlayGuard conta enquanto ele corre como aplicação, por isso, com um limite hoje, o tempo restante deve descer enquanto está aberto. Quando não se mexe durante cerca de 90 s no ecrã (temporizador ativo, um limite hoje, sem desbloqueio nem pausa para si, não aberto a partir do álbum), uma linha âmbar por baixo do tempo jogado indica *A consola não está a contar o tempo de jogo neste momento*, com as causas prováveis:

- o relógio foi atrasado (volta a contar mais tarde);
- o relógio de rede nunca foi acertado (*Tempo de jogo › Relógio de rede*);
- acabou de ser escrito um limite (inicie um jogo durante um minuto e verifique de novo).

Desaparece assim que o tempo restante volta a mexer. O Tempo de jogo também o indica.

### Alterado fora do PlayGuard

O tempo de jogo de hoje a recomeçar do zero no mesmo dia (uma mudança de relógio faz isso), o relógio da consola mudado em mais de 5 minutos, limites diferentes dos que o PlayGuard viu da última vez (a aplicação móvel, outra ferramenta): um cartão âmbar por cima do anel até ser dispensado (Ⓐ) ou até ao dia seguinte, e uma entrada no histórico de alterações. O PlayGuard não corre em segundo plano: só vê o que mudou enquanto estava aberto, ou desde a última vez que esteve, quando volta a ler a consola.

### As definições mudaram de sítio

As definições do PlayGuard estão em sete secções, as mesmas em todos os visuais: Tempo de jogo, Proteção, Consola, Ligações, Cópias, Preferências, Ajuda e sobre. *Boréale* e *Nativo* têm-nas na barra lateral, por baixo de *Hoje* e *Atividade*; *Mosaico*, em mosaicos; *Horizonte*, no painel de **＋**, cada uma com algumas palavras sobre o que contém.

Depois de uma atualização a partir de uma versão que as tinha noutro sítio, um ecrã diz uma única vez para onde foram, a seguir a *Novidades* e à escolha do visual: só aparece o que mudou de sítio desde a versão que tinha, sob o nome da sua secção. Uma primeira instalação nunca o mostra. O separador em que o PlayGuard abre, os separadores ocultados da barra lateral e os atalhos adaptam-se sozinhos.

### No limite

A consola mostra "Tempo esgotado" e depois suspende o jogo (sem "continuar") ou apenas avisa: *Quando o tempo acabar* mostra qual e permite mudá-lo, depois de definido um limite ou uma hora de dormir ([detalhes, em inglês](../parental-controls.md#when-the-time-runs-out)).

### Tempo extra e terminar o jogo por hoje

- **Tempo extra hoje**: +15 min, +30 min, +1 h por predefinição.
- **Terminar o jogo por hoje**: limite 0 só para hoje, *Agora* ou *Daqui a 5 minutos* quando o tempo jogado é conhecido (o limite passa então a ser o tempo jogado + 5 min, o tempo de guardar). No bloqueio aparece o "Tempo esgotado" da consola, e o progresso não guardado pode perder-se — a confirmação avisa.
- **No dia seguinte** — ao arrancar, ou à meia-noite se a aplicação estiver aberta — o PlayGuard repõe o limite habitual:
  - depois de tempo extra, sozinho, sem perguntar e sem PIN (só baixa o limite, como reativar o controlo parental), desbloqueando por um instante se o temporizador estiver a contar e voltando logo a bloquear. Espera enquanto não puder escrever (modo só de leitura, um firmware que não suporta, *Bloquear todos os jogos* ativo) e, uma semana depois no mesmo dia, enquanto o limite mais baixo pararia o jogo em curso (então no dia seguinte). Para manter mais tempo num dia, altere o limite desse dia;
  - depois de *Terminar o jogo por hoje*, pergunta se deve manter 0 ou repor o limite (com o PIN, como qualquer alteração que sobe um limite), ou repõe-no como qualquer alteração (*Tempo de jogo › Tempo extra › Repor o limite após "Terminar o jogo por hoje"*); repor "sem limite" é sempre perguntado.
- **Tempo extra noutro dia** (*Tempo extra › Outro dia…*, no fim da sua lista): amanhã ou um dos cinco dias seguintes, cada um listado com o seu limite, e depois a quantidade. O limite desse dia é aumentado já, só para essa data, e reposto sozinho (só baixa o limite) da próxima vez que o PlayGuard for aberto depois de o dia terminar — não numa consola onde o PlayGuard não é aberto, onde o mesmo dia da semana seguinte também o mantém. Um de cada vez: a lista propõe então retirá-lo (com o limite reposto de imediato). Uma alteração do limite desse dia entretanto (a semana, um perfil…) prevalece: nada é reposto.
- **O ecrã «tempo esgotado» da consola**, com uma hora de deitar definida: após uma alteração que devolve tempo, a consola mantém esse ecrã. O PlayGuard fecha-o desativando a hora de deitar de hoje durante 5 segundos e repondo-a, depois de o controlo parental voltar a ser bloqueado (não durante essas horas). A hora é anotada primeiro no cartão SD, por isso volta mesmo que o PlayGuard seja fechado entretanto.

### O ecrã da criança

*Mostrar à criança* em *Hoje*, para entregar a consola:

- só o tempo restante (enquanto o controlo parental está desbloqueado, o limite de hoje, em pausa), a hora a que o jogo termina (*Termina por volta das 16:40*; quando o alarme de hora de dormir vem primeiro, o anel faz antes a contagem decrescente até ele, *45 min antes de dormir*, como na última hora de um dia sem limite), a hora de dormir e o que acontece quando o tempo acaba;
- feito para ser lido do outro lado da sala, na TV; o seu texto mantém o tamanho seja qual for o tamanho do texto (só o título e o rodapé o seguem, como em todos os ecrãs);
- nos últimos 5 minutos (de jogo ou antes da hora de dormir), o fim passa a âmbar e o anel pulsa devagar; a hora de dormir passa a âmbar nos seus últimos 30;
- Ⓐ e Ⓨ, os botões do adulto, aparecem em pequeno no canto superior direito, para que o rodapé mostre só o da criança;
- Ⓐ abre o PlayGuard, os ecrãs do adulto, com o PIN; Ⓨ dá tempo extra a partir dali, depois do PIN (as quantidades de *Tempo extra*, sem sair do ecrã da criança); Ⓑ sai do PlayGuard, sem perguntar nada;
- Ⓧ *Pedir mais tempo*, o botão da criança: escolhe uma das quantidades de *Tempo extra* e o adulto recebe o pedido no Home Assistant, para o aceitar ou recusar de qualquer lado. Antes é preciso ativar *Pedidos de tempo* (desativado por predefinição) com o PIN (*Home Assistant › Ordens recebidas*): até lá o botão apenas o explica e não envia nada. O ecrã diz em que ponto está o pedido (à espera, aceite, recusado, sem resposta). Um pedido de cada vez, só num dia com limite; caduca ao fim de 30 minutos ou à meia-noite, e depois de uma recusa ou caducidade é preciso esperar 5 minutos para pedir de novo.
- enquanto o controlo parental continua desbloqueado temporariamente (*Desbloquear temporariamente*), o ecrã abre propondo voltar a ativá-lo quando o PlayGuard fechar (*Reativar ao sair*) ou deixá-lo desbloqueado: a pergunta é feita quando o ecrã da criança aparece, não quando a criança sai;
- com *Preferências › No arranque › Iniciar no ecrã da criança*, o PlayGuard abre nele, em vez do ecrã de bloqueio de *Para abrir o PlayGuard* (o seu PIN é pedido por Ⓐ e Ⓨ): as verificações de arranque e os seus ecrãs (uma nova versão, o firmware, os primeiros passos) esperam que o adulto entre.

Com o texto maior, *Hoje* continua a caber num só ecrã: a linha por cima do título só indica o dia e o seu limite (*QUINTA-FEIRA · 2 h*), e os botões e os cartões ficam um pouco mais apertados. Atualiza a cada 5 s (Ⓧ atualiza já).

## Atividade — quem jogou a quê, e durante quanto tempo

*[Experimentar no simulador ›](https://guard.boreale.dev/simulator/?tab=activity&utm_source=github&utm_medium=docs)*

Tempo por jogo **hoje**, nos **últimos 7 dias** e **no total**, a partir do próprio registo de atividade da consola — para todas as contas ou **uma conta de utilizador** (as contas em botões no topo, quando a consola tem várias). O PlayGuard abre na conta mostrada da última vez, ou na definida em *Conta mostrada primeiro* (todas as contas, ou uma; no fundo do separador, com *Todos os jogos*).

### No topo

- As contas em botões, o período e *Exportar*.
- Hoje, os últimos 7 dias e desde sempre em números. Por baixo dos últimos 7 dias, a comparação, por dia, com os 7 anteriores: ▲ *20 min a mais por dia que na semana anterior* a âmbar, ▼ menos a verde-azulado, *como na semana anterior* com uma diferença de até 5 minutos.
- Os quatro jogos mais jogados em cartões (Ⓐ abre um); nos últimos 7 dias, aquele cujo tempo mais aumentou em relação à semana anterior diz em quanto, a partir de meia hora (▲ *2 h a mais que na semana anterior*).
- Nada jogado no período: um cartão di-lo, com *Ver desde sempre* quando há alguma coisa para ver.

Por baixo, duas linhas abrem cada uma o seu próprio ecrã: *Resumo* e *Horas de jogo, últimos 7 dias*.

### Gráficos e resumo

- **Um gráfico dos últimos sete dias** (hoje à direita, uma legenda por baixo), com o limite desta semana para cada dia como uma linha e o tempo acima dele a âmbar, marcado com !; totais de hoje, da semana e de sempre.
- **Um resumo** do período escolhido (hoje, os últimos 7 dias, os **últimos 30 dias** ou desde sempre), para a conta mostrada: média por dia, o jogo mais jogado, os dias com jogo e o mais cheio (últimos 7 dias), a sessão média (desde sempre).
- **Horas de jogo, últimos 7 dias**: um quadrado para cada hora de cada dia, a partir do dia em que a semana começa (*Preferências › Idioma e calendário*; segunda-feira por predefinição na maior parte da Europa), mais intenso quanto mais se jogou (todos os jogos, a conta mostrada); depois as sessões (jogar com pausas de menos de 5 minutos conta como uma só sessão, mesmo mudando de jogo) e a sua duração média, a mais longa e o seu dia, as duas horas seguidas com mais jogo, e o tempo jogado entre as 21:00 e as 06:00.

### Todos os jogos e a página de um jogo

- **Todos os jogos**, num ecrã próprio: cada jogo jogado no período, os mais jogados primeiro, como **grelha de capas** ou **lista** (L3 alterna, e a escolha é mantida), com os números do jogo selecionado sempre no topo: o seu ícone e nome, o tempo de jogo no período, desde sempre, os arranques e a última vez que foi jogado. Ⓧ escolhe o período (o separador Atividade acompanha). Uma linha por baixo deles abre *Consola › Jogos instalados*. **ZL** mostra tudo, só os jogos ou só os homebrews, cada um com o seu número; **ZR** ordena por tempo de jogo, última partida ou nome (um título sem nome fica no fim). O ecrã diz as duas coisas, com *Predefinição* quando uma mudou; abre sempre com tudo, pela ordem escolhida em *Preferências*.
- Os ícones são lidos à volta do jogo selecionado (não no modo applet, para poupar memória); um comando cinzento ocupa o lugar até um chegar, e para um jogo sem ícone.
- Uma biblioteca grande mostra os primeiros 50 jogos e depois *Mostrar todos os jogos* (100 jogos no máximo no modo applet); a exportação contém-nos sempre todos. O PlayGuard lê 256 jogos no máximo (os desta semana primeiro): para além disso, o separador Atividade, Todos os jogos e a exportação (exceto CSV) dizem que faltam alguns, e o total de sempre não os inclui.
- **Ⓐ num jogo:** última e primeira vez que foi jogado, arranques e classificação etária, os números de hoje, dos últimos sete dias e de sempre, os sete dias em barras. Depois, uma linha para cada coisa: *Sessões*, *Mês a mês* e *Por conta* (as listas, cada uma no seu ecrã), *Nome e imagem*; um homebrew tem *Jogado por* primeiro. Os jogos eliminados mantêm os seus números de sempre, mesmo um eliminado antes de o PlayGuard ser instalado, desde que o registo de jogo da consola ainda o nomeie, e o seu nome desde que o PlayGuard o tenha visto (senão *Jogo eliminado* e o seu ID do título). Os programas da própria consola (o menu HOME, o Álbum, a Nintendo eShop…) nunca contam como jogos: se aparecer o ID do título de um deles, é chamado pelo seu nome em vez de aparecer como um jogo desconhecido, e um applet que um firmware mais recente acrescente e que o PlayGuard ainda não conheça aparece como *Applet do sistema* com o seu ID do título.
- **Sessões** (Ⓐ num jogo, depois *Sessões*): quando foi jogado, sessão a sessão. O número de sessões e a sua duração média, a mais longa, o tempo por dia da semana em barras e depois as últimas 50, cada uma com o dia, as horas de início e de fim, a duração e a conta que jogou. Nos números de uma conta estão apenas as suas próprias sessões, sem o nome de mais ninguém; um homebrew atribuído a uma conta conta como jogo dela. As pausas de menos de 5 minutos ficam na sessão, a não ser que outra conta continue. É lido do registo de jogo da consola quando o ecrã abre, com uma percentagem a indicar o progresso: com o tempo, a consola apaga as entradas mais antigas, por isso o ecrã diz quando começa o registo, e as importações e os dias mais antigos não têm sessões.
- **Mudar o nome** (Ⓐ num jogo e depois *Nome e imagem › Mudar o nome*): um nome à sua escolha para um jogo ou um homebrew, por exemplo um eliminado que ficou sem nome. A Atividade, os jogos instalados, o sino e as exportações do que estes ecrãs mostram usam-no (as exportações mantêm o ID do título ao lado). *Repor o nome original*, que mostra esse nome, repõe-no com um toque. O PIN é pedido como para qualquer alteração. Nada é escrito na consola: o menu HOME, os forwarders, o histórico de alterações, o registo por dia e o *Home Assistant* mantêm o nome original. Um homebrew mantém o nome escolhido quando o seu forwarder é refeito, e dois homebrews com o mesmo nome escolhido aparecem numa só linha.
- **Mudar a imagem** (Ⓐ num jogo e depois *Nome e imagem › Mudar a imagem*): uma imagem à sua escolha em vez do ícone de um jogo ou de um homebrew, por exemplo um eliminado que ficou sem ícone. Coloque ficheiros JPEG ou PNG (no máximo 8 MB, 4096 píxeis de lado e 8 megapíxeis) em `config/boreale/playguard/icons` no cartão SD, ou escolha uma captura do álbum; os ficheiros com o nome do jogo ou o seu ID do título aparecem primeiro. L e R deslocam o quadrado conservado ao longo de uma imagem que não é quadrada. A Atividade, os jogos instalados e as suas verificações usam-na. O PlayGuard guarda uma pequena cópia (256 × 256): uma imagem grande não atrasa nenhuma lista e o ficheiro pode ser eliminado; se a cópia faltar ou estiver danificada, o ícone original volta sozinho. *Repor o ícone original* repõe-no com um toque. O PIN é pedido como para qualquer alteração. Nada é escrito na consola: o menu HOME, os forwarders e o *Home Assistant* mantêm o ícone original. Um homebrew mantém a sua imagem quando o seu forwarder é refeito. Ausente do modo applet, que não mostra ícones.
- **Os homebrews** (um forwarder do menu HOME: o do próprio PlayGuard, os que ele criou, os que outra aplicação criou) contam na Atividade como os jogos, já que o temporizador de jogo da consola conta o seu tempo: cada um com o nome do seu homebrew, *PlayGuard* para o dele, o último nome que o PlayGuard viu para um entretanto eliminado, senão *Homebrew* e o seu ID do título. A ligação ao Home Assistant só publica os jogos pelo nome; o tempo dos homebrews segue para lá como um único total. A consola não abre nenhuma conta num forwarder, por isso este tempo está em *Todas as contas*, mas nos números de ninguém. Numa consola com várias contas, *Atividade › Quem joga os homebrews* (ou *Jogado por* no ecrã do homebrew) atribui cada homebrew à conta que o joga: todo o seu tempo, passado e futuro, conta então na Atividade dessa conta. Dois forwarders com o mesmo nome (um criado de novo, ou por outra aplicação) aparecem numa só linha. Isto só muda o que a Atividade mostra: os limites, o limite semanal, os dados da consola e o registo diário ficam como estão. O Home Assistant segue esta escolha e também mostra o tempo do homebrew nessa conta, hoje e esta semana. Uma conta eliminada da consola deixa de ter homebrews. Também pode escolher ao criar um forwarder em *Proteção › Homebrews protegidos* (*Quem joga …?*, perguntado depois do nome) ou na ficha dele; um homebrew com um nome já atribuído não volta a ser perguntado. *Escolher um utilizador ao iniciar* dispensa a escolha aqui: a consola regista então quem jogou. Ao ativá-lo, a atribuição é retirada, para que nenhum tempo conte duas vezes.

### Contas

- O tempo de um jogo que nenhuma conta de utilizador tem (alguns jogos nunca pedem uma, ou a conta foi eliminada entretanto) aparece como *Sem conta*, a partir de um minuto.
- Uma conta de utilizador que o PlayGuard nunca tinha visto é assinalada a âmbar no separador durante 30 dias (*Conta nova desde …*: uma conta nova é uma forma conhecida de recomeçar do zero) e registada no histórico de alterações; as contas que existem quando o PlayGuard as lista pela primeira vez não são assinaladas.

### Exportação

- **Exportação para o cartão SD** (*Exportar*) em CSV, JSON, XLSX (Excel) ou PDF, uma coluna por dia, e depois os últimos 7 dias, os últimos 30 dias e desde sempre.
- **O registo diário** (*Exportar › O registo diário*): todos os dias que o PlayGuard guardou, uma linha por dia, jogo e conta, nos mesmos quatro formatos. O PlayGuard acrescenta ao seu próprio histórico (no cartão SD, um ficheiro por ano e sistema) os seis dias completos anteriores a hoje sempre que lê os dados de jogo. Também lê todo o registo de jogo da consola uma primeira vez, e depois uma vez por semana, e acrescenta os dias mais antigos que faltam no seu histórico, também para cada conta: um dia em que a aplicação não foi aberta não se perde, enquanto a consola ainda o tiver (com o tempo, apaga as entradas mais antigas). CSV e JSON são o [formato `activity-daily`](../config.md#activity-daily-the-play-time-history-to-exchange) (em inglês), legível por uma folha de cálculo ou outra ferramenta.
- **Importar** (*Importar*, à esquerda de *Exportar*): lê um ficheiro dia a dia, um JSON ou um CSV no [formato `activity-daily`](../config.md#activity-daily-the-play-time-history-to-exchange) (em inglês), de `sd:/config/boreale/playguard/import/` (uma folha de cálculo de outra consola, uma exportação anterior, um script), ou o histórico do próprio outro sistema (*Do outro sistema*, numa consola com um sysMMC e um emuMMC). Uma pré-visualização diz quantas linhas foram lidas, o período e os jogos que abrangem, quantas são novas, quantos dias já têm dados e que linhas são ignoradas e porquê; nada é escrito até confirmar. As leituras da própria consola prevalecem sempre sobre um ficheiro; entre duas importações, fica a primeira. Uma importação é um único lote: *Importações feitas* lista-as, e cada uma é retirada num só passo. Os dias importados alimentam o ficheiro do histórico e a sua exportação; nunca alteram um limite.
- **Este ano** e **Todo o histórico** (na lista de períodos, com *Últimos 30 dias*): os mesmos cartões, resumo e *Todos os jogos* sobre o histórico datado que o PlayGuard guarda no cartão SD (os dias completos da consola, lidos sempre que a aplicação abre, e o que importou), com o jogo de hoje somado. Recua até onde ia o registo da consola quando o PlayGuard o leu pela primeira vez. O ecrã de um jogo lista os seus últimos doze meses. *Desde sempre* continua a ser o total da própria consola mais o que as importações acrescentaram, com a parte importada indicada à parte (*incluindo 3 h importadas*): uma importação que abranja dias que a consola já contou no seu total conta a dobrar, por isso importe o que a consola nunca viu. Uma importação sem conta só aparece em *Todas as contas*. Nenhum dos dois períodos é exportado nem enviado para o Home Assistant.
- Abre logo com os últimos números lidos (guardados no cartão SD entre utilizações), atualizados em segundo plano quando têm mais de um minuto; Ⓧ volta a lê-los já, com um indicador de carregamento.
- Os tempos são aproximados se o relógio da consola foi alterado.

### A atividade das consolas ligadas

Com [consolas ligadas](#consolas-ligadas), junto às contas aparece uma etiqueta **Esta consola**. Oferece *Esta consola*, *Todas as consolas ligadas*, uma consola ou uma pessoa (as contas associadas em *Quem joga*). Uma consola sozinha não mostra nada disto.

- Os números, as barras da semana, *Por consola*, *Quem jogou* e os jogos são os de todo o grupo no período escolhido. Cada número diz que parte vem de cada consola; um jogo jogado em duas consolas é uma só linha.
- Nada é contado duas vezes: o dia de uma consola vem só dela, e o tempo importado de um ficheiro não entra nos números do grupo.
- Uma consola ausente é assinalada a âmbar com a data das últimas notícias: conta o que jogou até aí. Os dias que uma consola nunca enviou são dados como em falta, não como não jogados.
- Ⓐ numa consola mostra só essa; outra vez, todas. Ⓐ num jogo jogado em várias consolas diz quanto em cada uma.
- Num dia lido do broker, os jogos não são distinguidos por pessoa: os totais estão completos e o ecrã di-lo.

Quanto histórico das outras consolas é guardado escolhe-se em [Consolas ligadas](#consolas-ligadas) (*Tempo de jogo das outras consolas*).

## Tempo de jogo — a semana é o editor

*[Experimentar no simulador ›](https://guard.boreale.dev/simulator/?tab=play_timer&utm_source=github&utm_medium=docs)*

### Editar a semana

Ⓐ num dia edita-o:

| Botão | Na edição |
|---|---|
| ↑/↓ | Alterá-lo em 15 min, de hora em hora quando mantidos premidos |
| ←/→ | Passar ao dia seguinte |
| Ⓛ | Copiá-lo para segunda–sexta |
| Ⓡ | Copiá-lo para o fim de semana |
| Ⓨ | Sem limite |
| Ⓧ | Uma duração exata (*Introduzir uma duração…*: ↑/↓ de 15 em 15 min, de hora em hora quando mantidos premidos, Ⓛ/Ⓡ de 5 em 5 min, com OK selecionado) |
| Ⓐ ou Ⓑ | Terminar a edição (Ⓐ diz que dia: *Concluir segunda-feira*; ainda nada fica guardado) |

- Por toque, um dia tocado fica em edição, e depois um toque na sua parte de cima ou de baixo altera-o em 15 min.
- As alterações são guardadas em conjunto, com **+** ou *Guardar*, como no editor por dia (a confirmação lista os dias alterados, antes → depois); *Descartar* anula-as. As alterações mantêm-se quando passa para outro ecrã, incluindo o editor por dia; ao sair do PlayGuard com alterações pendentes, este pergunta se as quer guardar.
- Dentro da barra de cada dia, o tempo jogado na sua última ocorrência (incluindo hoje, todas as contas). Acima do limite, a barra fica cheia e o topo a coral, na mesma proporção que o tempo acima do limite tem no tempo jogado; uma legenda por baixo da semana di-lo (*limite ultrapassado*), e o limite também fica a coral. Os dias depois de hoje mostram o jogo da semana passada, mais esbatidos (selecionado: *Sexta-feira anterior: 2 h 10 jogado de 2 h*).
- Um dia alterado e ainda não guardado tem o limite a âmbar e a barra contornada a âmbar; por baixo da semana, os números do dia selecionado (*Quinta-feira: 1 h 20 jogado de 2 h*).
- Por cima da semana, a âmbar, um limite atingido e o que a consola faz nesse caso, ou a consola a não contar o tempo de jogo.
- `0` minutos significa *sem jogo nesse dia*; *Remover o limite de tempo de jogo* desliga o temporizador.

### As regras, uma linha cada

Cada linha diz o que está definido e abre o seu próprio ecrã curto; o que agora não tem efeito não é mostrado. Com uma barra lateral (*Boréale*, *Nativo*), a semana vem primeiro, por cima das linhas; os outros visuais têm-na em *Limites por dia*, e *Horizonte* também nas suas *Regras*.

- **Limites por dia ›** a semana, editada como acima, com as suas predefinições rápidas: *Mesmo limite todos os dias*, *Segunda a sexta…*, *Fim de semana…* (uma lista rápida ou uma duração exata, *Introduzir uma duração…*), e os **perfis**. Nada é escrito antes de *Guardar*. Enquanto *Bloquear todos os jogos* está ativo, a linha indica-o e abre *Proteção*, onde se desativa.
- **Limite semanal ›** um orçamento para toda a semana ([abaixo](#limite-semanal)). É o agente Boréale que trata dele e das pausas para os olhos: quando não está instalado, a linha diz *Instalar o agente* e abre *Ligações › Componentes*; um limite ou pausas definidos antes são mantidos e indicam *não aplicado* a âmbar.
- **Hora de dormir ›** o alarme, por dia da semana, e quando se pode voltar a jogar ([abaixo](#alarme-de-hora-de-dormir)).
- **Quando o tempo acabar**: suspender o software ou só avisar; aparece quando há um limite ou uma hora de dormir. O que cada opção faz está na sua ajuda. Escolher *Suspender o software* com as pausas para os olhos ativas avisa que elas deixarão de funcionar.
- **Pausas para os olhos ›** ([abaixo](#pausas-para-descansar-a-vista)): não aparece enquanto o temporizador suspende o software, a não ser que estejam ativas (a âmbar: nesse caso não fazem nada).
- **Tempo extra ›** as durações propostas e a reposição do limite habitual.
- **Relógio de rede ›** e se está certo, já que os limites dependem dele ([abaixo](#relógio-de-rede)).
- **Avançado ›** as ações de classe de depuração e *Remover o limite* (o histórico permite anulá-lo).

Cada confirmação lista os dias que mudam, antes → depois. Enquanto o controlo parental está desbloqueado temporariamente, o tempo de jogo *pode* não ser contado: a questão continua em aberto ([documentação, em inglês](../parental-controls.md#still-open)).

### Pausas para descansar a vista

*Tempo de jogo › Pausas para os olhos* pede uma pausa depois de um período de jogo seguido (*Lembrar-me após*: desativado, 30, 45, 60 ou 90 min, ou outra duração de 5 min a 4 h), para uma pausa que conta a partir de uma duração mínima (*Uma pausa dura pelo menos*: 5, 10 ou 15 min, ou outra de 1 min a 1 h, sempre mais curta do que o período). Um dia típico: duas horas em quatro blocos de 30 minutos, com 5 minutos entre eles. No modo de programador, as listas acrescentam valores curtos (2, 5 e 10 min para o período, 1 e 2 min para a pausa) e *Outro…* aceita um período a partir de 2 min, para experimentar as pausas sem esperar; a consola guarda os limites em minutos inteiros, por isso nada abaixo de um minuto.

- **Como funciona.** A consola tem um limite por dia e nada pode ser desenhado por cima de um jogo, por isso o lembrete é a própria mensagem *tempo esgotado* da consola: o agente Boréale define o limite do dia para o fim do bloco atual, e repõe-no depois de uma pausa ter sido feita ou de o jogo ter continuado para além dele (outro lembrete vem um período mais tarde). Uma pausa é o tempo de jogo sem se mexer durante pelo menos a duração da pausa, seja qual for o motivo: o menu HOME, o modo de suspensão ou a consola desligada. O tempo em suspensão não conta como jogo, por isso um descanso em suspensão não custa nada. O limite real do dia, quando vem primeiro, é o limite habitual.
- **Precisa de *Quando o tempo acabar › Só avisar*,** senão a consola pararia o jogo a cada lembrete (o ecrã indica-o), e do alarme *tempo esgotado* ativo (*Tempo de jogo › Avançado*), senão a consola não mostra nenhuma mensagem. O agente tem de estar instalado (*Ligações › Componentes*): o PlayGuard não corre enquanto a consola está a ser usada para jogar.
- **A aplicação Controlo parental Nintendo Switch vê o limite mudar** a cada bloco: cerca de uma escrita por bloco, quatro para duas horas em blocos de 30 minutos.
- **Onde é guardado:** em `rules.json` da pasta do sistema (`breaks`, [formatos](../contributing/formats.md), em inglês), lido de novo de cada vez, por isso uma alteração feita a partir do Home Assistant (*Pause interval*, *Pause length*) é a mostrada. Da primeira vez, o ficheiro começa a partir da semana atual da consola como a semana definida pelo adulto.

### Perfis

- **Perfis** guardados no cartão SD: aplicar (um perfil já em vigor limita-se a dizê-lo), editar, mudar o nome ou eliminar um; guardar os limites atuais ou criar um novo.
- Qualquer nome, em qualquer escrita (*École*, *周末*, *Выходные* …) — um nome sem letras latinas recebe um nome de ficheiro próprio, e dois nomes que dariam o mesmo ficheiro são detetados.
- **Perfil agendado** (*Perfis › Perfil agendado*): *Com o Home Assistant*. O PlayGuard só funciona enquanto está aberto, por isso não consegue mudar de perfil sozinho no dia certo: o Home Assistant fá-lo, a partir de um calendário ou das férias escolares, depois de *Ligações › Home Assistant* lhe ligar a consola (uma automação que define o seu seletor *Perfil*; [o guia do Home Assistant](../home-assistant.md), em inglês). Um perfil agendado com uma versão anterior continua a ser proposto quando o seu período começa, e a linha continua a alterá-lo, removê-lo ou terminá-lo.

### Alarme de hora de dormir

- A hora do alarme (16:00 a 23:45, ou *Desativado*) e a hora a partir da qual se pode voltar a jogar (05:00 a 09:00), igual todos os dias, definidas com o manípulo: para cima e para baixo um quarto de hora, L e R uma hora.
- Ou, com *Por dia* (Ⓨ também na caixa de diálogo do alarme), de segunda a sexta, o fim de semana ou um só dia, mantendo os outros dias a sua (cada conjunto de dias listado com a sua hora). Quando os dias diferem, a linha indica cada conjunto de dias, e a semana em *Tempo de jogo* mostra o alarme de cada dia por baixo do seu nome.
- O seu lugar nas definições do temporizador, deduzido das definições da aplicação móvel, está verificado numa consola (22.0.0); mesmo assim, o PlayGuard só o altera quando a consola indica o que o PlayGuard lê ali, verifica a resposta da consola depois da alteração e repõe as definições anteriores se for diferente.

### Definições do tempo extra e Avançado

- **Tempo extra:** as quantidades propostas (+15/+30/+1 h, +10/+20/+30 min …) e repor o limite habitual sem perguntar depois de *Terminar o jogo por hoje* (o tempo extra é sempre retirado sem perguntar). Ambos são feitos da próxima vez que o PlayGuard é aberto, a partir do dia seguinte: uma consola onde não é aberto mantém o limite desse dia.
- **Avançado ›**, um ecrã próprio: *Remover o limite*, no fim e à parte, assim que um dia tem um; o interruptor das ações de classe de depuração e, enquanto está ativo, o alarme "Tempo esgotado" ligado/desligado e pausar / retomar a contagem decrescente. O mesmo interruptor permite que uma cópia de segurança ou o histórico reponham o alarme. Com *Quando o tempo acabar › Só avisar*, esse alarme é a única coisa que diz que o tempo acabou: não tem interruptor e fica ligado. O PlayGuard liga-o quando escolhe *Só avisar*, e sozinho se o encontrar desligado (indica-o, e o histórico guarda-o).

### Limite semanal

*Limite semanal ›*, um ecrã próprio, define um orçamento de tempo de jogo para a semana inteira, além do limite de cada dia: 1 h por dia no máximo e 5 h na semana, por exemplo, com os dias escolhidos livremente. Nenhum dos dois limites é ultrapassado.

- O orçamento é *Desativado*, 3 h, 5 h, 7 h, 10 h ou qualquer duração; alterá-lo pede o PIN como qualquer aumento de um limite. A semana começa no dia indicado em *Preferências › Idioma e calendário › A semana começa em*.
- O ecrã mostra o que foi jogado esta semana (todas as contas) em relação ao orçamento, o que resta, e os dias que o orçamento reduz (*Quinta-feira: 40 min em vez de 1 h*). Quando não resta nada, o jogo para até ao primeiro dia da semana.
- A consola só guarda um limite por dia da semana, por isso o orçamento atua baixando o limite de um dia: o limite de hoje é o menor entre o do próprio dia e o que resta da semana, e os dias seguintes são baixados antecipadamente para que a meia-noite fique coberta. É o agente (o módulo em segundo plano) que o faz, uma vez por dia e sempre que o orçamento muda; sem ele, nada mantém a semana dentro do orçamento: o ecrã indica-o e propõe instalá-lo, guardar o orçamento para mais tarde ou desativá-lo, mas não escolher outro.
- Enquanto um orçamento se aplica, a semana em *Tempo de jogo* é a que definiu, não a que o orçamento baixou; guardá-la guarda também a semana que o orçamento mantém para ela (os limites nunca ficam acima do orçamento). *Desativado* repõe a sua semana de imediato. Uma semana definida de qualquer outra forma (*Mesmo limite todos os dias*, o limite de hoje, um perfil, uma cópia de segurança, uma anulação a partir do histórico, *Remover o limite*) passa também a ser a semana que definiu, e a pergunta diz o que o limite semanal deixa dela. A aplicação Controlo parental Nintendo Switch vê o limite do dia mudar.
- As definições estão em `nand/<sistema>/rules.json` (`week_budget_min`, `week_first_day`), lido pelo agente; o Histórico lista as escritas como *Limite semanal*.
- O Home Assistant define-o com o número *Limite semanal* (minutos, 0 = nenhum) e vê *Played this week* e *Left this week*. A ordem altera apenas o orçamento, quer o PlayGuard esteja aberto quer o agente a receba; os limites seguem-se na próxima leitura do agente (dentro de um minuto). Um limite diário, uma semana ou um perfil enviado pelo Home Assistant passa a ser a semana que definiu, tal como na consola, e o limite semanal continua a manter os dias abaixo dele.

### Relógio de rede

*Relógio de rede ›*, um ecrã próprio — o relógio de que o temporizador de jogo depende. Uma consola que nunca se liga aos servidores da Nintendo mantém este relógio impreciso, o que falseia o temporizador de jogo.

- **Relógios da consola e da rede**, fuso horário, precisão. Quando o redirecionamento DNS do Atmosphère (`atmosphere/hosts`) desvia o servidor de hora da Nintendo (`aauth-lp1.ndas.srv.nintendo.net`), a consola deixa de conseguir acertar sozinha o seu relógio de rede: este ecrã, a entrada do sino e o cartão de *Hoje* dizem-no e remetem para a medição abaixo.
- **Escolher um servidor NTP público** (≈ 50 incluídos, por região, ou o seu).
- **Medir** com 3 servidores (mediana; um aviso âmbar quando não concordam): uma caixa de diálogo mostra o resultado — quanto o relógio de rede está adiantado ou atrasado, em grande, a hora dos servidores ao lado da do relógio de rede, a resposta de cada servidor — e acerta o relógio de rede a partir daí. Uma medição continua utilizável durante 2 minutos, com uma contagem decrescente por baixo de *Acertar o relógio de rede* (não é proposto enquanto a consola não seguir a hora da Internet, porque o recusaria). A confirmação diz: mudar o relógio repõe a zero o tempo de jogo de hoje, por isso todo o limite volta a ficar disponível.
- **Uma verificação do relógio de rede ao arrancar**, ativa por predefinição (*Relógio de rede › Verificar o relógio de rede ao iniciar*): uma entrada a fazer no sino e uma mensagem breve quando está desacertado em um minuto ou mais, apenas uma informação no sino a partir de 5 s; nunca acerta o relógio. *Relógio de rede* mostra essa mesma leitura ao abrir, sem ser preciso medir de novo. Por baixo do relógio de rede vê-se quanto se afasta do servidor de hora que indica, a âmbar a partir de 5 s, e à direita a hora desse servidor, que avança ao lado (um traço até ser medida). O relógio da consola segue o relógio de rede enquanto *Sincronizar relógio através da Internet* está ativo: formam então um só cartão, *Consola*. Com essa opção desativada, ou quando diferem, cada um tem o seu. *não sincronizado* é outra coisa: é a própria consola a dizer que o seu relógio de rede não foi acertado nem pelo servidor da Nintendo nem pelo PlayGuard, por mais certo que esteja. *Tempo de jogo › Relógio de rede* também diz se está certo.

#### Nenhum servidor responde

Numa consola sem Internet, *Usar o relógio da consola* é proposto na caixa de diálogo do resultado, e *Acertar o relógio de rede pelo relógio da consola* por baixo da medição (e no cartão do relógio de rede de *Hoje*, depois de a sua medição falhar), atrás da mesma confirmação.

- O PlayGuard não tem mais nada com que comparar o relógio da consola: a confirmação mostra a sua hora e pede-lhe que a confira primeiro com um telemóvel ou um relógio, e um relógio da consola anterior a 2026 (nunca acertado) é recusado.
- Com *Sincronizar relógio através da Internet* desativado, o relógio da consola fica onde está, e ativar a definição depois já não o faz saltar; com ela ativa, o relógio da consola já segue o relógio de rede, por isso a confirmação diz para a desativar e acertar a hora à mão se estiver errada.
- Só escreve o relógio, não o controlo parental, por isso não precisa de desbloqueio (o PIN de *Proteger o PlayGuard com o PIN* continua a aplicar-se); como qualquer mudança de relógio, repõe a zero o tempo de jogo de hoje.
- Ainda não experimentado numa consola.

## Proteção — restrições de idade, o PIN, o desbloqueio, os homebrews

*[Experimentar no simulador ›](https://guard.boreale.dev/simulator/?tab=protection&utm_source=github&utm_medium=docs)*

Uma linha para cada coisa, com o seu estado no fim; cada uma abre o seu próprio ecrã curto, e o que agora não tem efeito não é mostrado.

- **Restrições de idade ›** o nível em vigor ([abaixo](#restrições-de-idade)).
- **PIN ›** definido ou não; a âmbar quando precisa de si (nenhum, um fácil de adivinhar, o PlayGuard a abrir sem ele).
  - **No ecrã do PIN:** defini-lo ou alterá-lo (ecrã do PIN do sistema), mostrá-lo, proteger o PlayGuard com ele, voltar a pedi-lo, pausar o controlo parental enquanto está no PlayGuard. Sem PIN, apenas a forma de definir um.
  - **Mostrar o PIN**: depois de um aviso e do próprio PIN, pedido de cada vez; fica registado no histórico e depois é proposto um PIN novo.
- **Bloquear todos os jogos**, um interruptor ([abaixo](#bloquear-todos-os-jogos)).
- **Homebrews protegidos ›** os homebrews no menu HOME, quais deles pedem o PIN e o bloqueio do próprio menu homebrew ([abaixo](#forwarders)). A linha diz *Menu bloqueado* ou *Menu aberto*; nada sem PIN.
- **App Controlo Parental ›** só enquanto está associada; a âmbar quando a sua próxima sincronização substituiria os limites.
- **Desbloquear temporariamente:** levanta todas as restrições até as reativar ou até a consola reiniciar. Não aparece sem PIN, nem enquanto já está desbloqueado.
- **Avançado ›** *Reativar o controlo parental após uma alteração* (se o PlayGuard reativa sozinho o controlo parental logo depois de uma alteração que precisou do desbloqueio, ativo por predefinição; desativado, a linha diz *Fica desativado após uma alteração* a âmbar) e, no fim e à parte, [*Eliminar todo o controlo parental*](#eliminar-todo-o-controlo-parental).

### Restrições de idade

*Proteção › Restrições de idade*, um ecrã próprio: o que os jogos podem ser e fazer, seja qual for o tempo.

- **O nível de restrição:** Criança pequena, Criança, Adolescente e Personalizado lado a lado em mosaicos, cada um com o que restringe (um cadeado coral para o que é restrito, um visto verde no resto, e os jogos instalados que bloqueia; Ⓐ escolhe-o; com *Personalizado* em vigor, Ⓐ abre as suas definições); *Nenhum* por baixo deles. O nível em vigor diz *✓ Atual*; o contorno verde-azulado só está onde está o foco. O que um nível restringe (limite de idade, publicações, comunicação) é dito de novo antes de ser aplicado; *Nenhum* pergunta a coral, pois levanta todas as restrições.
- **Definições personalizadas ›** classificação etária, publicação em redes sociais e comunicação com outros, num ecrã curto próprio; a linha existe enquanto *Personalizado* é o nível em vigor (as de um nível predefinido estão no seu mosaico e só mudam com o nível). *Personalizado* volta com as definições que tinha: são listadas antes de o aplicar e depois abre-se o ecrã delas.
- **Organismo de classificação** (PEGI, ESRB, USK, CERO …): a lista diz para que países cada um classifica (PEGI: a maior parte da Europa, ESRB: Estados Unidos, Canadá e América Latina, USK: Alemanha, PEGI BBFC: Reino Unido…).
- **Jogos instalados bloqueados:** quantos dos jogos instalados o nível em vigor bloqueia pela sua classificação etária (*3 de 15*), com Ⓐ a listá-los com a sua classificação (*PEGI 16*); o mosaico de cada nível também o indica (*Jogos bloqueados · 3*).
  - As classificações são as de cada jogo (os seus dados de controlo, lidos pela verificação dos jogos instalados ao arrancar ou a partir de *Consola › Jogos instalados*), segundo o organismo que a consola usa.
  - Um jogo que esse organismo não classifica não é contado, nem as exceções definidas na aplicação móvel.
  - O ecrã de um jogo em Atividade mostra a sua classificação, e *bloqueado no nível atual* quando é o caso.
- **Modo VR.** Os jogos autorizados a comunicar estão no relatório de diagnóstico, em bruto, até a sua lista ser compreendida.

### Bloquear todos os jogos

*Proteção › Bloquear todos os jogos*: um interruptor que põe o limite de cada dia a 0, para que seja preciso o PIN para iniciar um jogo — um bloqueio leve, sem classificações etárias nem limites de comunicação.

- Bloqueia o início dos jogos, não o menu HOME, e precisa de um PIN: sem ele, ou antes do firmware 21.0.0, não aparece.
- Os limites anteriores voltam quando é desativado.
- Enquanto está ativo, *tempo extra* e *terminar o jogo por hoje* são recusados, e os limites definidos de outra forma (um perfil, uma cópia de segurança, o histórico…) substituem-no.

### Proteger o PlayGuard com o PIN

O PIN no próprio PlayGuard:

| Definição | Efeito |
|---|---|
| *Nunca* | Nenhum PIN no PlayGuard (o sino assinala-o enquanto a consola tiver um) |
| *Antes de uma alteração* | Qualquer pessoa pode ver, só o pai ou a mãe altera alguma coisa |
| *Para abrir o PlayGuard* (predefinição numa instalação nova) | Um ecrã de bloqueio ao arrancar |

- Depois de introduzido, o PIN vale até o PlayGuard fechar; *Pedir o PIN novamente após 5 minutos* (ativado por predefinição) volta a pedi-lo depois desse tempo, e traz de volta o ecrã de bloqueio de *Para abrir o PlayGuard* quando o PlayGuard regressa após 5 min ou mais fora de foco.
- É verificado na camada de serviço, por isso nenhuma alteração lhe escapa; voltar a bloquear nunca o pede. *Mostrar o PIN* pede-o sempre, em todos os modos e mesmo logo depois de ter sido introduzido, e um `config.json` em falta ou danificado conta como *Para abrir o PlayGuard*.
- A consola mostra a última imagem da aplicação, desfocada, por cima do seu ecrã do PIN: o PlayGuard desenha uma lisa para esse efeito, nas cores do seu tema, com o motivo do pedido (*Para abrir o PlayGuard*, *Para alterar uma definição*, *Para mostrar o PIN*), por isso o ecrã protegido não se vê por trás.
#### O PIN põe o controlo parental em pausa enquanto está no PlayGuard

- Só com *Proteção › PIN › Pausar o controlo parental enquanto estou no PlayGuard* ativado (ativado por predefinição; desativado, introduzir o PIN deixa o controlo parental como está, e o tempo passado no PlayGuard conta como tempo de jogo). Ativá-lo pede o PIN.
- Depois de introduzido o PIN (o ecrã de bloqueio de *Para abrir o PlayGuard*, a primeira alteração com *Antes de uma alteração*, o regresso a partir do ecrã da criança…), o PlayGuard desbloqueia temporariamente o controlo parental, para que o tempo passado nele não seja descontado do tempo de jogo da criança; *Aberto a partir de um jogo* sai de Hoje.
- A etiqueta do cabeçalho diz *Controlo parental em pausa*, a verde-azulado; tocar-lhe explica o que isso é, com *Reativar agora* (depois disso, sem nova pausa até o PIN ser introduzido de novo). Hoje mostra o dia tal como é para a criança, e o mosaico de Segurança diz *Controlo parental em pausa*, sem aviso.
- Volta a ativar-se sozinho assim que se sai do PlayGuard (menu HOME, suspensão) ou ele é fechado, também a partir do menu HOME (a saída espera por isso), e enquanto o ecrã da criança ou o ecrã de bloqueio está visível. De volta ao PlayGuard com o PIN ainda válido, entra de novo em pausa.
- Não a partir do álbum (o tempo não conta aí, e um jogo pode ficar aberto por trás), não no modo só de leitura, e nunca por cima de um desbloqueio feito com *Desbloquear temporariamente*, que fica como está.
- Registado como qualquer desbloqueio: se o PlayGuard parar sem voltar a bloquear, o seu próximo arranque bloqueia de novo, e um reinício da consola fá-lo sozinho. Depende de o tempo não contar enquanto está desbloqueado, algo deduzido mas ainda não medido ([abaixo](#o-que-conta-como-tempo-de-jogo)).
- **O bloqueio do menu homebrew** faz-se em *Proteção › Homebrews protegidos › Menu homebrew*, depois das suas verificações (veja [Forwarders](#forwarders)); é proposto quando há um PIN definido, já que o bloqueio o pede.
- **Sair** com o controlo parental ainda desbloqueado pergunta se deve voltar a bloqueá-lo (*Reativar e sair* fecha também o jogo sobre o qual o PlayGuard foi aberto, voltando ao menu HOME em vez do hbmenu); se for fechado a partir do menu HOME, o PlayGuard volta a bloqueá-lo da próxima vez que arrancar, e um reinício da consola bloqueia-o sozinho. A pausa do próprio PlayGuard não pergunta nada: termina quando o PlayGuard fecha.

### Aplicação móvel

- No seu próprio ecrã (*Proteção › App Controlo Parental*): se a aplicação Controlo parental Nintendo Switch está associada, a sua última sincronização, e **desvincular** (senão a sua próxima sincronização substitui os limites definidos aqui: enquanto está associada, cada alteração que o PlayGuard pede para confirmar avisa disso).
- Quando o redirecionamento DNS do Atmosphère (`atmosphere/hosts`) desvia o servidor de controlo parental da Nintendo, a aplicação não consegue sincronizar: o PlayGuard indica então *sincronização bloqueada (DNS)* aqui e não menciona a aplicação em mais lado nenhum (nenhuma nota nas caixas de diálogo, nenhuma entrada no sino, nenhum passo nos primeiros passos, nenhuma etiqueta em *Hoje*, nenhuma ajuda para decifrar, e desvincular pergunta sem dizer o que a aplicação substituiria).
- Enquanto está associada e consegue sincronizar, *Antes de desvincular: decifre duas definições* abre a comparação do bloco (veja [CONTRIBUTING.md](../../CONTRIBUTING.md#no-code-needed), em inglês).

### Eliminar todo o controlo parental

*Proteção › Avançado*. Duas confirmações, irreversível; antes é guardada uma cópia de segurança das definições.

### Forwarders

*Proteção › Homebrews protegidos*: um homebrew no menu HOME, com o seu ícone e o seu nome, iniciado a partir dali como um jogo (um forwarder de NRO, como os que o sphaira cria), e o que pede o PIN.

- **A lista por grupos:** o do próprio PlayGuard, os outros que criou (protegidos ou não, num só cartão), os criados por outra aplicação, os que já não estão no menu HOME. Uma palavra no fim de cada linha: *PIN*, *PIN, com regras próprias* (horas ou o limite do dia), *Sem PIN*, ou o que precisa de atenção, a âmbar (em pausa, `.nro` desaparecido, a refazer). Um protegido tem um cadeado no ícone (uma marca de verificação para um menu que já se viu funcionar através da sua porta), um criado aqui sem o PIN um cadeado aberto a âmbar.
- **Duas linhas por baixo, um ecrã para cada:** *Menu homebrew ›* (bloqueado ou aberto, a âmbar quando está bloqueado e algo está mal) e *Regras ›*, assim que um homebrew pede o PIN. Sem PIN na consola, *Definir um PIN* vem primeiro.
- **O ecrã do menu homebrew** começa com um cartão: bloqueado ou aberto, os seus caminhos de volta (o forwarder do PlayGuard, os menus protegidos, os que ainda nunca foram iniciados a partir do menu HOME), o que ainda o abre sem o PIN, e se o sysmodule de recuperação está instalado. Ⓐ nele lista o que fazer, cada coisa a um toque (o passo seguinte para um bloqueio, proteger ou eliminar um forwarder que o abre sem o PIN, *Reinstalar todos*). Por baixo: *Bloquear o menu homebrew*, *Proteger todos os forwarders com o PIN* enquanto algum criado aqui inicia sem ele, *Verificar o menu homebrew* e *Folha de recuperação*.
- **Ⓨ** abre esta parte do guia (um código QR). Depois de eliminar ou esquecer um forwarder, ou de mudar as suas horas sem PIN, *Pedir o PIN* ou *Fechado quando o tempo de jogo de hoje acaba*, **ZR** repõe-no durante alguns segundos (instalado novamente com o mesmo ID de programa, ou a definição como estava).
- **PlayGuard** com um só toque, enquanto não está no menu HOME: o seu próprio ícone e nome, com o forwarder a iniciar o `.nro` a partir do qual o PlayGuard foi aberto.
- **Outro homebrew**: qualquer `.nro` da pasta `/switch` do cartão SD (e uma pasta abaixo), listados de A a Z com a editora, a versão e a pasta, assinalados os que já estão no menu HOME, com o nome pedido primeiro (o do próprio `.nro`, para manter ou alterar), depois confirmado com o que o menu HOME vai mostrar: o seu ícone, o seu nome e a sua editora. O ícone é o do `.nro`, convertido no JPEG de 256 × 256 que o menu HOME mostra quando tem outro tamanho ou é um PNG (um comando no seu lugar quando o `.nro` não tem nenhum), como faz o sphaira. Um caminho com um espaço é passado ao homebrew entre aspas. Um `.nro` de **32 bits** (um que começa por um salto A32, raro: o loader do forwarder só inicia programas de 64 bits) é recusado de imediato, com o motivo, antes de o PlayGuard perguntar o que quer que seja: o seu forwarder ficaria no menu HOME sem nunca abrir. Isso inclui os três formatos de 32 bits dos homebrews Xenosphere (um registo `XEN0` no MOD0 do `.nro`: Vita32, Ctr32, Big32), que precisam de um loader de 32 bits que o forwarder do PlayGuard não tem. O quarto, **Low39** (um programa de 64 bits num espaço de endereços de 39 bits), é aceite, e o seu forwarder é feito para ele: um espaço de endereços de 39 bits e quatro núcleos. Um homebrew preparado para três núcleos arranca diretamente a partir de um forwarder de quatro núcleos, e vice-versa: o loader inicia o `.nro` no seu próprio processo e não relança nada.
- **Os forwarders do menu HOME**, cada um com o seu ícone: os que o PlayGuard criou (Ⓐ: detalhes, mudar o nome, mudar a editora, mudar a versão, usar de novo o nome, a editora e a versão do `.nro`, instalar novamente, eliminar) e os que outra aplicação criou (detalhes, eliminar). Ⓐ abre uma folha por secções (*Este forwarder*, *Ao iniciar*, *Proteção*, *Instalar e eliminar*) sob o seu ícone e o seu estado, cada linha com o seu ícone e o que está definido agora (as suas horas; um interruptor para *Pedir o PIN*, *Fechado quando o tempo de jogo de hoje acaba* e cada opção de arranque), *Eliminar* a vermelho; B ou um toque fora dela fecha-a. *Detalhes* lista as suas regras da mesma forma, e depois a editora, a versão, o `.nro` e o ID de programa; Ⓐ numa regra (ou na editora) altera-a, como na folha. Um cujo `.nro` desapareceu indica-o; um eliminado nas Definições da consola continua na lista até ser instalado novamente ou esquecido. Instalar novamente mantém o seu ID de programa, por isso a entrada do menu HOME é substituída, não duplicada; um forwarder criado por outra ferramenta para o mesmo `.nro` também é substituído. *Mudar a versão* define a versão que o menu HOME mostra para ele (caracteres imprimíveis, 15 no máximo; vazia, volta a ser a do `.nro`), e *Usar o nome, a editora e a versão do .nro* repõe o que o `.nro` diz de si próprio depois de uma mudança de nome; ambos mantêm o ID de programa, o ícone, a proteção e as suas regras, e cada um fica no registo.
- **Guardar como ficheiro NSP** (Ⓐ › *Guardar como ficheiro NSP*, para um criado pelo PlayGuard): o forwarder tal como está agora (ícone, nome, editora, proteção e regras) escrito como um `.nsp` em `config/boreale/playguard/nsp/`, com o seu nome e o seu ID de programa, para o guardar ou abrir noutra ferramenta. Nada é instalado nem memorizado; um NSP instalado noutro sítio só arranca com os mesmos patches de assinatura. É escrito por inteiro e depois renomeado, por isso um ficheiro cortado por uma falha de energia nunca fica com o seu nome.
- **Protegido com o PIN** (Ⓐ › *Proteger com o PIN*, para um criado pelo PlayGuard que não seja o seu): iniciado a partir do menu HOME, o forwarder abre primeiro uma pequena porta (`config/boreale/playguard/gate.nro`, algumas centenas de kilobytes que o PlayGuard escreve a partir dos seus próprios ficheiros), que mostra logo o ecrã do PIN da consola, e depois o homebrew quando o PIN está certo; B ali volta ao menu HOME. À volta do ecrã do PIN, o da própria porta: o ícone e o nome do homebrew, *Protected by PlayGuard*, e como correu (a iniciar, nas suas horas livres, PIN não introduzido), com o aspeto do ecrã de carregamento do PlayGuard, no seu idioma e tema (*Preferências*) (`make gate-preview` desenha-o num computador). Mantém o seu ID de programa e o seu ícone, e o histórico de alterações regista-o. A sua linha diz *PIN*, ou *PIN, com regras próprias* quando as tem; *Detalhes* (Ⓐ) lista-as. É preciso um PIN na consola. *Deixar de pedir o PIN* pede-o primeiro, seja qual for a opção de *Proteger o PlayGuard com o PIN*, tal como eliminá-lo ou voltar a criá-lo sem o PIN (*Adicionar um forwarder* para o mesmo `.nro`). Só protege o ícone do menu HOME: o `.nro` continua a iniciar a partir do menu homebrew, a não ser que este esteja bloqueado (abaixo). Um forwarder protegido por um PlayGuard anterior inicia o próprio PlayGuard como porta, o que continua a funcionar; *Reinstalar todos* passa-o para a pequena porta.
  - **Horas sem PIN** (Ⓐ num protegido): todos os dias, de segunda a sexta ou ao fim de semana, de uma hora a outra (também depois da meia-noite), ou *De segunda a sexta, e o fim de semana à parte* (um intervalo para cada); *Detalhes* indica quando. Defini-las pede o PIN. Seguem o relógio da consola, que as Definições da consola podem alterar: assim que se afasta mais de 5 minutos do relógio de rede, a porta pede o PIN mesmo assim nessas horas (*Sem horas livres: o relógio da consola difere do relógio da rede*), e o mesmo quando o relógio de rede não pode ser lido para o verificar (*Sem horas livres: relógio da rede indisponível*); *Tempo de jogo › Relógio de rede* acerta os dois, também numa consola sem Internet.
  - **Horas em que nunca abre** (Ⓐ num protegido), definidas da mesma forma: a porta diz então *Não a esta hora* e as horas, e volta ao menu HOME, mesmo com o PIN introduzido (a hora de dormir para o homebrew). Têm prioridade sobre as horas sem PIN. Com o relógio da consola a mais de 5 minutos do relógio de rede, fica fechado quando qualquer um dos dois relógios está nessas horas, e uma pausa após recusas conta pelo relógio de rede e pelo relógio contínuo da consola (que nenhuma definição altera), por isso mudar a hora não as contorna.
  - **Fechado quando o tempo de jogo de hoje acabar** (Ⓐ num protegido): quando o temporizador de jogo da consola já não tem tempo hoje, a porta diz *O tempo de jogo de hoje acabou* e volta ao menu HOME, com ou sem PIN. Desativado, a não ser que seja definido.
  - **As regras estão no forwarder, não no cartão SD:** as horas, o limite do dia e a pausa após recusas vão para os dados do próprio forwarder (no armazenamento da consola), por isso um computador não pode acrescentar horas livres editando um ficheiro; alterar uma refaz o forwarder, em poucos segundos. O forwarder guarda também o SHA-256 da porta (`config/boreale/playguard/gate-<hash>.nro`): uma porta alterada no cartão SD não é iniciada (erro 2347-0100, [resolução de problemas](troubleshooting.md#um-forwarder-protegido-mostra-o-erro-2347-0100)). Um protegido por um PlayGuard anterior lê as suas regras do cartão: as suas horas sem PIN não são então respeitadas, e o sino propõe *Refazer*.
  - **Uma pausa após PIN recusados** (*Regras › Pausa após PIN recusados*): cinco recusas seguidas (B no ecrã do PIN) e o forwarder deixa de o pedir durante 15 minutos, com a porta a dizer até quando; 3, 5 ou 10 tentativas e 15 minutos ou uma hora, ou nunca. O sino diz que forwarder está em pausa, e a sua linha também (até quando); *Levantar a pausa* (Ⓐ nele, com o PIN pedido) fá-lo pedir de novo de imediato. Cada pausa e cada pausa levantada fica no histórico de alterações.
  - **Cada tentativa fica no histórico de alterações**: aberto com o PIN, aberto nas suas horas, ou recusado (B no ecrã do PIN), à hora em que aconteceu; as tentativas de um tipo, num dia, para um forwarder formam uma só entrada, com as suas horas. A porta regista-as no cartão SD; o PlayGuard lê-as no arranque seguinte. *Cópias › Mostrar › Homebrew e forwarders* lista só estas, os forwarders e o bloqueio.
  - **Tentativas da semana** (em *Cópias › Histórico de alterações* e em *Regras*): nos últimos sete dias, as aberturas de cada forwarder, as suas recusas e em que dias, e as vezes em que não abriu; guardadas durante quatro semanas. Quando as recusas desta semana são mais do dobro das da semana anterior (pelo menos cinco), o sino avisa.
  - **O ecrã da porta diz mais:** as suas horas sem PIN enquanto pede o PIN, e as recusas do dia até ao momento (a âmbar) enquanto o pede e depois de recusado, por baixo de *Peça a um adulto para introduzir o PIN*. Depois de *Protected by PlayGuard*, um ícone por cada regra que transporta: um cadeado aberto (horas sem PIN), um quadrado (horas em que nunca abre), um temporizador (o tempo de jogo de hoje). Depois de recusado, Ⓐ tenta de novo e Ⓑ volta ao menu HOME (tal como esperar 15 segundos), até começar a pausa após as recusas. Também diz até quando abre sem o PIN, quando acaba uma pausa (*daqui a 12 min*), o tempo de jogo que resta hoje (com *Fechado quando o tempo de jogo de hoje acaba*), e o código de erro quando o ecrã do PIN não consegue abrir. A moldura do ícone toma a cor do resultado. Se a porta alguma vez parar a caminho do homebrew, termina ao fim de 10 segundos, de volta ao menu HOME, em vez de deixar a consola no seu ecrã.
  - **O ecrã de abertura** (*Regras › Ecrã de abertura*): iniciada a partir do menu HOME, a porta abre primeiro o homebrew da forma como o PlayGuard se abre a si próprio: centrado no azul-noite com o mostrador do Cadran à direita, o ícone do homebrew sobre um suave halo verde-azulado, o seu nome, *Protected by PlayGuard*, uma barra a encher e, em baixo, a marca do PlayGuard com o seu anel a rodar. Depois o ecrã do PIN da consola, e o homebrew logo que o PIN está certo (nas suas horas livres, logo a seguir à barra). Dura 0,8 segundos, como a introdução, a não ser que se escolha 2, 3 ou 5 segundos, ou *Desativado* (logo o ecrã do PIN); Ⓐ ou Ⓑ saltam o resto, e tentar de novo após uma recusa não o mostra outra vez. É lido do cartão SD a cada arranque (`config/boreale/playguard/gate_wait.txt`), por isso alterá-lo não volta a criar os forwarders.
- **O seu ícone a partir da biblioteca do PlayGuard ou do álbum** (Ⓐ › *Mudar o ícone*): primeiro o do `.nro` e os 35 ícones do PlayGuard, um por tipo de homebrew (emuladores, jogos, gravações, ficheiros, instaladores, overlays, batotas, mods, streaming, vídeo, música…, nas cores do PlayGuard), à frente o que o seu nome sugere (*Gravações* para o JKSV, *Emuladores* para o RetroArch); depois as 30 capturas mais recentes do álbum numa grelha, cada uma como o ícone que daria, assinalado o que está em uso, com X a passar de uma parte para a outra; ao lado, o ícone que o menu HOME mostra agora e o que vai mostrar, o jogo em que a captura foi tirada e quando (*Hoje*, *Ontem*, ao segundo quando duas foram tiradas no mesmo minuto). L e R movem o quadrado do ícone ao longo da captura (cinco posições, da margem esquerda à direita), Y volta ao do `.nro`, A escolhe o selecionado: passa a ser o JPEG de 256 × 256 do menu HOME. Instalá-lo novamente mantém-no, com o enquadramento. Um forwarder protegido com o PIN tem o escudo do PlayGuard com um buraco de fechadura no canto do seu ícone, seja ele qual for, num canto iluminado pela aurora e com uma moldura fina nas suas cores, para que o menu HOME mostre quais o PlayGuard protege; a pré-visualização também o mostra.
- **O seu ícone a partir da capa de um jogo** (Ⓐ › *Mudar o ícone*, a parte *Capas dos jogos (Atlas)*, depois dos ícones do PlayGuard): as capas que o [Atlas](https://atlas.boreale.dev/pt/?utm_source=github&utm_medium=docs) conhece dos jogos jogados nesta consola, primeiro os mais jogados (40 no máximo, uma por jogo). Nada é pedido antes de *Ver as capas*, que diz primeiro o que é enviado: o PlayGuard lê a lista completa de capas no jsDelivr (guardada uma semana), sem nomear nenhum jogo; depois pede essas capas ao [wsrv.nl](https://wsrv.nl/), um serviço de imagens. O wsrv.nl vê o endereço IP da consola e as capas pedidas, ou seja, de que jogos se trata; nenhuma conta, tempo de jogo ou identificador da consola. Cada capa é transferida uma única vez e guardada no cartão SD (`config/boreale/playguard/cache/atlas_covers`, 32 MB no máximo, as mais antigas saem primeiro): as que já lá estão aparecem logo nas vezes seguintes. A escolhida é copiada para `config/boreale/playguard/icons/atlas`, por isso mantém-se ao reinstalar, mesmo com a cache limpa. Um homebrew não tem capa própria no Atlas. As capas só são propostas aqui: a atividade, os jogos instalados e as suas verificações mantêm os ícones originais. Dados de [IGDB.com](https://www.igdb.com/).
- **O seu ícone a partir de uma imagem do cartão SD** (Ⓐ › *Mudar o ícone*, a última parte, *Imagens do cartão SD*): coloque ficheiros JPEG ou PNG em `config/boreale/playguard/icons` no cartão SD (a partir de um PC ou por FTP); aparecem numa grelha depois do álbum, por nome. Uma imagem passa a ser o ícone com o seu quadrado recortado do meio (L e R deslocam-no ao longo de uma imagem que não é quadrada), reduzido a 256 × 256 e escrito como o JPEG do menu HOME; a pré-visualização mostra o resultado antes de A o guardar, Y repõe o do `.nro`. Leem-se até 40 imagens de 8 MB e 4096 píxeis de lado no máximo; qualquer outro ficheiro (WebP, GIF, um documento) é posto de parte e contado sob a grelha, e uma imagem ilegível di-lo. A pasta é criada ao abrir a folha, que indica onde colocar os ficheiros enquanto estiver vazia.
- **Ícones e idiomas:** um ícone de outro tamanho, um PNG, ou um JPEG com dados EXIF ou codificação progressiva (o menu HOME mostra-os como um "?") passa a ser um JPEG de 256 × 256 simples. Os dados de controlo do forwarder só declaram o inglês americano, o idioma do seu único ícone: assim, o ícone aparece numa consola configurada em qualquer idioma.
- **Ao iniciar** (Ⓐ num forwarder, como as opções de forwarder do sphaira): *Escolher um utilizador ao iniciar* (desativado por predefinição) pergunta que utilizador joga quando ele inicia, como faz um jogo, por isso o seu tempo de jogo é o desse utilizador em *Atividade* (o perfil do próprio adulto mantém as estatísticas da criança como estão); o limite de tempo de jogo da própria consola continua a contá-lo, seja quem for que jogue, como conta todos os jogos. *Capturas de ecrã* e *Captura de vídeo* (ativados por predefinição) deixam o botão de captura tirá-las. Cada interruptor pede o PIN e cria de novo o forwarder (o mesmo ID de programa), e fica no histórico de alterações; *Detalhes* lista-os.
- **Proteger todos os forwarders com o PIN** e **Reinstalar todos** (o ícone e a versão de um novo `.nro`, a porta tal como este PlayGuard a traz, um eliminado do menu HOME reposto): com um toque cada.
- **Bloquear o menu homebrew** (*Menu homebrew ›*): nem o álbum nem um jogo iniciado com R premido abrem mais o menu homebrew, por isso um homebrew só inicia a partir do seu forwarder, que pode pedir o PIN.
  - **Passo a passo:** enquanto não puder ser bloqueado, Ⓐ lista os passos, numerados, o seguinte a âmbar e a um toque (*Passo seguinte*): um PIN, os patches de assinatura, o forwarder do PlayGuard, um menu homebrew protegido com o PIN (o sphaira encontrado em `/switch`, senão o hbmenu, criado já protegido de uma só vez), iniciado uma vez a partir do menu HOME; a lista volta depois de cada passo que cria um forwarder.
  - São precisos dois caminhos de volta para o PlayGuard a partir do menu HOME: o seu próprio forwarder, e um forwarder de um menu homebrew (sphaira ou hbmenu, pelo nome do `.nro`) protegido com o PIN, que mantém todos os homebrew, uma loja de homebrew incluída, à distância de um PIN. E um PIN na consola, e os patches de assinatura de que os forwarders precisam. Até lá, Ⓐ diz o que falta.
  - O caminho de volta pelo menu conta assim que se viu a funcionar: iniciado uma vez a partir do menu HOME, com o PIN introduzido na sua porta (o registo da porta di-lo, lido quando o PlayGuard abre ou bloqueia). Um menu protegido e nunca iniciado dessa forma aparece como tal.
  - Bloquear mostra as verificações numa lista (uma marca de verificação verde-azulada para o que está pronto, um triângulo âmbar ou coral para o que não está), e pede Ⓐ premido 2 segundos em *Bloquear* (ou um dedo mantido nele), com uma barra a encher entretanto; se soltar antes, nada muda. Depois vem a **folha de recuperação** (também escrita em `config/boreale/playguard/rescue.html`, uma página para abrir e imprimir num computador, no idioma da interface, com o código QR): como o anular a partir de um computador, ou com o sysmodule de recuperação quando está instalado, e um código QR para a ajuda ([abaixo](troubleshooting.md#menu-homebrew-bloqueado)); *Verificar o menu homebrew* também a tem.
  - No emuMMC (ou num sysMMC com um emuMMC configurado), avisa que o bloqueio está no cartão SD, por isso os dois sistemas o leem, enquanto os forwarders são de cada sistema: o outro sistema não tem nenhum destes caminhos de volta.
  - Enquanto está bloqueado, eliminar o forwarder do próprio PlayGuard, ou o último menu protegido (ou retirar-lhe o PIN), é recusado: desbloqueie primeiro. Eliminar um de vários menus protegidos pede confirmação, a coral, nomeando os que ficam.
  - Antes de bloquear, propõe proteger de uma só vez os forwarders criados pelo PlayGuard que ainda não estão protegidos, e diz quais continuariam a iniciar homebrew sem o PIN (um menu não protegido, ou um criado por outra aplicação), quais escrevem no cartão SD (um gestor de ficheiros, um instalador como o Cyberfoil ou o Goldleaf, um servidor FTP: poderiam alterar o ficheiro do bloqueio), e quando o uLaunch está instalado (inicia os homebrew à sua maneira, que o bloqueio não alcança).
  - O PIN recusado três vezes ou mais num dia na porta de um forwarder é assinalado no sino (que forwarder, o dia, quantas vezes).
  - Quando a escrita de um ficheiro falha, o erro diz porquê quando o consegue saber: o cartão SD cheio, ou nada pode ser escrito nele (o seu interruptor de bloqueio, ou o bit de arquivo que *Tools* do hekate corrige). Um ficheiro de ligação remota que o cartão SD recuse, ou a versão de um módulo acabado de instalar, também são indicados, e registados com o motivo.
  - *Verificar o menu homebrew* mostra o que o Atmosphère vai ler (se o álbum e um jogo iniciado com R abrem o menu homebrew), os caminhos de volta, os patches de assinatura, a versão do Atmosphère com que foi bloqueado e o sysmodule de recuperação; o relatório de diagnóstico tem o mesmo. Se não estiver bloqueado, di-lo primeiro e propõe *Bloquear*, os passos que ainda faltam (a folha de recuperação mantém-se); um sysmodule de recuperação desatualizado, o PlayGuard com que veio e como substituí-lo (*Atualizar o módulo* quando esta compilação o traz). No emuMMC, ou no sysMMC com uma emuMMC configurada, diz que o outro sistema também lê o bloqueio, sem os forwarders instalados aqui.
  - São algumas linhas no fim de `atmosphere/config/override_config.ini`, entre dois comentários do PlayGuard; o resto do ficheiro fica como está, e é guardado tal como estava em `config/boreale/playguard/override_config.ini.backup`. O Atmosphère lê o ficheiro em cada início de um programa: não é preciso reiniciar. Desbloquear retira essas linhas e volta a escrever os valores do próprio Atmosphère para as chaves que o resto do ficheiro não define (o Atmosphère mantém o que leu até a consola reiniciar).
  - Bloquear e desbloquear pedem o PIN seja qual for a opção de *Proteger o PlayGuard com o PIN*, e ficam no histórico de alterações. Enquanto está bloqueado, o PlayGuard verifica em cada arranque que os dois caminhos de volta continuam lá; o sino avisa quando um desapareceu. Um bloqueio retirado do ficheiro fora do PlayGuard (um computador, um homebrew) é assinalado no sino e no histórico de alterações; o PlayGuard nunca o repõe sozinho, já que eliminar o ficheiro é o caminho de volta a partir de um computador. Eliminar um forwarder (Definições da consola › Gestão de dados, onde não é pedido nenhum PIN) nunca levanta o bloqueio: só retira um caminho de volta.
  - A partir de um computador: elimine `atmosphere/config/override_config.ini` (ou reponha a cópia de segurança) e depois reinicie a consola.
  - Com o sysmodule de recuperação instalado (opcional, [sysmodule/README.md](../../sysmodule/README.md), em inglês), um pedido `RESCUE` também o levanta no arranque, tal como uma atualização do Atmosphère desde que foi bloqueado (os patches de assinatura podem atrasar-se, e nenhum forwarder inicia sem eles): o arranque seguinte do PlayGuard indica-o e propõe voltar a bloqueá-lo.
- **Um forwarder eliminado fora do PlayGuard** (nas Definições da consola): assinalado uma vez no histórico de alterações, e no sino enquanto durar, com *Instalar novamente* ou *Esquecer* na sua linha.
- **Patches de assinatura:** a consola só inicia um forwarder com patches de assinatura do fs e do loader (sys-patch, ou ficheiros sigpatch), com todos os padrões que o sys-patch tem para este firmware aplicados. Quando faltam, ou o sys-patch deixou um de fora (um sys-patch mais antigo num firmware mais recente), o ecrã indica-o por cima da lista, dizendo o que não tem patch, e adicionar, criar o do próprio PlayGuard ou reinstalar todos avisa primeiro que o forwarder ainda não iniciaria: adicioná-lo mesmo assim (inicia assim que os patches estiverem instalados), ou cancelar. Bloquear o menu homebrew também espera por eles (*Consola › Informações › Patches de jogos* tem os detalhes). Os ficheiros sigpatch deixados ao lado do sys-patch são assinalados, e *Consola › Informações › Patches de jogos* põe-nos de parte (movidos, nunca eliminados). Cada forwarder mantém o loader com que foi criado, e um protegido o emblema que tem: os criados por um PlayGuard mais antigo com outro loader ou emblema são propostos para serem criados de novo (o sino, *Proteção › Homebrews protegidos*). O `.nro` fica onde está; eliminar um forwarder nunca lhe toca.
- **Tempo de jogo:** iniciado a partir do seu ícone, um homebrew corre como um jogo: o tempo de jogo conta-o e suspende-o como qualquer jogo quando o tempo acaba, e *Atividade* lista-o. O PlayGuard continua à mão a partir do menu de homebrew.
- **Nas cópias de segurança das definições** (*Cópias*): o que o PlayGuard criou e se o menu homebrew estava bloqueado. Restaurar uma cópia de segurança propõe, depois do resto, repor os forwarders que já não estão no menu HOME (protegidos como estavam, com as suas horas e o seu ícone); um bloqueio é apenas indicado, para voltar a fazer a partir daqui.
- Cada alteração pede o PIN quando *Proteger o PlayGuard com o PIN* o pede, é recusada no modo só de leitura e fica no histórico de alterações. O que o PlayGuard criou é guardado por sistema (sysMMC / emuMMC), em `forwarders.json`.

## Consola — os jogos instalados, o que a consola executa

*[Experimentar no simulador ›](https://guard.boreale.dev/simulator/?tab=console&utm_source=github&utm_medium=docs)*

Três linhas, cada uma com o seu estado no fim, a âmbar quando algo precisa de ser revisto:

- **Versões do sistema**: o firmware, ou aquilo que tem uma versão mais recente. Um ecrã próprio: o firmware, o Atmosphère, o hekate quando está no cartão SD e o sys-patch quando está instalado; Ⓐ abre as notas de versão de cada um.
- **Jogos instalados**: quantos jogos a última verificação analisou (*208 jogos, todos OK*), ou o que precisa de ser revisto, com o número.
- **Informações**: o armazenamento, ou o que precisa de ser revisto. Um ecrã próprio: compatibilidade, armazenamento, número de série e patches de jogos.

### Jogos instalados

Uma linha no fim do ecrã abre *Todos os jogos* (todos os jogos jogados, todas as contas, desde sempre).

*Jogos instalados* encontra os jogos que o menu HOME não consegue iniciar ou mostrar — um ícone que fica sempre a carregar, um "!", uma moldura tracejada — com o que está errado e o que fazer, por baixo do ícone do jogo, e quantos jogos instalados têm um problema.

**Um jogo em cartão de jogo** cujo cartão a consola não vê não é um problema: não aparece na lista, e uma linha acima dela pede para introduzir o cartão (se já estiver na consola, retire-o e volte a colocá-lo). Quando o cartão está introduzido e a consola recusa mesmo assim o jogo, ou uma atualização ou conteúdo adicional dele no cartão SD ou na memória da consola está danificado, aparece como os outros, mas o PlayGuard nunca propõe remover o jogo inteiro: no máximo a atualização ou um conteúdo adicional.

**O que encontra:** nome e ícone ilegíveis, o próprio jogo em falta por trás da sua atualização, já nada instalado, ficheiros em falta, dados danificados detetados pela consola, um firmware mais recente exigido pelo jogo ou só pela sua atualização, chaves demasiado recentes para o firmware, uma licença (ticket) em falta, a consola a pedir uma atualização que foi removida, o cartão SD ilegível, um arranque que a consola recusa. Quando a consola recusa uma das perguntas do próprio PlayGuard sobre um jogo, o jogo aparece como *Verificação incompleta* (um aviso, em que verificar de novo é a única proposta): uma chamada falhada nunca é tomada por algo em falta, e nunca leva a uma remoção.

**A lista tem uma secção por solução**, cada uma com a sua contagem e o que fazer, os jogos com o mesmo problema juntos (dois jogos com o mesmo nome distinguem-se pela versão ou pelo ID do título):

| Secção | O que contém |
|---|---|
| **Reparáveis aqui** | O que o PlayGuard repara |
| **Por verificar** | Dados de que a consola suspeita: a verificação diz se é preciso reinstalar o jogo |
| **Reinstalar** | Ficheiros desaparecidos ou inutilizáveis, ou dados encontrados danificados: remover e depois instalar de novo |
| **Firmware ou cartão SD** | O jogo está bem, a consola não |

- **Verificar os dados:** o que a verificação de dados encontrou fica com o jogo até ser instalada outra versão: danificados, passa para *Reinstalar* como *Danificado (verificado)*, com a data e o código da consola; intactos, sai da lista. *Verificar estes jogos* verifica toda a secção *Por verificar*, um jogo a seguir ao outro, numa só caixa de diálogo, com as suas capas por cima (*jogo 2 de 5*), e depois diz quantos estão danificados, intactos ou não puderam ser verificados, com a remoção dos danificados à mão.
- **Vários jogos de uma vez:** Ⓨ escolhe jogos (uma marca de verificação à frente); a partir do primeiro escolhido, uma linha acima das secções diz quantos, e A nela escolhe também uma secção inteira; depois, uma só ação para todos: verificar os seus dados, ou removê-los (a sua lista guardada primeiro, uma pergunta, um PIN).
- **Remover vários:** as capas afastam-se a flutuar à medida que cada jogo sai (um "!" coral num que fica), a barra com um segmento por jogo (até 20); no fim, quantos foram removidos e o espaço libertado, e a caixa de diálogo fecha-se sozinha. Se ficarem alguns: as suas capas rodeadas a coral, e *Tentar de novo* para eles.
- **Em *Reinstalar*,** a lista pode ser guardada (JSON e texto, na pasta das exportações: nome, ID do título, versão, problema), e todos podem ser removidos de uma vez depois de uma pergunta e de um PIN: a lista é guardada primeiro e depois os jogos são removidos, para que um instalador deixe de os contar como instalados.
- **As ações:** quando uma ação é a solução, é o primeiro botão da caixa de diálogo; seguem-se as outras: aceitar de novo a versão instalada (quando a consola pede uma atualização removida), remover só a atualização ou um conteúdo adicional, verificar se os dados estão danificados (a verificação da própria consola, com o seu progresso e Cancelar), ou remover o jogo.
- As versões são mostradas como o jogo as mostra (*versão 1.4.0*, *atualização n.º 4*); depois de uma reparação, uma mensagem breve diz se o jogo voltou a funcionar. Os dados guardados ficam sempre; cada alteração está no histórico de alterações.
- **Quando verifica:** a última verificação aparece logo; depois só os jogos cuja entrada mudou são verificados de novo (todos os jogos uma vez por dia, depois de uma atualização do firmware, ou com Ⓧ *Verificar de novo*), cada um mostrado assim que é verificado. Ⓧ *Verificar de novo* abre uma caixa de diálogo: as capas dos jogos folheadas, uma barra e a contagem; *Cancelar* para depois do jogo em curso, e o que foi verificado fica. Sem nenhum jogo ainda listado, as capas vão passando no cartão enquanto verifica.
- **Tudo em ordem:** um cartão diz quantos jogos parecem estar bem e quando foram verificados, com um único *Verificar de novo* (o rodapé não o repete) e, por baixo, *Todos os jogos* (o que o separador Atividade lista). O tempo que a verificação demorou vai para o relatório de diagnóstico, não para o ecrã.
- Vários jogos avariados ao mesmo tempo apontam para o cartão SD ou para um jogo instalado a partir da outra memória (sysMMC / emuMMC).
- Ⓡ mostra os jogos como **lista** ou como **capas** (ícone, nome e problema; a escolha é mantida), como faz *Todos os jogos*.

### Versões do sistema e informações

- **Firmware, Atmosphère, hekate** (quando o seu `bootloader/update.bin` está no cartão SD) **e sys-patch** (quando está instalado; a sua versão vem do seu `config/sys-patch/log.ini`), cada um numa linha de *Versões do sistema* com a versão instalada, que fica âmbar quando a última procura de atualizações encontrou uma mais recente (guardada no cartão SD em `cache/sys_latest.json`, para que a linha a mostre logo que o PlayGuard abre, antes de qualquer nova verificação), indicada a seguir (*23.0.1 · 23.1.0 disponível*, com quantas versões de atraso quando é mais de uma); quando o firmware mais recente precisa primeiro de um Atmosphère ou hekate mais recente, ou ainda não é suportado por eles, as notas da versão do firmware (Ⓐ) e o sino das notificações dizem porquê. No ecrã das notas da versão, o aviso do firmware (porque precisa de um Atmosphère ou hekate mais recente) só aparece no separador da versão que o precisa, e uma versão mais recente do firmware, do Atmosphère ou do hekate tem um botão para abrir o **AIO Switch Updater** (para transferir ou atualizar) e, no caso do firmware, o **Daybreak** (para instalar), cada um só quando o seu `.nro` está no cartão SD; o PlayGuard passa-lhe a vez (como faz *O universo Boréale*) quando foi iniciado a partir do menu homebrew, senão diz para o abrir a partir daí.
- **Notas da versão:** Ⓐ em cada um abre-as: um separador para a versão instalada, um para cada versão mais recente (cinco no máximo) e versões mais antigas nos separadores que sobram (seis no total; Ⓛ / Ⓡ passam de um para outro), abrindo na seguinte, com etiquetas (uma marca de verificação para a versão instalada, um brilho para uma mais recente, o firmware mais recente que suporta, correções de segurança, controlo parental alterado), as notas tal como publicadas (em inglês), *Ver online* (um código QR) e quando foram obtidas. As do Atmosphère, do hekate e do sys-patch vêm das suas versões no GitHub (as do sys-patch de `impeeza/sys-patch`), as do firmware do switchbrew; ficam guardadas no cartão SD para leitura offline e são obtidas de novo uma vez por dia (Ⓧ já).
- **Compatibilidade**, em *Informações*: se o PlayGuard foi verificado neste firmware, a âmbar quando não foi (Ⓐ diz mais). Depois, o **armazenamento** (emuMMC ou sysMMC: Ⓐ indica quando o outro sistema tem o seu próprio controlo parental).
- O **número de série real** da consola, com o meio mascarado, numa só linha (âmbar no emuMMC quando o Atmosphère não o oculta, que Ⓐ explica primeiro): quando é ocultado, lido da cópia PRODINFO que o Atmosphère guarda em `atmosphere/automatic_backups/` (a desta consola, pelo seu ID de dispositivo, quando o cartão SD tem várias). Ⓐ mostra-o inteiro e de onde vem.
- **Patches de jogos** (sys-patch ou ficheiros sigpatch, recomendando o sys-patch quando só são usados ficheiros: a âmbar quando algo precisa de ser revisto, que Ⓐ explica).

## Ligações — Home Assistant, o seu servidor, os componentes, os outros homebrews

*[Experimentar no simulador ›](https://guard.boreale.dev/simulator/?tab=connections&utm_source=github&utm_medium=docs)*

O que liga esta consola a outra coisa, uma linha para cada com o seu estado no fim: *Home Assistant*, os seus *Servidores Lantern*, os *Componentes* que o PlayGuard instala e *O universo Boréale*. Há também as *Aplicações ligadas* de outros autores e as *Apps e companheiros* que acompanham o PlayGuard.

### Home Assistant

*Home Assistant ›*, a primeira linha do separador *Ligações*: uma ligação opcional a um broker MQTT e ao Home Assistant na sua rede local, configurada a partir da aplicação e desativada por predefinição ([o guia do Home Assistant](../home-assistant.md), em inglês). Até estar configurado, o ecrã só propõe *Ligar esta consola* e *Integração do Home Assistant* (códigos QR que instalam a integração PlayGuard a partir do Marketplace e adicionam a consola; depois de instalada, a sua versão e a mais recente). A seguir, uma linha para cada coisa:

- **Ligação**: como está a ligação, em direto. Lá dentro, o endereço, o utilizador e a palavra-passe do broker e o nome da consola: o ecrã que os outros homebrews Boréale partilham.
- **Dados publicados**: o que vai para o broker além do controlo parental, com um interruptor para cada coisa (tempo de jogo, jogos e os seus ícones, a consola, a rede, o hardware, o número de série, os relatórios de diagnóstico).
- **Ordens recebidas**: perguntar na consola, executá-las ou recusá-las; e se podem alterar o tempo de jogo (sim, por predefinição).
- **Pedidos de tempo** (desativado por predefinição, ativa-se com o PIN): permite à criança pedir mais tempo a partir do ecrã da criança. Uma vez ativado, a sua resposta no Home Assistant é aplicada sem pergunta na consola, mesmo com *Perguntar na consola*; só com um broker na Internet sem TLS ainda é confirmada lá. Se as ordens forem recusadas, os pedidos também.
- **Sincronizar agora**: tudo é publicado de novo.
- **Avançado**: o estado completo, o registo (um ecrã próprio: filtrar, exportar), o ID da consola, a versão do MQTT, o prefixo dos tópicos, a deteção pelo Home Assistant (a cinzento quando a integração do Home Assistant está presente: é a opção dela que decide, Ⓐ diz qual) e, enquanto está ativa, o seu prefixo.

### Consolas ligadas

Ligue as consolas em que a mesma criança joga, por exemplo uma Switch e uma Switch 2: mantêm as mesmas definições de tempo de jogo e partilham o limite de cada dia. Uma ligação pede-se aqui e aceita-se na outra consola, cada uma com o seu PIN.

- **Quem joga**: indica que conta de uma consola é a mesma pessoa que que conta de outra. O PlayGuard propõe as contas com o mesmo nome e não associa nada sem a sua confirmação. Se os nomes forem diferentes, Ⓐ numa conta propõe *Mesma pessoa que…* ou *Deixar à parte*, e Ⓐ numa pessoa associada separa-a. As contas de outra consola aparecem depois de ela enviar o seu tempo de jogo. A tabela é apagada quando as consolas são desligadas uma da outra.
- **Definições do grupo**: os limites diários, a hora de dormir, o limite semanal e as pausas são os mesmos em cada consola ligada. Altere-os em qualquer uma ou no Home Assistant: a alteração vale para todas assim que o PlayGuard for fechado nelas. O tempo extra dado hoje vale para o grupo e conta uma só vez; *Terminar o jogo por hoje* fica na consola onde é escolhido. O que se joga numa é retirado às outras: com 2 h por dia, 40 minutos na Switch deixam 1 h 20 na Switch 2.
- **Margem offline**: O que uma consola ainda pode jogar do tempo comum quando perdeu as outras (sem rede, broker parado). Entretanto, as outras consolas guardam-lhe o mesmo tempo, para que o grupo nunca jogue mais do que o tempo comum. Uma consola em modo de descanso ou desligada custa, por isso, a sua margem às outras até voltar. Com 0, nada é guardado, e uma consola sozinha deixa de jogar.
- **Parte guardada para uma consola nunca online**: Uma parte do tempo comum guardada para uma consola que nunca está online e, por isso, não pode ser ligada: mantém o seu próprio limite fixo, e essa parte é retirada do tempo comum das outras.
- A hora de deitar pode mudar de dia para dia, e também são partilhados o que acontece quando o tempo acaba (software suspenso ou só um aviso) e o alarme de *tempo esgotado*; *Definições do grupo*, neste ecrã, mostra os três. Fica na consola onde é dado quando esta foi parada por hoje ou está bloqueada ou num dia sem limite.
- **As ordens do Home Assistant para todo o grupo** (tempo extra, margem offline) são executadas de imediato quando a consola que as recebe executa ordens sem perguntar. Com *Perguntar na consola*, o PlayGuard diz o que a ordem muda em todas as consolas ligadas e pede o PIN parental; se for recusada, nada muda em lado nenhum. O tempo extra enviado a uma só consola ligada e confirmado nela também é do grupo. A ordem espera que o PlayGuard esteja aberto nessa consola.
- Uma ligação vale quando as duas consolas a confirmaram. Com três consolas, liga-se cada par: aceite os pedidos mostrados aqui.
- Uma consola em modo de descanso, desligada ou sem rede custa às outras a sua margem offline até voltar. O PIN nunca é partilhado.
- Se a outra consola recusar, a linha dessa consola diz *Recusou o pedido*; Ⓐ volta a pedir. Uma cópia completa nunca repõe a ligação: se a consola da cópia estava ligada e esta não, a reposição indica-o. Peça então a ligação a partir de uma consola que continue no grupo, para manter as definições dele; se esta consola substituir outra, desligue aí a antiga. A lista fica em `nand/<system>/group.json`, lida pelo agente ([o protocolo](../sync-protocol.md#files-on-the-sd-card)); o histórico regista cada alteração como *Consolas ligadas*.

### No seu próprio servidor

- **No seu próprio servidor** (*Servidores Lantern ›*): com um servidor Lantern seu que guarde as cópias das aplicações (o Lantern ainda é um rascunho), o PlayGuard envia-lhe esta mesma cópia completa, encriptada primeiro na consola: o servidor não a consegue ler. *Procurar nesta rede* (servidores em `https://`) ou *Escrever o endereço* (`https://`, ou `http://` para um servidor da sua rede local, [sem encriptação](#sem-encriptação)); o início de sessão é aprovado num telemóvel ou com um código de convite. Cada servidor tem depois um cartão com o seu estado e uma página própria: as suas mensagens, uma secção *Serviços*, o nome, os endereços, o lugar na lista e *Remover este servidor*.
  - **Serviços**: o que esse servidor pode fazer com esta consola, cada um ativado ou desativado aqui: *Cópias de segurança encriptadas*, quando o servidor as oferece, e *Partilha com o servidor*. Uma linha diz se o serviço está ativo, desativado, proposto pelo servidor ou exigido por ele. Só um servidor de cada vez guarda as cópias, quer o PlayGuard o use ou não para o resto; ativá-las noutro lado muda-as para lá. Um servidor que exige as cópias di-lo antes de pedir um código, e uma consola já ligada nunca é bloqueada. Desativar um serviço exigido que aceitou ao ligar avisa primeiro: o PlayGuard deixa então de usar esse servidor até ser reativado. As *Mensagens* também estão aí: no servidor em uso, a linha abre a conversa (as definições das mensagens ficam a um botão); noutro, essas definições. Os *Servidores associados*, quando o servidor os indica, também se podem desativar aí.
  - **O que elas contêm**: *O que as minhas cópias contêm*, no ecrã *Cópias de segurança encriptadas*, permite escolher as partes que seguem: histórico de jogo, controlo parental, pausas e limite semanal, perfis, definições do PlayGuard, nomes escolhidos, imagens escolhidas, quem joga os homebrews. No início estão todas marcadas, e a cópia continua a ser um só ficheiro. Uma parte marcada que não se consiga ler para a cópia, que o diz, para que nenhuma saia incompleta sem o saber. Um servidor só guarda um certo número de cópias por consola: depois de outras tantas novas, as mais antigas e mais completas desaparecem. Repor uma a que falte uma parte mantém o que a consola tem dela.
  - **Repor só uma parte**: ao restaurar uma cópia com dois tipos de dados ou mais, primeiro pergunta quais repor, com o tamanho de cada um. Só esses são descarregados; depois o PlayGuard mostra o que mudaria, como num ficheiro.
  - **O que é dito ao servidor**: nada, por predefinição. Um servidor pode pedir para saber os tipos de dados de cada cópia e a versão do PlayGuard (nunca um nome, uma contagem ou um tamanho): uma caixa di-lo, desmarcada quando o servidor o oferece, marcada quando o propõe. Um servidor que o exige não aceita cópias novas sem isso; as que tem podem continuar a ser repostas ou removidas. As cópias continuam encriptadas em qualquer caso. Onde é exigido, o PlayGuard envia sozinho e não deixa nada para o agente da consola terminar.
- **Um acesso suspenso:** o cartão e a página do servidor dizem-no, com o motivo e a data de fim dados pelo dono, e a conversa com ele continua aberta a não ser que a tenha fechado: pode ler e responder, enquanto as cópias e a partilha esperam. Emparelhar de novo a consola não o levanta: esta consola é reconhecida. Um servidor que não dê motivo mostra só a suspensão.
- **Enquanto uma cópia é enviada**: em que ponto está, as etapas, os bytes e os limites do servidor, e o que contém, parte a parte com o tamanho. Sair do ecrã não a para, e não começa uma segunda; o PlayGuard tem de ficar aberto, porque o agente em segundo plano não envia cópias. *Ver o conteúdo* numa cópia da lista mostra o mesmo. Um código a aprovar num telemóvel mantém-se o mesmo quando sai do ecrã dele e volta, enquanto durar, e um acesso que quem gere o servidor suspendeu di-lo.
- **Uma só lista para todas as aplicações Boréale**: um servidor adicionado, com sessão iniciada ou removido aqui fica assim nas outras (Pulka), com um acesso por servidor para esta consola. O servidor lista a consola uma vez, com um só nome, e iniciar sessão pede os direitos de todas as aplicações (biblioteca e gravações incluídas). O que aceita enviar (cópias, partilha) continua a ser próprio de cada aplicação. O PlayGuard fala com um servidor de cada vez, marcado *Usado aqui* na lista: com vários, *Usar este servidor aqui* na página de um servidor escolhe qual. Iniciar sessão noutro não muda isso.
- Da primeira vez, o PlayGuard pede o seu acordo e mostra uma **frase de recuperação** para escrever em papel; três dos seus grupos são pedidos de novo. Sem ela, e sem uma consola que ainda a guarde, ninguém pode abrir estas cópias. Depois sai no máximo uma por dia, ao iniciar o PlayGuard se algo mudou, ou de imediato com *Fazer uma cópia agora*. O sino avisa quando o servidor recusa uma. Restaurar segue os mesmos passos de um ficheiro, também noutra consola depois de introduzir a frase. Com o agente instalado (Switch 1), o agente termina uma cópia que ainda está a sair quando o PlayGuard é fechado, e o ecrã diz quando o pode fechar. A que não pôde sair espera em *As minhas cópias*, com *Enviar agora*; no arranque seguinte, o PlayGuard diz se o agente a enviou, e este desiste ao fim de três dias. É preciso um servidor cujo certificado seja garantido por uma autoridade pública, não um cuja chave tenha sido fixada.
- Uma consola que iniciou sessão antes de o servidor guardar cópias de aplicações volta a fazê-lo uma vez para obter esse direito: o PlayGuard di-lo. *Parar as cópias* mantém ou apaga as do servidor; *Remover este servidor* remove o servidor, em todas as aplicações Boréale da consola, o que retira o acesso desta consola e apaga o que ela partilhava; se não responder, o PlayGuard diz onde retirar o acesso.
- **Mensagens** de quem gere esse servidor, quando as tem: *Mensagens* também aparece aí, atrás do PIN, para as ler, responder e escrever. O PlayGuard procura as novas ao iniciar e depois a cada poucos minutos, e assinala-as no sino; uma mensagem também pode aparecer como aviso breve ou faixa no ecrã principal, ou em ecrã inteiro ao iniciar o PlayGuard, se o permitir para esse servidor. Nunca por cima de um jogo, do ecrã de bloqueio, do ecrã da criança ou das definições do controlo parental. *Definições das mensagens* decide tudo isto, e o servidor só fica a saber quais viu se concordar. Uma consola ligada antes inicia sessão de novo para as ter: o acesso antigo é então retirado do servidor. A resposta a um pedido de jogo fica nessa lista, sem alerta.
- **Partilha com o servidor**, quando o servidor o pede: um ecrã diz o que a consola enviaria, o que o servidor faz com isso e durante quanto tempo, e depois *Ativar tudo*, *Escolher* ou *Não, obrigado*. O PlayGuard pode dizer o sistema (a versão, o modelo da consola, o Atmosphère e o agente Boréale), os minutos jogados por semana e por jogo, todos os jogadores juntos, e que mensagens viu. Nunca o dia nem a hora, quem jogou, um homebrew ou o número de série. Nada sai antes do seu acordo; depois, uma vez por dia no máximo e após uma alteração. O PIN é pedido para aceitar, nunca para parar, e o que desliga é apagado do servidor.
- **O que um servidor exige**: quem o gere pode exigir parte da partilha, ou propô-la. O PlayGuard mostra então a lista antes de pedir um código: o exigido está bloqueado, o proposto começa em *Sim*, e nada é aceite antes de responder. Se recusar, nada é enviado e a consola não se liga. Enquanto o código espera, o ecrã diz em que ponto está e quanto tempo falta. Um servidor que passe a exigir mais de uma consola ligada diz-lo, com a data a partir da qual conta; quando passa a contar, o ecrã dele indica que aguarda o seu acordo. *Mensagens* e *Cópias de segurança encriptadas* mantêm-se: dizem o que está à espera e levam ao que o servidor pede, e o que estava a fazer é depois feito de novo. *Ver o que ele pede*, na página do servidor, faz o mesmo. Se recusar, ou parar algo que ele exige, o PlayGuard deixa de contactar esse servidor, sem assinalar avaria; a mesma linha recupera-o.
- **Outro servidor da mesma pessoa**: quem gere um servidor pode indicar os outros que tem. O PlayGuard pergunta uma vez, com o nome, o endereço e o servidor que o indica, logo após um início de sessão ou a partir do sino (*Mais tarde* deixa-o lá). Um sim adiciona-o sem escrever nada; o que partilha é perguntado de novo para ele. Um não é guardado e pode ser alterado na lista de servidores.
- **Em manutenção**: quando quem gere o servidor anuncia uma, o ecrã dele di-lo e até quando, com as suas palavras. O sino também o diz, e um aviso breve aparece um quarto de hora antes. Entretanto nada se perde: o acesso, as mensagens e as cópias são mantidos, o PlayGuard volta a perguntar sozinho e *Tentar de novo* pergunta logo.

#### Sem encriptação

O PlayGuard usa `https://` e TLS sempre que pode, e só contacta um servidor ou um broker sem eles depois do seu acordo.

- **Um servidor Lantern em `http://`**: aceite apenas para um servidor da sua rede local, nunca um na Internet. Escrever o endereço pergunta primeiro: *Recusar*, *Desta vez* ou *Sempre para este servidor*. O cartão dele diz depois *Não encriptado*, e a página permite retirar o acordo. Um servidor emparelhado em `https://` nunca é contactado em `http://`, e a descoberta e os convites continuam em `https://`. Quem estiver na sua rede pode então ler o que passa, incluindo o código de emparelhamento, e alterar o que a consola descarrega: compare a chave mostrada na consola com a que o servidor mostra quando a aprova.
- **Um broker MQTT sem TLS**: guardar um, ou desligar *TLS*, pergunta primeiro: *Recusar* ou *Sempre*. A palavra-passe do broker vai sem encriptação em cada ligação, e quem a ler pode enviar ordens. Um lembrete *Não encriptado* fica então na linha e no ecrã do Home Assistant; uma definição já em vigor continua a funcionar.
- **Um broker na Internet sem TLS**: cada ordem é confirmada na consola, mesmo com *Executá-las de imediato*, e as [consolas ligadas](#consolas-ligadas) deixam de sincronizar. O agente da consola tem de estar atualizado para reter assim as ordens: o PlayGuard diz quando é antigo demais.

### Componentes

A linha *Componentes* do separador *Ligações* indica os pequenos módulos que o PlayGuard instalou, ou diz a âmbar qual deles precisa de alguma coisa. Ⓐ abre a lista: o **agente Boréale**, partilhado por todos os homebrews Boréale, que mantém a ligação ao broker quando o PlayGuard está fechado, recebe ordens e procura atualizações; o **módulo de recuperação**, para um PIN esquecido com um limite de 0 minutos; e, no modo de programador, a ferramenta de medição da Boréale (numa Switch 2, este ecrã só existe no modo de programador, com a versão da ferramenta para essa consola, e só há a verificação do relógio do agente depois de instalado). *Verificar agora* procura novas versões, *Verificar todos os dias* fá-lo sozinho. Com o agente instalado, *Agente Boréale: verificações de rede* define o que ele consulta enquanto o PlayGuard está fechado: versões mais recentes e, uma vez por dia, o relógio face a um servidor de hora (ambas ativas por predefinição); o servidor de hora é o mesmo de *Tempo de jogo › Relógio de rede*, e escolhê-lo num dos sítios muda os dois.

Cada componente tem a sua página:

- **o que está instalado e o que é proposto**: a cópia que o PlayGuard traz (sem computador nem ligação), ou uma versão mais recente do GitHub, conferida com a sua soma de verificação antes de substituir o que quer que seja;
- **se é compatível com este PlayGuard**: *Compatível*, *Compatível, ainda não testado*, ou a versão do PlayGuard de que precisa. Quando a mais recente precisa de um PlayGuard mais recente, é proposta a que serve, e *Atualizar o PlayGuard* está na mesma página. *Versões e compatibilidade* lista as conhecidas ([a matriz completa](https://github.com/boreale-labs/boreale-link/blob/main/docs/compatibility.md), em inglês);
- **voltar à versão anterior**, guardada no cartão SD depois de uma atualização, iniciar ou parar o agente, remover.

O agente é substituído de imediato: quando o novo não responde em 10 segundos, o anterior é reposto. O módulo de recuperação só atua quando a consola arranca: *Reinício necessário* mantém-se até ser reiniciada. Cada alteração pede o PIN quando *Proteger o PlayGuard com o PIN* o pede. Um agente vindo de uma compilação de desenvolvimento mostra o seu commit (*main 2bef168*), nunca o número de uma versão publicada.

### Aplicações ligadas

*Aplicações ligadas ›* é onde decide que aplicações de **outros autores** podem usar a ligação da consola ao seu broker, através do agente Boréale. O PIN parental é pedido antes de abrir o ecrã e antes de cada alteração. A linha diz quantas estão permitidas ou, a âmbar, quantas esperam.

Uma aplicação que pede pela primeira vez fica à espera. A sua página mostra como se chama, a versão e como foi iniciada; escolhe o que pode fazer (**Enviar informações** ao broker, **Receber comandos** dele) e depois *Permitir* ou *Recusar*. *Retirar o acesso* fecha a ligação e apaga o que deixou no broker. O agente aplica a decisão em poucos segundos. A página diz também o que a aplicação fez com o agente: a última atividade (ou *Sem atividade*), a última recusa e as linhas mais recentes no registo do agente, com o que enviou e os comandos que recebeu. Uma aplicação que se apresenta de outra forma (depois de algumas atualizações) volta a perguntar. O ecrã avisa também quando o agente falta, está parado ou é demasiado antigo.

Este acordo não prova quem é uma aplicação: as iniciadas pelo menu homebrew parecem todas iguais, e qualquer aplicação pode ler e alterar o cartão SD. Permita apenas o que instalou. A Pulka, quando instalada e a publicar, entra sem perguntar. Os autores encontram a interface na [documentação do Boréale Link](https://github.com/boreale-labs/boreale-link/blob/main/docs/relay.md) (em inglês).

### Apps e companheiros

*Apps e companheiros ›* reúne o que acompanha o PlayGuard: homebrews e páginas web **feitos por outros**, cada um marcado como *não é da Boréale*, e a integração do Home Assistant. Cada um tem o endereço num código QR para digitalizar; neste ecrã nada é descarregado, instalado ou permitido. Diz se uma aplicação está no cartão SD ou já ligada; quando não o pode saber, não diz nada. A lista vem com o PlayGuard e é atualizada a partir de boreale.dev no máximo uma vez por dia.

### O universo Boréale

*O universo Boréale ›* abre o ecrã comum a todos os homebrews Boréale. Lista os outros homebrews da família instalados na consola, como cada um se regista quando arranca (`config/boreale/apps/`), com a sua versão, e depois os sites da Boréale, cada um com a sua utilidade e, enquanto não sai, o seu estado (pré-visualização, rascunho, em breve). Ao lado da lista, o endereço da linha escolhida aparece num código QR para ler com o telemóvel; Ⓐ num site amplia-o. Ⓐ num homebrew inicia-o quando o PlayGuard fecha; quando o PlayGuard não foi iniciado a partir do menu homebrew, uma mensagem diz para o abrir a partir daí. Um homebrew apagado do cartão SD sai da lista. A linha indica os homebrews instalados.

## Cópias — as cópias das definições, e o que o PlayGuard alterou

*[Experimentar no simulador ›](https://guard.boreale.dev/simulator/?tab=backups&utm_source=github&utm_medium=docs)*

Cinco linhas: *Histórico de alterações* (quantas alterações estão registadas), *Criar uma cópia de segurança* (o dia da última cópia, a âmbar quando não há nenhuma ou nenhuma há 30 dias), *Restaurar cópia de segurança…*, *Cópia de segurança completa* e *Cópias mantidas*.

### Histórico de alterações

- As 500 alterações mais recentes feitas pelo PlayGuard (limites, nível de restrição, PIN, desbloqueios, desvinculação, o relógio, restauros, pausar ou retomar a contagem decrescente …) e o que ele viu mudar fora dele, agrupadas por dia (*Hoje*, *Ontem*, depois o dia e a data), com a hora e a origem; um limite alterado para um dia nomeia esse dia.
- Uma alteração **recusada** pela consola também é listada, a âmbar, com o erro da consola e o que foi tentado (nunca reposta: nada mudou).
- *Mostrar* mantém um tipo (tempo de jogo, restrições, segurança e aplicação, visto fora do PlayGuard, recusado pela consola); *Exportar o que é mostrado* escreve-o em `exports/` em CSV, JSON, XLSX ou PDF.
- Ⓐ numa alteração mostra-a e, para um valor, **repõe o anterior** — com o mesmo desbloqueio e o mesmo PIN que qualquer alteração, indicando se mudou entretanto.
- Cada alteração guarda a versão do PlayGuard que a fez (uma versão de desenvolvimento: indicada como tal, com o seu commit e, para a compilação de um pull request, o seu número); uma alteração registada por uma versão mais recente do PlayGuard aparece como *Outra alteração*.

### Cópias de segurança

- **Fazer uma cópia de segurança / restaurar as definições** no cartão SD: nível de restrição, definições personalizadas, modo VR, organismo de classificação, limites diários, o alarme "Tempo esgotado" (com as ações avançadas ativas), e o bloco em bruto do temporizador, para registo — nunca o PIN.
- Um restauro lista o que a cópia contém, cada definição com «agora → cópia», e deixa escolher o que é reescrito (o que difere começa marcado; o que já é igual só é listado). Uma única confirmação nomeia o que será escrito; os limites diários continuam a passar pelo desbloqueio do temporizador. Os forwarders que já não estão no menu HOME são mais um item. Nada a mudar: diz isso, sem desbloqueio e sem escrever nada. Um alarme de hora de dormir que a cópia tinha ativo aparece como não reposto.
- **Cópias mantidas**: quantas cópias das definições ficam no cartão SD; a mais antiga é eliminada depois de cada nova. As cópias completas não contam.
- **Tudo num ficheiro** (*Cópia de segurança completa › Guardar tudo num ficheiro*): as definições do PlayGuard, o controlo parental, o histórico de jogo de cada sistema e conta com os totais da consola, os homebrews e quem os joga, os nomes e as imagens escolhidos, os perfis, as pausas e o limite semanal. Um só `.zip` em `config/boreale/playguard/full_backups/`, verificado depois de escrito, para copiar para um computador. Nunca inclui o PIN nem a forma como o PlayGuard o pede, os servidores, nem os tokens do Home Assistant, do Lantern e do GitHub.
- **Restaurar a partir de um ficheiro…** verifica primeiro todo o ficheiro: danificado, ou feito por um PlayGuard mais recente, é recusado e nada muda. Diz o que mudaria, deixa escolher as partes, pede o PIN e, antes de escrever, guarda o que está aqui agora na mesma pasta (ficam os três últimos). Na consola que fez o ficheiro (cartão SD perdido), o histórico de jogo volta a ser o dela; noutra consola, ou depois de reposta, volta como uma importação que *Atividade › Importar* retira de uma só vez. É você que diz qual conta daqui é qual; um dia que já está aqui fica, e o mesmo ficheiro duas vezes não muda nada.
- O tempo jogado antes do histórico diário volta como um só valor por jogo, contado apenas no total de sempre.
- **No seu próprio servidor:** a mesma cópia completa, encriptada primeiro na consola, pode seguir para um servidor Lantern ([Ligações](#no-seu-próprio-servidor)).

## Preferências

*[Experimentar no simulador ›](https://guard.boreale.dev/simulator/?tab=preferences&utm_source=github&utm_medium=docs)*

O que configura o próprio PlayGuard: um menu de poucas linhas, cada uma a dizer o que está definido agora e a abrir um ecrã curto. Uma definição que não faz nada com as outras tal como estão não é mostrada, e mantém o seu valor. **?** ao lado de um nome: a sua ajuda (**ZL**).

- **Aspeto**:
  - **Aspeto**: o visual do PlayGuard, aplicado de imediato. *Horizonte* é o de uma instalação nova; uma atualização mantém o visual em uso. Cada visual vem com as suas cores: *Horizonte* com a sua própria paisagem, *Boréale* e *Mosaico* com a paleta *Paisagem*, a não ser que antes tenha sido escolhida outra paleta com esse visual: nesse caso volta com ele. As paletas que não combinam com um visual ficam fora da lista: as que têm uma imagem, *Paisagem* ou um tema seu, com *Horizonte* e com o visual do sistema. Definições: `look_extra` e `theme_file` em [config.md](../config.md) (em inglês).
    - *Boréale* tem uma barra lateral com todos os separadores.
    - *Mosaico* põe o dia, a semana e as regras em grandes mosaicos sobre uma paisagem.
    - *Horizonte* (a predefinição) mostra toda a aplicação sobre uma paisagem, ao amanhecer com o tema claro e de noite com o escuro. **L** e **R** passam entre três lugares. *Hoje*: o dia ao longo da margem, o que foi jogado e a hora do fim, o tempo extra mostrado antes de ser dado. *Semana*: os últimos sete dias em barras, o limite a pontilhado e ao lado os jogos do dia escolhido. *Regras*: o limite de cada dia como um arco na margem, alterado ali com o manípulo e guardado com ＋. **＋** abre as sete secções num painel, e ao fechar uma secção volta-se a ele. No ecrã da criança, a luz atravessa o céu à medida que o tempo passa; à hora de dormir, a casa apaga-se sob a lua.
    - *Nativo* veste-o com o visual do sistema (Switch, Windows, macOS, GNOME), quando o Aurore tem um perfil para ele.
  - **A paleta**: as cores do próprio PlayGuard (*Predefinida*), as paletas que vêm com ele (Paisagem, a noite ou o amanhecer dos sites da Boréale atrás de cada ecrã, alto contraste escuro e claro, Oceano, Ametista, Areia, uma para cada estação e festividade, e *Conforme a estação*, que segue o calendário) ou um tema seu copiado para `config/boreale/playguard/themes/` no cartão SD, aplicada de imediato: um ficheiro, ou uma pasta com imagens (um fundo atrás de cada ecrã, um logótipo, a imagem do ecrã de carregamento, decorações, partículas que só flutuam quando os *Efeitos visuais* permitem movimento). Cada linha da lista mostra as cores da paleta e o seu motivo. Como escrever um: [themes.md](../themes.md) (em inglês).
  - **Tema**: escuro por predefinição, claro ou o da consola; **Efeitos visuais**: ver acima.
  - **Decoração sazonal** (ativa por predefinição): com *Horizonte*, a paisagem veste as festas do ano, as da sua língua: no Natal, neve, uma cidade iluminada no sopé das montanhas, a grande árvore e um trenó de vez em quando; depois, o Ano Novo, a Epifania e as outras, sempre atrás dos textos. Os outros aspetos têm, de 1 a 28 de dezembro, uma grinalda de luzes no topo, abetos em baixo, neve e um trenó. Todos mostram uma saudação a 24, 25 e 26 de dezembro. Desativada, os ecrãs ficam simples seja qual for o dia.
  - **Mesmo aspeto que os outros homebrews Boréale** (ativo por predefinição): o idioma, o tema, o tamanho do texto e os efeitos visuais são partilhados com os outros homebrews Boréale da consola (`config/boreale/prefs.conf`). Ao arrancar, o PlayGuard adota os que outro homebrew escolheu, e uma alteração feita aqui chega aos outros no seu próximo arranque. Desativado, o PlayGuard mantém os seus.
- **Idioma e calendário**:
  - **Idioma**: todas as línguas da consola, ou a da própria consola.
  - **A semana começa em**: o primeiro dia da semana, que os dias do temporizador de jogo, as horas jogadas nos últimos 7 dias e os alarmes de hora de dormir por dia seguem. Até escolher, é o dia que o idioma indica (domingo para o inglês, o francês do Canadá, o japonês, o coreano, o português e o chinês; segunda-feira para o alemão, o espanhol, o francês, o italiano, o neerlandês e o russo); mudá-lo desloca os dias, não os limites.
- **Texto**: automático, normal, maior ou muito grande.
- **No arranque**:
  - **Iniciar no ecrã da criança**: o PlayGuard abre no ecrã da criança (*O ecrã da criança*), desativado por predefinição; o adulto entra com Ⓐ e o PIN.
  - **Abrir em**: o separador em que o PlayGuard abre (*Hoje* por predefinição; um valor que esta versão não conhece volta a ser *Hoje*). Não aparece enquanto o ecrã da criança vem primeiro.
  - **A introdução** ao arrancar: o ecrã de carregamento (o seu ícone com o anel a rodar, a barra, o mostrador do Cadran à direita) durante 0,8 segundos (ativa por predefinição; Ⓐ *Saltar* termina-a, Ⓑ *Sair* fecha o PlayGuard, ambos indicados nas indicações dos botões; desativada, o PlayGuard abre assim que estiver pronto).
- **Comandos e suspensão**:
  - **Luz dos comandos (botão HOME)** (ativa por predefinição): enquanto algo demorado está a correr (uma atualização, um restauro, uma importação de atividade), a luz HOME de um Joy-Con direito ou de um Comando Pro pulsa; pisca duas vezes quando a tarefa acabou bem, três vezes quando falhou até ter visto a mensagem, e fica acesa quando a consola tem de ser reiniciada (o módulo de recuperação foi atualizado, os ficheiros sigpatch foram postos de lado) até reiniciar. Ativar o interruptor mostra um clarão. O comando do modo portátil não tem luz HOME.
  - **Resposta háptica (vibração do comando)** (ativa por predefinição): uma vibração curta quando confirma uma escolha importante, e quando uma tarefa termina ou falha. Nunca na navegação.
  - **Manter a consola acordada (gasta mais bateria)** (desativado por predefinição): a consola não entra sozinha em suspensão enquanto o PlayGuard está aberto. As tarefas demoradas (uma atualização, um restauro, uma importação) mantêm-na acordada por si, seja qual for esta opção, e libertam-na quando terminam.
- **Notificações**: os tipos de notificações (veja [acima](#como-se-comportam-as-entradas)), e:
  - **Um lembrete mensal para apoiar o PlayGuard** (ativo por predefinição, nunca no primeiro mês nem logo depois de uma atualização; *Não mostrar novamente* no lembrete, ou este interruptor, desativa-o de vez, incluindo nas atualizações).
- **Barra lateral**, com um visual que tenha uma (*Boréale*, *Nativo*): como se recolhe, e:
  - **Separadores da barra lateral**: um interruptor para cada separador exceto *Hoje* e *Preferências*, que ficam sempre. Desativado, o separador sai logo da barra lateral (e o separador visual por cima dele quando era o último do seu grupo); as suas definições e dados mantêm-se, e o sino continua a contar o que ele tem. Um separador que uma notificação, um atalho em *Hoje* ou outro homebrew Boréale abra enquanto oculto é mostrado até ao próximo arranque ou à próxima alteração destes interruptores; *Abrir em* um separador oculto abre *Hoje*. Definição: `hidden_tabs` em [config.md](../config.md) (em inglês).

Enquanto um restauro, uma atualização de módulo, uma limpeza de sigpatches ou uma importação escreve no cartão SD, o botão HOME está bloqueado e um pedido de fecho espera pelo fim da escrita, para que o cartão nunca fique meio escrito.

Uma definição que só diz respeito a uma funcionalidade fica junto dela: o tempo extra em *Tempo de jogo*, reativar o controlo parental em *Proteção*, a verificação do relógio em *Tempo de jogo › Relógio de rede*. O histórico de alterações e as cópias de segurança têm o seu separador, [Cópias](#cópias--as-cópias-das-definições-e-o-que-o-playguard-alterou); a forma como se atualiza, *Primeiros passos* e *Registos e relatórios* estão em *Ajuda e sobre*; a ligação remota, os componentes e os outros homebrews Boréale em *Ligações*.

## Ajuda e sobre

*[Experimentar no simulador ›](https://guard.boreale.dev/simulator/?tab=about&utm_source=github&utm_medium=docs)*

### Versão e atualizações

- No topo, o seu cartão: o símbolo, o nome, a versão.
- O PlayGuard instalado, no cartão no topo de *Ajuda e sobre*: versão (a âmbar quando há uma mais recente; Ⓐ no cartão abre as suas **notas da versão**).
- **Atualizações**: quando foi a última procura, ou a versão mais recente, a âmbar. O seu ecrã tem *Procurar atualizações* para procurar já, *Procurar atualizações todos os dias* no arranque e, quando há uma loja no cartão SD, as duas linhas abaixo.
- *Atualizar com*: no PlayGuard, que transfere a versão, verifica-a, substitui-se a si próprio e reinicia, ou sphaira, Homebrew App Store ou manualmente (no PlayGuard por predefinição; só é perguntado na primeira atualização quando a definição está vazia). Passar a vez a uma loja pede o PIN como uma alteração (*Proteger o PlayGuard com o PIN › Antes de uma alteração*), e sempre enquanto o menu homebrew estiver bloqueado: uma loja inicia qualquer homebrew. Instalado a partir da Homebrew App Store ou da App Store do sphaira, a loja é a forma recomendada aí, para que acompanhe a versão; quando o seu catálogo ainda não tem a nova versão (publica-a depois de uma revisão, muitas vezes alguns dias mais tarde), o PlayGuard indica-o e propõe atualizar-se diretamente. *Entrada no menu GitHub do sphaira* (ativa por predefinição) mantém o PlayGuard no menu *GitHub* do sphaira, que tem cada versão assim que sai: com ela, *Atualizar com › sphaira* aponta para lá, sem perguntar à loja.
- *Permanecer quando um pack é instalado* (ativado por predefinição; visível quando o AIO-Switch-Updater ou o OQB-updater está no cartão SD): instalar um pack com o OQB-updater esvazia `/atmosphere/contents/` e apagaria os módulos do PlayGuard (o agente, o módulo de recuperação). O PlayGuard acrescenta os seus módulos, as suas definições e a pasta comum dos homebrews Boréale à lista do que esses instaladores conservam (`/config/aio-switch-updater/preserve.txt`), ao iniciar e sempre que um módulo é instalado ou removido. As suas próprias linhas nesse ficheiro nunca são alteradas; ao desativar, só são retiradas as linhas que o PlayGuard acrescentou. Um módulo conservado fica como está quando um pack altera o Atmosphère: abra depois o PlayGuard para verificar se os seus módulos estão atualizados.
- Enquanto se conhece uma versão mais recente, o PlayGuard abre em **O PlayGuard X.Y.Z está disponível** (a sua data e notas): *Atualizar*, ou *Mais tarde* durante 1 dia, 1 semana ou 30 dias no máximo.
- As notas da versão são as do próprio PlayGuard, no mesmo ecrã que as do Atmosphère e do hekate em *Consola*: a partir das suas versões no GitHub, um separador por versão (a instalada, as mais recentes, as mais antigas), cada uma com os seus destaques em cartões e todas as alterações ordenadas por tema, marcadas como novas, melhoradas ou corrigidas (os botões em cima, ou ZL e ZR, passam de um tema para outro), guardadas no cartão SD para leitura offline (as da versão instalada também estão na aplicação, para quando ainda nada foi obtido).
- Depois de uma atualização, o PlayGuard abre uma vez em **Novidades da X.Y.Z** (os mesmos destaques e depois os códigos QR).

### Ajuda e diagnóstico

*Ajuda e diagnóstico ›*, um ecrã próprio:

- **Enviar um relatório…** (veja [Comunicar um erro](troubleshooting.md#comunicar-um-erro)); a sua ajuda (**ZL**) diz o que é enviado.
- **Primeiros passos** abre de novo o guia (com um passo *Desvincular a aplicação móvel* enquanto está associada, um passo *Reativar o alarme "Tempo esgotado"* enquanto está desativado, um passo *Proteger o PlayGuard* depois de definido um PIN — a escolha *Proteger o PlayGuard com o PIN* —, e um interruptor para deixar de aparecer ao arrancar).
- **Exportar relatório de diagnóstico** para o cartão SD.
- **Conta GitHub**, aquela com que um relatório é enviado: aparece depois de iniciar sessão, ou no modo de programador. Um único início de sessão serve para todas as aplicações Boréale da consola, e terminar a sessão numa termina-a em todas.

*Registos e relatórios ›*, por baixo: o registo, o que é registado e quanto dele fica.

### Programador

*Programador ›*, quando o modo de programador está ativo (sete toques em Ⓨ em *Ajuda e sobre › Versão*; o interruptor *Modo de programador* que lá está desativa-o). O modo é o mesmo para todas as aplicações Boréale da consola: as outras seguem-no no próximo arranque. Um ecrã próprio, por secções:

- **Programador**: *Modo de programador*, *Modo só de leitura* e instalar outra compilação.
- **Sistema**: as compilações do firmware, do Atmosphère e do PlayGuard, como o PlayGuard foi iniciado (uma aplicação sobre um jogo ou a partir do seu ícone no menu HOME, ou um applet) e a sua pasta de dados.
- **Relatórios**: o relatório de diagnóstico, limpar a cache e eliminar os ficheiros de registo.
- **Medições**: registar o temporizador de jogo, as estatísticas de imagem, o halo de fundo, a encriptação e o seu teste de desempenho.
- **Firmware**: o autoteste da consola, a comparação do bloco do temporizador, o ecrã do firmware de novo e as migrações de novo. Veja [Modo de programador](troubleshooting.md#modo-de-programador-investigar-um-novo-firmware).

### Créditos

*Créditos e licença ›*: quem o fez, aquilo em que se baseia, a sua licença e o seu código-fonte num código QR, numa só caixa de diálogo. Depois, como **apoiar o PlayGuard** ([GitHub Sponsors](https://github.com/sponsors/JigSawFr), [Ko-fi](https://ko-fi.com/jigsawfr), mostrados como códigos QR a ler com um telemóvel), e um pequeno *Made in France* 🇫🇷.

## Segurança desde a conceção

**Escrever o limite de tempo de jogo em segurança.** Substituir a configuração do temporizador enquanto ele conta desestabiliza o Atmosphère. Por isso, o PlayGuard verifica primeiro o estado; se o temporizador estiver ativo, a confirmação diz que o controlo parental vai ser desbloqueado temporariamente — com o PIN guardado, **não precisa de se lembrar dele**. Um toque desbloqueia, verifica que o sistema indica mesmo o desbloqueio, escreve e **volta logo a bloquear** (ou propõe fazê-lo, se *Reativar o controlo parental após uma alteração* estiver desativado). A camada de serviço volta a verificar o estado mesmo antes de escrever, por isso nenhum ecrã pode contornar esta proteção.

> [!CAUTION]
> Um limite abaixo do tempo já jogado hoje suspende o jogo assim que o controlo parental volta a ser bloqueado. A confirmação avisa quando isso aconteceria.

**Acabaram-se as falhas na 22.5.** O `pctl:a`, o serviço privilegiado de controlo parental, aceita **uma única sessão**. As versões antigas da aplicação original mantinham-na aberta, por isso o pedido de PIN do menu HOME (ou o applet de PIN) não a conseguia obter e o Atmosphère podia falhar. O PlayGuard abre a sessão para cada ação e liberta-a de imediato; as atualizações periódicas param enquanto a aplicação está em segundo plano. *(Diagnóstico do [fork de anbingxi](https://github.com/anbingxi/NX-Pctl-Manager/tree/diag/fw22-5-readonly).)*

**Nada corre em segundo plano.** O limite, o PIN, os avisos e a suspensão são os da própria consola; o PlayGuard só muda as suas definições. A ligação remota opcional funciona enquanto o PlayGuard está aberto, ou sempre depois de instalado o seu agente opcional, e executa uma ordem exatamente como uma alteração feita na consola (o mesmo desbloqueio, o mesmo novo bloqueio, o mesmo modo só de leitura e o mesmo histórico); nunca pode eliminar o controlo parental, desvincular a aplicação móvel nem mexer no PIN.

## O que conta como tempo de jogo

O temporizador de jogo é o da consola: o PlayGuard lê-o, não conta nada sozinho. O que se sabe, e com que certeza ([parental-controls.md](../parental-controls.md#time-spent-and-time-left), em inglês, tem as medições):

| Situação | Conta? | Com que certeza |
|---|---|---|
| Um jogo a correr | Sim | Medido (22.0.0) |
| **Um jogo deixado aberto no menu HOME** (suspenso em segundo plano) | **Sim**: feche-o, ou ponha a consola em modo de suspensão | Relatado por pais ([Arqade](https://gaming.stackexchange.com/questions/398954/)); bate certo com as medições (a consola conta enquanto uma aplicação está aberta) |
| Modo de suspensão | Não | Relatado ([Arqade](https://gaming.stackexchange.com/questions/398954/)); não medido pelo PlayGuard |
| **PlayGuard aberto sobre um jogo** (como aplicação) | **Sim**, como esse jogo | Medido (22.0.0): abra-o com o utilizador de um adulto, ou a partir do álbum para uma consulta rápida |
| **PlayGuard iniciado a partir de um forwarder** (o seu ícone no menu HOME, também uma aplicação) | **Sim**, com o nome do ícone | Deduzido: uma aplicação como qualquer outra; não medido pelo PlayGuard |
| PlayGuard aberto a partir do álbum (modo applet) | Não | Deduzido: não é uma aplicação, e o tempo fora das aplicações não pareceu contar |
| Enquanto o controlo parental está desbloqueado temporariamente (também a pausa do PlayGuard enquanto está nele) | Talvez não | Não medido: questão em aberto |
| Depois de o relógio ser mudado | O dia recomeça; depois de um salto para trás, a contagem para até o relógio passar a hora antiga | Observado (22.0.0); *Hoje* indica quando a consola não está a contar |
