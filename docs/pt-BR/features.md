<!-- translated from docs/features.md, sha256 f518afffe442 -->
# Recursos

O que cada aba faz, como o PlayGuard grava as configurações com segurança e o que o console conta como tempo de jogo. Novo no PlayGuard? Comece pelos [primeiros passos](getting-started.md). Volte ao [README](../../README.md).

<!-- github-only: the website shows each language's screenshots, in the page's theme -->

As capturas de tela mostram o tema escuro, o padrão do PlayGuard (em inglês).

| Hoje | Console |
|---|---|
| ![Hoje](../../images/screenshots/dashboard.png) | ![Console](../../images/screenshots/console.png) |
| **Tempo de jogo** | **Tempo de jogo › editando um dia** |
| ![Tempo de jogo](../../images/screenshots/play_timer.png) | ![Editando um dia](../../images/screenshots/per_day.png) |
| **Atividade** | **Um jogo** |
| ![Atividade](../../images/screenshots/activity.png) | ![Um jogo](../../images/screenshots/activity_game.png) |
| **Proteção › Restrições de idade** | **Tempo de jogo › Relógio de rede** |
| ![Restrições de idade](../../images/screenshots/restrictions.png) | ![Relógio de rede](../../images/screenshots/clock.png) |
| **Proteção** | **Preferências** |
| ![Proteção](../../images/screenshots/protection.png) | ![Preferências](../../images/screenshots/preferences.png) |

## Controles

| Botão | O que faz |
|---|---|
| ↑/↓ | Mover |
| Ⓐ | Confirmar |
| Ⓑ | Voltar ou cancelar (duas vezes na barra lateral para sair) |
| Ⓧ | Atualizar (nas abas que leem o console) |
| Ⓨ | Notificações, em qualquer aba |
| **−** | *Preferências*, em qualquer aba (no rodapé, são os primeiros a sair quando os botões da própria tela precisam do espaço) |
| **L** / **R** | A aba anterior ou seguinte no topo, da última de volta à primeira |
| **L3** | Grade ou lista, nas telas de jogos |
| **ZL**, **ZR** | Em *Todos os jogos*: o que aparece e em que ordem |
| **+** | Salva os limites por dia (e a semana editada em *Tempo de jogo*) |
| **ZL** | *Ajuda* sobre uma configuração com um **?** ao lado do nome |
| **ZR** | *Desfazer*, por alguns segundos depois que uma mudança é salva |

O app é organizado em abas, como as Configurações do console; cada uma tem sua seção abaixo.

- **O que falhou é dito em uma caixa de diálogo, o que deu certo em uma mensagem rápida.** Uma caixa de diálogo só diz o que vale para este console agora: que o jogo em andamento seria suspenso, só quando há um jogo aberto; que o app do celular poderia substituir uma mudança, só enquanto ele estiver vinculado e puder sincronizar.
- **O cabeçalho** mostra o estado do controle parental em um ícone ao lado do sino: um escudo enquanto está ativado, um cadeado aberto enquanto está desbloqueado temporariamente, um triângulo de aviso enquanto está desativado, um sinal de pausa enquanto é o PlayGuard que o suspende (o visual *Mosaico*, que não tem sino, diz em palavras). Um toque nele leva aonde isso é desfeito ou configurado. Um desbloqueio temporário não é uma notificação. Quando o app está somente leitura, a etiqueta do cabeçalho diz *Somente leitura*, e as ações que gravariam ficam em cinza e são recusadas, dizendo onde desativar; um toque nela leva à tela de firmware ou a *Desenvolvedor*. O rodapé mostra os botões que os abrem em qualquer aba: ⊖ para as *Preferências*, Ⓨ para as notificações (com a contagem).
- **No modo somente leitura**, as ações continuam no lugar, em cinza, e dizem por quê quando pressionadas.

## O visual: Cadran

O visual do PlayGuard se chama Cadran: uma barra de ícones para as abas, uma paleta azul-marinho ou branco frio (conforme o tema), cartões em vez de listas. O cabeçalho mostra o nome e a versão do app, e a barra de ícones nomeia a aba aberta. Cada aba abre no que mais importa (um anel, blocos, cartões, botões), com as outras configurações embaixo.

