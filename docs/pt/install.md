<!-- translated from docs/install.md, sha256 5cdaa6d80096 -->
# Instalação

Como instalar, atualizar e remover o PlayGuard, e o que ele escreve no cartão SD. Depois de instalado: [como começar](getting-started.md). Voltar ao [README](../../README.md).

## Onde o obter

À escolha:

- **Homebrew App Store** / **App Store do sphaira** (o mesmo catálogo) — Procure *PlayGuard* e instale-o. As novas versões são obtidas automaticamente, depois de uma revisão: muitas vezes alguns dias depois do GitHub. O PlayGuard sabe que foi instalado a partir dali e recomenda atualizar através da loja.
- **Manualmente** — Transfira o `playguard.zip` da [versão mais recente](https://github.com/boreale-labs/PlayGuard/releases/latest) e extraia-o para a **raiz** do cartão SD. A aplicação fica em `sd:/switch/boreale/playguard.nro` e os seus ficheiros em `sd:/config/boreale/playguard/`.
- **sphaira › GitHub** — O zip da versão já contém a entrada (`/config/sphaira/github/playguard.json`): depois de uma primeira instalação, atualize a partir de *GitHub* no sphaira. Instalado de outra forma (a Homebrew App Store não inclui a entrada), o PlayGuard escreve-a ao arrancar quando o sphaira está no cartão SD, para que o sphaira proponha cada versão assim que está no GitHub; *Ajuda e sobre › Entrada no menu GitHub do sphaira* (ativa por predefinição) desativa isso e remove-a.

O **sysmodule de recuperação** opcional instala-se a partir do PlayGuard (*Ligações › Componentes*), ou manualmente a partir da sua própria transferência (`playguard-rescue.zip`): extraia-o também para a raiz do cartão SD e depois reinicie a consola. Fica em `atmosphere/contents/4200000000505247/` e só atua quando um ficheiro `RESCUE` o pede — veja [Consola bloqueada?](troubleshooting.md#consola-bloqueada).

Depois, abra o PlayGuard **sobre um jogo**, com o utilizador de um adulto ([porquê](compatibility.md#launchers)).

## Atualizar

- **No PlayGuard:** *Ajuda e sobre › Atualizações › Atualizar com* escolhe a forma — no próprio PlayGuard (transfere a versão, verifica-a, substitui-se a si próprio e reinicia), o sphaira, a Homebrew App Store ou manualmente. Com *Procurar atualizações todos os dias* ativo, o PlayGuard abre na nova versão quando há uma.
- **O sysmodule de recuperação** tem a sua própria versão, que só muda quando o módulo muda: a maioria das atualizações do PlayGuard não lhe toca. Quando *Ligações › Componentes* propuser *Atualizar* (manualmente: quando o `version.txt` do `playguard-rescue.zip` da versão indicar um número superior ao do cartão), instale-o e reinicie a consola.
- **O agente da ligação remota**, se estiver instalado, é proposto no arranque seguinte quando o PlayGuard traz um mais recente ([Home Assistant](../home-assistant.md#keep-the-link-up-when-playguard-is-closed), em inglês).
- As definições, o histórico, os perfis e as cópias de segurança ficam: estão em `sd:/config/boreale/playguard/`, não junto da aplicação.

## Remover

Elimine `sd:/switch/boreale/playguard.nro` (a aplicação) e, para remover também os seus ficheiros, `sd:/config/boreale/playguard/`; com os sysmodules opcionais, também `sd:/atmosphere/contents/4200000000505247/` (recuperação) e `sd:/atmosphere/contents/4200000000504741/` (o agente), ou remova-os primeiro em *Ligações › Componentes*. Os limites, o PIN e as restrições são da própria consola: **ficam na consola**. Para os remover também, use primeiro *Proteção › Eliminar todo o controlo parental*.

## Ficheiros no cartão SD

Todos em `sd:/config/boreale/playguard/` (a aplicação em si fica em `sd:/switch/boreale/playguard.nro`: removê-la ou reinstalá-la mantém-nos). As versões que os guardavam junto da aplicação mudaram-nos para aqui no primeiro arranque.

Até à 1.4.0, a aplicação estava em `sd:/switch/playguard/playguard.nro` e os seus ficheiros em `sd:/config/playguard/`. O primeiro arranque de uma versão posterior move ambos; nada se perde. Depois, crie de novo o atalho do PlayGuard e os atalhos protegidos e, se usar o módulo de recuperação, imprima de novo a sua página. Voltar à 1.4.0 faria a aplicação começar vazia.

- **`config.json`** — Preferências (idioma, tema, servidor NTP, *Proteger o PlayGuard com o PIN*…); cada chave em [config.md](../config.md) (em inglês). Se não puder ser lido, é guardado como `config.json.bad` (o anterior como `.bad.1`) e as definições recomeçam dos valores predefinidos; o PlayGuard avisa uma vez ao arrancar
- **`profiles/`** — Perfis de limites de tempo de jogo guardados
- **`full_backups/`** — As cópias de segurança completas (*Cópias › Cópia de segurança completa*), um `.zip` cada, e os três últimos estados guardados antes de um restauro (`before_restore_…`)
- **`servers.json`**, **`lantern.json`**, **`lantern-leaving.json`**, **`backups.json`**, **`seen_messages.json`** — Só com *Ligações › Servidor Lantern* ligado: o endereço e o nome do servidor, o acesso desta consola, quando saiu a última cópia encriptada e, só se aceitou dizê-lo ao servidor, as mensagens vistas enquanto ele não respondia. O que aceitou partilhar está em **`sharing.json`**, e o número aleatório que designa esta consola nesse servidor em `sd:/config/boreale/console_ids.json`. A chave das cópias está em `sd:/config/boreale/backup_key.json`, selada para esta consola e partilhada com os outros homebrews Boréale. Nada disto está alguma vez num relatório ou numa cópia
- **`exports/`** — Exportações da atividade
- **`nand/<sistema>/`** — O que pertence a um sistema, cada um com o seu próprio controlo parental: `sysmmc/` para o sysMMC, `emummc/` para o emuMMC. Lá dentro: `history.json` o histórico de alterações (as 500 mais recentes, incluindo as que a consola recusou; se não puder ser lido, é guardado como `history.json.bad`, o anterior como `.bad.1`, em vez de ser substituído, e o PlayGuard avisa uma vez; um ficheiro escrito por um PlayGuard mais recente, depois de voltar a uma versão anterior, fica como está e o PlayGuard avisa nas notificações); `state.json` o que *Bloquear todos os jogos*, o tempo extra, um novo bloqueio pendente e a escolha do firmware precisam de lembrar ([config.md](../config.md#state-kept-between-launches), em inglês); `forwarders.json` os forwarders criados pelo PlayGuard (se não puder ser lido, é guardado como `forwarders.json.bad` e nunca substituído; um ficheiro que existe mas não pode ser lido, incluindo `link.conf`, `sync.conf`, `agent.conf` ou a configuração do menu homebrew, fica como está e a alteração é recusada, em vez de ser substituído pelos valores predefinidos); `watch.json` o que o PlayGuard viu da consola da última vez, para dizer o que mudou fora dele ([config.md](../config.md#watchjson), em inglês; eliminá-lo não faz mal); `backups/` as cópias de segurança das definições (nunca contêm o PIN); `cache/` a última atividade de jogo lida (todas as contas, e cada conta consultada), mostrada logo no arranque seguinte enquanto o registo é lido de novo. Os ficheiros de uma versão anterior a estas pastas vão para o primeiro sistema em que o PlayGuard arranca
- **`cache/`** — Os ícones dos jogos (`icons/`, 16 MB no máximo, esvaziada quando o idioma da consola muda), partilhados por todos os sistemas, para que os nomes e ícones não sejam lidos de novo de cada jogo a cada arranque; as notas da versão do Atmosphère, do hekate, do sys-patch e do firmware (`sys_notes.json`, para *Consola*) e as do próprio PlayGuard (para *Ajuda e sobre*); no modo de programador, a lista de *Instalar outra compilação* (`dev_builds.json`)
- **`sd:/config/boreale/github.json`** — A sessão GitHub de *Enviar um relatório…* e, no modo de programador, de *Instalar outra compilação*, selada para esta consola (uma cópia do cartão SD não abre nada noutra); eliminada ao terminar a sessão (*Ajuda e sobre › Ajuda e diagnóstico › Conta GitHub*, mostrado depois de iniciar sessão); uma só sessão para todas as aplicações Boréale da consola, e terminá-la numa termina-a em todas
- **`gate.nro`**, **`gate-<hash>.nro`**, **`gate_*.txt`** — A porta dos forwarders protegidos (*Proteção › Homebrews protegidos*): o seu programa, as suas horas livres, as horas em que nunca abre e a pausa após recusas, as suas tentativas até o PlayGuard as ler, e quanto tempo dura o seu ecrã de abertura (`gate_wait.txt`, lido a cada arranque)
- **`previous_build.json`**, **`boot_check.json`** — Depois de uma compilação ser instalada no lugar da atual: o nome da compilação substituída (guardada junto do `.nro` como `playguard.nro.previous`) e a verificação do arranque seguinte (eliminado assim que o seu primeiro ecrã aparece)
- **`rescue_report.txt`** — Deixado pelo sysmodule de recuperação depois de atuar, até o PlayGuard o mostrar ao arrancar (se não o puder ler, é removido, e o PlayGuard avisa)
- **`rescue_nonce`** — Um desafio aleatório a que o sysmodule de recuperação responde no seu relatório, para que o PlayGuard distinga um relatório escrito por ele de um escrito à mão ([sysmodule/rescue/README.md](../../sysmodule/rescue/README.md), em inglês); um novo a cada arranque
- **`sync.conf`** — Só depois de o *Home Assistant* ser configurado: as definições próprias da ligação (as do broker, incluindo a palavra-passe, estão em `sd:/config/boreale/link.conf`, partilhado com os outros homebrews Boréale); nenhum deles aparece num relatório nem num envio online
- **`sync/`** — Só com o *Home Assistant*: os perfis guardados, para o agente opcional (`profiles.txt`); o que ele lê e escreve para um sistema está no `nand/<sistema>/sync/` desse sistema (registos, nomes dos jogos, o que alterou, os seus eventos). Um sysMMC e um emuMMC partilham `sync.conf`, mas são dois dispositivos no Home Assistant
- **`logs/`** — `reports/` os relatórios de diagnóstico guardados (nunca contêm o PIN nem o número de série); `crashes/` um ficheiro por falha (o que fez o PlayGuard parar); `uploads/` um atalho de Internet (`.url`) por relatório enviado online; `play_timer/` os ficheiros do temporizador de jogo das ferramentas de programador. Quantos relatórios, ficheiros de falha e ligações são mantidos: *Ajuda e sobre › Registos e relatórios* (por número, idade ou tamanho; o mais recente fica sempre)

Mais em [packaging/README.md](../../packaging/README.md) (em inglês).
