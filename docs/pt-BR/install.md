<!-- translated from docs/install.md, sha256 1b8e0e81129b -->
# Instalação

Como instalar, atualizar e remover o PlayGuard, e o que ele grava no cartão SD. Depois de instalado: [primeiros passos](getting-started.md). Volte ao [README](../../README.md).

## Onde obter

Escolha uma opção:

- **Homebrew App Store** / **App Store do sphaira** (mesmo catálogo) — Procure *PlayGuard* e instale-o. As novas versões são baixadas automaticamente, depois de uma revisão: muitas vezes alguns dias depois do GitHub. O PlayGuard sabe que foi instalado por ali e recomenda atualizar pela loja.
- **Manual** — Baixe o `playguard.zip` da [versão mais recente](https://github.com/boreale-labs/PlayGuard/releases/latest) e extraia-o na **raiz** do cartão SD. O app fica em `sd:/switch/boreale/playguard.nro`, e os arquivos dele em `sd:/config/boreale/playguard/`.
- **Switch 2** (experimental, kaiHEN) — Baixe `playguard-switch2.zip` em vez do outro e extraia na raiz do cartão SD. Não está na Homebrew App Store. [O que funciona nele](compatibility.md#nintendo-switch-2).
- **sphaira › GitHub** — O zip da versão já contém a entrada (`/config/sphaira/github/playguard.json`): depois de uma primeira instalação, atualize pelo *GitHub* no sphaira. Instalado de outro jeito (a Homebrew App Store deixa a entrada de fora), o PlayGuard a grava na abertura quando o sphaira está no cartão SD, para o sphaira oferecer cada versão assim que ela está no GitHub; *Ajuda e sobre › Entrada no menu GitHub do sphaira* (ativada por padrão) desativa isso e a remove.

O **sysmodule de recuperação** opcional é instalado pelo PlayGuard (*Conexões › Componentes*), ou manualmente pelo download próprio dele (`playguard-rescue.zip`): extraia-o também na raiz do cartão SD e depois reinicie o console. Ele fica em `atmosphere/contents/4200000000505247/` e só age quando um arquivo `RESCUE` pede — veja [Console bloqueado?](troubleshooting.md#console-bloqueado).

Depois, abra o PlayGuard **por cima de um jogo**, com o usuário de um responsável ([por quê](compatibility.md#launchers)).

## Atualizar

- **No PlayGuard:** *Ajuda e sobre › Atualizações › Atualizar com* escolhe como — no próprio PlayGuard (ele baixa a versão, verifica, se substitui e reinicia), pelo sphaira, pela Homebrew App Store ou manualmente. Com *Procurar atualizações todos os dias* ativado, o PlayGuard abre mostrando a nova versão quando houver uma.
- **O sysmodule de recuperação** tem sua própria versão, que só muda quando o módulo muda: a maioria das atualizações do PlayGuard não mexe nele. Quando *Conexões › Componentes* oferecer *Atualizar* (manualmente: quando o `version.txt` do `playguard-rescue.zip` da versão indicar um número maior que o do cartão), instale-o e reinicie o console.
- **O agente da conexão remota**, se estiver instalado, é oferecido na próxima abertura quando o PlayGuard traz um mais novo ([Home Assistant](../home-assistant.md#keep-the-link-up-when-playguard-is-closed), em inglês).
- As configurações, o histórico, os perfis e os backups ficam: eles estão em `sd:/config/boreale/playguard/`, não ao lado do app.

## Remover

Apague `sd:/switch/boreale/playguard.nro` (o app) e, para remover também os arquivos dele, `sd:/config/boreale/playguard/`; com os sysmodules opcionais, apague também `sd:/atmosphere/contents/4200000000505247/` (recuperação) e `sd:/atmosphere/contents/4200000000504741/` (o agente), ou remova-os antes em *Conexões › Componentes*. Os limites, o PIN e as restrições são do próprio console: eles **continuam no console**. Para removê-los também, use antes *Proteção › Excluir todo o controle dos pais*.

## Arquivos no cartão SD

Todos ficam em `sd:/config/boreale/playguard/` (o app em si fica em `sd:/switch/boreale/playguard.nro`: removê-lo ou reinstalá-lo mantém esses arquivos). As versões que os guardavam ao lado do app os moveram para lá na primeira vez que foram abertas.

Até a 1.4.0, o app ficava em `sd:/switch/playguard/playguard.nro` e os arquivos dele em `sd:/config/playguard/`. A primeira abertura de uma versão posterior move os dois; nada se perde. Depois, crie de novo o atalho do PlayGuard e os atalhos protegidos e, se usar o módulo de recuperação, imprima de novo a página dele. Voltar para a 1.4.0 faria o app começar vazio.

- **`config.json`** — Preferências (idioma, tema, servidor NTP, *Proteger o PlayGuard com o PIN* …); cada chave em [config.md](../config.md) (em inglês). Se não puder ser lido, ele é guardado como `config.json.bad` (o anterior como `.bad.1`) e as configurações voltam aos valores padrão; o PlayGuard avisa uma vez ao abrir
- **`profiles/`** — Perfis de limite de tempo de jogo salvos
- **`full_backups/`** — Os backups completos (*Backups › Backup completo*), um `.zip` cada, e os três últimos estados guardados antes de uma restauração (`before_restore_…`)
- **`sd:/config/boreale/servers.json`**, **`lantern.json`**, **`lantern-leaving.json`**, **`backups.json`**, **`seen_messages.json`** — Só com *Conexões › Servidor Lantern* conectado: o endereço e o nome do servidor, o acesso deste console, quando saiu o último backup criptografado e, só se você aceitou dizer isso ao servidor, as mensagens vistas enquanto ele não respondia. O que você aceitou compartilhar fica em **`sharing.json`**, e o número aleatório que designa este console nesse servidor em `sd:/config/boreale/console_ids.json`. A chave dos backups fica em `sd:/config/boreale/backup_key.json`, selada para este console e compartilhada com os outros homebrews Boréale. Nada disso vai em um relatório ou em um backup
- **`exports/`** — Exportações da atividade
- **`nand/<system>/`** — O que pertence a um sistema, cada um com seu próprio controle parental: `sysmmc/` para o sysMMC, `emummc/` para o emuMMC. Dentro: `history.json` o histórico de alterações (as 500 mais recentes, incluindo as que o console recusou; se não puder ser lido, ele é guardado como `history.json.bad`, o anterior como `.bad.1`, em vez de ser sobrescrito, e o PlayGuard avisa uma vez; um arquivo gravado por um PlayGuard mais novo, depois de voltar de versão, fica como está e o PlayGuard avisa nas notificações); `state.json` o que *Bloquear todos os jogos*, o tempo extra, um rebloqueio pendente e a escolha de firmware precisam lembrar ([config.md](../config.md#state-kept-between-launches), em inglês); `forwarders.json` os forwarders criados pelo PlayGuard (se não puder ser lido, ele é guardado como `forwarders.json.bad` e nunca é sobrescrito; um arquivo que existe mas não pode ser lido, `link.conf`, `sync.conf`, `agent.conf` ou a configuração do menu homebrew incluídos, fica como está e a mudança é recusada, não substituída pelos valores padrão); `watch.json` o que o PlayGuard viu por último no console, para saber o que mudou fora dele ([config.md](../config.md#watchjson), em inglês; apagá-lo não causa problema); `backups/` os backups das configurações (nunca contêm o PIN); `cache/` a última atividade de jogo lida (todas as contas, e cada conta consultada), mostrada logo na próxima abertura enquanto o registro é lido de novo. Os arquivos de uma versão anterior a essas pastas vão para o primeiro sistema em que o PlayGuard for aberto
- **`cache/`** — Os ícones dos jogos (`icons/`, no máximo 16 MB, esvaziado quando o idioma do console muda), compartilhados por todos os sistemas, para que os nomes e os ícones não sejam lidos de novo de cada jogo a cada abertura; as notas de versão do Atmosphère, do hekate, do sys-patch e do firmware (`sys_notes.json`, para *Console*) e as do próprio PlayGuard (para *Ajuda e sobre*); no modo de desenvolvedor, a lista de *Instalar outra compilação* (`dev_builds.json`)
- **`sd:/config/boreale/github.json`** — O login no GitHub de *Enviar um relatório…* e, no modo de desenvolvedor, de *Instalar outra compilação*, selado para este console (uma cópia do cartão SD não abre nada em outro); apagado ao sair da conta (*Ajuda e sobre › Ajuda e diagnóstico › Conta do GitHub*, mostrado depois do login); um só login para todos os apps Boréale do console, e sair em um sai em todos
- **`gate.nro`**, **`gate-<hash>.nro`**, **`gate_*.txt`** — O portão dos forwarders protegidos (*Proteção › Homebrews protegidos*): o programa dele, os horários livres, as horas em que nunca abre e a pausa após recusas, as tentativas dele até o PlayGuard as ler, e quanto tempo dura a tela de abertura dele (`gate_wait.txt`, lido a cada abertura)
- **`previous_build.json`**, **`boot_check.json`** — Depois que uma compilação é instalada no lugar da atual: o nome da compilação substituída (guardada ao lado do `.nro` como `playguard.nro.previous`) e a verificação da próxima abertura (apagado assim que a primeira tela aparece)
- **`rescue_report.txt`** — Deixado pelo sysmodule de recuperação depois que ele agiu, até o PlayGuard mostrá-lo ao abrir (se não puder ser lido, ele é removido, e o PlayGuard avisa)
- **`rescue_nonce`** — Um desafio aleatório que o sysmodule de recuperação responde no relatório, para o PlayGuard distinguir um relatório escrito pelo sysmodule de um escrito à mão ([sysmodule/rescue/README.md](../../sysmodule/rescue/README.md), em inglês); um novo a cada abertura
- **`sync.conf`** — Só depois que o *Home Assistant* é configurado: as configurações da própria conexão (as do broker, incluindo a senha, ficam em `sd:/config/boreale/link.conf`, compartilhado com os outros homebrews Boréale); nenhum dos dois vai em um relatório nem em um envio online
- **`sync/`** — Só com o *Home Assistant*: os perfis salvos, para o agente opcional (`profiles.txt`); o que ele lê e grava para um sistema fica no `nand/<system>/sync/` desse sistema (registros, nomes dos jogos, o que ele alterou, os eventos dele). Um sysMMC e um emuMMC compartilham `sync.conf`, mas são dois dispositivos no Home Assistant
- **`logs/`** — `reports/` os relatórios de diagnóstico salvos (nunca contêm o PIN nem o número de série); `crashes/` um arquivo por falha (o que fez o PlayGuard parar); `uploads/` um atalho de Internet (`.url`) por relatório enviado online; `play_timer/` os arquivos do temporizador das ferramentas de desenvolvedor. Quantos relatórios, arquivos de falha e links são mantidos: *Ajuda e sobre › Registros e relatórios* (por quantidade, idade ou tamanho; o mais recente sempre fica)

Mais detalhes em [packaging/README.md](../../packaging/README.md) (em inglês).