- **A etiqueta do cabeçalho** diz do que trata a aba (*Controle dos pais ativo*, *Temporizador ativo*…); enquanto o controle parental estiver desbloqueado, ela avisa isso em todas as abas, e um toque nela abre *Hoje › Reativar*; enquanto ele estiver pausado para você (veja [abaixo](#o-pin-pausa-o-controle-parental-enquanto-você-está-no-playguard)), ela diz *Controle dos pais em pausa*, com calma, e um toque nela explica o que é isso. O texto secundário nunca fica abaixo de 15 px, para ser lido do sofá em uma TV. O relógio do rodapé mostra as horas e os minutos (*16:00*).
- **As caixas de diálogo** são cartões com botões em forma de pílula, a confirmação em verde-azulado (em coral quando ela remove ou interrompe algo).
  - As escolhas abrem em um cartão acima das indicações dos botões, a atual sobre um verde-azulado suave com a marca de seleção. O contorno verde-azulado é só do foco, em todo lugar: um nível, uma conta, uma escolha em vigor mantém o fundo suave.
  - Uma caixa de diálogo longa vai esmaecendo na parte de baixo enquanto há mais conteúdo, e o aviso dela (um jogo prestes a ser suspenso) vem primeiro, em um cartão âmbar.
  - Uma falha tem como título o que falhou, o código de erro pequeno abaixo do motivo, e oferece *Enviar um relatório* quando ajuda.
  - As mensagens aparecem como cartões abaixo do cabeçalho, com uma marca de seleção verde-azulada para o que foi feito e uma marca âmbar para o que foi recusado.
- **As outras telas** ganham o mesmo visual: o editor por dia de um perfil mostra a semana como em *Tempo de jogo* (editada do mesmo jeito, com os preenchimentos rápidos em blocos); *Jogos instalados* e *Todos os jogos* colocam as linhas em cartões; *Perfis* e *Ajuda e diagnóstico* dão a cada linha seu ícone.
- **Tamanho do texto** (*Preferências*, ou **AA** no cabeçalho):
  - *Automático*, o padrão, aumenta todos os textos em 25 % enquanto o console está na base, na TV, e volta ao normal no modo portátil; *Maior* mantém o texto maior, *Muito grande* o deixa 50 % maior, *Normal* nunca.
  - Os nomes das abas da barra lateral também crescem, igualmente 25 %; o título, a etiqueta e a data do cabeçalho e as dicas de botões e o relógio do rodapé crescem um pouco menos (15 a 20 %), já que as linhas deles estão cheias. Um nome longo demais para o seu espaço em um idioma é desenhado um pouco menor, nunca menor que no tamanho normal, em vez de ser cortado. Os nomes dos níveis de restrição mantêm o tamanho, que já é grande.
  - A mudança é imediata, em todas as telas, sem reiniciar.
  - Os 25 % vêm de uma TV de 55" em 4K: o menor texto (15 px) tem então 14,6 mm de altura em maiúsculas, 20′ de arco a 2,5 m, onde a leitura é confortável (16′ no tamanho normal, o mínimo indispensável).
- **Efeitos visuais** (*Preferências › Aparência*): *Automático: completos na TV* mantém o halo de fundo e todos os movimentos do visual enquanto o console está na base: as telas e suas linhas subindo para o lugar, o anel se desenhando e deslizando até um novo valor, a pulsação do anel da tela da criança nos últimos minutos, as pequenas respostas a um toque nos botões. Na mão (modo portátil ou semiportátil, carregando ou não) deixa todos eles de fora, e colocar o console de volta na base traz os efeitos de volta. *Sempre completos*, o padrão, mantém os efeitos na mão também. *Menos movimento* deixa de fora todo movimento decorativo, na base também, e mantém o halo: para quem se cansa com movimento.
- **Barra lateral** (*Preferências*): *Automático: aberta ao escolher uma aba*, o padrão, mantém a barra lateral recolhida nos ícones enquanto uma aba está com o foco, para a aba ter o espaço; de volta à barra (Ⓑ ou ← a partir de uma aba, ou um toque em um ícone), ela se abre por cima da aba com os nomes, e se recolhe de novo assim que você entra em uma aba (→, Ⓐ ou um toque na aba). A aba mantém a largura nos dois casos: nada se mexe embaixo dela. *Sempre aberta* mantém os nomes ao lado dos ícones, como antes; *Só ícones* mantém só os ícones, com as abas mais largas. Recolhida, o selo âmbar de uma aba fica no canto do ícone dela.
- **Registros e relatórios** (*Ajuda e sobre*): *Abrir o registro do app* abre o registro como um terminal (o do agente ou o do app: horário, nível, módulo, texto; rolar, filtrar por nível, módulo ou busca, exportar). *Nível registrado* é Erro, Aviso, Info, Depuração ou Detalhado (Depuração e Detalhado só enquanto o modo de desenvolvedor está ativado): Erro e Aviso dizem o que falhou ou foi recusado, Info cada mudança feita em uma configuração, um perfil, um backup ou um forwarder, Depuração as decisões (quais jogos foram verificados, qual arquivo foi mantido ou posto de lado), Detalhado cada leitura e gravação; *Tamanho de um arquivo de registro* e *Arquivos anteriores mantidos* definem a rotação dos arquivos de registro do app e do agente. *Relatórios mantidos*, *Excluir relatórios após* e *Espaço para relatórios* definem quantos relatórios salvos, arquivos de falha, logs de sessão e links de relatórios enviados online são mantidos.
- **Ajuda sobre uma configuração:** um **?** ao lado do nome de uma configuração indica que há mais para ler. **ZL** (*Ajuda* no rodapé) ou um toque na marca abre a ajuda: o que a configuração faz, o que muda na prática, uma dica e o que é bom saber. Abri-la não muda nada; ZL, Ⓑ ou *OK* fecha. As configurações cujo nome já diz tudo não têm ajuda.
- **Desfazer:** depois que uma mudança é salva, **ZR** *Desfazer* fica no rodapé por alguns segundos: ele abre essa mudança no histórico de alterações, para restaurar o valor anterior. Um histórico de alterações vazio avisa isso em um cartão.

## Notificações — o que precisa de você, em qualquer aba

Um sino no cabeçalho, à esquerda da versão, reúne o que precisa do responsável; Ⓨ abre a lista em qualquer aba. O contador do sino conta todas as entradas da lista, a fazer ou para informação (*5* para duas coisas a fazer e três versões mais novas): âmbar enquanto houver uma a fazer, cinza quando há só informação. Marcar uma entrada como lida, ou ignorá-la, a tira da contagem. Os selos das abas contam só as entradas a fazer que pertencem a uma aba, então a soma deles pode ser menor que o número do sino: a lista diz isso na primeira linha (*7 notificações, 4 delas em abas*).

À esquerda do sino, o idioma (o código dele, *FR*, *EN*…) e o tema (um sol para claro, uma lua para escuro, um círculo meio preenchido quando segue o console), depois o tamanho do texto (**AA**, com o A grande em verde-azulado enquanto o texto estiver maior): um toque abre a mesma lista de *Preferências*, e **−** abre as *Preferências* em qualquer aba. Um novo tema ou uma nova paleta vale na hora em todas as telas, sem refazer nada; um novo idioma também, com cada tela refeita na mesma aba e o foco na mesma linha, chinês e sua própria fonte incluídos. A lista de temas termina com a paleta ([mais abaixo](#preferências)).

### A fazer

Cada um com um sinal de alerta âmbar, contado no sino em âmbar; fica até ser resolvido:

- ainda sem PIN, ou um PIN que qualquer pessoa tentaria primeiro (0000, 1234, 1212, 2580…: avaliado no console, nunca mostrado);
- um PIN no console enquanto o próprio PlayGuard abre sem ele (*Proteger o PlayGuard com o PIN* em *Nunca*);
- o controle parental desbloqueado temporariamente (*Reativar*);
- tempo extra de um dia anterior ainda a desfazer;
- o alarme "Tempo esgotado" desativado;
- mudanças feitas fora do PlayGuard;
- o console sem contar o tempo de jogo;
- um relógio de rede impreciso.

### Para informação

Cada um com um "i", contado no sino; pode ser marcado como lido:

- um limite ainda reduzido por *Encerrar o jogo por hoje* em um dia anterior (*Restaurar*);
- uma nova versão instalada (*Novidades*; depois de uma atualização no próprio app, a compilação anterior guardada), ou uma versão mais nova do PlayGuard;
- um relatório enviado online (*Mostrar o link*), ou o PlayGuard fechado inesperadamente da última vez (*Enviar um relatório*);
- o tempo de jogo da semana (a cada 7 dias até ser lido; com a comparação, por dia, com a semana anterior), e um limite ultrapassado em dois ou mais dos últimos 7 dias enquanto o console só avisa;
- um backup das configurações a fazer (nenhum ainda, ou nenhum há 30 dias);
- todos os jogos bloqueados há uma semana;
- uma nova conta de usuário;
- o app do celular vinculado;
- o relógio de rede encontrado fora do horário na abertura.

### Console

As entradas sobre o console, e não sobre o controle parental, vêm por último, em uma linha que Ⓐ abre (aberta de cara quando não há mais nada). Elas são contadas no sino como as outras (o selo da aba Console conta só as a fazer):

- jogos instalados que não conseguem iniciar (*Verificar os jogos instalados*), patches de jogos que precisam de atenção;
- o cartão SD quase cheio (menos de 500 MB);
- um dos arquivos do próprio PlayGuard que não pôde ser posto de lado ou gravado no cartão SD;
- um componente com algo a fazer: um agente ou um módulo de recuperação mais novo a instalar, ou o console a reiniciar para o módulo de recuperação, até ele ser reiniciado (*Abrir* o mostra em *Conexões › Componentes*);
- uma compilação que não terminou de abrir e da qual o PlayGuard voltou (*Enviar um relatório*).

As para informação: uma volta para a compilação anterior, um firmware não testado com esta versão, um Atmosphère, hekate ou firmware mais novo (lido das verificações do agente quando ele as faz (ativadas por padrão, *Conexões › Componentes*), senão verificado pelo PlayGuard em segundo plano na abertura quando a última verificação tem mais de um dia; a entrada do firmware diz para esperar até o Atmosphère oferecer suporte), uma versão mais nova da integração do Home Assistant (depois que ela informou qual versão o Home Assistant tem: *Novidades* mostra o que mudou desde então e o QR code que a abre no Marketplace), o número de série não mascarado no emuMMC, o controle parental próprio do outro sistema, um dos arquivos do próprio PlayGuard encontrado danificado e posto de lado (uma mensagem rápida na abertura aponta para ele). Também aqui: o agente Boréale que sumiu do cartão SD sem ter sido removido pelo PlayGuard (extrair os arquivos do Atmosphère de novo pode apagá-lo), com o último dia em que foi visto; Ⓐ abre a aba *Conexões* para instalá-lo novamente. Se outro homebrew ou você o removeu de propósito, marque a entrada como lida.

### Os outros homebrews Boréale

Abaixo das entradas do próprio PlayGuard, cada outro homebrew Boréale instalado no console que tem algo a dizer ganha uma seção com o nome dele: o que está baixando, o que falhou, o que espera por você lá (a fazer ou com falha em âmbar). Ⓐ em um item abre esse homebrew na tela indicada depois que o PlayGuard fecha; quando o PlayGuard não foi aberto pelo menu homebrew, uma mensagem diz para abri-lo de lá. Nada do outro homebrew roda no PlayGuard. O que está a fazer ou falhou lá é contado no sino junto com o do PlayGuard, lido de novo a cada minuto enquanto a tela principal está aberta; *Preferências › Notificações › As notificações dos outros homebrews Boréale* desativa as seções e a contagem delas. Em troca, as entradas do próprio PlayGuard aparecem nos sinos deles, e abrir uma delas lá inicia o PlayGuard na aba onde ela é resolvida. Uma vez por dia, a verificação da atualização do próprio PlayGuard também procura uma versão mais nova de cada outro homebrew Boréale instalado, e guarda a resposta em `config/boreale/updates.conf`: um homebrew com uma versão mais nova ganha uma linha própria nessa lista (*Pulka 1.4 está disponível*), e Ⓐ nela abre *Ajuda e sobre*. Os homebrews leem esse arquivo em vez de cada um consultar a rede; uma verificação que não consegue alcançar a rede mantém a última resposta.

### Como as entradas se comportam

- Cada seção lista suas entradas em uma ordem fixa, seja qual for a verificação que terminou primeiro.
- **Na barra lateral**, um selo âmbar ao lado do nome de uma aba conta as entradas a fazer dela, onde elas são resolvidas: a aba Proteção (sem PIN, um PIN fraco, o PlayGuard sem o PIN, desbloqueado temporariamente), Tempo de jogo (o alarme desativado, o console sem contar, o relógio de rede), *Hoje* (mudanças feitas fora do PlayGuard, tempo extra a desfazer), o Console (as entradas acima). As entradas ignoradas e as para informação não são contadas.
- Na aba, o mesmo selo fica na linha onde cada uma é resolvida (*Relógio de rede*, *Jogos instalados*, *Armazenamento*, *Patches de jogos*; *PIN ›* (em Proteção: abre *Definir ou alterar o PIN*, *Proteger o PlayGuard com o PIN*); *Avançado* do Tempo de jogo para o alarme), e a aba abre na primeira delas. Uma linha sem valor próprio diz antes, em âmbar, para que serve o selo (*Fácil de adivinhar*, *Não está preciso*).
- **Ⓐ** em uma entrada aplica a solução (*Ativar*, *Acertar*, *Atualizar*…) ou abre a aba onde ela é feita. Uma entrada some sozinha quando o que ela diz é resolvido.
- **Ⓧ** marca uma entrada para informação como lida; **Ⓨ** marca todas. Uma entrada marcada como lida continua lida na próxima abertura, até o texto dela mudar.
- **Ignorar:** algumas entradas a fazer podem ser ignoradas com Ⓧ, depois de uma confirmação e do PIN: um PIN que qualquer pessoa tentaria primeiro, o PlayGuard abrindo sem o PIN, o alarme "Tempo esgotado" desativado, o cartão SD quase cheio (nunca a falta de PIN, o controle desbloqueado, o relógio, o temporizador sem contar ou os arquivos do próprio PlayGuard). Uma entrada ignorada deixa de ser contada e aparece por último em *Ignorados*, onde Ⓐ volta a contá-la. Ela volta sozinha 30 dias depois (a menos que *Contar de novo os avisos ignorados após 30 dias* esteja desativado), quando o que ela diz é resolvido e depois acontece de novo, ou, para o PIN, com um novo PIN de outro tamanho.
- **Mensagens recentes**, no fim da lista: as últimas dez mensagens que o PlayGuard mostrou por um momento desde que foi aberto, cada uma com seu horário; Ⓐ mostra uma delas de novo. Elas nunca são contadas, e a lista volta a ficar vazia na próxima abertura.
- *Preferências › Notificações* desativa três tipos: versões do Atmosphère, do hekate e do firmware; o tempo de jogo da semana; avisos (backups, segundo sistema do console, jogos bloqueados).
- O estado por trás disso é lido quando o PlayGuard abre, a cada minuto na tela principal e a cada 5 s enquanto *Hoje* está na tela.

## Hoje — o dia em um relance

*[Experimente no simulador ›](https://guard.boreale.dev/simulator/?utm_source=github&utm_medium=docs)*

### O anel e a linha

**O tempo restante** em um anel: um dia sem jogo mostra *Sem jogar*, não *0 min*; o tempo extra dado hoje aparece como um segmento mais claro no final, e o anel desliza até cada novo valor.

Abaixo dele, o que vai interromper o jogo primeiro:

- antes do fim do tempo ou do alarme de hora de dormir, o resto do dia como uma linha, com o momento atual à esquerda, cada um deles uma marca com o horário (*16:40 tempo esgotado*, *21:00 hora de dormir*), em verde-azulado até o primeiro, em âmbar nos últimos 15 minutos dele;
- senão, em palavras: o alarme de hora de dormir depois que o tempo do dia se esgota, quando o jogo volta a ser permitido; enquanto o controle parental estiver desbloqueado, o limite de hoje em pausa e por quê.

### As ações

- **Tempo extra**, os valores em uma fileira (+15 min, +30 min, +1 h), cada um a um toque, depois **…** para qualquer outro (uma duração, outro dia): um valor selecionado move na linha o fim do tempo (*com mais 15 min*), ou avisa na marca do alarme de hora de dormir que ele continua vindo primeiro; o primeiro se destaca em verde-azulado quando restam 15 min ou menos, ou nada. O tempo extra de um dia anterior que nunca foi desfeito é desfeito pelo próximo tempo extra ou *Encerrar o jogo por hoje*, na mesma gravação, para não continuar aumentado.
- **Terminar por hoje**, **Mostrar à criança**.
- **Limite de hoje…**: o limite de hoje escolhido ali mesmo, gravado depois de uma confirmação.
- **O perfil em vigor**, pelo nome, depois que um perfil é salvo (*Perfis…* quando nenhum corresponde): Ⓐ lista os perfis, com o que está em vigor marcado, para aplicar outro depois de uma confirmação (os dias que mudam), ou *Gerenciar os perfis…*.
- Enquanto o controle parental estiver desbloqueado, **Reativar** vem primeiro, ocupando a largura toda da linha, e *Tempo extra* sai de cena.
- Sem limite em nenhum dia, **Definir os limites da semana** abre a semana em *Tempo de jogo*.

### Os cartões e as etiquetas

- O **alarme de hora de dormir** (quando o jogo volta a ser permitido, ou daqui a quanto tempo ele toca quando o console não informa; desativado, *Desativado* em letras grandes e Ⓐ *Definir*), o **controle parental** e o **relógio de rede**, em cartões.
- O estado do console em **etiquetas**:
  - uma diz se o redirecionamento DNS do Atmosphère bloqueia os servidores da Nintendo, e Ⓐ nela diz quais e o que isso muda: sem sincronização para o app do celular, um relógio de rede que não se ajusta mais sozinho;
  - outra, quando aberto como aplicativo, que o tempo passado no PlayGuard conta: como esse jogo quando aberto por cima de um jogo (*Aberto a partir de um jogo*), com o nome do ícone quando iniciado por um forwarder no menu HOME (*Aberto pelo ícone no HOME*), com Ⓐ explicando como;
  - um jogo deixado aberto no menu HOME aparece como uma etiqueta âmbar (*continua contando*, com Ⓐ explicando por quê), quando a etiqueta sobre o tempo do próprio PlayGuard ainda não diz isso;
  - nenhuma das duas enquanto o controle parental estiver pausado para você: o tempo passado aqui não é o da criança.
- As etiquetas mostram primeiro o que precisa do responsável (âmbar, com um triângulo), depois o que está ativado (verde-azulado, com uma marca de seleção), depois o resto (cinza, com um ponto): a forma diz isso tanto quanto a cor.
- O que está bem e o que é só informado se juntam em uma única etiqueta depois das que precisam do responsável (*✓ 3 verificações ok*); Ⓐ nela mostra esses itens, enquanto a aba estiver aberta.
- Abaixo das etiquetas, o tempo extra ainda a desfazer (Ⓐ o desfaz) e o alarme "Tempo esgotado" enquanto estiver desativado (Ⓐ o reativa).

### O visual para começar

Na primeira vez, o PlayGuard pergunta qual visual usar: *Horizonte* (já escolhido), *Boréale* ou *Mosaico*, cada um com uma imagem da tela principal dele, no tema em uso. Ⓐ escolhe o que está com o foco e depois *Primeiros passos* se abre; Ⓑ deixa a escolha para depois, com Horizonte. O visual nativo do Switch continua em *Preferências › Aparência*, com os outros três.

Depois de uma atualização a partir de uma versão que não perguntava (1.4.0 ou anterior), a mesma tela aparece uma vez, depois de *Novidades*: o visual em uso está marcado, *Horizonte* aparece como novo, e Ⓑ mantém o visual e as cores como estavam. Quando várias dessas telas aparecem em sequência, uma linha no topo mostra os passos e em qual você está.

### Primeiros passos

Até o PIN e os limites da semana serem definidos, um cartão acima dos cartões lista as três etapas (o PIN, um limite diário, o relógio de rede), cada uma marcada em verde-azulado quando concluída ou circulada em âmbar, com quantas estão concluídas (*1 de 3*); Ⓐ em uma delas a faz ali mesmo.

### O console está contando?

O tempo do próprio PlayGuard conta enquanto ele roda como aplicativo; então, com um limite hoje, o tempo restante deve diminuir enquanto ele está aberto. Quando ele não muda por cerca de 90 s na tela (temporizador ativado, um limite hoje, sem desbloqueio nem pausa para você, não aberto pelo álbum), uma linha âmbar abaixo do tempo jogado diz *O console não está contando o tempo de jogo agora*, com as causas prováveis:

- o relógio foi atrasado (volta a contar mais tarde);
- o relógio de rede nunca foi ajustado (*Tempo de jogo › Relógio de rede*);
- um limite acabou de ser gravado (abra um jogo por um minuto e depois confira).

Ela some assim que o tempo restante volta a mudar. O Tempo de jogo também avisa.

### Mudanças fora do PlayGuard

O tempo de jogo de hoje recomeçando no mesmo dia (uma mudança de relógio faz isso), o relógio do console movido em mais de 5 minutos, limites diferentes dos que o PlayGuard viu por último (o app do celular, outra ferramenta): um cartão âmbar acima do anel até ser dispensado (Ⓐ) ou até o dia seguinte, e uma entrada no histórico de alterações. O PlayGuard não roda em segundo plano: ele só vê o que mudou enquanto estava aberto, ou desde a última vez que esteve, quando lê o console de novo.

### As configurações mudaram de lugar

As configurações do PlayGuard estão em sete seções, as mesmas em todos os visuais: Tempo de jogo, Proteção, Console, Conexões, Backups, Preferências, Ajuda e sobre. *Boréale* e *Nativo* têm essas seções na barra lateral, abaixo de *Hoje* e *Atividade*; *Mosaico*, em blocos; *Horizonte*, no painel de **＋**, cada uma com algumas palavras sobre o que contém.

Depois de uma atualização a partir de uma versão em que elas ficavam em outro lugar, uma tela diz uma única vez para onde foram, depois de *Novidades* e da escolha do visual: só aparece o que mudou de lugar desde a versão que você tinha, sob o nome da seção. Uma primeira instalação nunca mostra essa tela. A aba em que o PlayGuard abre, as abas ocultas da barra lateral e os atalhos se adaptam sozinhos.

### No limite

O console mostra "Tempo esgotado" e depois suspende o jogo (sem "continuar") ou só avisa: *Quando o tempo acabar* mostra qual e permite mudar, depois que um limite ou uma hora de dormir é definido ([detalhes, em inglês](../parental-controls.md#when-the-time-runs-out)).

### Tempo extra e encerrar o jogo por hoje

- **Tempo extra hoje**: +15 min, +30 min, +1 h por padrão.
- **Encerrar o jogo por hoje**: limite 0 só para hoje, *agora* ou *daqui a 5 minutos* quando o tempo jogado é conhecido (o limite passa a ser o tempo jogado + 5 min, tempo para salvar). No bloqueio, o "Tempo esgotado" do console aparece, e o progresso não salvo pode ser perdido — a confirmação avisa.
- **No dia seguinte** — na abertura, ou à meia-noite se o app estiver aberto — o PlayGuard volta ao limite de sempre:
  - depois de tempo extra, sozinho, sem perguntar e sem PIN (ele só reduz o limite, como reativar o controle parental), desbloqueando por um instante se o temporizador estiver contando e bloqueando de novo na hora. Ele espera enquanto não pode gravar (modo somente leitura, um firmware sem suporte, *Bloquear todos os jogos* ativado) e, uma semana depois no mesmo dia, enquanto o limite menor pararia o jogo em andamento (aí, no dia seguinte). Para ter mais tempo em um dia, mude o limite desse dia;
  - depois de *Encerrar o jogo por hoje*, ele pergunta se mantém 0 ou volta ao limite (com o PIN, como qualquer mudança que aumenta um limite), ou volta ao limite como qualquer mudança (*Tempo de jogo › Tempo extra › Voltar ao limite após "Encerrar o jogo por hoje"*); voltar para "sem limite" sempre é perguntado.
- **Tempo extra em outro dia** (*Tempo extra › Outro dia…*, no fim da lista): amanhã ou um dos cinco dias seguintes, cada um listado com seu limite, e depois o valor. O limite desse dia é aumentado na hora, só para essa data, e restaurado sozinho (ele só reduz o limite) na próxima vez que o PlayGuard for aberto depois que o dia terminar — não em um console em que o PlayGuard não é aberto, onde o mesmo dia da semana seguinte também fica com ele. Um de cada vez: a lista então oferece removê-lo (com o limite restaurado na hora). Uma mudança no limite desse dia nesse meio-tempo (a semana, um perfil…) prevalece: nada é restaurado.
- **A tela “tempo esgotado” do console**, com uma hora de dormir definida: depois de uma mudança que devolve tempo, o console mantém essa tela. O PlayGuard a fecha desligando a hora de dormir de hoje por 5 segundos e definindo-a de novo, depois que o controle parental é bloqueado outra vez (não durante essas horas). Ela é anotada antes no cartão SD, então volta mesmo que o PlayGuard seja fechado nesse meio-tempo.

### A tela da criança

*Mostrar à criança* em *Hoje*, para entregar o console:

- só o tempo restante (enquanto o controle parental estiver desbloqueado, o limite de hoje, em pausa), quando o jogo termina (*Termina por volta das 16:40*; quando o alarme de hora de dormir vem antes, o anel faz a contagem regressiva até ele, *45 min antes de dormir*, como na última hora de um dia sem limite), a hora de dormir e o que acontece quando o tempo acaba;
- feita para ser lida do outro lado da sala, na TV; o texto dela mantém o tamanho seja qual for o tamanho do texto (só o título e o rodapé o seguem, como em todas as telas);
- nos últimos 5 minutos (de jogo ou antes da hora de dormir), o fim fica âmbar e o anel pulsa devagar; a hora de dormir fica âmbar nos últimos 30;
- Ⓐ e Ⓨ, os botões do responsável, aparecem em tamanho pequeno no canto superior direito, para que o rodapé mostre só o da criança;
- Ⓐ abre o PlayGuard, nas telas do responsável, com o PIN; Ⓨ dá tempo extra dali mesmo, depois do PIN (os valores de *Tempo extra*, sem sair da tela da criança); Ⓑ sai do PlayGuard, sem perguntar nada;
- Ⓧ *Pedir mais tempo*, o botão da criança: ela escolhe um dos valores de *Tempo extra* e o responsável recebe o pedido no Home Assistant, para aceitar ou recusar de qualquer lugar. Antes é preciso ativar *Pedidos de tempo* (desativado por padrão) com o PIN (*Home Assistant › Ordens recebidas*): até lá o botão só explica isso e não envia nada. A tela mostra como está o pedido (aguardando, aceito, recusado, sem resposta). Um pedido por vez, só em um dia com limite; ele expira após 30 minutos ou à meia-noite, e depois de uma recusa ou expiração é preciso esperar 5 minutos para pedir de novo.
- enquanto o controle parental ainda estiver desbloqueado temporariamente (*Desbloquear temporariamente*), a tela abre oferecendo reativá-lo quando o PlayGuard fechar (*Reativar ao sair*) ou deixá-lo desbloqueado: a pergunta aparece quando a tela da criança surge, não quando a criança sai;
- com *Preferências › Na inicialização › Iniciar na tela da criança*, o PlayGuard abre nela, no lugar da tela de bloqueio de *Para abrir o PlayGuard* (o PIN é pedido por Ⓐ e Ⓨ): as verificações da abertura e as telas delas (uma versão nova, o firmware, os primeiros passos) esperam o responsável entrar.

Com o texto maior, *Hoje* continua cabendo em uma só tela: a linha acima do título só mostra o dia e o limite dele (*QUINTA-FEIRA · 2 h*), e os botões e os cartões ficam um pouco mais apertados. A tela se atualiza a cada 5 s (Ⓧ atualiza agora).

## Atividade — quem jogou o quê, e por quanto tempo

*[Experimente no simulador ›](https://guard.boreale.dev/simulator/?tab=activity&utm_source=github&utm_medium=docs)*

Tempo por jogo **hoje**, nos **últimos 7 dias** e **desde sempre**, do próprio registro de atividade do console — para todas as contas ou **uma conta de usuário** (as contas em botões no topo, quando o console tem várias). O PlayGuard abre na última conta mostrada, ou na definida em *Conta exibida primeiro* (todas as contas, ou uma; no fim da aba, com *Todos os jogos*).

### No topo

- As contas em botões, o período e *Exportar*.
- Hoje, os últimos 7 dias e desde sempre em números. Abaixo dos últimos 7 dias, a comparação, por dia, com os 7 anteriores: ▲ *20 min a mais por dia que na semana anterior* em âmbar, ▼ menos em verde-azulado, *como na semana anterior* com até 5 minutos de diferença.
- Os quatro jogos mais jogados em cartões (Ⓐ abre um); nos últimos 7 dias, aquele cujo tempo mais aumentou em relação à semana anterior diz quanto, a partir de meia hora (▲ *2 h a mais que na semana anterior*).
- Nada jogado no período: um cartão avisa, com *Ver desde sempre* quando há algo para ver.

Abaixo, duas linhas abrem cada uma a sua própria tela: *Resumo* e *Horas de jogo, últimos 7 dias*.

### Gráficos e resumo

- **Um gráfico dos últimos sete dias** (hoje à direita, uma legenda embaixo), com o limite desta semana para cada dia como uma linha e o tempo acima dele em âmbar, marcado com !; os totais de hoje, da semana e de sempre.
- **Um resumo** do período escolhido (hoje, os últimos 7 dias, os **últimos 30 dias** ou desde sempre), para a conta mostrada: média por dia, o jogo mais jogado, os dias jogados e o mais movimentado (últimos 7 dias), a sessão média (desde sempre).
- **Horas de jogo, últimos 7 dias**: um quadrado para cada hora de cada dia, a partir do dia em que a semana começa (*Preferências › Idioma e calendário*; segunda-feira por padrão na maior parte da Europa), mais forte quanto mais se jogou (todos os jogos, a conta mostrada); depois as sessões (jogar com pausas de menos de 5 minutos conta como uma única sessão, mesmo trocando de jogo) e a duração média delas, a mais longa e o dia dela, as duas horas seguidas mais jogadas, e o tempo jogado entre 21:00 e 06:00.

### Todos os jogos e a página de um jogo

- **Todos os jogos**, em uma tela própria: cada jogo jogado no período, os mais jogados primeiro, como **grade de capas** ou **lista** (L3 alterna, e a escolha é mantida), com os números do jogo selecionado sempre no topo: ícone e nome, o tempo de jogo no período, desde sempre, as inicializações e a última vez que foi jogado. Ⓧ escolhe o período (a aba Atividade acompanha). Uma linha abaixo deles abre *Console › Jogos instalados*. **ZL** mostra tudo, só os jogos ou só os homebrews, cada um com o seu número; **ZR** ordena por tempo jogado, última partida ou nome (um título sem nome fica no fim). A tela diz as duas coisas, com *Padrão* quando uma mudou; ela sempre abre com tudo, na ordem escolhida em *Preferências*.
- Os ícones são lidos em torno do jogo selecionado (não no modo applet, para poupar memória); um controle cinza fica no lugar até o ícone chegar, e para um jogo que não tem ícone.
- Uma biblioteca grande mostra os primeiros 50 jogos, depois *Mostrar todos os jogos* (no máximo 100 jogos no modo applet); a exportação sempre contém todos. O PlayGuard lê no máximo 256 jogos (os desta semana primeiro): além disso, a aba Atividade, Todos os jogos e a exportação (menos o CSV) avisam que alguns estão faltando, e o total desde sempre os deixa de fora.
- **Ⓐ em um jogo:** a última e a primeira vez que foi jogado, inicializações e classificação indicativa, os números de hoje, dos últimos sete dias e de todo o período, os sete dias em barras. Depois, uma linha para cada coisa: *Sessões*, *Mês a mês* e *Por conta de usuário* (as listas, cada uma em sua tela), *Nome e imagem*; um homebrew tem *Jogado por* primeiro. Os jogos excluídos mantêm os números de sempre, mesmo um excluído antes de o PlayGuard ser instalado, desde que o registro de jogo do console ainda o mencione, e o nome, depois que o PlayGuard o viu (senão, *Jogo excluído* e o ID do título). Os programas do próprio console (o menu HOME, o Álbum, o Nintendo eShop…) nunca contam como jogos: se o ID do título de um deles aparecer, ele é chamado pelo nome em vez de aparecer como um jogo desconhecido, e um applet que um firmware mais novo acrescenta e o PlayGuard ainda não conhece aparece como *Applet do sistema* com o ID do título.
- **Sessões** (Ⓐ em um jogo, depois *Sessões*): quando ele foi jogado, sessão por sessão. O número de sessões e a duração média, a mais longa, o tempo por dia da semana em barras e depois as últimas 50, cada uma com o dia, os horários de início e de fim, a duração e a conta que jogou. Nos números de uma conta aparecem só as sessões dela, sem o nome de mais ninguém; um homebrew atribuído a uma conta conta como jogo dela. Pausas de menos de 5 minutos continuam na sessão, a menos que outra conta assuma. Tudo é lido do registro de jogo do console quando a tela abre, com uma porcentagem mostrando o andamento: com o tempo, o console apaga as entradas mais antigas, então a tela diz quando o registro começa, e as importações e os dias mais antigos não têm sessões.
- **Mudar o nome** (Ⓐ em um jogo e depois *Nome e imagem › Mudar o nome*): um nome à sua escolha para um jogo ou um homebrew, por exemplo um excluído que ficou sem nome. A Atividade, os jogos instalados, o sino e as exportações do que essas telas mostram usam esse nome (as exportações mantêm o ID do título ao lado). *Restaurar o nome original*, que mostra esse nome, volta a ele com um toque. O PIN é pedido como para qualquer mudança. Nada é gravado no console: o menu HOME, os forwarders, o histórico de mudanças, o registro por dia e o *Home Assistant* mantêm o nome original. Um homebrew mantém o nome escolhido quando o forwarder dele é refeito, e dois homebrews com o mesmo nome escolhido aparecem em uma só linha.
- **Mudar a imagem** (Ⓐ em um jogo e depois *Nome e imagem › Mudar a imagem*): uma imagem à sua escolha no lugar do ícone de um jogo ou um homebrew, por exemplo um excluído que ficou sem ícone. Coloque arquivos JPEG ou PNG (no máximo 8 MB, 4096 pixels por lado e 8 megapixels) em `config/boreale/playguard/icons` no cartão SD, ou escolha uma captura do álbum; os arquivos com o nome do jogo ou o ID do título dele aparecem primeiro. L e R movem o quadrado mantido ao longo de uma imagem que não é quadrada. A Atividade, os jogos instalados e as verificações deles usam essa imagem. O PlayGuard guarda uma cópia pequena (256 × 256): uma imagem grande não deixa nenhuma lista lenta e o arquivo pode ser excluído; se a cópia faltar ou estiver danificada, o ícone original volta sozinho. *Restaurar o ícone original* volta a ele com um toque. O PIN é pedido como para qualquer mudança. Nada é gravado no console: o menu HOME, os forwarders e o *Home Assistant* mantêm o ícone original. Um homebrew mantém a imagem quando o forwarder dele é refeito. Ausente do modo applet, que não mostra ícones.
- **Os homebrews** (um forwarder do menu HOME: o do próprio PlayGuard, os que ele criou, os que outro app criou) contam na Atividade como os jogos, já que o temporizador de jogo do console conta o tempo deles: cada um com o nome do seu homebrew, *PlayGuard* para o dele, o último nome que o PlayGuard viu para um excluído depois, senão *Homebrew* e o ID do título. A conexão com o Home Assistant só publica os jogos pelo nome; o tempo dos homebrews vai para lá como um total único. O console não abre nenhuma conta em um forwarder, por isso esse tempo está em *Todas as contas*, mas nos números de ninguém. Em um console com várias contas, *Atividade › Quem joga os homebrews* (ou *Jogado por* na tela do homebrew) atribui cada homebrew à conta que o joga: todo o tempo dele, passado e futuro, passa a contar na Atividade dessa conta. Dois forwarders com o mesmo nome (um criado de novo, ou por outro app) aparecem em uma só linha. Isso só muda o que a Atividade mostra: os limites, o limite semanal, os dados do console e o registro diário ficam como estão. O Home Assistant segue essa escolha e também mostra o tempo do homebrew nessa conta, hoje e nesta semana. Uma conta excluída do console não tem mais nenhum homebrew. Você também pode escolher ao criar um forwarder em *Proteção › Homebrews protegidos* (*Quem joga …?*, perguntado depois do nome) ou na ficha dele; um homebrew com um nome já atribuído não é perguntado de novo. *Escolher um usuário ao iniciar* dispensa a escolha aqui: o console registra quem jogou. Ao ativá-lo, a atribuição é retirada, para que nenhum tempo conte duas vezes.

### Contas

- O tempo de um jogo que nenhuma conta de usuário tem (alguns jogos nunca pedem uma, ou a conta foi excluída depois) aparece como *Sem conta*, a partir de um minuto.
- Uma conta de usuário que o PlayGuard nunca viu antes é marcada em âmbar na aba por 30 dias (*Conta nova desde …*: criar uma conta nova é um jeito conhecido de recomeçar do zero) e registrada no histórico de alterações; as contas que existem quando o PlayGuard as lista pela primeira vez não são marcadas.

### Exportação

- **Exportação para o cartão SD** (*Exportar*) em CSV, JSON, XLSX (Excel) ou PDF, uma coluna por dia, e depois os últimos 7 dias, os últimos 30 dias e desde sempre.
- **O registro diário** (*Exportar › O registro diário*): todos os dias que o PlayGuard guardou, uma linha por dia, jogo e conta, nos mesmos quatro formatos. O PlayGuard acrescenta os seis dias completos anteriores a hoje ao próprio histórico (no cartão SD, um arquivo por ano e sistema) cada vez que lê os dados de jogo. Ele também lê todo o registro de jogo do console uma primeira vez, e depois uma vez por semana, e acrescenta os dias mais antigos que faltam no histórico, também para cada conta: um dia em que o app não foi aberto não se perde, enquanto o console ainda o tiver (com o tempo, ele apaga as entradas mais antigas). CSV e JSON seguem o [formato `activity-daily`](../config.md#activity-daily-the-play-time-history-to-exchange), legível por uma planilha ou outra ferramenta.
- **Importação** (*Importar*, à esquerda de *Exportar*): lê um arquivo dia a dia, um JSON ou um CSV no [formato `activity-daily`](../config.md#activity-daily-the-play-time-history-to-exchange), de `sd:/config/boreale/playguard/import/` (uma planilha de outro console, uma exportação anterior, um script), ou o histórico do outro sistema (*Do outro sistema*, em um console com sysMMC e emuMMC). Uma prévia diz quantas linhas foram lidas, o período e os jogos que cobrem, quantas são novas, quantos dias já têm dados e quais linhas são puladas e por quê; nada é gravado até você confirmar. As leituras do próprio console sempre prevalecem sobre um arquivo; entre duas importações, a primeira fica. Uma importação é um lote: *Importações feitas* os lista, e cada um é retirado de uma vez. Os dias importados alimentam o arquivo de histórico e a exportação dele; nunca mudam um limite.
- **Este ano** e **Todo o histórico** (na lista de períodos, com *Últimos 30 dias*): os mesmos cartões, resumo e *Todos os jogos* sobre o histórico datado que o PlayGuard guarda no cartão SD (os dias completos do console, lidos cada vez que o app abre, e o que você importou), mais o jogo de hoje. Ele volta até onde ia o registro do console quando o PlayGuard o leu pela primeira vez. A tela de um jogo lista os últimos doze meses dele. *Desde sempre* continua sendo o total do próprio console mais o que as importações acrescentaram, com a parte importada dita à parte (*incluindo 3 h importadas*): uma importação que cobre dias que o console já contou no total conta duas vezes, então importe o que o console nunca viu. Uma importação sem conta aparece só em *Todas as contas*. Nenhum dos dois períodos é exportado nem enviado ao Home Assistant.
- Abre na hora com os últimos números lidos (guardados no cartão SD entre uma execução e outra), atualizados em segundo plano quando têm mais de um minuto; Ⓧ os lê de novo agora, com um indicador de carregamento.
- Os tempos são aproximados se o relógio do console foi alterado.

### A atividade dos consoles vinculados

Com [consoles vinculados](#consoles-vinculados), ao lado das contas aparece uma etiqueta **Este console**. Ela oferece *Este console*, *Todos os consoles vinculados*, um console ou uma pessoa (as contas associadas em *Quem joga*). Um console sozinho não mostra nada disso.

- Os números, as barras da semana, *Por console*, *Quem jogou* e os jogos são os do grupo inteiro no período escolhido. Cada número diz que parte vem de cada console; um jogo jogado em dois consoles é uma linha só.
- Nada é contado duas vezes: o dia de um console vem só dele, e o tempo importado de um arquivo não entra nos números do grupo.
- Um console ausente é indicado em âmbar com a data das últimas notícias: o que ele jogou até ali conta. Os dias que um console nunca enviou são dados como faltando, não como não jogados.
- Ⓐ em um console mostra só esse; de novo, todos. Ⓐ em um jogo jogado em vários consoles diz quanto em cada um.
- Em um dia lido do broker, os jogos não são separados por pessoa: os totais estão completos e a tela informa isso.

Quanto do histórico dos outros consoles é guardado se escolhe em [Consoles vinculados](#consoles-vinculados) (*Tempo de jogo dos outros consoles*).

## Tempo de jogo — a semana é o editor

*[Experimente no simulador ›](https://guard.boreale.dev/simulator/?tab=play_timer&utm_source=github&utm_medium=docs)*

### Editar a semana

Ⓐ em um dia o edita:

| Botão | Na edição |
|---|---|
| ↑/↓ | Muda o limite em 15 min, de hora em hora quando mantidos pressionados |
| ←/→ | Passa para o dia seguinte |
| Ⓛ | Copia o limite para segunda a sexta |
| Ⓡ | Copia o limite para o fim de semana |
| Ⓨ | Sem limite |
| Ⓧ | Uma duração exata (*Inserir uma duração…*: ↑/↓ de 15 em 15 min, de hora em hora quando mantidos pressionados, Ⓛ/Ⓡ de 5 em 5 min, com OK selecionado) |
| Ⓐ ou Ⓑ | Encerra a edição (Ⓐ diz qual dia: *Concluir segunda-feira*; nada é salvo ainda) |

- Pelo toque, um dia tocado entra em edição, e depois um toque na parte de cima ou de baixo dele muda o limite em 15 min.
- As mudanças são salvas juntas, com **+** ou *Salvar*, como no editor por dia (a confirmação lista os dias alterados, antes → depois); *Descartar* desfaz as mudanças. As mudanças continuam lá quando você vai para outra tela, inclusive o editor por dia; ao sair do PlayGuard com mudanças pendentes, ele pergunta se quer salvá-las.
- Dentro da barra de cada dia, o tempo jogado na última ocorrência dele (incluindo hoje, todas as contas). Acima do limite, a barra fica cheia e o topo em coral, na mesma proporção que o tempo acima do limite tem no tempo jogado; uma legenda abaixo da semana avisa (*limite ultrapassado*), e o limite também fica em coral. Os dias depois de hoje mostram o jogo da semana passada, mais apagados (selecionado: *Sexta-feira anterior: 2 h 10 jogado de 2 h*).
- Um dia alterado e ainda não salvo tem o limite em âmbar e a barra contornada em âmbar; abaixo da semana, os números do dia selecionado (*Quinta-feira: 1 h 20 jogado de 2 h*).
- Acima da semana, em âmbar, um limite atingido e o que o console faz nesse caso, ou o console sem contar o tempo de jogo.
- `0` minuto significa *sem jogar nesse dia*; *Remover o limite de tempo de jogo* desativa o temporizador.

### As regras, uma linha para cada

Cada linha diz o que está definido e abre sua própria tela curta; o que não tem efeito agora não é mostrado. Com uma barra lateral (*Boréale*, *Nativo*), a semana vem primeiro, acima das linhas; os outros visuais a têm em *Limites por dia*, e *Horizonte* também em suas *Regras*.

- **Limites por dia ›** a semana, editada como acima, com os atalhos de preenchimento: *Mesmo limite todos os dias*, *Segunda a sexta…*, *Fim de semana…* (uma lista rápida ou uma duração exata, *Inserir uma duração…*), e os **perfis**. Nada é gravado antes de *Salvar*. Enquanto *Bloquear todos os jogos* está ativado, a linha avisa e abre *Proteção*, onde ele é desativado.
- **Limite semanal ›** uma cota para a semana inteira ([abaixo](#limite-semanal)). Quem cuida dela e das pausas para os olhos é o agente Boréale: quando ele não está instalado, a linha diz *Instalar o agente* e abre *Conexões › Componentes*; um limite ou pausas definidos antes são mantidos e indicam *não aplicado* em âmbar.
- **Hora de dormir ›** o alarme, por dia da semana, e quando se pode voltar a jogar ([abaixo](#alarme-de-hora-de-dormir)).
- **Quando o tempo acabar**: suspender o software ou só avisar; aparece quando há um limite ou uma hora de dormir. O que cada opção faz está na ajuda. Escolher *Suspender o software* com as pausas para os olhos ativadas avisa que elas vão parar de funcionar.
- **Pausas para os olhos ›** ([abaixo](#pausas-para-descansar-os-olhos)): não aparece enquanto o controle de tempo suspende o software, a menos que estejam ativadas (em âmbar: nesse caso elas não fazem nada).
- **Tempo extra ›** as durações oferecidas e a volta do limite habitual.
- **Relógio de rede ›** e se ele está certo, já que os limites dependem dele ([abaixo](#relógio-de-rede)).
- **Avançado ›** as ações de depuração e *Remover o limite* (o histórico permite desfazer).

Cada confirmação lista os dias que mudam, antes → depois. Enquanto o controle parental estiver desbloqueado temporariamente, o tempo de jogo *talvez* não seja contado: isso ainda está em aberto ([docs, em inglês](../parental-controls.md#still-open)).

### Pausas para descansar os olhos

*Tempo de jogo › Pausas para os olhos* pede uma pausa depois de um período de jogo seguido (*Me lembrar após*: desativado, 30, 45, 60 ou 90 min, ou outra duração de 5 min a 4 h), com uma pausa que só conta a partir de uma duração mínima (*Uma pausa dura pelo menos*: 5, 10 ou 15 min, ou outra de 1 min a 1 h, sempre menor que o período). Um dia típico: duas horas em quatro blocos de 30 minutos, com 5 minutos entre eles. No modo de desenvolvedor, as listas acrescentam valores curtos (2, 5 e 10 min para o período, 1 e 2 min para a pausa) e *Outro…* aceita um período a partir de 2 min, para testar as pausas sem esperar; o console guarda os limites em minutos inteiros, então nada abaixo de um minuto.

- **Como funciona.** O console tem um limite por dia e nada pode ser desenhado por cima de um jogo, então o lembrete é a própria mensagem de *tempo esgotado* do console: o agente Boréale define o limite do dia no fim do bloco atual e depois volta atrás quando uma pausa foi feita ou o jogo continuou além dele (outro lembrete vem um período depois). Uma pausa é o tempo de jogo sem mudar por pelo menos a duração da pausa, seja qual for o motivo: o menu HOME, o modo de espera ou o console desligado. O tempo no modo de espera não conta como jogo, então um descanso em modo de espera não custa nada. O limite real do dia, quando vem primeiro, é o limite como sempre.
- **Precisa de *Quando o tempo acabar › Só avisar*,** senão o console interromperia o jogo a cada lembrete (a tela avisa isso), e do alarme *Tempo esgotado* ativado (*Tempo de jogo › Avançado*), senão o console não mostra mensagem nenhuma. O agente precisa estar instalado (*Conexões › Componentes*): o PlayGuard não roda enquanto o console está sendo jogado.
- **O app Controle parental do Nintendo Switch vê o limite mudar** a cada bloco: cerca de uma gravação por bloco, quatro para duas horas em blocos de 30 minutos.
- **Onde fica guardado:** em `rules.json`, na pasta do sistema (`breaks`, [formatos, em inglês](../contributing/formats.md)), relido toda vez, então uma mudança feita pelo Home Assistant (*Pause interval*, *Pause length*) é a que aparece. Na primeira vez, o arquivo é iniciado com a semana atual do console como a semana definida pelo responsável.

### Perfis

- **Perfis** salvos no cartão SD: aplicar (um perfil já em vigor só avisa isso), editar, renomear ou excluir um; salvar os limites atuais ou criar um novo.
- Qualquer nome, em qualquer escrita (*École*, *周末*, *Выходные* …) — um nome sem letras latinas recebe um nome de arquivo próprio, e dois nomes que dariam no mesmo arquivo são detectados.
- **Perfil agendado** (*Perfis › Perfil agendado*): *Com o Home Assistant*. O PlayGuard só funciona enquanto está aberto, então não consegue trocar de perfil sozinho no dia certo: o Home Assistant faz isso, a partir de um calendário ou das férias escolares, depois que *Conexões › Home Assistant* conecta o console a ele (uma automação que define o seletor *Perfil* dele; [o guia do Home Assistant](../home-assistant.md), em inglês). Um perfil agendado com uma versão anterior continua sendo oferecido quando o período dele começa, e a linha continua a alterá-lo, removê-lo ou encerrá-lo.

### Alarme de hora de dormir

- O horário do alarme (das 16:00 às 23:45, ou *Desativado*) e quando o jogo volta a ser permitido (das 05:00 às 09:00), o mesmo todos os dias, definidos com o analógico: para cima e para baixo um quarto de hora, L e R uma hora.
- Ou, com *Por dia* (Ⓨ também na caixa de diálogo do alarme), de segunda a sexta, o fim de semana ou um único dia, com os outros dias mantendo o seu (cada grupo de dias listado com seu horário). Quando os dias são diferentes, a linha mostra cada grupo de dias, e a semana em *Tempo de jogo* mostra o alarme de cada dia abaixo do nome dele.
- A posição dele nas configurações do temporizador, deduzida das configurações do app do celular, foi verificada em um console (22.0.0); mesmo assim, o PlayGuard só o altera quando o console informa o que o PlayGuard lê ali, confere a resposta do console depois da mudança e restaura as configurações anteriores se ela for diferente.

### Configurações de tempo extra e Avançado

- **Tempo extra:** os valores oferecidos (+15/+30/+1 h, +10/+20/+30 min …) e a volta ao limite de sempre sem perguntar depois de *Encerrar o jogo por hoje* (o tempo extra sempre volta sem perguntar). As duas coisas são feitas na próxima vez que o PlayGuard é aberto, a partir do dia seguinte: um console em que ele não é aberto fica com o limite daquele dia.
- **Avançado ›**, uma tela própria: *Remover o limite*, por último e à parte, assim que um dia tem um; a chave das ações de depuração e, enquanto ela estiver ativada, o alarme "Tempo esgotado" ativado/desativado e pausar / retomar a contagem. A mesma chave permite que um backup ou o histórico restaure o alarme. Com *Quando o tempo acabar › Só avisar*, esse alarme é a única coisa que avisa que o tempo acabou: ele não tem chave e fica ativado. O PlayGuard o ativa quando você escolhe *Só avisar*, e sozinho se o encontrar desativado (ele avisa, e o histórico guarda isso).

### Limite semanal

*Limite semanal ›*, uma tela própria, define uma cota de tempo de jogo para a semana inteira, além do limite de cada dia: no máximo 1 h por dia e 5 h na semana, por exemplo, com os dias escolhidos livremente. Nenhum dos dois limites é ultrapassado.

- A cota é *Desativado*, 3 h, 5 h, 7 h, 10 h ou qualquer duração; mudá-la pede o PIN como qualquer aumento de limite. A semana começa no dia definido em *Preferências › Idioma e calendário › A semana começa em*.
- A tela mostra o que foi jogado nesta semana (todas as contas) em relação à cota, o que resta e os dias que a cota reduz (*Quinta-feira: 40 min em vez de 1 h*). Quando não resta nada, o jogo para até o primeiro dia da semana.
- O console só guarda um limite por dia da semana, então a cota age reduzindo o limite de um dia: o limite de hoje é o menor entre o do próprio dia e o que resta da semana, e os dias seguintes são reduzidos com antecedência para cobrir a meia-noite. O agente (o módulo em segundo plano) faz isso, uma vez por dia e cada vez que a cota muda; sem ele, nada mantém a semana dentro da cota: a tela avisa e oferece instalá-lo, guardar a cota para depois ou desativá-la, mas não escolher outra.
- Enquanto uma cota vale, a semana em *Tempo de jogo* é a que você definiu, não a reduzida pela cota; salvá-la também salva a semana que a cota guarda para ela (os limites nunca ficam acima da cota). *Desativado* devolve a sua semana na hora. Uma semana definida de qualquer outra forma (*Mesmo limite todos os dias*, o limite de hoje, um perfil, um backup, algo desfeito pelo histórico, *Remover o limite*) também passa a ser a semana que você definiu, e a pergunta diz o que o limite semanal deixa dela. O app Controle parental do Nintendo Switch vê o limite do dia mudar.
- As configurações ficam em `nand/<system>/rules.json` (`week_budget_min`, `week_first_day`), lidas pelo agente; o Histórico lista as gravações como *Limite semanal*.
- O Home Assistant a define com o número *Weekly limit* (minutos, 0 = nenhuma) e vê *Played this week* e *Left this week*. A ordem muda só a cota, com o PlayGuard aberto ou quando o agente a recebe; os limites acompanham na próxima leitura do agente (em até um minuto). Um limite diário, uma semana ou um perfil enviado pelo Home Assistant passa a ser a semana que você definiu, como no console, e o limite semanal continua mantendo os dias abaixo dele.

### Relógio de rede

*Relógio de rede ›*, uma tela própria — o relógio de que o temporizador depende. Um console que nunca acessa os servidores da Nintendo mantém esse relógio impreciso, o que distorce o temporizador.

- **Relógios do console e de rede**, fuso horário, precisão. Quando o redirecionamento DNS do Atmosphère (`atmosphere/hosts`) desvia o servidor de horário da Nintendo (`aauth-lp1.ndas.srv.nintendo.net`), o console não consegue mais ajustar o relógio de rede sozinho: esta tela, a entrada do sino e o cartão de *Hoje* avisam isso e apontam para a medição abaixo.
- **Escolha de um servidor NTP público** (≈ 50 incluídos, por região, ou o seu).
- **Medir** com 3 servidores (mediana; um aviso âmbar quando eles discordam): uma caixa de diálogo mostra o resultado — quanto o relógio de rede está adiantado ou atrasado, em destaque, a hora dos servidores ao lado da do relógio de rede, a resposta de cada servidor — e ajusta o relógio de rede a partir dali. Uma medição continua válida por 2 minutos, com uma contagem regressiva abaixo de *Ajustar o relógio de rede* (não é oferecido enquanto o console não segue a hora da Internet, porque ele recusaria). A confirmação avisa: mudar o relógio recomeça o tempo de jogo de hoje, então o limite inteiro fica disponível de novo.
- **Uma verificação do relógio de rede na abertura**, ativada por padrão (*Relógio de rede › Verificar o relógio de rede ao iniciar*): uma entrada a fazer no sino e uma mensagem rápida quando ele está um minuto ou mais fora, só uma informação no sino a partir de 5 s; ela nunca ajusta o relógio. *Relógio de rede* mostra essa mesma leitura ao abrir, sem precisar medir de novo. Abaixo do relógio de rede aparece quanto ele se afasta do servidor de horário indicado, em âmbar a partir de 5 s, e à direita o horário desse servidor, avançando ao lado (um traço até ser medido). O relógio do console segue o relógio de rede enquanto *Sincronizar relógio pela Internet* está ativado: então os dois formam um só cartão, *Console*. Com essa opção desativada, ou quando eles diferem, cada um tem o seu. *não sincronizado* é outra coisa: é o próprio console dizendo que o relógio de rede dele não foi ajustado nem pelo servidor da Nintendo nem pelo PlayGuard, por mais certo que esteja. *Tempo de jogo › Relógio de rede* também diz se ele está certo.

#### Nenhum servidor responde

Em um console sem internet, *Usar o relógio do console* é oferecido na caixa de diálogo do resultado, e *Ajustar o relógio de rede pelo relógio do console* abaixo da medição (e no cartão do relógio de rede de *Hoje*, depois que a medição dele falha), atrás da mesma confirmação.

- O PlayGuard não tem mais nada com que comparar o relógio do console: a confirmação mostra o horário dele e pede que você o confira primeiro com um celular ou um relógio, e um relógio do console anterior a 2026 (nunca ajustado) é recusado.
- Com *Sincronizar relógio pela Internet* desativado, o relógio do console fica onde está, e ativar a configuração depois não o faz mais pular; com ela ativada, o relógio do console já segue o relógio de rede, então a confirmação diz para desativá-la e acertar o horário à mão se ele estiver errado.
- Só o relógio é gravado, não o controle parental, então não é preciso desbloquear (o PIN de *Proteger o PlayGuard com o PIN* continua valendo); como qualquer mudança de relógio, isso recomeça o tempo de jogo de hoje.
- Ainda não testado em um console.

## Proteção — restrições de idade, o PIN, o desbloqueio, os homebrews

*[Experimente no simulador ›](https://guard.boreale.dev/simulator/?tab=protection&utm_source=github&utm_medium=docs)*

Uma linha para cada coisa, com o estado no fim; cada uma abre sua própria tela curta, e o que não tem efeito agora não é mostrado.

- **Restrições de idade ›** o nível em vigor ([abaixo](#restrições-de-idade)).
- **PIN ›** definido ou não; em âmbar quando precisa de você (nenhum, um fácil de adivinhar, o PlayGuard abrindo sem ele).
  - **Na tela do PIN:** definir ou alterar o PIN (tela de PIN do sistema), mostrá-lo, proteger o PlayGuard com ele, pedi-lo de novo, pausar o controle parental enquanto você está no PlayGuard. Sem PIN, só o jeito de definir um.
  - **Mostrar o PIN**: depois de um aviso e do próprio PIN, pedido toda vez; fica registrado no histórico e depois um PIN novo é oferecido.
- **Bloquear todos os jogos**, uma chave ([abaixo](#bloquear-todos-os-jogos)).
- **Homebrews protegidos ›** os homebrews no menu HOME, quais deles pedem o PIN e o bloqueio do próprio menu homebrew ([abaixo](#forwarders)). A linha diz *Menu bloqueado* ou *Menu aberto*; nada sem PIN.
- **App Controle dos pais ›** só enquanto está vinculado; em âmbar quando a próxima sincronização dele substituiria os limites.
- **Desbloquear temporariamente:** suspende todas as restrições até você reativá-las ou até o console reiniciar. Não aparece sem PIN, nem enquanto já está desbloqueado.
- **Avançado ›** *Reativar o controle dos pais após alterar* (se o PlayGuard reativa sozinho o controle parental logo depois de uma mudança que precisou do desbloqueio, ativado por padrão; desativado, a linha diz *Continua desativado após uma alteração* em âmbar) e, por último e à parte, [*Excluir todo o controle dos pais*](#excluir-todo-o-controle-dos-pais).

### Restrições de idade

*Proteção › Restrições de idade*, uma tela própria: o que os jogos podem ser e fazer, seja qual for o tempo.

- **O nível de restrição:** Criança pequena, Criança, Adolescente e Personalizado lado a lado em blocos, cada um com o que restringe (um cadeado coral para o que é restrito, um visto verde nos outros casos, e os jogos instalados que ele bloqueia; Ⓐ o escolhe; com *Personalizado* em vigor, Ⓐ abre as configurações dele); *Nenhum* abaixo deles. O nível em vigor diz *✓ Atual*; o contorno verde-azulado fica só onde está o foco. O que um nível restringe (limite de idade, publicações, comunicação) é dito de novo antes de ele ser aplicado; *Nenhum* pergunta em coral, pois remove todas as restrições.
- **Configurações personalizadas ›** classificação indicativa, publicação em redes sociais e comunicação com outras pessoas, em uma tela curta própria; a linha existe enquanto *Personalizado* é o nível em vigor (as de um nível pronto ficam no bloco dele e só mudam com o nível). *Personalizado* volta com as configurações que tinha: elas são listadas antes de ele ser aplicado, e depois a tela delas se abre.
- **Sistema de classificação** (PEGI, ESRB, USK, CERO …): a lista diz para quais países cada um classifica (PEGI: a maior parte da Europa, ESRB: Estados Unidos, Canadá e América Latina, USK: Alemanha, PEGI BBFC: Reino Unido…).
- **Jogos instalados bloqueados:** quantos dos jogos instalados o nível em vigor bloqueia pela classificação indicativa (*3 de 15*), com Ⓐ listando-os com a classificação (*PEGI 16*); o bloco de cada nível também mostra isso (*Jogos bloqueados · 3*).
  - As classificações são as de cada jogo (os dados de controle dele, lidos pela verificação dos jogos instalados na abertura ou em *Console › Jogos instalados*), pelo sistema que o console usa.
  - Um jogo que esse sistema não classifica não é contado, nem as exceções definidas no app do celular.
  - A tela de um jogo em Atividade mostra a classificação dele, e *bloqueado no nível atual* quando for o caso.
- **Modo VR.** Os jogos com permissão para se comunicar estão no relatório de diagnóstico, em formato bruto, até a lista deles ser entendida.

### Bloquear todos os jogos

*Proteção › Bloquear todos os jogos*: uma chave que define o limite de todos os dias como 0, então é preciso um PIN para iniciar um jogo — um bloqueio leve, sem classificação indicativa nem limites de comunicação.

- Ele bloqueia a abertura dos jogos, não o menu HOME, e precisa de um PIN: sem PIN, ou antes do firmware 21.0.0, não aparece.
- Os limites anteriores voltam quando ele é desativado.
- Enquanto ele estiver ativado, *tempo extra* e *encerrar o jogo por hoje* são recusados, e limites definidos de outro jeito (um perfil, um backup, o histórico…) o substituem.

### Proteger o PlayGuard com o PIN

O PIN no próprio PlayGuard:

| Configuração | Efeito |
|---|---|
| *Nunca* | Nenhum PIN no PlayGuard (o sino avisa enquanto o console tiver um) |
| *Antes de alterar* | Qualquer pessoa pode olhar, só o responsável muda algo |
| *Para abrir o PlayGuard* (padrão em uma instalação nova) | Uma tela de bloqueio na abertura |

- Depois de digitado, o PIN vale até o PlayGuard fechar; *Pedir o PIN de novo após 5 minutos* (ativado por padrão) pede de novo depois desse tempo, e traz de volta a tela de bloqueio de *Para abrir o PlayGuard* quando o PlayGuard volta depois de 5 min ou mais fora de foco.
- Verificado na camada de serviço, então nenhuma mudança escapa; bloquear de novo nunca pede o PIN. *Mostrar o PIN* sempre o pede, em todos os modos e mesmo logo depois de ele ter sido digitado, e um `config.json` ausente ou danificado conta como *Para abrir o PlayGuard*.
- O console mostra a última imagem do aplicativo, desfocada, acima da sua tela do PIN: o PlayGuard desenha uma lisa para isso, nas cores do seu tema, com o motivo do pedido (*Para abrir o PlayGuard*, *Para alterar uma configuração*, *Para mostrar o PIN*), então a tela protegida não aparece por trás.
#### O PIN pausa o controle parental enquanto você está no PlayGuard

- Só com *Proteção › PIN › Pausar o controle dos pais enquanto estou no PlayGuard* ativado (ativado por padrão; desativado, digitar o PIN deixa o controle parental como está, e o tempo passado no PlayGuard conta como tempo de jogo). Ativar pede o PIN.
- Depois que o PIN é digitado (a tela de bloqueio de *Para abrir o PlayGuard*, a primeira alteração com *Antes de alterar*, a volta pela tela da criança…), o PlayGuard desbloqueia o controle parental temporariamente, para que o tempo passado nele não seja descontado do tempo de jogo da criança; *Aberto a partir de um jogo* sai de Hoje.
- A etiqueta do cabeçalho diz *Controle dos pais em pausa*, em verde-azulado; um toque nela explica o que é isso, com *Reativar agora* (e aí não pausa de novo até o PIN ser digitado outra vez). Hoje mostra o dia como ele é para a criança, e o bloco de Segurança diz *Controle dos pais em pausa*, sem alerta.
- Ele volta a ser ativado sozinho assim que o PlayGuard é deixado (menu HOME, modo de espera) ou fechado, pelo menu HOME também (o fechamento espera por isso), e enquanto a tela da criança ou a tela de bloqueio estiver aberta. De volta ao PlayGuard com o PIN ainda valendo, ele pausa de novo.
- Não pelo álbum (o tempo não conta lá, e um jogo pode ficar aberto atrás), não no modo somente leitura, e nunca por cima de um desbloqueio feito com *Desbloquear temporariamente*, que fica como está.
- Registrado como qualquer desbloqueio: se o PlayGuard parar sem bloquear de novo, a próxima abertura dele bloqueia de novo, e reiniciar o console faz isso sozinho. Isso depende de o tempo não contar enquanto está desbloqueado, algo deduzido mas ainda não medido ([abaixo](#o-que-conta-como-tempo-de-jogo)).
- **O bloqueio do menu homebrew** é feito em *Proteção › Homebrews protegidos › Menu homebrew*, depois das verificações (veja [Forwarders](#forwarders)); é oferecido quando há um PIN definido, já que o bloqueio pede o PIN.
- **Sair** enquanto o controle parental ainda está desbloqueado pergunta se deve bloqueá-lo de novo (*Reativar e sair* também fecha o jogo por cima do qual o PlayGuard foi aberto, voltando ao menu HOME em vez do hbmenu); se ele for fechado pelo menu HOME, o PlayGuard o bloqueia de novo na próxima abertura, e reiniciar o console o bloqueia sozinho. A pausa do próprio PlayGuard não pergunta nada: ela termina quando o PlayGuard fecha.

### App do celular

- Em uma tela própria (*Proteção › App Controle dos pais*): se o app Controle parental do Nintendo Switch está vinculado, a última sincronização dele, e **desvincular** (senão, a próxima sincronização dele substitui os limites definidos aqui: enquanto ele estiver vinculado, cada mudança que o PlayGuard pede para confirmar avisa isso).
- Quando o redirecionamento DNS do Atmosphère (`atmosphere/hosts`) desvia o servidor de controle parental da Nintendo, o app não consegue sincronizar: o PlayGuard então mostra *sincronização bloqueada (DNS)* aqui e não menciona o app em nenhum outro lugar (nenhuma nota nas caixas de diálogo, nenhuma entrada no sino, nenhuma etapa nos primeiros passos, nenhuma etiqueta em *Hoje*, nenhuma ajuda para decifrar, e desvincular pergunta sem dizer o que o app substituiria).
- Enquanto ele estiver vinculado e puder sincronizar, *Antes de desvincular: decifre…* abre a comparação do bloco (veja [CONTRIBUTING.md](../../CONTRIBUTING.md#no-code-needed), em inglês).

### Excluir todo o controle dos pais

*Proteção › Avançado*. Duas confirmações, irreversível; um backup das configurações é salvo antes.

### Forwarders

*Proteção › Homebrews protegidos*: um homebrew no menu HOME, com o ícone e o nome dele, aberto dali como um jogo (um forwarder de NRO, como os que o sphaira cria), e o que pede o PIN.

- **A lista por grupo:** o do próprio PlayGuard, os outros que ele criou (protegidos ou não, em um só cartão), os que outro app criou, os que não estão mais no menu HOME. Uma palavra no fim de cada linha: *PIN*, *PIN, com regras próprias* (horários ou o limite do dia), *Sem PIN*, ou o que precisa de atenção, em âmbar (em pausa, `.nro` sumido, a refazer). Um protegido tem um cadeado no ícone (um visto para um menu que já foi visto funcionando pelo portão dele); um criado aqui sem o PIN, um cadeado aberto em âmbar.
- **Duas linhas abaixo, uma tela para cada:** *Menu homebrew ›* (bloqueado ou aberto, em âmbar quando está bloqueado e algo está errado) e *Regras ›*, assim que um homebrew pede o PIN. Sem PIN no console, *Definir um PIN* vem primeiro.
- **A tela do menu homebrew** começa com um cartão: bloqueado ou aberto, os caminhos de volta dele (o forwarder do PlayGuard, os menus protegidos, os que ainda não foram abertos pelo menu HOME), o que ainda o abre sem o PIN e se o sysmodule de recuperação está instalado. Ⓐ nele lista o que fazer, cada coisa a um toque (o próximo passo até o bloqueio, proteger ou excluir um forwarder que o abre sem o PIN, *Reinstalar todos*). Abaixo: *Bloquear o menu homebrew*, *Proteger todos os forwarders com o PIN* enquanto algum criado aqui abre sem ele, *Verificar o menu homebrew* e *Folha de resgate*.
- **Ⓨ** abre esta parte do guia (um QR code). Depois de excluir ou esquecer um forwarder, ou de mudar os horários sem PIN dele, *Pedir o PIN* ou *Fechado quando o tempo de jogo de hoje acaba*, **ZR** o restaura por alguns segundos (instalado novamente com o mesmo ID do programa, ou a configuração como estava).
- **PlayGuard** com um toque só, enquanto não está no menu HOME: o próprio ícone e nome, com o forwarder abrindo o `.nro` pelo qual o PlayGuard foi aberto.
- **Outro homebrew**: qualquer `.nro` da pasta `/switch` do cartão SD (e uma pasta abaixo), listados de A a Z com a editora, a versão e a pasta, marcados os que já estão no menu HOME, com o nome pedido antes (o do próprio `.nro`, para manter ou mudar), depois confirmado com o que o menu HOME vai mostrar: o ícone, o nome e a editora dele. O ícone é o do `.nro`, convertido no JPEG de 256 × 256 que o menu HOME mostra quando ele tem outro tamanho ou é um PNG (um controle no lugar dele quando o `.nro` não tem nenhum), como o sphaira faz. Um caminho com espaço é passado ao homebrew entre aspas. Um `.nro` de **32 bits** (um que começa com um salto A32, raro: o loader do forwarder só inicia programas de 64 bits) é recusado na hora, com o motivo, antes de o PlayGuard perguntar qualquer coisa: o forwarder dele ficaria no menu HOME e nunca abriria. Isso inclui os três formatos de 32 bits dos homebrews Xenosphere (um registro `XEN0` no MOD0 do `.nro`: Vita32, Ctr32, Big32), que precisam de um loader de 32 bits que o forwarder do PlayGuard não tem. O quarto, **Low39** (um programa de 64 bits em um espaço de endereçamento de 39 bits), é aceito, e o forwarder dele é feito para isso: espaço de endereçamento de 39 bits e quatro núcleos. Um homebrew configurado para três núcleos inicia direto de um forwarder de quatro núcleos, e vice-versa: o loader inicia o `.nro` no próprio processo e não relança nada.
- **Os forwarders do menu HOME**, cada um com o seu ícone: os que o PlayGuard criou (Ⓐ: detalhes, mudar o nome, mudar a editora, mudar a versão, usar de novo o nome, a editora e a versão do próprio `.nro`, instalar novamente, excluir) e os que outro app criou (detalhes, excluir). Ⓐ abre uma folha em seções (*Este forwarder*, *Ao iniciar*, *Proteção*, *Instalar e excluir*) sob o ícone e o estado dele, cada linha com o seu ícone e o que está configurado agora (os horários; um interruptor para *Pedir o PIN*, *Fechado quando o tempo de jogo de hoje acaba* e cada opção de inicialização), *Excluir* em vermelho; B ou um toque fora dela a fecha. *Detalhes* lista as regras dele do mesmo jeito, e depois a editora, a versão, o `.nro` e o ID do programa; Ⓐ numa regra (ou na editora) a altera, como na folha. Um cujo `.nro` sumiu avisa isso; um excluído nas Configurações do console continua na lista até ser instalado novamente ou esquecido. Instalar novamente mantém o ID do programa, então a entrada do menu HOME é substituída, não duplicada; um forwarder criado por outra ferramenta para o mesmo `.nro` também é substituído. *Mudar a versão* define a versão que o menu HOME mostra para ele (caracteres imprimíveis, no máximo 15; vazia, volta a do próprio `.nro`), e *Usar o nome, a editora e a versão do .nro* devolve o que o `.nro` diz de si depois de uma mudança de nome; os dois mantêm o ID do programa, o ícone, a proteção e as regras dela, e cada um é registrado no registro.
- **Salvar como arquivo NSP** (Ⓐ › *Salvar como arquivo NSP*, para um que o PlayGuard criou): o forwarder como está agora (ícone, nome, editora, proteção e regras) gravado como um `.nsp` em `config/boreale/playguard/nsp/`, com o nome dele e o ID do programa, para guardá-lo ou abri-lo em outra ferramenta. Nada é instalado nem memorizado; um NSP instalado em outro lugar só inicia com os mesmos patches de assinatura. É gravado inteiro e depois renomeado, para um arquivo cortado por uma queda de energia nunca ficar com o nome dele.
- **Protegido com o PIN** (Ⓐ › *Proteger com o PIN*, para um que o PlayGuard criou, fora o dele próprio): aberto pelo menu HOME, o forwarder abre antes um pequeno portão (`config/boreale/playguard/gate.nro`, algumas centenas de kilobytes que o PlayGuard grava a partir dos próprios arquivos), que mostra na hora a tela do PIN do console e depois o homebrew quando o PIN está certo; B ali volta ao menu HOME. Em volta da tela do PIN, a do próprio portão: o ícone e o nome do homebrew, *Protected by PlayGuard*, e como foi (iniciando, no horário livre, PIN não digitado), com o visual da tela de carregamento do PlayGuard, no idioma e no tema dele (*Preferências*) (`make gate-preview` a desenha em um computador). Ele mantém o ID do programa e o ícone, e o histórico de alterações registra isso. A linha dele diz *PIN*, ou *PIN, com regras próprias* quando ele tem; *Detalhes* (Ⓐ) lista as regras. É preciso um PIN no console. *Parar de pedir o PIN* pede o PIN antes, seja qual for a configuração de *Proteger o PlayGuard com o PIN*, assim como excluí-lo e criá-lo de novo sem o PIN (*Adicionar um forwarder* para o mesmo `.nro`). Ele protege só o ícone do menu HOME: o `.nro` continua abrindo pelo menu homebrew, a não ser que ele esteja bloqueado (abaixo). Um forwarder protegido por um PlayGuard anterior abre o próprio PlayGuard como portão, o que continua funcionando; *Reinstalar todos* o passa para o pequeno portão.
  - **Horários sem PIN** (Ⓐ em um protegido): todos os dias, de segunda a sexta ou no fim de semana, de um horário a outro (passando da meia-noite também), ou *De segunda a sexta, e o fim de semana separado* (um intervalo para cada); *Detalhes* diz quando. Defini-los pede o PIN. Eles seguem o relógio do console, que as Configurações do console podem mudar: assim que ele se afasta mais de 5 minutos do relógio de rede, o portão pede o PIN mesmo assim nesses horários (*Sem horário livre: o relógio do console difere do relógio da rede*), e o mesmo acontece quando o relógio de rede não pode ser lido para conferi-lo (*Sem horário livre: relógio da rede indisponível*); *Tempo de jogo › Relógio de rede* acerta os dois, também em um console sem Internet.
  - **Horas em que nunca abre** (Ⓐ em um protegido), definidas do mesmo jeito: aí o portão diz *Não neste horário* e os horários, e volta ao menu HOME, mesmo com o PIN digitado (a hora de dormir dos homebrews). Elas vêm antes dos horários sem PIN. Com o relógio do console a mais de 5 minutos do relógio de rede, ele continua fechado quando qualquer um dos dois relógios está nesses horários, e uma pausa depois de recusas conta pelo relógio de rede e pelo relógio contínuo do console (que nenhuma configuração altera), então mudar a hora não as contorna.
  - **Fechado quando o tempo de jogo de hoje acabar** (Ⓐ em um protegido): quando o temporizador do console não tem mais tempo hoje, o portão diz *O tempo de jogo de hoje acabou* e volta ao menu HOME, com ou sem PIN. Desativado, a não ser que seja definido.
  - **As regras ficam no forwarder, não no cartão SD:** os horários, o limite do dia e a pausa após recusas vão para os dados do próprio forwarder (no armazenamento do console), então um computador não consegue acrescentar horários livres editando um arquivo; mudar um deles refaz o forwarder, em poucos segundos. O forwarder também guarda o SHA-256 do portão (`config/boreale/playguard/gate-<hash>.nro`): um portão alterado no cartão SD não é aberto (erro 2347-0100, [solução de problemas](troubleshooting.md#um-forwarder-protegido-mostra-o-erro-2347-0100)). Um protegido por um PlayGuard anterior lê as regras no cartão: os horários sem PIN dele não são respeitados então, e o sino oferece *Refazer*.
  - **Uma pausa após PIN recusados** (*Regras › Pausa após PIN recusados*): cinco recusas seguidas (B na tela do PIN) e o forwarder não pede mais o PIN por 15 minutos, com o portão dizendo até quando; 3, 5 ou 10 tentativas e 15 minutos ou uma hora, ou nunca. O sino diz qual forwarder está em pausa, e a linha dele também (até quando); *Tirar a pausa* (Ⓐ nele, com o PIN pedido) o faz pedir de novo na hora. Cada pausa e cada pausa tirada ficam no histórico de alterações.
  - **Cada tentativa fica no histórico de alterações**: aberto com o PIN, aberto no horário dele, ou recusado (B na tela do PIN), no horário em que aconteceu; as tentativas de um mesmo tipo, em um mesmo dia, para um mesmo forwarder formam uma só entrada, com os horários delas. O portão as anota no cartão SD; o PlayGuard as lê na próxima abertura. *Backups › Mostrar › Homebrew e forwarders* lista só essas, os forwarders e o bloqueio.
  - **Tentativas da semana** (em *Backups › Histórico de alterações* e em *Regras*): nos últimos sete dias, as aberturas de cada forwarder, as recusas dele e em quais dias, e as vezes em que ele não abriu; guardadas por quatro semanas. Quando as recusas desta semana passam do dobro das da semana anterior (cinco no mínimo), o sino avisa.
  - **A tela do portão diz mais:** os horários sem PIN dele enquanto pede o PIN, e as recusas do dia até então (em âmbar) enquanto pede e depois de uma recusa, abaixo de *Peça a um responsável para digitar o PIN*. Depois de *Protected by PlayGuard*, um ícone para cada regra que ele carrega: um cadeado aberto (horários sem PIN), um quadrado (horários em que ele nunca abre), um temporizador (o tempo de jogo de hoje). Depois de uma recusa, Ⓐ tenta de novo e Ⓑ volta ao menu HOME (esperar 15 segundos também), até a pausa após as recusas começar. Ele também diz até quando abre sem o PIN, quando uma pausa termina (*em 12 min*), o tempo de jogo restante de hoje (com *Fechado quando o tempo de jogo de hoje acaba*), e o código de erro quando a tela do PIN não consegue abrir. A moldura do ícone fica com a cor do resultado. Se o portão algum dia travar no caminho para o homebrew, ele se encerra depois de 10 segundos, de volta ao menu HOME, em vez de deixar o console parado na tela dele.
  - **A tela de abertura** (*Regras › Tela de abertura*): aberto pelo menu HOME, o portão primeiro abre o homebrew do jeito que o PlayGuard abre a si mesmo: centralizado no azul-marinho com o mostrador do Cadran à direita, o ícone do homebrew sobre um halo verde-azulado suave, o nome dele, *Protected by PlayGuard*, uma barra enchendo e, embaixo, a marca do PlayGuard com o anel girando. Depois a tela do PIN do console, e o homebrew na hora assim que o PIN está certo (no horário livre dele, logo depois da barra). Ela dura 0,8 segundos, como a introdução, a não ser que seja configurada para 2, 3 ou 5 segundos, ou *Desativada* (a tela do PIN na hora); Ⓐ ou Ⓑ pulam o resto, e tentar de novo depois de uma recusa não a mostra outra vez. Ela é lida do cartão SD a cada abertura (`config/boreale/playguard/gate_wait.txt`), então mudá-la não cria os forwarders de novo.
- **O ícone dele a partir da biblioteca do PlayGuard ou do álbum** (Ⓐ › *Mudar o ícone*): primeiro o do `.nro` e os 35 ícones do PlayGuard, um por tipo de homebrew (emuladores, jogos, saves, arquivos, instaladores, overlays, cheats, mods, streaming, vídeo, música…, nas cores do PlayGuard), na frente o que o nome dele sugere (*Saves* para o JKSV, *Emuladores* para o RetroArch); depois as 30 capturas de tela mais recentes do álbum em uma grade, cada uma como o ícone que daria, marcado o que está em uso, com X passando de uma parte para a outra; ao lado, o ícone que o menu HOME mostra agora e o que vai mostrar, o jogo em que a captura foi tirada e quando (*Hoje*, *Ontem*, ao segundo quando duas foram tiradas no mesmo minuto). L e R movem o quadrado do ícone ao longo da captura (cinco posições, da borda esquerda à direita), Y volta ao do `.nro`, A escolhe o selecionado: ele vira o JPEG de 256 × 256 do menu HOME. Instalar novamente o mantém, com o enquadramento. Um forwarder protegido com o PIN tem o escudo do PlayGuard com um buraco de fechadura no canto do ícone, seja qual for, em um canto iluminado pela aurora e com uma moldura fina nas cores dela, para o menu HOME mostrar quais o PlayGuard protege; a prévia também mostra isso.
- **O ícone dele a partir da capa de um jogo** (Ⓐ › *Mudar o ícone*, a parte *Capas dos jogos (Atlas)*, depois dos ícones do PlayGuard): as capas que o [Atlas](https://atlas.boreale.dev/pt-br/?utm_source=github&utm_medium=docs) conhece dos jogos jogados neste console, primeiro os mais jogados (40 no máximo, uma por jogo). Nada é pedido antes de *Ver as capas*, que diz primeiro o que é enviado: o PlayGuard lê a lista completa de capas no jsDelivr (guardada por uma semana), sem citar nenhum jogo; depois pede essas capas ao [wsrv.nl](https://wsrv.nl/), um serviço de imagens. O wsrv.nl vê o endereço IP do console e as capas pedidas, ou seja, de quais jogos se trata; nenhuma conta, tempo de jogo ou identificador do console. Cada capa é baixada uma única vez e guardada no cartão SD (`config/boreale/playguard/cache/atlas_covers`, 32 MB no máximo, as mais antigas saem primeiro): as que já estão lá aparecem na hora nas vezes seguintes. A escolhida é copiada para `config/boreale/playguard/icons/atlas`, então ela se mantém ao reinstalar, mesmo com o cache limpo. Um homebrew não tem capa própria no Atlas. As capas só são oferecidas aqui: a atividade, os jogos instalados e as verificações deles mantêm os ícones originais. Dados de [IGDB.com](https://www.igdb.com/).
- **O seu ícone a partir de uma imagem do cartão SD** (Ⓐ › *Mudar o ícone*, a última parte, *Imagens do cartão SD*): coloque arquivos JPEG ou PNG em `config/boreale/playguard/icons` no cartão SD (a partir de um PC ou por FTP); aparecem numa grade depois do álbum, por nome. Uma imagem vira o ícone com o seu quadrado recortado do meio (L e R deslocam-no ao longo de uma imagem que não é quadrada), reduzido a 256 × 256 e escrito como o JPEG do menu HOME; a pré-visualização mostra o resultado antes de A o guardar, Y restaura o do `.nro`. Leem-se até 40 imagens de 8 MB e 4096 pixels de lado no máximo; qualquer outro arquivo (WebP, GIF, um documento) é descartado e contado sob a grade, e uma imagem ilegível diz isso. A pasta é criada ao abrir a folha, que indica onde colocar os arquivos enquanto estiver vazia.
- **Ícones e idiomas:** um ícone de outro tamanho, um PNG, ou um JPEG com dados EXIF ou codificação progressiva (o menu HOME mostra esses como um "?") vira um JPEG de 256 × 256 simples. Os dados de controle do forwarder só declaram o inglês americano, o idioma do seu único ícone: assim, o ícone aparece em um console configurado em qualquer idioma.
- **Ao iniciar** (Ⓐ em um forwarder, como as opções de forwarder do sphaira): *Escolher um usuário ao iniciar* (desativado por padrão) pergunta qual usuário vai jogar quando ele abre, como um jogo faz, então o tempo de jogo dele fica com esse usuário em *Atividade* (o perfil do próprio responsável mantém as estatísticas da criança como estão); o limite de tempo de jogo do próprio console continua contando ele, seja quem for que jogue, como conta todos os jogos. *Capturas de tela* e *Captura de vídeo* (ativados por padrão) deixam o botão de captura tirá-las. Cada interruptor pede o PIN e cria o forwarder de novo (o mesmo ID do programa), e fica no histórico de alterações; *Detalhes* lista essas opções.
- **Proteger todos os forwarders com o PIN** e **Reinstalar todos** (o ícone e a versão de um `.nro` novo, o portão como este PlayGuard o traz, um excluído do menu HOME de volta): com um toque cada.
- **Bloquear o menu homebrew** (*Menu homebrew ›*): nem o álbum nem um jogo aberto segurando R abrem mais o menu homebrew, então um homebrew só abre pelo forwarder dele, que pode pedir o PIN.
  - **Passo a passo:** enquanto ele não pode ser bloqueado, Ⓐ lista os passos, numerados, o próximo em âmbar e a um toque (*Próximo passo*): um PIN, os patches de assinatura, o forwarder do PlayGuard, um menu homebrew protegido com o PIN (o sphaira encontrado em `/switch`, senão o hbmenu, criado já protegido de uma vez), aberto uma vez pelo menu HOME; a lista volta depois de cada passo que cria um forwarder.
  - São precisos dois caminhos de volta ao PlayGuard pelo menu HOME: o próprio forwarder dele e um forwarder de um menu homebrew (sphaira ou hbmenu, pelo nome do `.nro`) protegido com o PIN, que deixa todo homebrew, uma loja de homebrew inclusive, atrás do PIN. E também um PIN no console e os patches de assinatura de que os forwarders precisam. Até lá, Ⓐ diz o que falta.
  - O caminho de volta pelo menu só conta depois de visto funcionando: aberto uma vez pelo menu HOME, com o PIN digitado no portão dele (o registro do portão diz isso, lido quando o PlayGuard abre ou bloqueia). Um menu protegido e nunca aberto assim aparece como tal.
  - Bloquear mostra as verificações em uma lista (um visto verde-azulado para o que está pronto, um triângulo âmbar ou coral para o que não está) e pede Ⓐ segurado por 2 segundos em *Bloquear* (ou um dedo segurado nele), com uma barra enchendo enquanto isso; soltando antes, nada muda. Depois vem a **folha de resgate** (gravada também em `config/boreale/playguard/rescue.html`, uma página para abrir e imprimir em um computador, no idioma da interface, com o QR code): como desfazer o bloqueio por um computador, ou com o sysmodule de recuperação quando ele está instalado, e um QR code para a ajuda ([abaixo](troubleshooting.md#menu-homebrew-bloqueado)); *Verificar o menu homebrew* também a tem.
  - No emuMMC (ou em um sysMMC com um emuMMC configurado), ele avisa que o bloqueio fica no cartão SD, então os dois sistemas o leem, enquanto os forwarders são de cada sistema: o outro sistema não tem nenhum desses caminhos de volta.
  - Enquanto ele está bloqueado, excluir o forwarder do próprio PlayGuard, ou o último menu protegido (ou tirar o PIN dele), é recusado: desbloqueie primeiro. Excluir um de vários menus protegidos pede confirmação, em coral, citando os que restam.
  - Antes de bloquear, ele oferece proteger de uma vez os forwarders que o PlayGuard criou e que ainda não estão protegidos, e diz quais ainda abririam homebrew sem o PIN (um menu não protegido, ou um que outro app criou), quais gravam no cartão SD (um gerenciador de arquivos, um instalador como o Cyberfoil ou o Goldleaf, um servidor FTP: eles poderiam mudar o arquivo do bloqueio), e quando o uLaunch está instalado (ele abre homebrew do jeito dele, que o bloqueio não alcança).
  - O PIN recusado três vezes ou mais em um mesmo dia no portão de um forwarder é avisado no sino (qual forwarder, o dia, quantas vezes).
  - Quando gravar um arquivo falha, o erro diz por quê quando dá para saber: o cartão SD cheio, ou nada gravado nele (a trava dele, ou o bit de arquivo que as *Tools* do hekate corrigem). Um arquivo da conexão remota que o cartão SD recusa, ou a versão de um módulo recém-instalado, também é avisado e registrado com o motivo.
  - *Verificar o menu homebrew* mostra o que o Atmosphère vai ler (se o álbum e um jogo aberto com R abrem o menu homebrew), os caminhos de volta, os patches de assinatura, a versão do Atmosphère em que ele foi bloqueado e o sysmodule de recuperação; o relatório de diagnóstico traz o mesmo. Se não estiver bloqueado, ele avisa isso primeiro e oferece *Bloquear*, as etapas que ainda faltam (a folha de resgate continua); um sysmodule de recuperação desatualizado, o PlayGuard com que ele veio e como substituí-lo (*Atualizar o módulo* quando esta build o traz). No emuMMC, ou no sysMMC com um emuMMC configurado, ele diz que o outro sistema também lê o bloqueio, sem os forwarders instalados aqui.
  - São algumas linhas no fim de `atmosphere/config/override_config.ini`, entre dois comentários do PlayGuard; o resto do arquivo fica como está, e guardado como era em `config/boreale/playguard/override_config.ini.backup`. O Atmosphère lê o arquivo a cada abertura de um programa: sem reiniciar. Desbloquear tira essas linhas e grava de volta os valores do próprio Atmosphère para as chaves que o resto do arquivo não define (o Atmosphère mantém o que leu até o console reiniciar).
  - Bloquear e desbloquear pedem o PIN, seja qual for a configuração de *Proteger o PlayGuard com o PIN*, e ficam no histórico de alterações. Enquanto ele está bloqueado, o PlayGuard verifica a cada abertura se os dois caminhos de volta continuam lá; o sino avisa quando um sumiu. Um bloqueio tirado do arquivo fora do PlayGuard (por um computador, por um homebrew) é avisado no sino e no histórico de alterações; o PlayGuard nunca o recoloca sozinho, já que excluir o arquivo é o caminho de volta por um computador. Excluir um forwarder (Configurações do console › Gerenciamento de dados, onde nenhum PIN é pedido) nunca desfaz o bloqueio: só tira um caminho de volta.
  - Por um computador: exclua `atmosphere/config/override_config.ini` (ou recoloque o backup) e depois reinicie o console.
  - Com o sysmodule de recuperação instalado (opcional, [sysmodule/README.md](../../sysmodule/README.md), em inglês), um pedido `RESCUE` também o desfaz na inicialização, e o mesmo acontece com uma atualização do Atmosphère desde o bloqueio (os patches de assinatura dele podem demorar, e nenhum forwarder abre sem eles): a próxima abertura do PlayGuard avisa isso e oferece bloquear de novo.
- **Um forwarder excluído fora do PlayGuard** (nas Configurações do console): avisado uma vez no histórico de alterações, e no sino enquanto durar, com *Instalar novamente* ou *Esquecer* na linha dele.
- **Patches de assinatura:** o console só abre um forwarder com patches de assinatura do fs e do loader (sys-patch, ou arquivos de sigpatch), com todos os padrões que o sys-patch tem para este firmware aplicados. Quando eles faltam, ou o sys-patch deixou um de fora (um sys-patch mais antigo em um firmware mais novo), a tela avisa isso acima da lista, dizendo o que não tem patch, e adicionar, criar o do próprio PlayGuard ou reinstalar todos avisa antes que o forwarder ainda não abriria: adicionar mesmo assim (ele abre assim que os patches estiverem no lugar), ou cancelar. Bloquear o menu homebrew também espera por eles (*Console › Informações › Patches de jogos* tem os detalhes). Arquivos de sigpatch deixados junto do sys-patch geram um aviso, e *Console › Informações › Patches de jogos* os coloca de lado (movidos, nunca excluídos). Cada forwarder mantém o loader com que foi criado, e um protegido o selo que carrega: os criados por um PlayGuard mais antigo com outro loader ou selo podem ser criados de novo (o sino, *Proteção › Homebrews protegidos*). O `.nro` fica onde está; excluir um forwarder nunca mexe nele.
- **Tempo de jogo:** aberto pelo ícone, um homebrew roda como um jogo: o tempo de jogo o conta e o suspende como qualquer jogo quando o tempo acaba, e *Atividade* o lista. O PlayGuard continua à mão pelo menu de homebrew.
- **Nos backups das configurações** (*Backups*): o que o PlayGuard criou e se o menu homebrew estava bloqueado. Restaurar um backup oferece, depois do resto, recolocar os forwarders que não estão mais no menu HOME (protegidos como estavam, com os horários e o ícone deles); um bloqueio só é avisado, para ser feito de novo por aqui.
- Cada alteração pede o PIN quando *Proteger o PlayGuard com o PIN* pede, é recusada no modo somente leitura e fica no histórico de alterações. O que o PlayGuard criou é guardado por sistema (sysMMC / emuMMC), em `forwarders.json`.

## Console — os jogos instalados, o que o console executa

*[Experimente no simulador ›](https://guard.boreale.dev/simulator/?tab=console&utm_source=github&utm_medium=docs)*

Três linhas, cada uma com o estado no fim, em âmbar quando algo precisa de atenção:

- **Versões do sistema**: o firmware, ou o que tem uma versão mais nova. Uma tela própria: o firmware, o Atmosphère, o hekate quando está no cartão SD e o sys-patch quando está instalado; Ⓐ abre as notas da versão de cada um.
- **Jogos instalados**: quantos jogos a última verificação analisou (*208 jogos, todos OK*), ou o que precisa de atenção, com o número.
- **Informações**: o armazenamento, ou o que precisa de atenção. Uma tela própria: compatibilidade, armazenamento, número de série e patches de jogos.

### Jogos instalados

Uma linha no fim da tela abre *Todos os jogos* (todos os jogos jogados, todas as contas, desde sempre).

*Jogos instalados* encontra os jogos que o menu HOME não consegue iniciar ou mostrar — um ícone que fica carregando, um "!", uma moldura pontilhada — com o que está errado e o que fazer, abaixo do ícone do jogo, e quantos jogos instalados têm um problema.

**Um jogo em cartão** cujo cartão o console não vê não é um problema: ele não aparece na lista, e uma linha acima dela pede para inserir o cartão (se ele já estiver no console, retire e coloque de novo). Quando o cartão está inserido e o console mesmo assim recusa o jogo, ou uma atualização ou conteúdo adicional dele no cartão SD ou na memória do console está danificado, ele aparece como os outros, mas o PlayGuard nunca oferece remover o jogo inteiro: no máximo a atualização ou um conteúdo adicional.

**O que ela encontra:** nome e ícone ilegíveis, o próprio jogo faltando por trás da atualização, nada mais instalado, arquivos faltando, dados corrompidos encontrados pelo console, um firmware mais novo exigido pelo jogo ou só pela atualização dele, chaves novas demais para o firmware, uma licença (ticket) faltando, o console pedindo uma atualização que foi removida, o cartão SD ilegível, uma inicialização recusada pelo console. Quando o console recusa uma das perguntas do próprio PlayGuard sobre um jogo, o jogo aparece como *Verificação incompleta* (um aviso, com só uma nova verificação oferecida): uma chamada que falha nunca é tomada como algo faltando, e nunca leva a uma remoção.

**A lista tem uma seção por saída**, cada uma com sua contagem e o que fazer, os jogos com o mesmo problema juntos (dois jogos com o mesmo nome são diferenciados pela versão ou pelo ID do título):

| Seção | O que contém |
|---|---|
| **Reparáveis aqui** | O que o PlayGuard repara |
| **A verificar** | Dados de que o console suspeita: a verificação diz se é preciso instalar o jogo de novo |
| **Reinstalar** | Arquivos sumidos ou inutilizáveis, ou dados encontrados corrompidos: remover e depois instalar de novo |
| **Firmware ou cartão SD** | O jogo está bem, o console não |

- **Verificar os dados:** o que a verificação de dados encontrou fica com o jogo até outra versão ser instalada: corrompidos, ele passa para *Reinstalar* como *Danificado (verificado)*, com a data e o código do console; intactos, ele sai da lista. *Verificar estes jogos* verifica toda a seção *A verificar*, um jogo depois do outro em uma única caixa de diálogo, com as capas deles acima (*jogo 2 de 5*), e depois diz quantos estão corrompidos, intactos ou não puderam ser verificados, com a remoção dos corrompidos à mão.
- **Vários jogos de uma vez:** Ⓨ seleciona jogos (uma marca de seleção na frente); a partir do primeiro selecionado, uma linha acima das seções diz quantos, e A nela também seleciona uma seção inteira; depois, uma ação para todos: verificar os dados ou removê-los (a lista deles salva antes, uma pergunta, um PIN).
- **Remover vários:** as capas flutuam para longe à medida que cada jogo sai (um "!" coral em um que fica), a barra com um segmento por jogo (até 20); no final, quantos foram removidos e quanto espaço isso liberou, e a caixa de diálogo fecha sozinha. Se sobrar algum: as capas deles contornadas em coral, e *Tentar de novo* para eles.
- **Em *Reinstalar*,** a lista pode ser salva (JSON e texto, na pasta de exportações: nome, ID do título, versão, problema), e todos podem ser removidos de uma vez depois de uma pergunta e um PIN: a lista é salva antes, e depois os jogos são removidos para que um instalador não os conte mais como instalados.
- **As ações:** quando uma ação é a solução, ela é o primeiro botão da caixa de diálogo; as outras vêm em seguida: aceitar de novo a versão instalada (quando o console pede uma atualização removida), remover só a atualização ou um conteúdo adicional, verificar se os dados estão corrompidos (a verificação do próprio console, com o progresso e Cancelar) ou remover o jogo.
- As versões aparecem como o jogo as mostra (*versão 1.4.0*, *atualização nº 4*); depois de um reparo, uma mensagem rápida diz se o jogo voltou a funcionar. Os dados salvos sempre ficam; cada mudança está no histórico de alterações.
- **Quando ela verifica:** a última verificação aparece na hora; depois, só os jogos cuja entrada mudou são verificados de novo (todos os jogos uma vez por dia, depois de uma atualização do firmware, ou com Ⓧ *Verificar de novo*), cada um mostrado assim que é verificado. Ⓧ *Verificar de novo* abre uma caixa de diálogo: as capas dos jogos sendo folheadas, uma barra e a contagem; *Cancelar* para depois do jogo em andamento, e o que foi verificado fica. Sem nenhum jogo listado ainda, as capas vão passando no cartão enquanto ela verifica.
- **Tudo certo:** um cartão diz quantos jogos parecem bem e quando foram verificados, com um único *Verificar de novo* (o rodapé não o repete) e, abaixo dele, *Todos os jogos* (o que a aba Atividade lista). Quanto tempo a verificação levou vai para o relatório de diagnóstico, não para a tela.
- Vários jogos com problema ao mesmo tempo apontam para o cartão SD ou para um jogo instalado pelo outro armazenamento (sysMMC / emuMMC).
- Ⓡ mostra os jogos como **lista** ou como **capas** (ícone, nome e problema; a escolha é mantida), como em *Todos os jogos*.

### Versões do sistema e informações

- **Firmware, Atmosphère, hekate** (quando o `bootloader/update.bin` dele está no cartão SD) **e sys-patch** (quando está instalado; a versão dele vem do `config/sys-patch/log.ini` dele), cada um em uma linha de *Versões do sistema* com a versão instalada, que fica âmbar quando a última busca de atualizações encontrou uma mais nova (guardada no cartão SD em `cache/sys_latest.json`, para a linha a mostrar na hora em que o PlayGuard abre, antes de qualquer nova busca), indicada depois dela (*23.0.1 · 23.1.0 disponível*, com quantas versões atrás quando é mais de uma); quando o firmware mais recente precisa antes de um Atmosphère ou hekate mais novo, ou ainda não tem suporte deles, as notas de versão do firmware (Ⓐ) e o sino de notificações dizem por quê. Na tela das notas de versão, o aviso do firmware (por que ele precisa de um Atmosphère ou hekate mais novo) só aparece na aba da versão que precisa dele, e uma versão mais nova do firmware, do Atmosphère ou do hekate tem um botão para abrir o **AIO Switch Updater** (para baixar ou atualizar) e, no caso do firmware, o **Daybreak** (para instalar), cada um só quando o `.nro` dele está no cartão SD; o PlayGuard passa a vez para ele (como o *O universo Boréale* faz) quando foi aberto pelo menu homebrew, senão diz para abri-lo de lá.
- **Notas da versão:** Ⓐ em cada um as abre: uma aba para a versão instalada, uma para cada versão mais nova (no máximo cinco) e versões mais antigas nas abas que sobram (seis no total; Ⓛ / Ⓡ passam de uma para a outra), abrindo na seguinte, com etiquetas (uma marca de seleção para a versão instalada, um brilho para uma mais nova, o firmware mais recente que ela suporta, correções de segurança, controle parental alterado), as notas como publicadas (em inglês), *Ver online* (um QR code) e quando foram baixadas. As do Atmosphère, do hekate e do sys-patch vêm das versões deles no GitHub (as do sys-patch de `impeeza/sys-patch`), as do firmware do switchbrew; elas ficam guardadas no cartão SD para leitura offline e são baixadas de novo uma vez por dia (Ⓧ agora).
- **Compatibilidade**, em *Informações*: se o PlayGuard foi verificado neste firmware, em âmbar quando não foi (Ⓐ diz mais). Depois, o **armazenamento** (emuMMC ou sysMMC: Ⓐ avisa quando o outro sistema tem seu próprio controle parental).
- O **número de série real** do console, com o meio mascarado, em uma única linha (âmbar no emuMMC quando o Atmosphère não o mascara, o que Ⓐ explica primeiro): quando mascarado, lido do backup PRODINFO que o Atmosphère guarda em `atmosphere/automatic_backups/` (o deste console, pelo ID do dispositivo, quando o cartão SD tem vários). Ⓐ o mostra inteiro e de onde ele vem.
- **Patches de jogos** (sys-patch ou arquivos de sigpatch, recomendando o sys-patch quando só arquivos são usados: em âmbar quando algo precisa de atenção, que Ⓐ explica).

## Conexões — Home Assistant, seu servidor, os componentes, os outros homebrews

*[Experimente no simulador ›](https://guard.boreale.dev/simulator/?tab=connections&utm_source=github&utm_medium=docs)*

O que liga este console a outra coisa, uma linha para cada com o estado no fim: *Home Assistant*, os seus *Servidores Lantern*, os *Componentes* que o PlayGuard instala e *O universo Boréale*. Há também os *Apps vinculados* de outros autores e os *Apps e companheiros* que acompanham o PlayGuard.

### Home Assistant

*Home Assistant ›*, a primeira linha da aba *Conexões*: uma conexão opcional com um broker MQTT e o Home Assistant na sua rede local, configurada pelo app e desativada por padrão ([o guia do Home Assistant](../home-assistant.md), em inglês). Até ser configurado, a tela só oferece *Conectar este console* e *Integração do Home Assistant* (códigos QR que instalam a integração PlayGuard pelo Marketplace e adicionam o console; depois de instalada, a versão dela e a mais nova). Em seguida, uma linha para cada coisa:

- **Conexão**: como está a conexão, ao vivo. Dentro dela, o endereço, o usuário e a senha do broker e o nome do console: a tela que os outros homebrews Boréale compartilham.
- **Dados publicados**: o que vai para o broker além do controle parental, com uma chave para cada coisa (tempo de jogo, jogos e seus ícones, o console, a rede, o hardware, o número de série, os relatórios de diagnóstico).
- **Ordens recebidas**: perguntar no console, executar ou recusar; e se elas podem mudar o tempo de jogo (sim, por padrão).
- **Pedidos de tempo** (desativado por padrão, ativado com o PIN): permite que a criança peça mais tempo na tela da criança. Com ele ativado, sua resposta no Home Assistant é aplicada sem pergunta no console, mesmo com *Perguntar no console*; só com um broker na Internet sem TLS ainda há confirmação ali. Se as ordens forem recusadas, os pedidos também.
- **Sincronizar agora**: tudo é publicado de novo.
- **Avançado**: o estado completo, o registro (uma tela própria: filtrar, exportar), o ID do console, a versão do MQTT, o prefixo dos tópicos, a descoberta pelo Home Assistant (em cinza quando a integração do Home Assistant está presente: quem decide é a opção dela, Ⓐ diz qual) e, enquanto ela estiver ativada, o prefixo dela.

### Consoles vinculados

Vincule os consoles em que a mesma criança joga, por exemplo um Switch e um Switch 2: eles mantêm as mesmas configurações de tempo de jogo e dividem o limite de cada dia. Um vínculo é pedido aqui e aceito no outro console, cada um com o seu PIN.

- **Quem joga**: indica qual conta de um console é a mesma pessoa que qual conta de outro. O PlayGuard propõe as contas com o mesmo nome e não associa nada sem a sua confirmação. Se os nomes forem diferentes, Ⓐ em uma conta oferece *Mesma pessoa que…* ou *Deixar separada*, e Ⓐ em uma pessoa associada a separa. As contas de outro console aparecem depois que ele enviar o tempo de jogo. A tabela é apagada quando os consoles são desvinculados.
- **Configurações do grupo**: os limites diários, o horário de dormir, o limite semanal e as pausas são os mesmos em cada console vinculado. Mude em qualquer um deles ou pelo Home Assistant: a mudança vale para todos assim que o PlayGuard for fechado neles. O tempo extra dado hoje vale para o grupo e conta uma vez só; *Encerrar o jogo por hoje* fica no console onde for escolhido. O que é jogado em um é descontado dos outros: com 2 h por dia, 40 minutos no Switch deixam 1 h 20 no Switch 2.
- **Margem offline**: O que um console ainda pode jogar do tempo em comum quando perdeu os outros (sem rede, broker parado). Enquanto isso, os outros consoles reservam o mesmo tempo para ele, para que o grupo nunca jogue mais do que o tempo em comum. Um console em modo de repouso ou desligado custa, portanto, a margem dele aos outros até voltar. Com 0, nada é reservado, e um console sozinho não joga mais.
- **Parte reservada para um console nunca online**: Uma parte do tempo em comum reservada para um console que nunca fica online e, por isso, não pode ser vinculado: ele mantém o próprio limite fixo, e essa parte é descontada do tempo em comum dos outros.
- A hora de dormir pode mudar de um dia para o outro, e também são compartilhados o que acontece quando o tempo acaba (software suspenso ou só um aviso) e o alarme de *tempo esgotado*; *Configurações do grupo*, nesta tela, mostra os três. Ele fica no console onde é dado quando este foi parado por hoje ou está bloqueado ou em um dia sem limite.
- **As ordens do Home Assistant para todo o grupo** (tempo extra, margem offline) são executadas na hora quando o console que as recebe executa ordens sem perguntar. Com *Perguntar no console*, o PlayGuard diz o que a ordem muda em todos os consoles vinculados e pede o PIN parental; se recusada, nada muda em lugar nenhum. O tempo extra enviado a um só console vinculado e confirmado nele também é do grupo. A ordem espera o PlayGuard estar aberto naquele console.
- Um vínculo vale quando os dois consoles o confirmaram. Com três consoles, cada par é vinculado: aceite os pedidos mostrados aqui.
- Um console em modo de repouso, desligado ou sem rede custa aos outros a sua margem offline até voltar. O PIN nunca é compartilhado.
- Se o outro console recusar, a linha desse console diz *Recusou o pedido*; Ⓐ pede de novo. Um backup completo nunca restaura o vínculo: se o console do backup estava vinculado e este não, a restauração avisa. Peça então o vínculo por um console que continue no grupo, para manter as configurações dele; se este console substitui outro, desvincule o antigo por lá. A lista fica em `nand/<system>/group.json`, lida pelo agente ([o protocolo](../sync-protocol.md#files-on-the-sd-card)); o histórico registra cada mudança como *Consoles vinculados*.

### No seu próprio servidor

- **No seu próprio servidor** (*Servidores Lantern ›*): com um servidor Lantern seu que guarde os backups dos aplicativos (o Lantern ainda é um rascunho), o PlayGuard envia a ele este mesmo backup completo, criptografado antes no console: o servidor não consegue ler. *Procurar nesta rede* (servidores em `https://`) ou *Digitar o endereço* (`https://`, ou `http://` para um servidor da sua rede local, [sem criptografia](#sem-criptografia)); a entrada é aprovada em um celular ou com um código de convite. Cada servidor tem então um cartão com o estado dele e uma página própria: as mensagens, uma seção *Serviços*, o nome, os endereços, o lugar na lista e *Remover este servidor*.
  - **Serviços**: o que esse servidor pode fazer com este console, cada um ativado ou desativado aqui: *Backups criptografados*, quando o servidor os oferece, e *Compartilhamento com o servidor*. Uma linha diz se o serviço está ativado, desativado, proposto pelo servidor ou exigido por ele. Só um servidor por vez guarda os backups, quer o PlayGuard o use ou não para o resto; ativá-los em outro lugar os leva para lá. Um servidor que exige os backups diz isso antes de pedir um código, e um console já conectado nunca é bloqueado. Desativar um serviço exigido que você aceitou ao conectar avisa antes: o PlayGuard então não usa mais esse servidor até ele ser reativado. As *Mensagens* também ficam ali: no servidor em uso, a linha abre a conversa (as configurações das mensagens ficam a um botão); em outro, essas configurações. Os *Servidores parceiros*, quando o servidor indica algum, também podem ser desativados ali.
  - **O que eles contêm**: *O que meus backups contêm*, na tela *Backups criptografados*, permite escolher as partes que vão: histórico de jogo, controle parental, pausas e limite semanal, perfis, configurações do PlayGuard, nomes escolhidos, imagens escolhidas, quem joga os homebrews. No começo todas estão marcadas, e o backup continua sendo um único arquivo. Uma parte marcada que não possa ser lida interrompe o backup, que avisa, para que nenhum saia incompleto sem você saber. Um servidor guarda só um certo número de backups por console: depois de outros tantos novos, os mais antigos e mais completos somem. Restaurar um que não tenha uma parte mantém o que o console tem dela.
  - **Recuperar só uma parte**: ao restaurar um backup com dois tipos de dados ou mais, primeiro pergunta quais recuperar, com o tamanho de cada um. Só esses são baixados; depois o PlayGuard mostra o que mudaria, como em um arquivo.
  - **O que é informado ao servidor**: nada, por padrão. Um servidor pode pedir para saber os tipos de dados de cada backup e a versão do PlayGuard (nunca um nome, uma contagem ou um tamanho): uma caixa diz isso, desmarcada quando o servidor oferece, marcada quando ele propõe. Um servidor que exige isso não aceita backups novos sem; os que ele tem ainda podem ser restaurados ou removidos. Os backups continuam criptografados de qualquer forma. Onde isso é exigido, o PlayGuard envia sozinho e não deixa nada para o agente do console terminar.
- **Um acesso suspenso:** o cartão e a página do servidor avisam, com o motivo e a data de término dados pelo dono, e a conversa com ele continua aberta a menos que ele a tenha fechado: você pode ler e responder, enquanto os backups e o compartilhamento esperam. Parear o console de novo não remove a suspensão: este console é reconhecido. Um servidor que não dá motivo mostra só a suspensão.
- **Enquanto um backup é enviado**: em que ponto está, as etapas, os bytes e os limites do servidor, e o que ele contém, parte por parte com o tamanho. Sair da tela não o interrompe, e não começa um segundo; o PlayGuard precisa ficar aberto, porque o agente em segundo plano não envia backups. *Ver o conteúdo* em um backup da lista mostra o mesmo. Um código a aprovar em um celular continua o mesmo quando você sai da tela dele e volta, enquanto durar, e um acesso que quem administra o servidor suspendeu avisa isso.
- **Uma só lista para todos os apps Boréale**: um servidor adicionado, conectado ou removido aqui fica assim nos outros (Pulka), com um acesso por servidor para este console. O servidor lista o console uma vez, com um só nome, e entrar pede os direitos de todos os apps (biblioteca e saves incluídos). O que você aceita enviar (backups, compartilhamento) continua sendo de cada app. O PlayGuard fala com um servidor por vez, marcado como *Usado aqui* na lista: com vários, *Usar este servidor aqui* na página de um servidor escolhe qual. Entrar em outro não muda isso.
- Na primeira vez, o PlayGuard pede sua concordância e mostra uma **frase de recuperação** para escrever em papel; três dos grupos dela são pedidos de novo. Sem ela, e sem um console que ainda a guarde, ninguém consegue abrir estes backups. Depois sai no máximo um por dia, ao iniciar o PlayGuard se algo mudou, ou na hora com *Fazer backup agora*. O sino avisa quando o servidor recusa um. Restaurar segue os mesmos passos de um arquivo, também em outro console depois de digitar a frase. Com o agente instalado (Switch 1), o agente termina um backup que ainda está saindo quando o PlayGuard é fechado, e a tela diz quando você pode fechá-lo. O que não conseguiu sair espera em *Meus backups*, com *Enviar agora*; na próxima abertura, o PlayGuard diz se o agente o enviou, e ele desiste depois de três dias. É preciso um servidor cujo certificado seja garantido por uma autoridade pública, não um cuja chave tenha sido fixada.
- Um console que entrou antes de o servidor guardar backups de aplicativos entra mais uma vez para obter esse direito: o PlayGuard avisa. *Parar os backups* mantém ou apaga os do servidor; *Remover este servidor* remove o servidor, em todos os apps Boréale do console, o que retira o acesso deste console e apaga o que ele compartilhava; se não responder, o PlayGuard diz onde remover o acesso.
- **Mensagens** de quem administra esse servidor, quando ele as tem: *Mensagens* também aparece ali, atrás do PIN, para lê-las, responder e escrever. O PlayGuard procura as novas ao iniciar e depois a cada poucos minutos, e as indica no sino; uma mensagem também pode aparecer como aviso breve ou faixa na tela principal, ou em tela cheia ao iniciar o PlayGuard, se você permitir para esse servidor. Nunca por cima de um jogo, da tela de bloqueio, da tela da criança ou das configurações do controle dos pais. *Configurações das mensagens* decide tudo isso, e o servidor só fica sabendo quais você viu se você concordar. Um console conectado antes entra de novo para tê-las: o acesso antigo é então retirado do servidor. A resposta a um pedido de jogo fica nessa lista, sem alerta.
- **Compartilhamento com o servidor**, quando o servidor pede: uma tela diz o que o console enviaria, o que o servidor faz com isso e por quanto tempo, e depois *Ativar tudo*, *Escolher* ou *Não, obrigado*. O PlayGuard pode dizer o sistema (a versão, o modelo do console, o Atmosphère e o agente Boréale), os minutos jogados por semana e por jogo, todos os jogadores juntos, e quais mensagens você viu. Nunca o dia nem a hora, quem jogou, um homebrew ou o número de série. Nada sai antes do seu acordo; depois, no máximo uma vez por dia e após uma mudança. O PIN é pedido para aceitar, nunca para parar, e o que você desliga é apagado do servidor.
- **O que um servidor exige**: quem o administra pode exigir parte do compartilhamento, ou propô-la. O PlayGuard então mostra a lista antes de pedir um código: o exigido fica travado, o proposto começa em *Sim*, e nada é aceito antes da sua resposta. Se você recusar, nada é enviado e o console não se conecta. Enquanto o código aguarda, a tela diz em que pé está e quanto tempo falta. Um servidor que passa a exigir mais de um console conectado avisa, com a data a partir da qual vale; quando passa a valer, a tela dele indica que aguarda seu consentimento. *Mensagens* e *Backups criptografados* continuam ali: dizem o que está esperando e levam ao que o servidor pede, e o que você estava fazendo é então feito de novo. *Ver o que ele pede*, na página do servidor, faz o mesmo. Se você recusar, ou parar algo que ele exige, o PlayGuard não chama mais esse servidor, sem apontar falha; a mesma linha o recupera.
- **Outro servidor da mesma pessoa**: quem administra um servidor pode indicar os outros que tem. O PlayGuard pergunta uma vez, com o nome, o endereço e o servidor que o indica, logo depois de uma entrada ou pelo sino (*Mais tarde* o deixa lá). Um sim o adiciona sem digitar nada; o que você compartilha é perguntado de novo para ele. Um não é guardado e pode ser mudado na lista de servidores.
- **Em manutenção**: quando quem administra o servidor anuncia uma, a tela dele diz isso e até quando, com as palavras de quem administra. O sino também diz, e um aviso breve aparece quinze minutos antes. Enquanto isso nada se perde: o acesso, as mensagens e os backups são mantidos, o PlayGuard volta a perguntar sozinho e *Tentar de novo* pergunta na hora.

#### Sem criptografia

O PlayGuard usa `https://` e TLS sempre que pode, e só acessa um servidor ou um broker sem eles depois da sua concordância.

- **Um servidor Lantern em `http://`**: aceito só para um servidor da sua rede local, nunca um na Internet. Digitar o endereço pergunta antes: *Recusar*, *Desta vez* ou *Sempre para este servidor*. O cartão dele passa a dizer *Sem criptografia*, e a página permite retirar a concordância. Um servidor pareado em `https://` nunca é chamado em `http://`, e a descoberta e os convites continuam em `https://`. Quem estiver na sua rede pode então ler o que passa, inclusive o código de pareamento, e mudar o que o console baixa: compare a chave mostrada no console com a que o servidor mostra quando você o aprova.
- **Um broker MQTT sem TLS**: salvar um, ou desativar *TLS*, pergunta antes: *Recusar* ou *Sempre*. A senha do broker vai sem criptografia a cada conexão, e quem a ler pode enviar ordens. Um lembrete *Sem criptografia* fica então na linha e na tela do Home Assistant; uma configuração já em uso continua funcionando.
- **Um broker na Internet sem TLS**: toda ordem é confirmada no console, mesmo com *Executá-las de imediato*, e os [consoles vinculados](#consoles-vinculados) deixam de sincronizar. O agente do console precisa estar atualizado para reter as ordens assim: o PlayGuard avisa quando ele é antigo demais.

### Componentes

A linha *Componentes* da aba *Conexões* mostra o nome dos pequenos módulos que o PlayGuard instalou, ou diz em âmbar qual deles precisa de algo. Ⓐ abre a lista deles: o **agente Boréale**, compartilhado por todos os homebrews Boréale, que mantém a conexão com o broker quando o PlayGuard está fechado, recebe ordens e procura atualizações; o **módulo de recuperação**, para um PIN esquecido com um limite de 0 minuto; e, no modo de desenvolvedor, a ferramenta de medição da Boréale (em um Switch 2, essa tela só existe no modo de desenvolvedor, com a versão da ferramenta para esse console, e só há a verificação do relógio do agente depois de instalado). *Verificar agora* procura versões novas, *Verificar todos os dias* faz isso sozinho. Com o agente instalado, *Agente Boréale: verificações de rede* define o que ele consulta enquanto o PlayGuard está fechado: versões mais novas e, uma vez por dia, o relógio em relação a um servidor de horário (ambos ativados por padrão); o servidor de horário é o mesmo de *Tempo de jogo › Relógio de rede*, e escolhê-lo em um dos lugares muda os dois.

Cada componente tem sua página:

- **o que está instalado e o que é oferecido**: a cópia incluída no PlayGuard (sem precisar de computador nem de conexão), ou uma versão mais nova do GitHub, conferida com o checksum dela antes de substituir qualquer coisa;
- **se combina com este PlayGuard**: *Compatível*, *Compatível, ainda não testado*, ou a versão do PlayGuard que ele exige. Quando a mais recente precisa de um PlayGuard mais novo, é oferecida a que serve, e *Atualizar o PlayGuard* está na mesma página. *Versões e compatibilidade* lista as conhecidas ([a matriz completa](https://github.com/boreale-labs/boreale-link/blob/main/docs/compatibility.md), em inglês);
- **voltar à versão anterior**, guardada no cartão SD depois de uma atualização, iniciar ou parar o agente, remover.

O agente é substituído na hora: quando o novo não responde em 10 segundos, o anterior é colocado de volta. O módulo de recuperação só age quando o console inicia: *Reinício necessário* fica até ele ser reiniciado. Cada mudança pede o PIN quando *Proteger o PlayGuard com o PIN* o faz. Um agente que vem de uma compilação de desenvolvimento mostra o commit dela (*main 2bef168*), nunca o número de uma versão.

### Apps vinculados

*Apps vinculados ›* é onde você decide quais apps de **outros autores** podem usar a conexão do console com o seu broker, por meio do agente Boréale. O PIN parental é pedido antes de abrir a tela e antes de cada alteração. A linha diz quantos estão permitidos ou, em âmbar, quantos esperam.

Um app que pede pela primeira vez fica esperando. A página dele mostra como se chama, a versão e como foi iniciado; você escolhe o que ele pode fazer (**Enviar informações** ao broker, **Receber comandos** dele) e depois *Permitir* ou *Recusar*. *Remover o acesso* fecha a conexão e apaga o que ele deixou no broker. O agente aplica a decisão em poucos segundos. A página também diz o que o app fez com o agente: a última atividade (ou *Nenhuma atividade*), a última recusa e as linhas mais recentes no registro do agente, com o que enviou e os comandos recebidos. Um app que se apresenta de outro jeito (depois de algumas atualizações) pergunta de novo. A tela também avisa quando o agente falta, está parado ou é antigo demais.

Essa permissão não prova quem é um app: os iniciados pelo menu homebrew parecem todos iguais, e qualquer app pode ler e alterar o cartão SD. Permita só o que você mesmo instalou. O Pulka, quando instalado e publicando, entra sem perguntar. Os autores encontram a interface na [documentação do Boréale Link](https://github.com/boreale-labs/boreale-link/blob/main/docs/relay.md) (em inglês).

### Apps e companheiros

*Apps e companheiros ›* reúne o que acompanha o PlayGuard: homebrews e páginas web **feitos por outros**, cada um marcado como *não é da Boréale*, e a integração do Home Assistant. Cada um tem o endereço em um QR code para escanear; nesta tela nada é baixado, instalado ou permitido. Ela diz se um app está no cartão SD ou já vinculado; quando não tem como saber, não diz nada. A lista vem com o PlayGuard e é atualizada a partir de boreale.dev no máximo uma vez por dia.

### O universo Boréale

*O universo Boréale ›* abre a tela comum a todos os homebrews Boréale. Ela lista os outros homebrews da família instalados no console, à medida que cada um se registra ao iniciar (`config/boreale/apps/`), com a versão, e depois os sites da Boréale, cada um com sua utilidade e, enquanto não é lançado, seu estado (prévia, rascunho, em breve). Ao lado da lista, o endereço da linha escolhida aparece em um código QR para ler com o celular; Ⓐ em um site o amplia. Ⓐ em um homebrew o inicia assim que o PlayGuard fecha; quando o PlayGuard não foi aberto pelo menu homebrew, uma mensagem diz para abri-lo de lá. Um homebrew apagado do cartão SD sai da lista. A linha mostra os homebrews instalados.

## Backups — as cópias das configurações, e o que o PlayGuard mudou

*[Experimente no simulador ›](https://guard.boreale.dev/simulator/?tab=backups&utm_source=github&utm_medium=docs)*

Cinco linhas: *Histórico de alterações* (quantas mudanças estão registradas), *Fazer backup das configurações* (o dia do último backup, em âmbar quando não há nenhum ou nenhum há 30 dias), *Restaurar um backup…*, *Backup completo* e *Backups mantidos*.

### Histórico de alterações

- As 500 alterações mais recentes feitas pelo PlayGuard (limites, nível de restrição, PIN, desbloqueios, desvinculação, o relógio, restaurações, pausar ou retomar a contagem …) e o que ele viu mudar fora dele, agrupadas por dia (*Hoje*, *Ontem*, depois o dia e a data), com o horário e de onde veio; um limite alterado para um único dia cita esse dia.
- Uma alteração **recusada** pelo console também aparece, em âmbar, com o erro do console e o que foi tentado (nunca restaurada: nada mudou).
- *Mostrar* mantém um tipo (tempo de jogo, restrições, segurança e app, visto fora do PlayGuard, recusado pelo console); *Exportar o que é mostrado* grava em `exports/` como CSV, JSON, XLSX ou PDF.
- Ⓐ em uma alteração a mostra e, para um valor, **restaura o anterior** — com o mesmo desbloqueio e o mesmo PIN de qualquer mudança, avisando se ele mudou desde então.
- Cada alteração guarda a versão do PlayGuard que a fez (uma versão de desenvolvimento: indicada como tal, com o commit e, para a build de um pull request, o número dele); uma alteração registrada por uma versão mais nova do PlayGuard aparece como *Outra alteração*.

### Backups

- **Fazer backup / restaurar as configurações** no cartão SD: nível de restrição, configurações personalizadas, modo VR, sistema de classificação, limites diários, o alarme "Tempo esgotado" (com as ações avançadas ativadas), e o bloco bruto do temporizador para registro — nunca o PIN.
- Uma restauração lista o que o backup contém, cada configuração com “agora → backup”, e deixa escolher o que é regravado (o que difere já vem marcado; o que já é igual só é listado). Uma única confirmação nomeia o que será gravado; os limites diários continuam passando pelo desbloqueio do tempo de jogo. Os forwarders que não estão mais no menu HOME são mais um item. Nada a mudar: ela só avisa, sem desbloqueio e sem gravar nada. Um alarme de hora de dormir que o backup tinha ativo aparece como não restaurado.
- **Backups mantidos**: quantos backups das configurações ficam no cartão SD; o mais antigo é excluído depois de cada novo. Os backups completos não contam.
- **Tudo em um arquivo** (*Backup completo › Salvar tudo em um arquivo*): as configurações do PlayGuard, o controle dos pais, o histórico de jogo de cada sistema e conta com os totais do console, os homebrews e quem os joga, os nomes e as imagens escolhidos, os perfis, as pausas e o limite semanal. Um só `.zip` em `config/boreale/playguard/full_backups/`, verificado depois de gravado, para copiar para um computador. Nunca inclui o PIN nem a forma como o PlayGuard o pede, os servidores, nem os tokens do Home Assistant, do Lantern e do GitHub.
- **Restaurar de um arquivo…** verifica primeiro o arquivo inteiro: danificado, ou feito por um PlayGuard mais recente, ele é recusado e nada muda. Diz o que mudaria, deixa escolher as partes, pede o PIN e, antes de gravar, salva o que está aqui agora na mesma pasta (ficam os três últimos). No console que fez o arquivo (cartão SD perdido), o histórico de jogo volta a ser o dele; em outro console, ou depois de restaurado de fábrica, volta como uma importação que *Atividade › Importar* remove de uma só vez. Você diz qual conta daqui é qual; um dia que já está aqui fica, e o mesmo arquivo duas vezes não muda nada.
- O tempo jogado antes do histórico diário volta como um só número por jogo, contado apenas no total de sempre.
- **No seu próprio servidor:** o mesmo backup completo, criptografado antes no console, pode ir para um servidor Lantern ([Conexões](#no-seu-próprio-servidor)).

## Preferências

*[Experimente no simulador ›](https://guard.boreale.dev/simulator/?tab=preferences&utm_source=github&utm_medium=docs)*

O que configura o próprio PlayGuard: um menu de poucas linhas, cada uma dizendo o que está definido agora e abrindo uma tela curta. Uma configuração que não faz nada com as outras do jeito que estão não é mostrada, e mantém seu valor. **?** ao lado de um nome: a ajuda dele (**ZL**).

- **Aparência**:
  - **Aparência**: o visual do PlayGuard, aplicado na hora. *Horizonte* é o de uma instalação nova; uma atualização mantém o visual em uso. Cada visual vem com suas cores: *Horizonte* com sua própria paisagem, *Boréale* e *Mosaico* com a paleta *Paisagem*, a menos que outra paleta tenha sido escolhida antes com esse visual: nesse caso ela volta com ele. As paletas que não combinam com um visual ficam fora da lista: as que têm uma imagem, *Paisagem* ou um tema seu, com *Horizonte* e com o visual do sistema. Configurações: `look_extra` e `theme_file` em [config.md](../config.md) (em inglês).
    - *Boréale* tem uma barra lateral com todas as abas.
    - *Mosaico* coloca o dia, a semana e as regras em grandes blocos sobre uma paisagem.
    - *Horizonte* (o padrão) mostra todo o app sobre uma paisagem, ao amanhecer com o tema claro e à noite com o escuro. **L** e **R** passam entre três lugares. *Hoje*: o dia ao longo da margem, o que foi jogado e a hora do fim, o tempo extra mostrado antes de ser dado. *Semana*: os últimos sete dias em barras, o limite pontilhado e ao lado os jogos do dia escolhido. *Regras*: o limite de cada dia como um arco na margem, alterado ali com o direcional e salvo com ＋. **＋** abre as sete seções em um painel, e ao fechar uma seção você volta a ele. Na tela da criança, a luz cruza o céu conforme o tempo passa; na hora de dormir, a casa se apaga sob a lua.
    - *Nativo* o veste com o visual do sistema (Switch, Windows, macOS, GNOME), quando o Aurore tem um perfil para ele.
  - **A paleta**: as cores do próprio PlayGuard (*Padrão*), as paletas que vêm com ele (Paisagem, a noite ou o amanhecer dos sites da Boréale atrás de cada tela, alto contraste escuro e claro, Oceano, Ametista, Areia, uma para cada estação e data comemorativa, e *Conforme a estação*, que segue o calendário) ou um tema seu copiado para `config/boreale/playguard/themes/` no cartão SD, aplicada na hora: um arquivo, ou uma pasta com imagens (um fundo atrás de cada tela, um logo, a imagem da tela de carregamento, decorações, partículas que só flutuam quando *Efeitos visuais* permite movimento). Cada linha da lista mostra as cores da paleta e o motivo dela. Como escrever um: [themes.md](../themes.md) (em inglês).
  - **Tema**: escuro por padrão, claro ou o do console; **Efeitos visuais**: veja acima.
  - **Decoração sazonal** (ativada por padrão): com *Horizonte*, a paisagem veste as festas do ano, as do seu idioma: no Natal, neve, uma cidade iluminada ao pé das montanhas, a grande árvore e um trenó de vez em quando; depois, o Ano-Novo, a Epifania e as outras, sempre atrás dos textos. As outras aparências têm, de 1 a 28 de dezembro, uma guirlanda de luzes no topo, pinheiros embaixo, neve e um trenó. Todas mostram uma saudação em 24, 25 e 26 de dezembro. Desativada, as telas ficam sóbrias seja qual for o dia.
  - **Mesma aparência dos outros homebrews Boréale** (ativado por padrão): o idioma, o tema, o tamanho do texto e os efeitos visuais são compartilhados com os outros homebrews Boréale do console (`config/boreale/prefs.conf`). Na abertura, o PlayGuard adota os que outro homebrew escolheu, e uma mudança feita aqui chega aos outros quando eles abrirem de novo. Desativado, o PlayGuard mantém os seus.
- **Idioma e calendário**:
  - **Idioma**: todos os idiomas do console, ou o do próprio console.
  - **A semana começa em**: o primeiro dia da semana, seguido pelos dias do tempo de jogo, pelas horas de jogo dos últimos 7 dias e pelos alarmes de hora de dormir por dia. Até você escolher, é o dia que o idioma indica (domingo para inglês, francês canadense, japonês, coreano, português e chinês; segunda-feira para alemão, espanhol, francês, italiano, holandês e russo); mudá-lo move os dias, não os limites.
- **Texto**: automático, normal, maior ou muito grande.
- **Na inicialização**:
  - **Iniciar na tela da criança**: o PlayGuard abre na tela da criança (*A tela da criança*), desativado por padrão; o responsável entra com Ⓐ e o PIN.
  - **Abrir em**: a aba em que o PlayGuard abre (*Hoje* por padrão; um valor que esta versão não conhece volta para *Hoje*). Não aparece enquanto a tela da criança vem primeiro.
  - **A introdução** na abertura: a tela de carregamento (o ícone com o anel girando, a barra, o mostrador do Cadran à direita) por 0,8 segundos (ativada por padrão; Ⓐ *Pular* a encerra, Ⓑ *Sair* fecha o PlayGuard, ambos indicados nas dicas; desativada, o PlayGuard abre assim que estiver pronto).
- **Controles e suspensão**:
  - **Luz dos controles (botão HOME)** (ativada por padrão): enquanto algo demorado está em andamento (uma atualização, uma restauração, uma importação de atividade), a luz HOME de um Joy-Con direito ou de um Pro Controller pulsa; ela pisca duas vezes quando a tarefa terminou bem, três vezes quando falhou, até você ver a mensagem, e fica acesa quando o console precisa ser reiniciado (o módulo de recuperação foi atualizado, arquivos de sigpatch foram postos de lado) até ele reiniciar. Ativar a chave mostra uma piscada. O controle do modo portátil não tem luz HOME.
  - **Resposta tátil (vibração do controle)** (ativada por padrão): uma vibração curta quando você confirma uma escolha importante e quando uma tarefa termina ou falha. Nunca na navegação.
  - **Manter o console acordado (gasta mais bateria)** (desativado por padrão): o console não entra em modo de espera sozinho enquanto o PlayGuard está aberto. As tarefas longas (uma atualização, uma restauração, uma importação) o mantêm acordado por conta própria, seja qual for esta configuração, e soltam quando terminam.
- **Notificações**: os tipos de notificações (veja [acima](#como-as-entradas-se-comportam)), e:
  - **Um lembrete mensal para apoiar o PlayGuard** (ativado por padrão, nunca no primeiro mês nem logo depois de uma atualização; *Não mostrar de novo* no lembrete ou esta chave o desativa de vez, inclusive nas atualizações).
- **Barra lateral**, com um visual que tenha uma (*Boréale*, *Nativo*): como ela se recolhe, e:
  - **Abas da barra lateral**: uma chave para cada aba, menos *Hoje* e *Preferências*, que sempre ficam. Desativada, a aba sai da barra lateral na hora (e o separador acima dela quando era a última do grupo); as configurações e os dados dela são mantidos, e o sino continua contando o que ela guarda. Uma aba escondida que uma notificação, um atalho em *Hoje* ou outro homebrew Boréale abre é mostrada até a próxima abertura ou a próxima mudança dessas chaves; *Abrir em* com uma aba escondida abre *Hoje*. Configuração: `hidden_tabs` em [config.md](../config.md) (em inglês).

Enquanto uma restauração, uma atualização de módulo, uma limpeza de sigpatches ou uma importação grava no cartão SD, o botão HOME fica bloqueado e um pedido de fechamento espera o fim da gravação, para o cartão nunca ficar gravado pela metade.

Uma configuração que molda um recurso fica junto dele: o tempo extra em *Tempo de jogo*, a reativação do controle parental em *Proteção*, a verificação do relógio em *Tempo de jogo › Relógio de rede*. O histórico de alterações e os backups têm a aba deles, [Backups](#backups--as-cópias-das-configurações-e-o-que-o-playguard-mudou); como ele se atualiza, *Primeiros passos* e *Registros e relatórios* ficam em *Ajuda e sobre*; a conexão remota, os componentes e os outros homebrews Boréale em *Conexões*.

## Ajuda e sobre

*[Experimente no simulador ›](https://guard.boreale.dev/simulator/?tab=about&utm_source=github&utm_medium=docs)*

### Versão e atualizações

- No topo, o cartão dele: o símbolo, o nome, a versão.
- O PlayGuard instalado, no cartão no topo de *Ajuda e sobre*: versão (em âmbar quando sai uma mais nova; Ⓐ no cartão abre as **notas de versão** dela).
- **Atualizações**: quando foi a última busca, ou a versão mais nova, em âmbar. A tela tem *Procurar atualizações* para buscar agora, *Procurar atualizações todos os dias* ao iniciar e, quando há uma loja no cartão SD, as duas linhas abaixo.
- *Atualizar com*: no PlayGuard, que baixa a versão, verifica, se substitui e reinicia, ou sphaira, Homebrew App Store ou manualmente (no PlayGuard por padrão; perguntado na primeira atualização só quando a configuração está vazia). Passar a vez para uma loja pede o PIN como uma alteração (*Proteger o PlayGuard com o PIN › Antes de alterar*), e sempre enquanto o menu homebrew estiver bloqueado: uma loja abre qualquer homebrew. Instalado pela Homebrew App Store ou pela App Store do sphaira, a loja é o caminho recomendado ali, para ela acompanhar a versão; quando o catálogo dela ainda não tem a versão nova (ela publica uma depois de uma revisão, muitas vezes alguns dias depois), o PlayGuard avisa isso e oferece atualizar no próprio lugar. *Entrada no menu GitHub do sphaira* (ativada por padrão) mantém o PlayGuard no menu *GitHub* do sphaira, que tem cada versão assim que ela sai: com ela, *Atualizar com › sphaira* aponta para lá, sem consultar a loja.
- *Permanecer quando um pack é instalado* (ativado por padrão; visível quando o AIO-Switch-Updater ou o OQB-updater está no cartão SD): instalar um pack com o OQB-updater esvazia `/atmosphere/contents/` e apagaria os módulos do PlayGuard (o agente, o módulo de recuperação). O PlayGuard adiciona seus módulos, suas configurações e a pasta comum dos homebrews Boréale à lista do que esses instaladores preservam (`/config/aio-switch-updater/preserve.txt`), ao iniciar e sempre que um módulo é instalado ou removido. Suas próprias linhas nesse arquivo nunca são alteradas; ao desativar, só são removidas as linhas que o PlayGuard adicionou. Um módulo preservado fica como está quando um pack altera o Atmosphère: abra depois o PlayGuard para verificar se os módulos estão atualizados.
- Enquanto houver uma versão mais nova conhecida, o PlayGuard abre em **O PlayGuard X.Y.Z está disponível** (a data e as notas dela): *Atualizar*, ou *Mais tarde* por 1 dia, 1 semana ou no máximo 30 dias.
- As notas da versão são as do próprio PlayGuard, na mesma tela que as do Atmosphère e do hekate em *Console*: das versões dele no GitHub, uma aba por versão (a instalada, as mais novas, as mais antigas), cada uma com os destaques em cartões e todas as mudanças ordenadas por assunto, marcadas como novas, melhoradas ou corrigidas (os botões acima, ou ZL e ZR, passam de um assunto a outro), guardadas no cartão SD para leitura offline (as da versão instalada também estão no app, para quando nada foi baixado ainda).
- Depois de uma atualização, o PlayGuard abre uma vez em **Novidades da X.Y.Z** (os mesmos destaques, depois os QR codes).

### Ajuda e diagnóstico

*Ajuda e diagnóstico ›*, uma tela própria:

- **Enviar um relatório…** (veja [Relatar um problema](troubleshooting.md#relatar-um-bug)); a ajuda dele (**ZL**) diz o que é enviado.
- **Primeiros passos** abre o guia de novo (com uma etapa *Desvincular o app do celular* enquanto ele estiver vinculado, uma etapa *Reativar o alarme "Tempo esgotado"* enquanto ele estiver desativado, uma etapa *Proteger o PlayGuard* depois que um PIN for definido — a escolha de *Proteger o PlayGuard com o PIN* —, e uma chave para ele não aparecer mais na abertura).
- **Exportar relatório de diagnóstico** para o cartão SD.
- **Conta do GitHub**, a que envia um relatório: aparece depois que você entra na conta, ou no modo de desenvolvedor. Entrar uma vez vale para todos os apps Boréale do console, e sair em um deles sai em todos.

*Registros e relatórios ›*, abaixo: o registro, o que é registrado e quanto dele fica.

### Desenvolvedor

*Desenvolvedor ›*, quando o modo de desenvolvedor está ativado (sete toques em Ⓨ em *Ajuda e sobre › Versão*; a chave *Modo de desenvolvedor* que fica ali o desativa). O modo é um só para todos os apps Boréale do console: os outros o seguem na próxima vez que abrirem. Uma tela própria, em seções:

- **Desenvolvedor**: *Modo de desenvolvedor*, *Modo somente leitura* e instalar outra compilação.
- **Sistema**: as versões do firmware, do Atmosphère e do PlayGuard, como o PlayGuard foi aberto (um aplicativo por cima de um jogo ou pelo ícone dele no menu HOME, ou um applet) e a pasta de dados dele.
- **Relatórios**: o relatório de diagnóstico, limpar o cache e excluir os arquivos de log.
- **Medições**: registrar o limite de tempo de jogo, estatísticas de imagem, o halo de fundo, criptografia e o benchmark dela.
- **Firmware**: o autoteste do console, a comparação do bloco do temporizador, a tela de firmware de novo e as migrações de novo. Veja [Modo de desenvolvedor](troubleshooting.md#modo-de-desenvolvedor-investigar-um-novo-firmware).

### Créditos

*Créditos e licença ›*: quem o fez, no que ele se baseia, a licença e o código-fonte como QR code, em uma só caixa de diálogo. Depois, como **apoiar o PlayGuard** ([GitHub Sponsors](https://github.com/sponsors/JigSawFr), [Ko-fi](https://ko-fi.com/jigsawfr), mostrados como QR codes para escanear com um celular), e um pequeno *Made in France* 🇫🇷.

## Seguro por design

**Gravar o limite de tempo de jogo com segurança.** Sobrescrever a configuração do temporizador enquanto ele faz a contagem desestabiliza o Atmosphère. Por isso, o PlayGuard verifica o estado primeiro; se o temporizador estiver ativo, a confirmação diz que o controle parental será desbloqueado temporariamente — com o PIN armazenado, **você não precisa lembrá-lo**. Um toque então desbloqueia, confere se o sistema realmente informa o desbloqueio, grava e **bloqueia de novo na hora** (ou oferece fazer isso, se *Reativar o controle dos pais após alterar* estiver desativado). A camada de serviço confere o estado de novo logo antes de gravar, então nenhuma tela consegue pular essa proteção.

> [!CAUTION]
> Um limite menor que o tempo já jogado hoje suspende o jogo assim que o controle parental é bloqueado de novo. A confirmação avisa quando isso vai acontecer.

**Fim das falhas no 22.5.** O `pctl:a`, o serviço privilegiado de controle parental, aceita **uma única sessão**. As compilações antigas do app original a mantinham aberta, então a tela de PIN do menu HOME (ou o applet de PIN) não conseguia obtê-la e o Atmosphère podia falhar. O PlayGuard abre a sessão para cada ação e a libera na hora; as atualizações periódicas pausam enquanto o app está em segundo plano. *(Diagnóstico do [fork do anbingxi](https://github.com/anbingxi/NX-Pctl-Manager/tree/diag/fw22-5-readonly).)*

**Nada roda em segundo plano.** O limite, o PIN, os avisos e a suspensão são do próprio console; o PlayGuard só muda as configurações deles. A conexão remota opcional funciona enquanto o PlayGuard está aberto, ou o tempo todo depois que o agente opcional dela é instalado, e executa uma ordem exatamente como uma alteração feita no console (o mesmo desbloqueio, o mesmo novo bloqueio, o mesmo modo somente leitura e o mesmo histórico); ela nunca pode excluir o controle dos pais, desvincular o app do celular nem mexer no PIN.

## O que conta como tempo de jogo

O temporizador é do console: o PlayGuard o lê, ele mesmo não conta nada. O que se sabe, e com que certeza ([parental-controls.md](../parental-controls.md#time-spent-and-time-left), em inglês, tem as medições):

| Situação | Conta? | Com que certeza |
|---|---|---|
| Um jogo rodando | Sim | Medido (22.0.0) |
| **Um jogo deixado aberto no menu HOME** (suspenso em segundo plano) | **Sim**: feche-o, ou coloque o console no modo de espera | Relatado por pais ([Arqade](https://gaming.stackexchange.com/questions/398954/)); condiz com as medições (o console conta enquanto um aplicativo está aberto) |
| Modo de espera | Não | Relatado ([Arqade](https://gaming.stackexchange.com/questions/398954/)); não medido pelo PlayGuard |
| **PlayGuard aberto por cima de um jogo** (como aplicativo) | **Sim**, como esse jogo | Medido (22.0.0): abra-o com o usuário de um responsável, ou pelo álbum para uma olhada rápida |
| **PlayGuard aberto por um forwarder** (o ícone dele no menu HOME, também um aplicativo) | **Sim**, com o nome do ícone | Deduzido: um aplicativo como qualquer outro; não medido pelo PlayGuard |
| PlayGuard aberto pelo álbum (modo applet) | Não | Deduzido: ele não é um aplicativo, e o tempo fora dos aplicativos não pareceu contar |
| Enquanto o controle parental está desbloqueado temporariamente (a pausa do PlayGuard enquanto você está nele também) | Talvez não | Não medido: ainda em aberto |
| Depois que o relógio foi alterado | O dia recomeça; depois de um salto para trás, a contagem para até o relógio passar do horário antigo | Observado (22.0.0); *Hoje* avisa quando o console não está contando |
