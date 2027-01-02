<!-- translated from docs/install.md, sha256 1b8e0e81129b -->
# Installazione

Come installare, aggiornare e rimuovere PlayGuard, e cosa scrive sulla scheda SD. Una volta installato: [Per iniziare](getting-started.md). Torna al [README](../../README.md).

## Dove trovarlo

A scelta:

- **Homebrew App Store** / **App Store di sphaira** (stesso catalogo) — Cerca *PlayGuard* e installalo. Le nuove versioni vengono riprese automaticamente, dopo una verifica: spesso qualche giorno dopo GitHub. PlayGuard sa di essere stato installato da lì e consiglia di aggiornarlo tramite lo store.
- **Manualmente** — Scarica `playguard.zip` dall'[ultima versione](https://github.com/boreale-labs/PlayGuard/releases/latest) ed estrailo nella **radice** della scheda SD. L'app finisce in `sd:/switch/boreale/playguard.nro`, i suoi file in `sd:/config/boreale/playguard/`.
- **Switch 2** (sperimentale, kaiHEN) — Scarica invece `playguard-switch2.zip` ed estrailo nella radice della scheda SD. Non è nell'Homebrew App Store. [Cosa funziona](compatibility.md#nintendo-switch-2).
- **sphaira › GitHub** — Lo zip della versione contiene già la voce (`/config/sphaira/github/playguard.json`): dopo una prima installazione, aggiorna da *GitHub* in sphaira. Installato in un altro modo (l'Homebrew App Store non include la voce), PlayGuard la scrive all'avvio quando sphaira è sulla scheda SD, così sphaira propone ogni versione appena è su GitHub; *Aiuto e info › Voce nel menu GitHub di sphaira* (attiva per impostazione predefinita) la disattiva e la rimuove.

Il **sysmodule di ripristino** facoltativo si installa da PlayGuard (*Connessioni › Componenti*), o a mano dal suo download (`playguard-rescue.zip`): estrai anche lui nella radice della scheda SD, poi riavvia la console. Finisce in `atmosphere/contents/4200000000505247/` e agisce solo quando un file `RESCUE` glielo chiede — vedi [Console bloccata?](troubleshooting.md#console-bloccata).

Poi apri PlayGuard **sopra un gioco**, con l'utente di un genitore ([perché](compatibility.md#launcher)).

## Aggiornare

- **In PlayGuard:** *Aiuto e info › Aggiornamenti › Aggiorna con* sceglie come — in PlayGuard stesso (scarica la versione, la verifica, si sostituisce e si riavvia), sphaira, l'Homebrew App Store o manualmente. Con *Cerca aggiornamenti ogni giorno* attivo, PlayGuard si apre sulla nuova versione quando ce n'è una.
- **Il sysmodule di ripristino** ha una versione propria, che cambia solo quando cambia il modulo: la maggior parte degli aggiornamenti di PlayGuard non lo tocca. Quando *Connessioni › Componenti* propone *Aggiorna* (a mano: quando il `version.txt` nel `playguard-rescue.zip` della release riporta un numero più alto di quello sulla scheda), installalo e riavvia la console.
- **L'agente del collegamento remoto**, se è installato: all'avvio successivo ne viene proposto l'aggiornamento quando PlayGuard ne contiene uno più recente ([Home Assistant](../home-assistant.md#keep-the-link-up-when-playguard-is-closed), in inglese).
- Impostazioni, cronologia, profili e backup restano: sono in `sd:/config/boreale/playguard/`, non accanto all'app.

## Rimuoverlo

Elimina `sd:/switch/boreale/playguard.nro` (l'app) e, per rimuovere anche i suoi file, `sd:/config/boreale/playguard/`; con i sysmodule facoltativi, anche `sd:/atmosphere/contents/4200000000505247/` (ripristino) e `sd:/atmosphere/contents/4200000000504741/` (l'agente), oppure rimuovili prima in *Connessioni › Componenti*. I limiti, il PIN e le limitazioni sono quelli della console: **restano sulla console**. Per rimuovere anche loro, usa prima *Protezione › Elimina il filtro famiglia*.

## File sulla scheda SD

Tutti in `sd:/config/boreale/playguard/` (l'app stessa resta in `sd:/switch/boreale/playguard.nro`: rimuoverla o reinstallarla li conserva). Le versioni che li tenevano accanto all'app li hanno spostati lì al primo avvio.

Fino alla 1.4.0 l'app era in `sd:/switch/playguard/playguard.nro` e i suoi file in `sd:/config/playguard/`. Il primo avvio di una versione successiva sposta entrambi; non si perde nulla. Ricrea poi il collegamento di PlayGuard e quelli protetti e, se usi il modulo di soccorso, stampa di nuovo la sua pagina. Tornando alla 1.4.0 ripartirebbe vuota.

- **`config.json`** — Preferenze (lingua, tema, server NTP, *Proteggi PlayGuard con il PIN*…); ogni chiave in [config.md](../config.md) (in inglese). Se non si può leggere, viene conservato come `config.json.bad` (il precedente come `.bad.1`) e le impostazioni ripartono dai valori predefiniti; PlayGuard lo segnala una volta all'avvio
- **`profiles/`** — I profili di limiti del tempo di gioco salvati
- **`full_backups/`** — I backup completi (*Backup › Backup completo*), uno `.zip` ciascuno, e gli ultimi tre stati conservati prima di un ripristino (`before_restore_…`)
- **`sd:/config/boreale/servers.json`**, **`lantern.json`**, **`lantern-leaving.json`**, **`backups.json`**, **`seen_messages.json`** — Solo con *Connessioni › Server Lantern* collegato: l'indirizzo e il nome del server, l'accesso di questa console, quando è partito l'ultimo backup cifrato e, solo se hai accettato di dirlo al server, i messaggi visti mentre non rispondeva. Ciò che hai accettato di condividere è in **`sharing.json`**, e il numero casuale che indica questa console su quel server in `sd:/config/boreale/console_ids.json`. La chiave dei backup è in `sd:/config/boreale/backup_key.json`, sigillata per questa console e condivisa con gli altri homebrew Boréale. Nessuno di questi è mai in un rapporto o in un backup
- **`exports/`** — Le esportazioni dell'attività
- **`nand/<system>/`** — Ciò che appartiene a un sistema, ognuno con il proprio filtro famiglia: `sysmmc/` per il sysMMC, `emummc/` per l'emuMMC. Dentro: `history.json` la cronologia delle modifiche (le 500 più recenti, comprese quelle rifiutate dalla console; se non si può leggere, viene conservata come `history.json.bad`, la precedente come `.bad.1`, invece di essere sovrascritta, e PlayGuard lo segnala una volta; un file scritto da un PlayGuard più recente, dopo un ritorno indietro, resta com'è e PlayGuard lo segnala nelle notifiche); `state.json` ciò che *Blocca tutti i giochi*, il tempo extra, un nuovo blocco in sospeso e la scelta del firmware devono ricordare ([config.md](../config.md#state-kept-between-launches), in inglese); `forwarders.json` i forwarder creati da PlayGuard (se non si può leggere viene conservato come `forwarders.json.bad` e mai riscritto; un file presente ma illeggibile, `link.conf`, `sync.conf`, `agent.conf` o la configurazione del menu homebrew compresi, resta com'è e la modifica viene rifiutata, non sostituita dai valori predefiniti); `watch.json` ciò che PlayGuard ha visto per ultimo della console, per segnalare cosa è cambiato fuori da lui ([config.md](../config.md#watchjson), in inglese; eliminarlo non fa danni); `backups/` i backup delle impostazioni (mai il PIN); `cache/` l'ultima attività di gioco letta (tutti gli utenti, e ogni utente consultato), mostrata subito all'avvio successivo mentre il registro viene riletto. I file di una versione precedente a queste cartelle vanno al primo sistema su cui PlayGuard si avvia
- **`cache/`** — Le icone dei giochi (`icons/`, 16 MB al massimo, svuotata quando cambia la lingua della console), comuni a tutti i sistemi, per non rileggere nome e icona di ogni gioco a ogni avvio; le note di rilascio di Atmosphère, hekate, sys-patch e del firmware (`sys_notes.json`, per *Console*) e quelle di PlayGuard (per *Aiuto e info*); in modalità sviluppatore, l'elenco di *Installa un'altra build* (`dev_builds.json`)
- **`sd:/config/boreale/github.json`** — L'accesso a GitHub di *Invia un rapporto…* e, in modalità sviluppatore, di *Installa un'altra build*, sigillato per questa console (una copia della scheda SD non apre nulla su un'altra); eliminato uscendo dall'account (*Aiuto e info › Aiuto e diagnostica › Account GitHub*, mostrato una volta effettuato l'accesso); un solo accesso per tutte le app Boréale della console, e uscendo da una si esce da tutte
- **`gate.nro`**, **`gate-<hash>.nro`**, **`gate_*.txt`** — Il cancello dei forwarder protetti (*Protezione › Homebrew protetti*): il suo programma, i suoi orari liberi, gli orari in cui non si apre mai e la pausa dopo i rifiuti, i suoi tentativi finché PlayGuard non li legge, e quanto dura la sua schermata di apertura (`gate_wait.txt`, letto a ogni avvio)
- **`previous_build.json`**, **`boot_check.json`** — Dopo l'installazione di una build al posto di quella attuale: il nome della build sostituita (conservata accanto al `.nro` come `playguard.nro.previous`), e il controllo dell'avvio successivo (eliminato appena compare la sua prima schermata)
- **`rescue_report.txt`** — Lasciato dal sysmodule di ripristino dopo il suo intervento, finché PlayGuard non lo mostra all'avvio (se non si può leggere viene rimosso, e PlayGuard lo segnala)
- **`rescue_nonce`** — Una sfida casuale a cui il sysmodule di ripristino risponde nel suo rapporto, perché PlayGuard distingua un rapporto scritto da lui da uno scritto a mano ([sysmodule/rescue/README.md](../../sysmodule/rescue/README.md), in inglese); uno nuovo a ogni avvio
- **`sync.conf`** — Solo una volta configurato *Home Assistant*: le impostazioni proprie del collegamento (quelle del broker, password compresa, sono in `sd:/config/boreale/link.conf`, condiviso con gli altri homebrew Boréale); nessuno dei due finisce mai in un rapporto né in un invio
- **`sync/`** — Solo con *Home Assistant*: i profili salvati, per l'agente facoltativo (`profiles.txt`); ciò che legge e scrive per un sistema è nel `nand/<system>/sync/` di quel sistema (registrazioni, nomi dei giochi, ciò che ha cambiato, i suoi eventi). Un sysMMC e un emuMMC condividono `sync.conf` ma sono due dispositivi in Home Assistant
- **`logs/`** — `reports/` i rapporti di diagnostica salvati (mai il PIN né il numero di serie); `crashes/` un file per crash (ciò che ha fermato PlayGuard); `uploads/` un collegamento Internet (`.url`) per ogni rapporto inviato online; `play_timer/` i file del tempo di gioco degli strumenti per sviluppatori. Quanti rapporti, file di crash e link vengono conservati: *Aiuto e info › Registri e rapporti* (per numero, età o dimensione; il più recente resta sempre)

Maggiori dettagli in [packaging/README.md](../../packaging/README.md) (in inglese).
