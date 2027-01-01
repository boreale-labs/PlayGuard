<!-- translated from docs/features.md, sha256 f518afffe442 -->
# Funzioni

Cosa fa ogni scheda, come PlayGuard scrive senza rischi, e cosa la console conta come tempo di gioco. Nuovo su PlayGuard? Comincia da [Per iniziare](getting-started.md). Torna al [README](../../README.md).

<!-- github-only: the website shows each language's screenshots, in the page's theme -->

Le schermate mostrano il tema scuro, quello predefinito di PlayGuard (in inglese).

| Oggi | Console |
|---|---|
| ![Oggi](../../images/screenshots/dashboard.png) | ![Console](../../images/screenshots/console.png) |
| **Tempo di gioco** | **Tempo di gioco › modifica di un giorno** |
| ![Tempo di gioco](../../images/screenshots/play_timer.png) | ![Modifica di un giorno](../../images/screenshots/per_day.png) |
| **Attività** | **Un gioco** |
| ![Attività](../../images/screenshots/activity.png) | ![Un gioco](../../images/screenshots/activity_game.png) |
| **Protezione › Limitazioni per età** | **Tempo di gioco › Orologio di rete** |
| ![Limitazioni per età](../../images/screenshots/restrictions.png) | ![Orologio di rete](../../images/screenshots/clock.png) |
| **Protezione** | **Preferenze** |
| ![Protezione](../../images/screenshots/protection.png) | ![Preferenze](../../images/screenshots/preferences.png) |

## Comandi

| Tasto | Cosa fa |
|---|---|
| ↑/↓ | Sposta |
| Ⓐ | Conferma |
| Ⓑ | Indietro o annulla (due volte sulla barra laterale per uscire) |
| Ⓧ | Aggiorna (sulle schede che leggono la console) |
| Ⓨ | Notifiche, da qualsiasi scheda |
| **−** | *Preferenze*, da qualsiasi scheda (nel piè di pagina, i primi a essere tolti quando i tasti propri di una schermata hanno bisogno di spazio) |
| **L** / **R** | La scheda precedente o successiva in alto, dall'ultima di nuovo alla prima |
| **L3** | Griglia o elenco, nelle schermate dei giochi |
| **ZL**, **ZR** | In *Tutti i giochi*: che cosa si vede e in quale ordine |
| **+** | Salva i limiti per giorno (e la settimana modificata in *Tempo di gioco*) |
| **ZL** | *Aiuto* su un'impostazione con un **?** accanto al nome |
| **ZR** | *Annulla*, per qualche secondo dopo che una modifica è stata salvata |

L'app è organizzata in schede, come le Impostazioni di sistema; ognuna ha la sua sezione qui sotto.

- **Ciò che non è riuscito viene detto in una finestra di dialogo, ciò che è riuscito in un avviso a comparsa.** Una finestra di dialogo dice solo ciò che vale per questa console adesso: che il gioco in corso verrebbe sospeso, solo mentre un gioco è aperto; che l'app Filtro famiglia potrebbe sovrascrivere una modifica, solo mentre è collegata e può sincronizzarsi.
- **L'intestazione** mostra lo stato del filtro famiglia con un'icona accanto alla campanella: uno scudo mentre è attivo, un lucchetto aperto mentre è sbloccato temporaneamente, un triangolo di avviso mentre è disattivato, un simbolo di pausa mentre è PlayGuard a sospenderlo (l'aspetto *Mosaico*, che non ha la campanella, lo dice a parole). Toccarla porta dove lo si annulla o lo si imposta. Uno sblocco temporaneo non è una notifica. Quando l'app è in sola lettura, la pillola dell'intestazione dice *Sola lettura*, e le azioni che scriverebbero sono in grigio e rifiutate indicando dove disattivarla; toccarla porta alla schermata del firmware o a *Sviluppatore*. Il piè di pagina indica i tasti che li aprono da qualsiasi scheda: ⊖ per le *Preferenze*, Ⓨ per le notifiche (con il loro numero).
- **In sola lettura**, le azioni restano al loro posto, in grigio, e dicono perché quando le premi.

## L'aspetto: Cadran

L'aspetto di PlayGuard si chiama Cadran: una barra di icone per le schede, una tavolozza blu notte o bianco freddo (a seconda del tema), riquadri al posto degli elenchi. L'intestazione mostra il nome e la versione dell'app, e la barra laterale nomina la scheda aperta. Ogni scheda si apre su ciò che conta di più (un anello, tessere, riquadri, chip), con le altre impostazioni sotto.

- **La pillola dell'intestazione** dice di cosa tratta la scheda (*Filtro famiglia attivo*, *Timer attivo*…); mentre il filtro famiglia è sbloccato lo dice su ogni scheda, e toccarla apre *Oggi › Riattiva*; mentre è in pausa per te (vedi [sotto](#il-pin-mette-in-pausa-il-filtro-famiglia-mentre-sei-in-playguard)) dice *Filtro famiglia in pausa*, senza allarmi, e toccarla spiega cos'è. Il testo secondario non scende mai sotto i 15 px, per poterlo leggere dal divano su una TV. L'orologio a piè di pagina mostra ore e minuti (*16:00*).
- **Le finestre di dialogo** sono riquadri con i pulsanti a pillola, la conferma in verde acqua (in corallo quando rimuove o ferma qualcosa).
  - Le scelte si aprono in un riquadro sopra i suggerimenti dei tasti, quella attuale su un verde acqua tenue con la sua spunta. Il contorno verde acqua è solo del focus, ovunque: un livello, un utente, una scelta in vigore mantiene lo sfondo tenue.
  - Una finestra di dialogo lunga sfuma in fondo finché c'è altro sotto, e il suo avviso (un gioco sul punto di essere sospeso) viene per primo, in un riquadro ambra.
  - Un errore ha come titolo ciò che non è riuscito, il codice di errore in piccolo sotto il motivo, e propone *Invia un rapporto* quando serve.
  - I messaggi compaiono come riquadri sotto l'intestazione, con una spunta verde acqua per ciò che è stato fatto e un segno ambra per ciò che è stato rifiutato.
- **Le altre schermate** prendono lo stesso aspetto: l'editor per giorno di un profilo mostra la settimana come in *Tempo di gioco* (modificata allo stesso modo, i riempimenti rapidi come tessere); *Giochi installati* e *Tutti i giochi* mettono le loro righe in riquadri; *Profili* e *Aiuto e diagnostica* danno a ogni riga la sua icona.
- **Dimensione del testo** (*Preferenze*, o **AA** nell'intestazione):
  - *Automatico*, l'impostazione predefinita, ingrandisce tutti i testi del 25 % quando la console è nella base, sulla TV, e li riporta com'erano in modalità portatile; *Più grande* li tiene ingranditi, *Molto grande* li ingrandisce del 50 %, *Normale* mai.
  - Anche i nomi delle schede della barra laterale crescono, sempre del 25 %; il titolo, l'etichetta e la data dell'intestazione e i suggerimenti dei tasti e l'orologio del piè di pagina crescono un po' meno (dal 15 al 20 %), perché le loro righe sono già piene. Un nome troppo lungo per il suo spazio in una lingua viene disegnato un po' più piccolo, mai meno che nella dimensione normale, invece di essere tagliato. I nomi dei livelli di limitazione mantengono la loro dimensione, già grande.
  - Il cambio è immediato, su ogni schermata, senza riavviare.
  - Il 25 % viene da una TV da 55" in 4K: il testo più piccolo (15 px) è allora alto 14,6 mm in maiuscolo, 20′ d'arco da 2,5 m, dove la lettura è comoda (16′ in dimensione normale, il minimo indispensabile).
- **Effetti visivi** (*Preferenze › Aspetto*): *Automatico: completi sulla TV* mantiene l'alone di sfondo e ogni movimento dell'interfaccia finché la console è nella base: le schermate e le loro righe che salgono al loro posto, l'anello che si disegna e scorre verso un nuovo valore, il battito dell'anello della schermata del bambino nei suoi ultimi minuti, le piccole risposte a una pressione. In mano (in modalità portatile o da tavolo, in carica o no) li toglie tutti, e rimettere la console nella base li fa tornare. *Sempre completi*, l'impostazione predefinita, li mantiene anche in mano. *Meno movimento* toglie ogni movimento decorativo, anche nella base, e mantiene l'alone: per chi si stanca con il movimento.
- **Barra laterale** (*Preferenze*): *Automatico: aperta per scegliere una scheda*, l'impostazione predefinita, tiene la barra laterale ridotta alle sue icone finché una scheda ha il focus, così la scheda ha tutto lo spazio; tornando sulla barra (Ⓑ o ← da una scheda, o un tocco su un'icona), si apre sopra la scheda con i nomi, e si richiude appena si entra in una scheda (→, Ⓐ o un tocco sulla scheda). La scheda mantiene la sua larghezza in entrambi i casi: sotto non si sposta nulla. *Sempre aperta* tiene i nomi accanto alle icone, come prima; *Solo icone* tiene soltanto le icone, con le schede più larghe. A barra chiusa, il badge ambra di una scheda si sposta sull'angolo della sua icona.
- **Registri e rapporti** (*Aiuto e info*): *Apri il registro dell'app* apre il registro come un terminale (dell'agente o dell'app: ora, livello, modulo, testo; scorrere, filtrare per livello, modulo o ricerca, esportare). *Livello registrato* è Errore, Avviso, Info, Debug o Dettagliato (Debug e Dettagliato solo mentre la modalità sviluppatore è attiva): Errore e Avviso dicono cosa è fallito o è stato rifiutato, Info ogni modifica a un'impostazione, un profilo, un backup o un forwarder, Debug le decisioni (quali giochi sono stati controllati, quale file è stato tenuto o messo da parte), Dettagliato ogni lettura e scrittura; *Dimensione di un file di registro* e *File precedenti conservati* regolano la rotazione dei file di registro dell'app e dell'agente. *Rapporti da conservare*, *Elimina i rapporti dopo* e *Spazio per i rapporti* stabiliscono quanti rapporti salvati, file di crash, registri di sessione e link dei rapporti inviati online vengono conservati.
- **Aiuto su un'impostazione:** un **?** accanto al nome di un'impostazione indica che c'è altro da leggere. **ZL** (*Aiuto* nel piè di pagina) o un tocco sul segno lo apre: cosa fa l'impostazione, cosa cambia in pratica, un consiglio e ciò che è bene sapere. Aprirlo non cambia nulla; ZL, Ⓑ o *OK* lo chiude. Le impostazioni il cui nome dice tutto non ne hanno.
- **Annulla:** dopo che una modifica è stata salvata, **ZR** *Annulla* resta nel piè di pagina per qualche secondo: apre quella modifica nella cronologia delle modifiche, per rimettere il valore precedente. Una cronologia delle modifiche vuota lo dice in un riquadro.

## Notifiche — ciò che richiede la tua attenzione, da qualsiasi scheda

Una campanella nell'intestazione, a sinistra della versione, raccoglie ciò che richiede l'intervento del genitore; Ⓨ apre l'elenco da qualsiasi scheda. Il suo contatore conta ogni voce dell'elenco, da fare o per informazione (*5* per due cose da fare e tre versioni più recenti): è ambra finché ce n'è una da fare, grigio quando ci sono solo informazioni. Segnare una voce come letta, o ignorarla, la toglie dal conto. I badge delle schede contano solo le voci da fare che appartengono a una scheda, quindi la loro somma può essere inferiore al numero della campanella: l'elenco lo dice nella prima riga (*7 notifiche, 4 delle quali sulle schede*).

A sinistra della campanella, la lingua (il suo codice, *FR*, *EN*…) e il tema (un sole per il chiaro, una luna per lo scuro, un cerchio pieno a metà quando segue la console), poi la dimensione del testo (**AA**, con la A grande in verde acqua quando il testo è ingrandito): un tocco apre lo stesso elenco di *Preferenze*, e **−** apre le *Preferenze* da qualsiasi scheda. Un nuovo tema o una nuova tavolozza ha effetto subito su ogni schermata, senza rifare nulla; una nuova lingua anche, con ogni schermata rifatta sulla stessa scheda e il focus sulla stessa riga, cinese e il suo carattere compresi. L'elenco dei temi finisce con la tavolozza ([più sotto](#preferenze)).

### Da fare

Ognuno con un segnale di avviso ambra, contato in ambra sulla campanella; resta finché non è risolto:

- ancora nessun PIN, o un PIN che chiunque proverebbe per primo (0000, 1234, 1212, 2580…: valutato sulla console, mai mostrato);
- un PIN sulla console mentre PlayGuard stesso si apre senza (*Proteggi PlayGuard con il PIN* su *Mai*);
- il filtro famiglia sbloccato temporaneamente (*Riattiva*);
- del tempo extra di un giorno precedente ancora da togliere;
- l'avviso "Tempo scaduto" disattivato;
- modifiche fatte fuori da PlayGuard;
- la console che non conta il tempo di gioco;
- un orologio di rete non preciso.

### Per informazione

Ognuno con una "i", contato sulla campanella; si può segnare come letta:

- un limite ancora abbassato da *Basta giocare per oggi* in un giorno precedente (*Ripristina*);
- una nuova versione installata (*Novità*; dopo un aggiornamento sul posto, la build precedente conservata), o una versione più recente di PlayGuard;
- un rapporto inviato online (*Mostra il link*), o PlayGuard chiuso in modo imprevisto l'ultima volta (*Invia un rapporto*);
- il tempo di gioco della settimana (ogni 7 giorni finché non viene letto; con il confronto, al giorno, con la settimana precedente), e un limite superato in due o più degli ultimi 7 giorni mentre la console si limita ad avvisare;
- un backup delle impostazioni da fare (nessuno, o nessuno da 30 giorni);
- tutti i giochi bloccati da una settimana;
- un nuovo utente;
- l'app Filtro famiglia collegata;
- l'orologio di rete trovato sfasato all'avvio.

### Console

Le voci che riguardano la console più che il filtro famiglia vengono per ultime, su una riga che Ⓐ apre (aperta subito quando non c'è nient'altro). Sono contate sulla campanella come le altre (il badge della scheda Console conta solo quelle da fare):

- giochi installati che non si avviano (*Controlla i giochi installati*), patch dei giochi da controllare;
- la scheda SD quasi piena (meno di 500 MB);
- un file di PlayGuard che non è stato possibile mettere da parte o scrivere sulla scheda SD;
- un componente con qualcosa da fare: un agente o un modulo di ripristino più recente da installare, o la console da riavviare per il modulo di ripristino, finché non è stata riavviata (*Apri* lo mostra in *Connessioni › Componenti*);
- una build che non ha finito di avviarsi e da cui si è tornati indietro (*Invia un rapporto*).

Quelle per informazione: un ritorno alla build precedente, un firmware non testato con questa versione, una versione più recente di Atmosphère, hekate o del firmware (letta dalle verifiche dell'agente quando le fa (attive per impostazione predefinita, *Connessioni › Componenti*), altrimenti verificata da PlayGuard in background all'avvio quando l'ultima verifica risale a più di un giorno; la voce del firmware dice di aspettare finché Atmosphère non lo supporta), una versione più recente dell'integrazione Home Assistant (una volta che ha indicato quale versione usa Home Assistant: *Novità* mostra cosa è cambiato da allora e il codice QR che la apre nel Marketplace), il numero di serie non oscurato su emuMMC, il filtro famiglia proprio dell'altro sistema, un file di PlayGuard trovato danneggiato e messo da parte (un avviso a comparsa all'avvio lo indica). Anche qui: l'agente Boréale scomparso dalla scheda SD senza essere stato rimosso da PlayGuard (estrarre di nuovo i file di Atmosphère può toglierlo; con l'ultimo giorno in cui è stato visto); Ⓐ apre la scheda *Connessioni* per installarlo di nuovo. Se l'hai rimosso apposta tu o un altro homebrew, segnala la voce come letta.

### Gli altri homebrew Boréale

Sotto le voci di PlayGuard stesso, ogni altro homebrew Boréale installato sulla console che ha qualcosa da dire ha una sezione con il suo nome: cosa sta scaricando, cosa è fallito, cosa ti aspetta lì (da fare o fallito in ambra). Ⓐ su una voce avvia quell'homebrew sulla schermata che indica, una volta chiuso PlayGuard; quando PlayGuard non è stato avviato dal menu homebrew, un messaggio dice di aprirlo da lì. Niente dell'altro homebrew gira in PlayGuard. Ciò che lì è da fare o fallito viene contato sulla campanella insieme alle voci di PlayGuard, riletto ogni minuto mentre è aperta la schermata principale; *Preferenze › Notifiche › Le notifiche degli altri homebrew Boréale* disattiva le sezioni e il loro conteggio. In cambio, le voci di PlayGuard compaiono nelle loro campanelle, e aprirne una lì avvia PlayGuard sulla scheda dove si risolve. Una volta al giorno, la ricerca dell'aggiornamento di PlayGuard cerca anche una versione più recente di ogni altro homebrew Boréale installato, e conserva la risposta in `config/boreale/updates.conf`: un homebrew con una versione più recente ha una riga tutta sua in quell'elenco (*Pulka 1.4 è disponibile*), e Ⓐ su di essa apre *Aiuto e info*. Gli homebrew leggono quel file invece di interrogare la rete ciascuno per conto suo; un controllo che non raggiunge la rete lascia l'ultima risposta.

### Come si comportano le voci

- Ogni sezione elenca le sue voci in un ordine fisso, qualunque sia il controllo finito per primo.
- **Nella barra laterale**, un badge ambra accanto al nome di una scheda conta le sue voci da fare, là dove si risolvono: la scheda Protezione (nessun PIN, un PIN debole, PlayGuard senza il suo PIN, sbloccato temporaneamente), Tempo di gioco (l'avviso disattivato, la console che non conta, l'orologio di rete), Oggi (modifiche fatte fuori da PlayGuard, tempo extra da togliere), la Console (le sue voci qui sopra). Le voci ignorate e quelle per informazione non vengono contate.
- Nella scheda, lo stesso badge è sulla riga dove ognuna si risolve (*Orologio di rete*, *Giochi installati*, *Memoria*, *Patch dei giochi*; *PIN ›* (in Protezione: apre *Imposta o cambia il PIN*, *Proteggi PlayGuard con il PIN*); *Avanzate* di Tempo di gioco per l'avviso), e la scheda si apre sulla prima di esse. Una riga senza un valore proprio dice prima, in ambra, a cosa serve il badge (*Facile da indovinare*, *Non preciso*).
- **Ⓐ** su una voce applica la soluzione (*Attivalo*, *Regolalo*, *Aggiorna*…) o apre la scheda dove si applica. Una voce sparisce da sola una volta risolto ciò che segnala.
- **Ⓧ** segna come letta una voce per informazione; **Ⓨ** le segna tutte. Una voce segnata come letta resta letta all'avvio successivo, finché il suo testo non cambia.
- **Ignorare:** alcune voci da fare si possono ignorare con Ⓧ, dopo una conferma e il PIN: un PIN che chiunque proverebbe per primo, PlayGuard che si apre senza il PIN, l'avviso "Tempo scaduto" disattivato, la scheda SD quasi piena (mai l'assenza di PIN, il filtro famiglia sbloccato, l'orologio, il tempo di gioco non contato o i file di PlayGuard). Una voce ignorata non viene più contata, e compare per ultima sotto *Ignorati*, dove Ⓐ la fa contare di nuovo. Torna da sola 30 giorni dopo (a meno che *Conta di nuovo gli avvisi ignorati dopo 30 giorni* non sia disattivato), una volta risolto ciò che segnala e poi ripresentatosi, oppure, per il PIN, con un nuovo PIN di un'altra lunghezza.
- **Messaggi recenti**, in fondo all'elenco: gli ultimi dieci messaggi che PlayGuard ha mostrato per un momento dal suo avvio, ciascuno con la sua ora; Ⓐ ne mostra di nuovo uno. Non vengono mai contati, e l'elenco è di nuovo vuoto all'avvio successivo.
- *Preferenze › Notifiche* disattiva tre tipi: le versioni di Atmosphère, hekate e firmware; il tempo di gioco della settimana; i promemoria (backup, il secondo sistema della console, i giochi bloccati).
- Lo stato che c'è dietro viene letto all'avvio di PlayGuard, ogni minuto sulla schermata principale, e ogni 5 s mentre è mostrata la scheda *Oggi*.

## Oggi — la giornata a colpo d'occhio

*[Provalo nel simulatore ›](https://guard.boreale.dev/simulator/?utm_source=github&utm_medium=docs)*

### L'anello e la linea

**Il tempo rimanente** come anello: un giorno senza gioco indica *Niente gioco*, non *0 min*; il tempo extra dato oggi appare come un segmento più chiaro alla sua estremità, e l'anello scorre verso ogni nuovo valore.

Sotto, ciò che fermerà il gioco per primo:

- prima dello scadere del tempo o di Sogni d'oro, il resto della giornata come una linea, con il momento attuale alla sua sinistra, e ognuno dei due come un segno con la sua ora (*16:40 tempo scaduto*, *21:00 ora di dormire*), in verde acqua fino al primo, in ambra nei suoi ultimi 15 minuti;
- altrimenti a parole: Sogni d'oro una volta esaurito il tempo del giorno, quando si può giocare di nuovo; mentre il filtro famiglia è sbloccato, il limite di oggi in pausa e il perché.

### Le azioni

- **Tempo extra**, le sue quantità su una riga (+15 min, +30 min, +1 h), ognuna a portata di una sola pressione, poi **…** per qualsiasi altra (una durata, un altro giorno): una quantità selezionata sposta in avanti sulla linea lo scadere del tempo (*con 15 min in più*), o dice sul segno di Sogni d'oro che questo arriva comunque prima; la prima risalta in verde acqua quando restano 15 min o meno, o niente. Il tempo extra di un giorno precedente mai tolto viene tolto dal tempo extra o dal *Basta giocare per oggi* successivo, nella stessa scrittura, così non resta alzato.
- **Basta per oggi**, **Mostra al bambino**.
- **Limite di oggi…**: il limite di oggi scelto sul momento, scritto dopo una sola conferma.
- **Il profilo in vigore**, con il suo nome, una volta salvato un profilo (*Profili…* quando nessuno corrisponde): Ⓐ li elenca, quello in vigore spuntato, per metterne in vigore un altro dopo una sola conferma (i giorni che cambiano), o *Gestisci i profili…*.
- Mentre il filtro famiglia è sbloccato, **Riattiva** viene per primo, su tutta la larghezza della riga, e *Tempo extra* si fa da parte.
- Senza limiti in nessun giorno, **Impostare i limiti della settimana** apre la settimana in *Tempo di gioco*.

### I riquadri e le pillole

- **Sogni d'oro** (quando si può giocare di nuovo, o tra quanto suona quando la console non lo dice; se è disattivato, *Disattivata* in grande e Ⓐ *Impostarla*), **il filtro famiglia** e **l'orologio di rete**, come riquadri.
- Lo stato della console come **pillole**:
  - una dice se il reindirizzamento DNS di Atmosphère blocca i server di Nintendo, e Ⓐ su di essa quali e cosa cambia: nessuna sincronizzazione per l'app Filtro famiglia, nessun orologio di rete che si regola da solo;
  - un'altra, quando PlayGuard è aperto come applicazione, che il tempo passato in PlayGuard viene contato: come quel gioco quando è aperto sopra un gioco (*Aperto da un gioco*), con il nome della sua icona quando è avviato da un forwarder del menu HOME (*Aperto dalla sua icona HOME*), con Ⓐ che spiega come;
  - un gioco lasciato aperto nel menu HOME compare come pillola ambra (*continua a contare*, con Ⓐ che spiega perché), quando la pillola sul tempo di PlayGuard stesso non lo dice già;
  - nessuna delle due mentre il filtro famiglia è in pausa per te: il tempo passato qui allora non è quello del bambino.
- Le pillole mettono prima ciò che richiede il genitore (ambra, con un triangolo), poi ciò che è attivo (verde acqua, con una spunta), poi il resto (grigio, con un punto): la forma lo dice quanto il colore.
- Ciò che va bene e ciò che è solo detto si raccolgono in una sola pillola dopo quelle che richiedono il genitore (*✓ 3 controlli a posto*); Ⓐ su di essa li mostra, finché la scheda resta aperta.
- Sotto le pillole, il tempo extra ancora da togliere (Ⓐ lo toglie) e l'avviso "Tempo scaduto" finché è disattivato (Ⓐ lo riattiva).

### L'aspetto con cui iniziare

Il primo avvio chiede quale aspetto usare: *Orizzonte* (già scelto), *Boréale* o *Mosaico*, ognuno con un'immagine della sua schermata principale, nel tema in uso. Ⓐ prende quello selezionato, poi si apre *Primi passi*; Ⓑ rimanda la scelta, con Orizzonte. L'aspetto nativo della Switch resta in *Preferenze › Aspetto*, con gli altri tre.

Dopo un aggiornamento da una versione che non lo chiedeva (1.4.0 o precedente), la stessa schermata appare una volta, dopo *Novità*: l'aspetto in uso è segnato, *Orizzonte* è indicato come nuovo, e Ⓑ lascia aspetto e colori com'erano. Quando più di queste schermate si susseguono, una riga in alto mostra i passaggi e quello in cui ti trovi.

### Primi passi

Finché il PIN e i limiti della settimana non sono impostati, un riquadro sopra gli altri riquadri elenca i tre passaggi (il PIN, un limite giornaliero, l'orologio di rete), ognuno spuntato in verde acqua una volta fatto o cerchiato in ambra, con quanti sono fatti (*1 di 3*); Ⓐ su uno lo fa lì.

### La console sta contando?

Il tempo di PlayGuard stesso viene contato mentre gira come applicazione, quindi con un limite oggi il tempo rimanente deve scendere mentre è aperto. Quando non si è mosso per circa 90 s sullo schermo (timer attivo, un limite oggi, né sbloccato né in pausa per te, non aperto dall'album), una riga ambra sotto il tempo giocato indica *La console non sta conteggiando il tempo di gioco in questo momento*, con le cause probabili:

- l'orologio è stato portato indietro (riprende a contare più tardi);
- l'orologio di rete non è mai stato impostato (*Tempo di gioco › Orologio di rete*);
- un limite è appena stato scritto (avvia un gioco per un minuto, poi controlla).

Sparisce appena il tempo rimanente si muove di nuovo. Lo dice anche Tempo di gioco.

### Modificato fuori da PlayGuard

Il tempo di gioco di oggi ripartito da zero nello stesso giorno (lo fa un cambio d'orologio), l'orologio della console spostato di più di 5 minuti, limiti diversi da quelli che PlayGuard ha visto per ultimi (l'app Filtro famiglia, un altro strumento): un riquadro ambra sopra l'anello finché non viene chiuso (Ⓐ) o fino al giorno dopo, e una voce nella cronologia delle modifiche. PlayGuard non gira in background: vede solo ciò che è cambiato mentre era aperto, o dalla sua ultima apertura, quando rilegge la console.

### Le impostazioni sono state spostate

Le impostazioni di PlayGuard sono in sette sezioni, le stesse in ogni aspetto: Tempo di gioco, Protezione, Console, Connessioni, Backup, Preferenze, Aiuto e info. *Boréale* e *Nativo* le hanno nella barra laterale, sotto *Oggi* e *Attività*; *Mosaico* in riquadri; *Orizzonte* nel pannello di **＋**, ognuna con qualche parola su ciò che contiene.

Dopo un aggiornamento da una versione che le aveva altrove, una schermata dice una sola volta dove sono finite, dopo *Novità* e la scelta dell'aspetto: è elencato solo ciò che si è spostato rispetto alla versione che avevi, sotto il nome della sua sezione. Una prima installazione non la mostra mai. La scheda su cui si apre PlayGuard, le schede nascoste dalla barra laterale e le scorciatoie si adeguano da sole.

### Al limite

La console mostra "Tempo scaduto", poi sospende il gioco (senza "continua") o si limita ad avvisare: *Quando il tempo è scaduto* indica quale e permette di cambiarlo, una volta impostato un limite o Sogni d'oro ([dettagli, in inglese](../parental-controls.md#when-the-time-runs-out)).

### Tempo extra e basta giocare per oggi

- **Tempo extra oggi**: +15 min, +30 min, +1 h per impostazione predefinita.
- **Basta giocare per oggi**: limite 0 solo per oggi, *Adesso* o *Tra 5 minuti* quando il tempo giocato è noto (il limite diventa allora il tempo giocato + 5 min, il tempo di salvare). Al blocco compare il "Tempo scaduto" della console, e i progressi non salvati possono andare persi — la conferma lo dice.
- **Il giorno dopo** — all'avvio, o a mezzanotte se l'app è aperta — PlayGuard rimette il limite abituale:
  - dopo il tempo extra, da solo, senza domande né PIN (abbassa solo il limite, come fa la riattivazione del filtro famiglia), sbloccando per un attimo se il timer sta contando e bloccando di nuovo subito. Aspetta finché non può scrivere (modalità sola lettura, un firmware che non supporta, *Blocca tutti i giochi* attivo) e, una settimana dopo nello stesso giorno, finché il limite più basso fermerebbe il gioco in corso (allora il giorno dopo). Per tenere più tempo in un giorno, cambia il limite di quel giorno;
  - dopo *Basta giocare per oggi*, chiede se tenere 0 o rimettere il limite (con il PIN, come ogni modifica che alza un limite), oppure lo rimette come ogni modifica (*Tempo di gioco › Tempo extra › Dopo "Basta giocare per oggi", ripristina il limite*); rimettere "nessun limite" viene sempre chiesto.
- **Tempo extra in un altro giorno** (*Tempo extra › Un altro giorno…*, alla fine del suo elenco): domani o uno dei cinque giorni successivi, ognuno elencato con il suo limite, poi la quantità. Il limite di quel giorno viene alzato subito, solo per quella data, e rimesso da solo (abbassa solo il limite) la prossima volta che PlayGuard viene aperto dopo la fine di quel giorno — non su una console su cui PlayGuard non viene aperto, dove lo mantiene anche lo stesso giorno della settimana successiva. Uno alla volta: l'elenco propone allora di toglierlo (il suo limite torna subito com'era). Una modifica del limite di quel giorno nel frattempo (la settimana, un profilo…) prevale: non viene rimesso nulla.
- **La schermata «tempo scaduto» della console**, con un orario della nanna impostato: dopo una modifica che ridà tempo, la console la lascia visibile. PlayGuard la chiude disattivando per 5 secondi la nanna di oggi e reimpostandola, una volta ribloccato il filtro famiglia (non durante quelle ore). La annota prima sulla scheda SD: torna anche se PlayGuard viene chiuso nel frattempo.

### La schermata del bambino

*Mostra al bambino* in *Oggi*, per consegnare la console:

- solo il tempo rimanente (mentre il filtro famiglia è sbloccato, il limite di oggi, in pausa), quando finisce il gioco (*Finisce verso le 16:40*; quando Sogni d'oro arriva prima, l'anello fa invece il conto alla rovescia fino ad esso, *45 min prima di dormire*, come nell'ultima ora di un giorno senza limite), l'ora di andare a letto e cosa succede quando il tempo è scaduto;
- pensata per essere letta dall'altra parte della stanza, sulla TV; il suo testo mantiene la sua dimensione qualunque sia la dimensione del testo (solo il titolo e il piè di pagina la seguono, come in ogni schermata);
- negli ultimi 5 minuti (di gioco o prima dell'ora di andare a letto), la fine diventa ambra e l'anello pulsa lentamente; l'ora di andare a letto diventa ambra negli ultimi 30;
- Ⓐ e Ⓨ, i tasti del genitore, sono indicati in piccolo in alto a destra, così il piè di pagina mostra solo quello del bambino;
- Ⓐ apre PlayGuard, le schermate del genitore, con il PIN; Ⓨ dà tempo extra da lì, dopo il PIN (le quantità di *Tempo extra*, restando sulla schermata del bambino); Ⓑ esce da PlayGuard, senza chiedere nulla;
- Ⓧ *Chiedi altro tempo*, il tasto del bambino: sceglie una delle quantità di *Tempo extra* e il genitore riceve la richiesta in Home Assistant, per concederla o rifiutarla da ovunque. Serve *Richieste di tempo*, disattivato per impostazione predefinita, da attivare prima con il PIN (*Home Assistant › Comandi ricevuti*): fino ad allora il tasto lo spiega e non invia nulla. La schermata dice a che punto è la richiesta (in attesa, concessa, rifiutata, senza risposta). Una richiesta alla volta, solo in un giorno con un limite; decade dopo 30 minuti o a mezzanotte, e dopo un rifiuto o una scadenza bisogna attendere 5 minuti per chiedere di nuovo.
- finché il filtro famiglia è ancora sbloccato temporaneamente (*Sblocca temporaneamente*), la schermata si apre proponendo di riattivarlo alla chiusura di PlayGuard (*Riattiva all'uscita*) o di lasciarlo sbloccato: lo chiede quando compare la schermata del bambino, non quando il bambino esce;
- con *Preferenze › All'avvio › Avvia dalla schermata del bambino*, PlayGuard si apre su di essa, al posto della schermata di blocco di *Per aprire PlayGuard* (il suo PIN viene chiesto da Ⓐ e Ⓨ): i controlli all'avvio e le loro schermate (una nuova versione, il firmware, i primi passi) aspettano che entri il genitore.

Con il testo più grande, Oggi sta ancora in una sola schermata: la riga sopra il titolo indica solo il giorno e il suo limite (*GIOVEDÌ · 2 h*), i pulsanti e i riquadri si stringono un po'. Si aggiorna ogni 5 s (Ⓧ aggiorna subito).

## Attività — chi ha giocato a cosa, e per quanto

*[Provalo nel simulatore ›](https://guard.boreale.dev/simulator/?tab=activity&utm_source=github&utm_medium=docs)*

Tempo per gioco **oggi**, negli **ultimi 7 giorni** e **in totale**, dal registro attività della console stessa — per tutti gli utenti o per **un solo utente** (gli utenti come chip in alto, quando la console ne ha più di uno). PlayGuard si apre sull'utente mostrato per ultimo, o su quello scelto in *Account mostrato per primo* (tutti gli utenti, o uno solo; in fondo alla scheda, con *Tutti i giochi*).

### In alto

- Gli utenti come chip, il periodo e *Esporta*.
- Oggi, gli ultimi 7 giorni e da sempre come cifre. Sotto gli ultimi 7 giorni, il confronto con i 7 precedenti, al giorno: ▲ *20 min in più al giorno rispetto alla settimana prima* in ambra, ▼ in meno in verde acqua, *come la settimana prima* entro 5 minuti.
- I quattro giochi più giocati come riquadri (Ⓐ ne apre uno); sugli ultimi 7 giorni, quello giocato più della settimana prima dice di quanto, a partire da mezz'ora (▲ *2 h in più della settimana prima*).
- Niente giocato nel periodo: un riquadro lo dice, con *Vedi da sempre* quando c'è qualcosa da vedere.

Sotto, due righe aprono ciascuna una propria schermata: *Riepilogo* e *Orari di gioco, ultimi 7 giorni*.

### Grafici e riepilogo

- **Un grafico degli ultimi sette giorni** (oggi a destra, una legenda sotto), con il limite di questa settimana per ogni giorno come linea e il tempo oltre il limite in ambra, segnato !; i totali di oggi, della settimana e di sempre.
- **Un riepilogo** sul periodo scelto (oggi, gli ultimi 7 giorni, gli **ultimi 30 giorni** o da sempre), per l'utente mostrato: media al giorno, il gioco più giocato, i giorni giocati e quello più intenso (ultimi 7 giorni), la sessione media (da sempre).
- **Orari di gioco, ultimi 7 giorni**: un quadratino per ogni ora di ogni giorno, dal giorno in cui inizia la settimana (*Preferenze › Lingua e calendario*; il lunedì per impostazione predefinita in gran parte d'Europa), tanto più intenso quanto più si è giocato (tutti i giochi, l'utente mostrato); poi le sessioni (giocare con pause inferiori a 5 minuti è una sola sessione, cambio di gioco compreso) e la loro durata media, la più lunga e il suo giorno, le due ore consecutive più intense, e il tempo giocato tra le 21:00 e le 06:00.

### Tutti i giochi e la pagina di un gioco

- **Tutti i giochi**, in una schermata a parte: ogni gioco giocato nel periodo, i più giocati per primi, come **griglia di copertine** o come **elenco** (L3 cambia, e la scelta viene ricordata), con i dati del gioco selezionato sempre in alto: icona e nome, il tempo di gioco del periodo, il totale di sempre, gli avvii e l'ultima partita. Ⓧ sceglie il periodo (la scheda Attività segue). Una riga sotto di essi apre *Console › Giochi installati*. **ZL** mostra tutto, solo i giochi o solo gli homebrew, ciascuno con il suo numero; **ZR** li ordina per tempo di gioco, ultima partita o nome (un titolo senza nome va in fondo). La schermata dice entrambe le cose, con *Predefinito* quando una è cambiata; si apre sempre con tutto, nell'ordine scelto in *Preferenze*.
- Le icone vengono lette intorno al gioco selezionato (non in modalità applet, per risparmiare memoria); un controller grigio le sostituisce finché non arrivano, e per un gioco che non ne ha.
- Una libreria grande mostra i primi 50 giochi, poi *Mostra tutti i giochi* (al massimo 100 giochi in modalità applet); l'esportazione li contiene sempre tutti. PlayGuard legge al massimo 256 giochi (prima quelli di questa settimana): oltre, la scheda Attività, Tutti i giochi e l'esportazione (non il CSV) dicono che ne mancano alcuni, e il totale di sempre li esclude.
- **Ⓐ su un gioco:** ultima e prima partita, avvii e classificazione per età, le cifre di oggi, degli ultimi sette giorni e di sempre, i sette giorni a barre. Poi una riga per ciascuna cosa: *Sessioni*, *Mese per mese* e *Per utente* (i loro elenchi, ognuno su una sua schermata), *Nome e immagine*; un homebrew ha prima *Giocato da*. I giochi eliminati conservano i dati di sempre, anche uno eliminato prima dell'installazione di PlayGuard purché il registro di gioco della console lo nomini ancora, e il loro nome una volta che PlayGuard l'ha visto (altrimenti *Gioco eliminato* e il suo ID titolo). I programmi della console stessa (il menu HOME, l'Album, il Nintendo eShop…) non contano mai come giochi: se compare l'ID titolo di uno di essi, viene chiamato con il suo nome anziché come gioco sconosciuto, e un applet che un firmware più recente aggiunge e che PlayGuard non conosce ancora compare come *Applet di sistema* con il suo ID titolo.
- **Sessioni** (Ⓐ su un gioco, poi *Sessioni*): quando è stato giocato, sessione per sessione. Il numero di sessioni e la loro durata media, la più lunga, il tempo per giorno della settimana a barre, poi le ultime 50, ognuna con il giorno, l'ora di inizio e di fine, la durata e l'account che ha giocato. Nei dati di un account ci sono solo le sue sessioni, senza il nome di nessun altro; un homebrew assegnato a un account conta come suo. Le pause sotto i 5 minuti restano nella sessione, a meno che non subentri un altro account. Tutto è letto dal registro di gioco della console all'apertura della schermata, con una percentuale che indica l'avanzamento: col tempo la console elimina le voci più vecchie, quindi la schermata dice quando inizia il registro, e le importazioni e i giorni più vecchi non hanno sessioni.
- **Rinomina** (Ⓐ su un gioco, poi *Nome e immagine › Rinomina*): un nome a tua scelta per un gioco o un homebrew, per esempio uno eliminato rimasto senza nome. L'Attività, i giochi installati, la campanella e le esportazioni di ciò che mostrano queste schermate lo usano (le esportazioni mantengono accanto l'ID titolo). *Ripristina il nome originale*, che mostra quel nome, lo rimette con una pressione. Il PIN viene chiesto come per ogni modifica. Nella console non viene scritto nulla: il menu HOME, i forwarder, la cronologia delle modifiche, il registro giornaliero e *Home Assistant* mantengono il nome originale. Un homebrew conserva il nome scelto quando il suo forwarder viene ricreato, e due homebrew con lo stesso nome scelto appaiono in una sola riga.
- **Cambia l'immagine** (Ⓐ su un gioco, poi *Nome e immagine › Cambia l'immagine*): un'immagine a tua scelta al posto dell'icona di un gioco o un homebrew, per esempio uno eliminato rimasto senza icona. Metti dei file JPEG o PNG (al massimo 8 MB, 4096 pixel per lato e 8 megapixel) in `config/boreale/playguard/icons` sulla scheda SD, oppure scegli uno screenshot dell'album; i file con il nome del gioco o il suo ID titolo vengono per primi. L e R spostano il quadrato conservato lungo un'immagine non quadrata. L'Attività, i giochi installati e i loro controlli la usano. PlayGuard ne conserva una piccola copia (256 × 256): un'immagine grande non rallenta nessun elenco e il file si può eliminare; se la copia manca o è danneggiata, l'icona originale torna da sola. *Ripristina l'icona originale* la rimette con una pressione. Il PIN viene chiesto come per ogni modifica. Nella console non viene scritto nulla: il menu HOME, i forwarder e *Home Assistant* mantengono l'icona originale. Un homebrew conserva la sua immagine quando il suo forwarder viene ricreato. Assente in modalità applet, che non mostra icone.
- **Gli homebrew** (un forwarder del menu HOME: quello di PlayGuard stesso, quelli che ha creato, quelli creati da un'altra app) contano nell'Attività come i giochi, dato che il timer di gioco della console ne conta il tempo: ognuno con il nome del suo homebrew, *PlayGuard* per il suo, l'ultimo nome visto da PlayGuard per uno eliminato nel frattempo, altrimenti *Homebrew* e il suo ID titolo. Il collegamento a Home Assistant pubblica solo i giochi per nome; il tempo degli homebrew vi arriva come un unico totale. La console non apre alcun utente in un forwarder, quindi questo tempo è in *Tutti gli utenti* ma nelle cifre di nessuno. Su una console con più utenti, *Attività › Chi gioca agli homebrew* (o *Giocato da* nella schermata dell'homebrew) assegna ogni homebrew all'utente che ci gioca: tutto il suo tempo, passato e futuro, conta allora nell'Attività di quell'utente. Due forwarder con lo stesso nome (uno rifatto, o creato da un'altra app) compaiono in una sola riga. Cambia solo ciò che mostra l'Attività: i limiti, il limite settimanale, i dati della console e il registro giornaliero restano come sono. Home Assistant segue questa scelta e mostra anch'esso il tempo dell'homebrew per quell'utente, oggi e questa settimana. Un utente eliminato dalla console non ha più nessun homebrew. Si può scegliere anche quando si crea un forwarder in *Protezione › Homebrew protetti* (*Chi gioca a …?*, chiesto dopo il nome) o nella sua scheda; per un homebrew con un nome già assegnato non viene più chiesto. *Scegli un utente all'avvio* evita la scelta qui: la console registra allora chi ha giocato. Attivandolo l'assegnazione viene tolta, così nessun tempo conta due volte.

### Utenti

- Il tempo di un gioco che nessun utente detiene (alcuni giochi non ne chiedono mai uno, o l'utente è stato eliminato nel frattempo) compare come *Senza utente*, a partire da un minuto.
- Un utente che PlayGuard non aveva mai visto viene segnalato in ambra nella scheda per 30 giorni (*Nuovo utente dal …*: un utente nuovo è un modo noto per ricominciare da zero) e registrato nella cronologia delle modifiche; gli utenti presenti quando PlayGuard li elenca per la prima volta non vengono segnalati.

### Esportazione e condivisione

- **Esportazione sulla scheda SD** (*Esporta*) in CSV, JSON, XLSX (Excel) o PDF, una colonna per giorno, poi gli ultimi 7 giorni, gli ultimi 30 giorni e da sempre.
- **Il registro giornaliero** (*Esporta › Il registro giornaliero*): ogni giorno che PlayGuard ha conservato, una riga per giorno, gioco e utente, negli stessi quattro formati. PlayGuard aggiunge alla propria cronologia (sulla scheda SD, un file per anno e sistema) i sei giorni completi prima di oggi ogni volta che legge i dati di gioco. Legge anche tutto il registro di gioco della console una prima volta, poi una volta alla settimana, e aggiunge i giorni più vecchi che mancano alla sua cronologia, anche per ogni utente: un giorno in cui l'app non è stata aperta non va perso, finché la console lo conserva (col tempo elimina le voci più vecchie). CSV e JSON sono nel [formato `activity-daily`](../config.md#activity-daily-the-play-time-history-to-exchange) (in inglese), leggibile da un foglio di calcolo o da un altro strumento.
- **Importa** (*Importa*, a sinistra di *Esporta*): legge un file giornaliero, un JSON o un CSV nel [formato `activity-daily`](../config.md#activity-daily-the-play-time-history-to-exchange) (in inglese), da `sd:/config/boreale/playguard/import/` (un foglio di calcolo di un'altra console, un'esportazione precedente, uno script), o la cronologia dell'altro sistema (*Dall'altro sistema*, su una console con sysMMC ed emuMMC). Un'anteprima dice quante righe sono state lette, il periodo e i giochi che coprono, quante sono nuove, quanti giorni contengono già dati e quali righe vengono saltate e perché; non si scrive nulla finché non confermi. Le letture della console prevalgono sempre su un file; tra due importazioni resta la prima. Un'importazione è un unico lotto: *Importazioni fatte* le elenca, e ognuna si toglie in un solo passaggio. I giorni importati alimentano il file della cronologia e la sua esportazione; non cambiano mai un limite.
- **Quest'anno** e **Tutta la cronologia** (nell'elenco dei periodi, con *Ultimi 30 giorni*): gli stessi riquadri, riepilogo e *Tutti i giochi* sulla cronologia datata che PlayGuard conserva sulla scheda SD (i giorni completi della console, letti a ogni apertura dell'app, e ciò che hai importato), con il gioco di oggi aggiunto. Risale fin dove arrivava il registro della console la prima volta che PlayGuard lo ha letto. La schermata di un gioco elenca i suoi ultimi dodici mesi. *Da sempre* resta il totale della console più ciò che le importazioni hanno aggiunto, con la parte importata indicata a parte (*di cui 3 h importate*): un'importazione che copre giorni che la console aveva già contato nel suo totale li conta due volte, quindi importa ciò che la console non ha mai visto. Un'importazione senza utente compare solo in *Tutti gli utenti*. Nessuno dei due periodi viene esportato o inviato a Home Assistant.
- Si apre subito sugli ultimi dati letti (conservati sulla scheda SD tra un avvio e l'altro), aggiornati in background quando hanno più di un minuto; Ⓧ li rilegge subito, con un indicatore di caricamento.
- I tempi sono approssimativi se l'orologio della console è stato cambiato.

### L’attività delle console collegate

Con le [console collegate](#console-collegate), accanto agli account compare un’etichetta **Questa console**. Offre *Questa console*, *Tutte le console collegate*, una console o una persona (gli account abbinati in *Chi gioca*). Una console da sola non mostra nulla di tutto questo.

- Le cifre, le barre della settimana, *Per console*, *Chi ha giocato* e i giochi sono quelli di tutto il gruppo nel periodo scelto. Ogni cifra dice quale parte viene da ogni console; un gioco giocato su due console è una sola riga.
- Nulla è contato due volte: la giornata di una console viene solo da essa, e il tempo importato da un file non entra nelle cifre del gruppo.
- Una console assente è segnalata in ambra con la data delle ultime notizie: conta quello che ha giocato fino ad allora. I giorni che una console non ha mai inviato sono detti mancanti, non non giocati.
- Ⓐ su una console mostra solo quella; di nuovo, tutte. Ⓐ su un gioco giocato su più console dice quanto su ciascuna.
- In un giorno letto dal broker, i giochi non sono distinti per persona: i totali sono completi e la schermata lo dice.

Quanta cronologia delle altre console viene conservata si sceglie in [Console collegate](#console-collegate) (*Tempo di gioco delle altre console*).

## Tempo di gioco — la settimana è l'editor

*[Provalo nel simulatore ›](https://guard.boreale.dev/simulator/?tab=play_timer&utm_source=github&utm_medium=docs)*

### Modificare la settimana

Ⓐ su un giorno lo modifica:

| Tasto | Nella modifica |
|---|---|
| ↑/↓ | Lo cambia di 15 min, di un'ora se tenuti premuti |
| ←/→ | Passa al giorno successivo |
| Ⓛ | Lo copia da lunedì a venerdì |
| Ⓡ | Lo copia sul weekend |
| Ⓨ | Nessun limite |
| Ⓧ | Una durata esatta (*Inserisci una durata…*: ↑/↓ di 15 min, di un'ora se tenuti premuti, Ⓛ/Ⓡ di 5 min, con OK selezionato) |
| Ⓐ o Ⓑ | Termina la modifica (Ⓐ dice quale giorno: *Fatto per lunedì*; non è ancora salvato nulla) |

- Al tocco, un giorno toccato passa in modifica, poi un tocco sulla sua parte alta o bassa lo cambia di 15 min.
- Le modifiche si salvano insieme, con **+** o *Salva*, come nell'editor per giorno (la conferma elenca i giorni cambiati, prima → dopo); *Annulla* le rimette com'erano. Le modifiche restano quando passi a un'altra schermata, editor per giorno compreso; se esci da PlayGuard con modifiche in sospeso, ti chiede se salvarle.
- Dentro la barra di ogni giorno, il tempo giocato nella sua ultima occorrenza (oggi compreso, tutti gli utenti). Oltre il limite, la barra è piena e la sua cima in corallo, per la stessa parte che il tempo oltre il limite occupa nel tempo giocato; una legenda sotto la settimana lo dice (*limite superato*), e anche il limite è in corallo. I giorni dopo oggi mostrano il gioco della settimana scorsa, più tenui (selezionato: *Venerdì precedente: 2 h 10 giocato su 2 h*).
- Un giorno cambiato e non ancora salvato ha il limite in ambra e la barra contornata d'ambra; sotto la settimana, i dati del giorno selezionato (*Giovedì: 1 h 20 giocato su 2 h*).
- Sopra la settimana, in ambra, un limite raggiunto e ciò che fa allora la console, o la console che non conta il tempo di gioco.
- `0` minuti significa *niente gioco quel giorno*; *Rimuovi il limite di tempo di gioco* disattiva il timer.

### Le regole, una riga ciascuna

Ogni riga dice che cosa è impostato e apre la sua breve schermata; ciò che ora non ha effetto non viene mostrato. Con una barra laterale (*Boréale*, *Nativo*) la settimana viene per prima, sopra le righe; gli altri aspetti la hanno in *Limiti per giorno*, e *Orizzonte* anche nelle sue *Regole*.

- **Limiti per giorno ›** la settimana, modificata come sopra, con le sue impostazioni rapide: *Stesso limite ogni giorno*, *Da lunedì a venerdì…*, *Fine settimana…* (un elenco rapido o una durata esatta, *Inserisci una durata…*), e i **profili**. Nulla viene scritto prima di *Salva*. Mentre *Blocca tutti i giochi* è attivo, la riga lo dice e apre *Protezione*, dove si disattiva.
- **Limite settimanale ›** un budget per l'intera settimana ([sotto](#limite-settimanale)). Del budget e delle pause per gli occhi si occupa l'agente Boréale: quando non è installato, la riga dice *Installa l’agente* e apre *Connessioni › Componenti*; un limite o delle pause impostati prima vengono conservati e indicano *non applicato* in ambra.
- **Sogni d'oro ›** l'avviso, per giorno della settimana, e quando si può di nuovo giocare ([sotto](#sogni-doro)).
- **Quando il tempo è scaduto**: sospendere il software o solo avvisare; compare quando è impostato un limite o un'ora della buonanotte. Che cosa fa ciascuna scelta è nel suo aiuto. Scegliendo *Sospendi il software* con le pause per gli occhi attive, PlayGuard dice che smetteranno di funzionare.
- **Pause per gli occhi ›** ([sotto](#pause-per-gli-occhi)): non compare mentre il timer sospende il software, a meno che siano attive (in ambra: in quel caso non fanno nulla).
- **Tempo extra ›** le durate proposte e il ripristino del limite abituale.
- **Orologio di rete ›** e se è preciso, dato che i limiti si basano su di esso ([sotto](#orologio-di-rete)).
- **Avanzate ›** le azioni di classe debug e *Rimuovi il limite* (la cronologia permette di annullarlo).

Ogni conferma elenca i giorni che cambiano, prima → dopo. Mentre il filtro famiglia è sbloccato temporaneamente, il tempo di gioco *potrebbe* non essere contato: la questione è ancora aperta ([documentazione, in inglese](../parental-controls.md#still-open)).

### Pause per gli occhi

*Tempo di gioco › Pause per gli occhi* chiede una pausa dopo un periodo di gioco di seguito (*Ricordami dopo*: disattivato, 30, 45, 60 o 90 min, o un'altra durata da 5 min a 4 h), per una pausa che conta a partire da una durata minima (*Una pausa dura almeno*: 5, 10 o 15 min, o un'altra da 1 min a 1 h, sempre più breve del periodo). Una giornata tipo: due ore in quattro blocchi di 30 minuti, separati da 5 minuti. In modalità sviluppatore gli elenchi aggiungono valori brevi (2, 5 e 10 min per il periodo, 1 e 2 min per la pausa) e *Altro…* accetta un periodo da 2 min, per provare le pause senza aspettare; la console tiene i suoi limiti in minuti interi, quindi niente sotto il minuto.

- **Come funziona.** La console ha un solo limite al giorno e nulla può essere disegnato sopra un gioco, quindi il promemoria è il messaggio "Tempo scaduto" della console stessa: l'agente Boréale imposta il limite del giorno alla fine del blocco in corso, poi lo rimette una volta fatta una pausa o quando il gioco è continuato oltre (un altro promemoria arriva un periodo dopo). Una pausa è il tempo di gioco che non si muove per almeno la durata della pausa, qualunque sia il motivo: il menu HOME, la modalità standby o la console spenta. Il tempo in standby non conta come gioco, quindi un riposo in standby non costa nulla. Il vero limite del giorno, quando arriva prima, è il limite come sempre.
- **Richiede *Quando il tempo è scaduto › Solo avviso*,** altrimenti la console fermerebbe il gioco a ogni promemoria (la schermata lo dice), e l'avviso "Tempo scaduto" attivo (*Tempo di gioco › Avanzate*), altrimenti la console non mostra alcun messaggio. L'agente deve essere installato (*Connessioni › Componenti*): PlayGuard non gira mentre si gioca sulla console.
- **L'app Filtro famiglia per Nintendo Switch vede il limite cambiare** a ogni blocco: circa una scrittura per blocco, quattro per due ore in blocchi di 30 minuti.
- **Dove si conserva:** in `rules.json` della cartella del sistema (`breaks`, [formati](../contributing/formats.md)), riletto ogni volta, quindi è quella mostrata una modifica fatta da Home Assistant (*Pause interval*, *Pause length*). La prima volta, il file viene creato a partire dalla settimana attuale della console, come settimana impostata dal genitore.

### Profili

- **Profili** salvati sulla scheda SD: applica (un profilo già in vigore lo dice e basta), modifica, rinomina o elimina un profilo; salva i limiti attuali o creane uno nuovo.
- Qualsiasi nome, in qualsiasi scrittura (*École*, *周末*, *Выходные* …) — un nome senza lettere latine riceve un nome di file tutto suo, e due nomi che porterebbero allo stesso file vengono individuati.
- **Profilo programmato** (*Profili › Profilo programmato*): *Con Home Assistant*. PlayGuard funziona solo mentre è aperto, quindi non può cambiare profilo da solo il giorno giusto: lo fa Home Assistant, da un calendario o dalle vacanze scolastiche, una volta che *Connessioni › Home Assistant* gli collega la console (un'automazione che imposta il suo selettore *Profilo*; [la guida a Home Assistant](../home-assistant.md), in inglese). Un profilo programmato con una versione precedente viene ancora proposto quando inizia il suo periodo, e la riga lo cambia, lo toglie o lo termina ancora.

### Sogni d'oro

- L'ora dell'avviso (dalle 16:00 alle 23:45, o *Disattivato*) e l'ora in cui si può giocare di nuovo (dalle 05:00 alle 09:00), la stessa ogni giorno, impostate con la levetta: su e giù di un quarto d'ora, L e R di un'ora.
- Oppure, con *Per giorno* (Ⓨ anche nella finestra dell'avviso), da lunedì a venerdì, il weekend o un solo giorno, mentre gli altri giorni mantengono la loro (ogni gruppo di giorni elencato con la sua ora). Quando i giorni differiscono, la riga indica ogni gruppo di giorni, e la settimana in *Tempo di gioco* mostra l'avviso di ogni giorno sotto il suo nome.
- La sua posizione nelle impostazioni del timer, ricavata dalle impostazioni dell'app Filtro famiglia, è verificata su una console (22.0.0); PlayGuard la modifica comunque solo quando la console riporta ciò che PlayGuard vi legge, controlla la risposta della console dopo la modifica e rimette le impostazioni precedenti se è diversa.

### Impostazioni del tempo extra e Avanzate

- **Tempo extra:** le quantità proposte (+15/+30/+1 h, +10/+20/+30 min …) e il ripristino del limite abituale senza chiedere dopo *Basta giocare per oggi* (il tempo extra viene sempre tolto senza chiedere). L'uno e l'altro avvengono la prossima volta che PlayGuard viene aperto, dal giorno dopo in poi: una console su cui non viene aperto mantiene il limite di quel giorno.
- **Avanzate ›**, una schermata a parte: *Rimuovi il limite*, in fondo e separato, appena un giorno ne ha uno; l'interruttore per le azioni di classe debug e, mentre è attivo, l'avviso "Tempo scaduto" attivato/disattivato e la pausa / ripresa del conto alla rovescia. Lo stesso interruttore permette a un backup o alla cronologia di rimettere l'avviso. Con *Quando il tempo è scaduto › Solo avviso*, quell'avviso è l'unica cosa che dice che il tempo è scaduto: non ha interruttore e resta attivo. PlayGuard lo attiva quando scegli *Solo avviso*, e da solo se lo trova disattivato (lo dice, e la cronologia lo conserva).

### Limite settimanale

*Limite settimanale ›*, una schermata a parte, fissa un budget di tempo di gioco per l'intera settimana, oltre al limite di ogni giorno: al massimo 1 h al giorno e 5 h nella settimana, per esempio, con i giorni scelti liberamente. Nessuno dei due limiti viene superato.

- Il budget è *Disattivato*, 3 h, 5 h, 7 h, 10 h o una durata qualsiasi; cambiarlo chiede il PIN come ogni aumento di un limite. La settimana inizia il giorno indicato in *Preferenze › Lingua e calendario › La settimana inizia il*.
- La schermata mostra quanto si è giocato questa settimana (tutti gli utenti) rispetto al budget, quanto resta, e i giorni che il budget abbassa (*Giovedì: 40 min invece di 1 h*). Quando non resta nulla, il gioco si ferma fino al primo giorno della settimana.
- La console tiene un solo limite per giorno della settimana, quindi il budget agisce abbassando il limite di un giorno: il limite di oggi è il minore tra quello del giorno e ciò che resta della settimana, e i giorni a venire vengono abbassati in anticipo perché la mezzanotte sia coperta. Lo fa l'agente (il modulo in background), una volta al giorno e a ogni modifica del budget; senza di esso, nulla tiene la settimana entro il budget: la schermata lo dice e propone di installarlo, di conservare il budget per dopo o di disattivarlo, ma non di sceglierne un altro.
- Mentre è in vigore un budget, la settimana in *Tempo di gioco* è quella che hai impostato, non quella che il budget ha abbassato; salvandola si salva anche la settimana che il budget tiene per essa (i limiti non superano mai il budget). *Disattivato* rimette subito la tua settimana. Una settimana impostata in qualsiasi altro modo (*Stesso limite ogni giorno*, il limite di oggi, un profilo, un backup, un annullamento dalla cronologia, *Rimuovi il limite*) diventa anch'essa la settimana che hai impostato, e la domanda dice che cosa ne lascia il limite settimanale. L'app Filtro famiglia per Nintendo Switch vede cambiare il limite del giorno.
- Le impostazioni sono in `nand/<system>/rules.json` (`week_budget_min`, `week_first_day`), lette dall'agente; la Cronologia elenca le scritture come *Limite settimanale*.
- Home Assistant lo imposta con il numero *Weekly limit* (minuti, 0 = nessuno) e vede *Played this week* e *Left this week*. Il comando cambia solo il budget, che PlayGuard sia aperto o che lo prenda l'agente; i limiti seguono alla successiva lettura dell'agente (entro un minuto). Un limite giornaliero, una settimana o un profilo inviato da Home Assistant diventa la settimana che hai impostato, come sulla console, e il limite settimanale continua a tenere i giorni al di sotto.

### Orologio di rete

*Orologio di rete ›*, una schermata a parte — l'orologio su cui si basa il tempo di gioco. Una console che non raggiunge mai i server di Nintendo mantiene questo orologio impreciso, il che falsa il tempo di gioco.

- **Orologio della console e orologio di rete**, fuso orario, precisione. Quando il reindirizzamento DNS di Atmosphère (`atmosphere/hosts`) manda altrove il server dell'ora di Nintendo (`aauth-lp1.ndas.srv.nintendo.net`), la console non può più regolare da sola il suo orologio di rete: questa schermata, la voce della campanella e il riquadro di *Oggi* lo dicono e rimandano alla misurazione qui sotto.
- **Scegli un server NTP pubblico** (≈ 50 integrati, per regione, o il tuo).
- **Misura** su 3 server (mediana; un avviso ambra quando non concordano): una finestra di dialogo mostra il risultato — di quanto l'orologio di rete è avanti o indietro, in grande, l'ora dei server accanto a quella dell'orologio di rete, la risposta di ogni server — e da lì imposta l'orologio di rete. Una misurazione resta valida per 2 minuti, con un conto alla rovescia sotto *Imposta l'orologio di rete* (non proposto mentre la console non segue l'ora di Internet, perché lo rifiuterebbe). La conferma lo dice: cambiare l'orologio azzera il tempo di gioco di oggi, quindi l'intero limite torna disponibile.
- **Un controllo dell'orologio di rete all'avvio**, attivo per impostazione predefinita (*Orologio di rete › Controlla l'orologio di rete all'avvio*): una voce da fare nella campanella e un avviso a comparsa quando è sfasato di un minuto o più, solo un'informazione nella campanella da 5 s; non imposta mai l'orologio. *Orologio di rete* mostra quella stessa lettura all'apertura, senza bisogno di misurare di nuovo. Sotto l'orologio di rete si legge di quanto si scosta dal server orario indicato, in ambra da 5 s, e a destra l'ora di quel server, che scorre accanto (un trattino finché non è misurata). L'orologio della console segue l'orologio di rete finché *Sincronizza l'orologio tramite Internet* è attivo: allora sono una sola scheda, *Console*. Se è disattivato, o se differiscono, ognuno ha la sua. *non sincronizzato* è un'altra cosa: è la console stessa a dire che il suo orologio di rete non è stato impostato né dal server di Nintendo né da PlayGuard, per quanto preciso sia. Anche *Tempo di gioco › Orologio di rete* dice se è preciso.

#### Nessun server risponde

Su una console senza Internet, *Usa l'orologio della console* è proposto nella finestra di dialogo del risultato, *Imposta l'orologio di rete sull'orologio della console* sotto la misurazione (e sul riquadro dell'orologio di rete di *Oggi*, quando la sua misurazione non riesce), dietro la stessa conferma.

- PlayGuard non ha nient'altro con cui confrontare l'orologio della console: la conferma mostra la sua ora e ti chiede di controllarla prima con un telefono o un orologio, e un orologio della console precedente al 2026 (mai impostato) viene rifiutato.
- Con *Sincronizza l'orologio tramite Internet* disattivato, l'orologio della console resta dov'è, e attivare l'impostazione in seguito non lo fa più saltare; se è attivato, l'orologio della console segue già l'orologio di rete, quindi la conferma dice di disattivarlo e di impostare l'ora a mano se è sbagliata.
- Scrive solo l'orologio, non il filtro famiglia, quindi non serve alcuno sblocco (il PIN di *Proteggi PlayGuard con il PIN* si applica comunque); come ogni cambio d'orologio, azzera il tempo di gioco di oggi.
- Non ancora provato su una console.

## Protezione — limitazioni per età, il PIN, lo sblocco, gli homebrew

*[Provalo nel simulatore ›](https://guard.boreale.dev/simulator/?tab=protection&utm_source=github&utm_medium=docs)*

Una riga per ogni cosa, con il suo stato alla fine; ognuna apre la sua breve schermata, e ciò che ora non ha effetto non viene mostrato.

- **Limitazioni per età ›** il livello in vigore ([sotto](#limitazioni-per-età)).
- **PIN ›** impostato o no; in ambra quando ha bisogno di te (nessuno, uno facile da indovinare, PlayGuard che si apre senza).
  - **Nella schermata del PIN:** impostarlo o cambiarlo (schermata del PIN di sistema), mostrarlo, proteggere PlayGuard con esso, chiederlo di nuovo, mettere in pausa il controllo parentale mentre sei in PlayGuard. Senza PIN, solo il modo per impostarne uno.
  - **Mostra il PIN**: dopo un avviso e il PIN stesso, chiesto ogni volta; registrato nella cronologia, poi viene proposto un nuovo PIN.
- **Blocca tutti i giochi**, un interruttore ([sotto](#blocca-tutti-i-giochi)).
- **Homebrew protetti ›** gli homebrew nel menu HOME, quali chiedono il PIN e il blocco del menu homebrew stesso ([sotto](#forwarder)). La riga dice *Menu bloccato* o *Menu aperto*; nulla senza PIN.
- **App Filtro famiglia ›** solo mentre è collegata; in ambra quando la sua prossima sincronizzazione sovrascriverebbe i limiti.
- **Sblocca temporaneamente:** toglie ogni limitazione finché non le riattivi o finché la console non si riavvia. Non compare senza PIN, né mentre è già sbloccato.
- **Avanzate ›** *Riattiva il filtro famiglia dopo una modifica* (se PlayGuard riattiva da solo il controllo parentale subito dopo una modifica che ha richiesto lo sblocco, attivo per impostazione predefinita; se è disattivato, la riga dice *Resta disattivato dopo una modifica* in ambra) e, in fondo e separato, [*Elimina il filtro famiglia*](#elimina-il-filtro-famiglia).

### Limitazioni per età

*Protezione › Limitazioni per età*, una schermata a parte: che cosa possono essere e fare i giochi, qualunque sia il tempo.

- **Il livello limitazioni:** Bambino piccolo, Bambino, Adolescente e Personalizzato affiancati come tessere, ognuno con ciò che limita (un lucchetto corallo per ciò che è limitato, una spunta verde per il resto, e i giochi installati che blocca; Ⓐ lo imposta; con *Personalizzato* in vigore, Ⓐ apre le sue impostazioni); *Nessuno* sotto di esse. Il livello in vigore dice *✓ Attuale*; il contorno verde acqua è solo dove si trova il focus. Ciò che un livello limita (limite di età, pubblicazione, comunicazione) viene ripetuto prima di impostarlo; *Nessuno* lo chiede in corallo, perché toglie ogni limitazione.
- **Impostazioni personalizzate ›** classificazione per età, pubblicazione sui social media, comunicazione con gli altri, in una breve schermata a parte; la riga c'è mentre *Personalizzato* è il livello in vigore (quelle di un livello predefinito sono nella sua tessera e cambiano solo con il livello). *Personalizzato* torna con le impostazioni che aveva: vengono elencate prima di applicarlo, poi si apre la loro schermata.
- **Sistema di classificazione** (PEGI, ESRB, USK, CERO …): l'elenco indica i paesi per cui classifica ognuno (PEGI: gran parte dell'Europa, ESRB: Stati Uniti, Canada e America Latina, USK: Germania, PEGI BBFC: Regno Unito…).
- **Giochi installati bloccati:** quanti dei giochi installati il livello in vigore blocca in base alla loro classificazione per età (*3 su 15*), con Ⓐ che li elenca con la loro classificazione (*PEGI 16*); lo dice anche la tessera di ogni livello (*Giochi bloccati · 3*).
  - Le classificazioni sono quelle di ogni gioco (i suoi dati di controllo, letti dal controllo dei giochi installati all'avvio o da *Console › Giochi installati*), secondo il sistema usato dalla console.
  - Un gioco che quel sistema non classifica non viene contato, né le eccezioni impostate nell'app Filtro famiglia.
  - La schermata di un gioco in Attività mostra la sua classificazione, e *bloccato al livello attuale* quando lo è.
- **Modalità VR.** I giochi autorizzati a comunicare sono nel rapporto di diagnostica, grezzi, finché il loro elenco non è compreso.

### Blocca tutti i giochi

*Protezione › Blocca tutti i giochi*: un interruttore che porta a 0 il limite di ogni giorno, quindi serve un PIN per avviare un gioco — un blocco leggero senza classificazioni per età né limiti di comunicazione.

- Blocca l'avvio dei giochi, non il menu HOME, e richiede un PIN: senza, o prima del firmware 21.0.0, non compare.
- I limiti precedenti tornano quando lo si disattiva.
- Mentre è attivo, *tempo extra* e *basta giocare per oggi* vengono rifiutati, e i limiti impostati in un altro modo (un profilo, un backup, la cronologia…) lo sostituiscono.

### Proteggi PlayGuard con il PIN

Il PIN in PlayGuard stesso:

| Impostazione | Effetto |
|---|---|
| *Mai* | Nessun PIN in PlayGuard (la campanella lo segnala finché la console ne ha uno) |
| *Prima di una modifica* | Tutti possono consultare, solo il genitore modifica |
| *Per aprire PlayGuard* (predefinita in una nuova installazione) | Una schermata di blocco all'avvio |

- Una volta inserito, il PIN vale fino alla chiusura di PlayGuard; *Richiedi di nuovo il PIN dopo 5 minuti* (attivato per impostazione predefinita) lo richiede trascorso quel tempo, e riporta la schermata di blocco di *Per aprire PlayGuard* quando PlayGuard torna in primo piano dopo 5 min o più.
- Controllato nel livello dei servizi, quindi nessuna modifica lo salta; bloccare di nuovo non lo chiede mai. *Mostra il PIN* lo chiede ogni volta, in ogni modalità e anche subito dopo averlo inserito, e un `config.json` mancante o danneggiato vale come *Per aprire PlayGuard*.
- La console mostra l'ultima immagine dell'app, sfocata, sopra la sua schermata del PIN: PlayGuard ne disegna una semplice apposta, nei colori del suo tema, con il motivo della richiesta (*Per aprire PlayGuard*, *Per modificare un'impostazione*, *Per mostrare il PIN*), così la schermata protetta non si vede dietro.
#### Il PIN mette in pausa il filtro famiglia mentre sei in PlayGuard

- Solo con *Protezione › PIN › Metti in pausa il filtro famiglia mentre sono in PlayGuard* attivato (attivato per impostazione predefinita; se è disattivato, inserire il PIN lascia il filtro famiglia com'è, e il tempo passato in PlayGuard conta come tempo di gioco). Attivarlo chiede il PIN.
- Una volta inserito il PIN (la schermata di blocco di *Per aprire PlayGuard*, la prima modifica con *Prima di una modifica*, il ritorno dalla schermata del bambino…), PlayGuard sblocca temporaneamente il filtro famiglia, così il tempo passato al suo interno non viene tolto dal tempo di gioco del bambino; *Aperto da un gioco* sparisce da Oggi.
- La pillola dell'intestazione dice *Filtro famiglia in pausa*, in verde acqua; toccarla spiega cos'è, con *Riattiva ora* (poi non torna in pausa finché il PIN non viene inserito di nuovo). Oggi mostra la giornata com'è per il bambino, e la tessera di Sicurezza dice *Filtro famiglia in pausa*, senza avvisi.
- Si riattiva da solo appena si esce da PlayGuard (menu HOME, standby) o lo si chiude, anche dal menu HOME (l'uscita lo aspetta), e mentre è aperta la schermata del bambino o la schermata di blocco. Tornati in PlayGuard con il PIN ancora valido, torna in pausa.
- Non dall'album (lì il tempo non conta, e un gioco può restare aperto dietro), non in modalità sola lettura, e mai sopra uno sblocco fatto con *Sblocca temporaneamente*, che resta com'è.
- Registrato come qualsiasi sblocco: se PlayGuard si fermasse senza bloccarlo di nuovo, il suo avvio successivo lo blocca di nuovo, e un riavvio della console lo fa da solo. Si basa sul fatto che il tempo non conta durante uno sblocco, dedotto ma non ancora misurato ([sotto](#cosa-conta-come-tempo-di-gioco)).
- **Il blocco del menu homebrew** si fa in *Protezione › Homebrew protetti › Menu homebrew*, dopo i suoi controlli (vedi [Forwarder](#forwarder)); è proposto quando c'è un PIN, perché il blocco lo chiede.
- **Uscire** mentre il filtro famiglia è ancora sbloccato chiede se bloccarlo di nuovo (*Riattiva ed esci* chiude anche il gioco sopra cui PlayGuard è stato aperto, tornando al menu HOME anziché a hbmenu); se invece viene chiuso dal menu HOME, PlayGuard lo blocca di nuovo al prossimo avvio, e un riavvio della console lo blocca da solo. La pausa di PlayGuard stesso non chiede nulla: finisce con la chiusura di PlayGuard.

### App Filtro famiglia

- In una schermata a parte (*Protezione › App Filtro famiglia*): se l'app Filtro famiglia per Nintendo Switch è collegata, la sua ultima sincronizzazione, e **scollega** (altrimenti la sua prossima sincronizzazione sovrascrive i limiti impostati qui: finché è collegata, ogni modifica che PlayGuard chiede di confermare lo ricorda).
- Quando il reindirizzamento DNS di Atmosphère (`atmosphere/hosts`) manda altrove il server del filtro famiglia di Nintendo, l'app non può sincronizzarsi: PlayGuard allora indica qui *sincronizzazione bloccata (DNS)* e non nomina l'app da nessun'altra parte (nessuna nota nelle finestre di dialogo, nessuna voce nella campanella, nessun passaggio nei primi passi, nessuna pillola in *Oggi*, nessun aiuto per decifrare, e lo scollegamento chiede conferma senza dire cosa sovrascriverebbe l'app).
- Finché è collegata e può sincronizzarsi, *Prima di scollegare: decifra due impostazioni* apre il confronto del blocco (vedi [CONTRIBUTING.md](../../CONTRIBUTING.md#no-code-needed), in inglese).

### Elimina il filtro famiglia

*Protezione › Avanzate*. Due conferme, irreversibile; prima viene salvato un backup delle impostazioni.

### Forwarder

*Protezione › Homebrew protetti*: un homebrew nel menu HOME, con la sua icona e il suo nome, avviato da lì come un gioco (un forwarder di NRO, come quelli creati da sphaira), e che cosa chiede il PIN.

- **L'elenco per gruppi:** quello di PlayGuard, gli altri che ha creato (protetti o no, in un'unica scheda), quelli creati da un'altra app, quelli non più nel menu HOME. Una parola in fondo a ogni riga: *PIN*, *PIN, con regole proprie* (orari o il limite del giorno), *Senza PIN*, o ciò che va guardato, in ambra (in pausa, `.nro` sparito, da rifare). Uno protetto ha un lucchetto sulla sua icona (una spunta per un menu visto funzionare attraverso il suo cancello), uno creato qui senza il PIN un lucchetto aperto in ambra.
- **Due righe sotto, una schermata ciascuna:** *Menu homebrew ›* (bloccato o aperto, in ambra quando è bloccato e qualcosa non va) e *Regole ›*, appena un homebrew chiede il PIN. Senza PIN sulla console, *Imposta un PIN* viene prima.
- **La schermata del menu homebrew** inizia con un riquadro: bloccato o aperto, le sue vie di ritorno (il forwarder di PlayGuard, i menu protetti, quelli mai avviati finora dal menu HOME), ciò che lo apre ancora senza il PIN, e se il sysmodule di ripristino è installato. Ⓐ su di esso elenca cosa fare, ogni azione a una pressione di distanza (il passo successivo verso il blocco, proteggere o eliminare un forwarder che lo apre senza il PIN, *Reinstalla tutti*). Sotto: *Blocca il menu homebrew*, *Proteggi tutti i forwarder con il PIN* finché uno creato qui si avvia senza, *Controlla il menu homebrew* e *Scheda di soccorso*.
- **Ⓨ** apre questa parte della guida (un codice QR). Dopo aver eliminato o dimenticato un forwarder, o cambiato i suoi orari senza il PIN, *Chiedi il PIN* o *Chiuso esaurito il tempo di gioco di oggi*, **ZR** lo rimette per qualche secondo (reinstallato con lo stesso ID programma, o l'impostazione com'era).
- **PlayGuard** con una sola pressione, finché non è nel menu HOME: la sua icona e il suo nome, con il forwarder che avvia il `.nro` da cui è stato aperto PlayGuard.
- **Un altro homebrew**: qualsiasi `.nro` della cartella `/switch` della scheda SD (e di una cartella più sotto), elencati dalla A alla Z con editore, versione e cartella, con quelli già nel menu HOME contrassegnati, con il suo nome chiesto prima (quello del `.nro`, da tenere o cambiare), poi confermato con ciò che mostrerà il menu HOME: la sua icona, il suo nome e il suo editore. La sua icona è quella del `.nro`, convertita nel JPEG 256 × 256 che mostra il menu HOME quando ha un'altra dimensione o è un PNG (un controller al suo posto quando il `.nro` non ne ha), come fa sphaira. Un percorso con uno spazio viene passato all'homebrew tra virgolette. Un `.nro` **a 32 bit** (che inizia con un salto A32, raro: il loader del forwarder avvia solo programmi a 64 bit) viene rifiutato subito, con il motivo, prima che PlayGuard chieda qualcosa: il suo forwarder starebbe nel menu HOME senza mai aprirsi. Ciò include i tre formati a 32 bit degli homebrew Xenosphere (un record `XEN0` nel MOD0 del `.nro`: Vita32, Ctr32, Big32), che richiedono un loader a 32 bit che il forwarder di PlayGuard non ha. Il quarto, **Low39** (un programma a 64 bit in uno spazio di indirizzi a 39 bit), è accettato, e il suo forwarder è fatto per esso: uno spazio di indirizzi a 39 bit e quattro core. Un homebrew impostato per tre core si avvia direttamente da un forwarder a quattro core, e viceversa: il loader avvia il `.nro` nel proprio processo e non rilancia nulla.
- **I forwarder del menu HOME**, ognuno con la sua icona: quelli creati da PlayGuard (Ⓐ: dettagli, rinomina, cambia l'editore, cambia la versione, usa di nuovo nome, editore e versione del `.nro`, reinstalla, elimina) e quelli di un'altra app (dettagli, elimina). Ⓐ apre una scheda per sezioni (*Questo forwarder*, *All'avvio*, *Protezione*, *Installa ed elimina*) sotto la sua icona e il suo stato, ogni riga con la sua icona e ciò che è impostato ora (i suoi orari; un interruttore per *Chiedi il PIN*, *Chiuso esaurito il tempo di gioco di oggi* e ogni opzione di avvio), *Elimina* in rosso; B o un tocco fuori la chiude. *Dettagli* elenca le sue regole allo stesso modo, poi il suo editore, la sua versione, il suo `.nro` e il suo ID programma; Ⓐ su una regola (o sull'editore) la cambia, come nella scheda. Uno il cui `.nro` non c'è più lo dice; uno eliminato nelle Impostazioni di sistema resta in elenco finché non viene reinstallato o dimenticato. Reinstallare mantiene il suo ID programma, così la voce del menu HOME viene sostituita, non raddoppiata; anche un forwarder creato da un altro strumento per lo stesso `.nro` viene sostituito. *Cambia la versione* imposta la versione che il menu HOME mostra per esso (caratteri stampabili, al massimo 15; lasciata vuota, torna quella del `.nro`), e *Usa nome, editore e versione del .nro* restituisce ciò che il `.nro` dice di sé dopo una rinomina; entrambe mantengono l'ID programma, l'icona, la protezione e le sue regole, e ognuna è tracciata nel registro.
- **Salva come file NSP** (Ⓐ › *Salva come file NSP*, per uno creato da PlayGuard): il forwarder com'è ora (icona, nome, editore, protezione e regole) scritto come `.nsp` in `config/boreale/playguard/nsp/`, con il suo nome e il suo ID programma, per conservarlo o aprirlo in un altro strumento. Non viene installato né ricordato nulla; un NSP installato altrove si avvia solo con le stesse patch di firma. Scritto per intero, poi rinominato, così un file interrotto da un'assenza di corrente non resta mai sotto il suo nome.
- **Protetto con il PIN** (Ⓐ › *Proteggi con il PIN*, per uno creato da PlayGuard diverso dal suo): avviato dal menu HOME, il forwarder apre prima un piccolo cancello (`config/boreale/playguard/gate.nro`, qualche centinaio di kilobyte che PlayGuard scrive dai propri file), che mostra subito la schermata del PIN della console, poi l'homebrew una volta inserito il PIN giusto; B lì riporta al menu HOME. Attorno alla schermata del PIN, quella del cancello: l'icona e il nome dell'homebrew, *Protected by PlayGuard*, e com'è andata (avvio, nei suoi orari liberi, PIN non inserito), come la schermata di caricamento di PlayGuard, nella sua lingua e nel suo tema (*Preferenze*) (`make gate-preview` la disegna su un computer). Mantiene il suo ID programma e la sua icona, e la cronologia delle modifiche lo registra. La sua riga dice *PIN*, o *PIN, con regole proprie* quando ne ha; *Dettagli* (Ⓐ) le elenca. Serve un PIN sulla console. *Non chiedere più il PIN* lo chiede prima, qualunque cosa preveda *Proteggi PlayGuard con il PIN*, e così anche eliminarlo e ricrearlo senza PIN (*Aggiungi un forwarder* per lo stesso `.nro`). Protegge solo l'icona del menu HOME: il `.nro` si avvia ancora dal menu homebrew, a meno che questo non sia bloccato (sotto). Un forwarder protetto da un PlayGuard precedente avvia PlayGuard stesso come cancello, il che funziona ancora; *Reinstalla tutti* lo passa al piccolo cancello.
  - **Orari senza PIN** (Ⓐ su uno protetto): ogni giorno, dal lunedì al venerdì o nel fine settimana, da un'ora a un'altra (anche oltre la mezzanotte), oppure *Dal lunedì al venerdì, e il fine settimana a parte* (un intervallo per ciascuno); *Dettagli* dice quando. Impostarli chiede il PIN. Seguono l'orologio della console, che le Impostazioni di sistema possono cambiare: appena si discosta di più di 5 minuti dall'orologio di rete, il cancello chiede comunque il PIN in quegli orari (*Niente orari liberi: l'orologio della console non coincide con quello di rete*), e così pure quando l'orologio di rete non può essere letto per verificarlo (*Niente orari liberi: ora di rete non disponibile*); *Tempo di gioco › Orologio di rete* li rimette entrambi a posto, anche su una console senza Internet.
  - **Ore in cui non si apre mai** (Ⓐ su uno protetto), impostati allo stesso modo: il cancello dice allora *Non a quest'ora* e gli orari, e torna al menu HOME, anche con il PIN inserito (l'ora di andare a letto per gli homebrew). Vengono prima degli orari senza PIN. Con l'orologio della console a più di 5 minuti da quello di rete, resta chiuso quando uno dei due orologi è in quegli orari, e una pausa dopo i rifiuti si conta con l'orologio di rete e con l'orologio continuo della console (che nessuna impostazione sposta), così cambiare l'ora non li aggira.
  - **Chiuso esaurito il tempo di gioco di oggi** (Ⓐ su uno protetto): quando il timer della console non ha più tempo per oggi, il cancello dice *Il tempo di gioco di oggi è esaurito* e torna al menu HOME, con o senza PIN. Disattivato finché non lo si imposta.
  - **Le regole sono nel forwarder, non sulla scheda SD:** gli orari, il limite del giorno e la pausa dopo i rifiuti vanno nei dati del forwarder stesso (nella memoria della console), così un computer non può aggiungere orari liberi modificando un file; cambiarne uno rifà il forwarder, in pochi secondi. Il forwarder conserva anche lo SHA-256 del cancello (`config/boreale/playguard/gate-<hash>.nro`): un cancello modificato sulla scheda SD non viene avviato (errore 2347-0100, [risoluzione dei problemi](troubleshooting.md#un-forwarder-protetto-mostra-lerrore-2347-0100)). Uno protetto da un PlayGuard precedente legge le sue regole dalla scheda: i suoi orari senza PIN allora non vengono rispettati, e la campanella propone *Rifai*.
  - **Una pausa dopo PIN rifiutati** (*Regole › Pausa dopo PIN rifiutati*): cinque rifiuti di fila (B sulla schermata del PIN) e il forwarder non lo chiede più per 15 minuti, con il cancello che dice fino a quando; 3, 5 o 10 tentativi e 15 minuti o un'ora, oppure mai. La campanella dice quale forwarder è in pausa, e anche la sua riga (fino a quando); *Togli la pausa* (Ⓐ su di esso, con il PIN chiesto) lo fa richiedere subito. Ogni pausa e ogni pausa tolta compare nella cronologia delle modifiche.
  - **Ogni tentativo è nella cronologia delle modifiche**: aperto con il PIN, aperto nei suoi orari, o rifiutato (B sulla schermata del PIN), all'ora in cui è successo; i tentativi di uno stesso tipo, in uno stesso giorno, per uno stesso forwarder formano una sola voce, con i loro orari. Il cancello li annota sulla scheda SD; PlayGuard li legge al suo avvio successivo. *Backup › Mostra › Homebrew e forwarder* elenca solo questi, i forwarder e il blocco.
  - **Tentativi della settimana** (in *Backup › Cronologia delle modifiche* e sotto *Regole*): per gli ultimi sette giorni, le aperture di ogni forwarder, i suoi rifiuti e in quali giorni, e le volte in cui non si è aperto; conservati per quattro settimane. Quando i rifiuti di questa settimana sono più del doppio di quelli della settimana prima (almeno cinque), la campanella lo segnala.
  - **La schermata del cancello dice di più:** i suoi orari senza PIN mentre lo chiede, e i rifiuti del giorno finora (in ambra) mentre lo chiede e una volta rifiutato, sotto *Chiedi a un genitore di inserire il PIN*. Dopo *Protected by PlayGuard*, un'icona per ogni regola che porta: un lucchetto aperto (orari senza PIN), un quadrato (orari in cui non si apre mai), un timer (il tempo di gioco di oggi). Una volta rifiutato, Ⓐ riprova e Ⓑ torna al menu HOME (così come attendere 15 secondi), finché non inizia la pausa dopo i rifiuti. Dice anche fino a quando si apre senza PIN, quando finisce una pausa (*tra 12 min*), il tempo di gioco di oggi rimasto (con *Chiuso esaurito il tempo di gioco di oggi*), e il codice di errore quando la schermata del PIN non si apre. La cornice dell'icona prende il colore di com'è andata. Se il cancello dovesse mai fermarsi sulla strada verso l'homebrew, si chiude dopo 10 secondi, tornando al menu HOME, invece di lasciare la console sulla sua schermata.
  - **La schermata di apertura** (*Regole › Schermata di apertura*): avviato dal menu HOME, il cancello apre prima l'homebrew come PlayGuard apre se stesso: centrato sul blu notte con il quadrante di Cadran a destra, l'icona dell'homebrew su un leggero alone verde acqua, il suo nome, *Protected by PlayGuard*, una barra che si riempie e, in basso, il marchio di PlayGuard con il suo anello che gira. Poi la schermata del PIN della console, e l'homebrew subito una volta inserito il PIN giusto (nei suoi orari liberi, subito dopo la barra). Dura 0,8 secondi, come l'intro, a meno che non sia impostata su 2, 3 o 5 secondi, oppure su *Disattivata* (subito la schermata del PIN); Ⓐ o Ⓑ saltano il resto, e riprovare dopo un rifiuto non la mostra di nuovo. Viene letta dalla scheda SD a ogni avvio (`config/boreale/playguard/gate_wait.txt`), quindi cambiarla non rifà i forwarder.
- **La sua icona dalla libreria di PlayGuard o dall'album** (Ⓐ › *Cambia l'icona*): prima quella del `.nro` e le 35 icone di PlayGuard, una per tipo di homebrew (emulatori, giochi, salvataggi, file, installazione, overlay, trucchi, mod, streaming, video, musica…, nei colori di PlayGuard), in testa quella suggerita dal suo nome (*Salvataggi* per JKSV, *Emulatori* per RetroArch); poi i 30 screenshot più recenti dell'album in una griglia, ognuno come l'icona che darebbe, spuntata quella in uso, con X per passare da una parte all'altra; accanto, l'icona che il menu HOME mostra ora e quella che mostrerà, il gioco in cui è stato scattato lo screenshot e quando (*Oggi*, *Ieri*, al secondo quando due sono stati scattati nello stesso minuto). L e R spostano il quadrato dell'icona lungo lo screenshot (cinque posizioni, dal bordo sinistro a quello destro), Y riprende quella del `.nro`, A quella selezionata: diventa il JPEG 256 × 256 del menu HOME. Reinstallarlo la mantiene, inquadratura compresa. Un forwarder protetto con il PIN porta lo scudo di PlayGuard con il buco della serratura nell'angolo della sua icona, qualunque essa sia, su un angolo illuminato dall'aurora e con una cornice sottile nei suoi colori, così il menu HOME mostra quali protegge PlayGuard; anche l'anteprima lo mostra.
- **La sua icona dalla copertina di un gioco** (Ⓐ › *Cambia l'icona*, la parte *Copertine dei giochi (Atlas)*, dopo le icone di PlayGuard): le copertine che [Atlas](https://atlas.boreale.dev/it/?utm_source=github&utm_medium=docs) conosce dei giochi giocati su questa console, prima i più giocati (al massimo 40, una per gioco). Non viene chiesto nulla prima di *Vedi le copertine*, che dice prima che cosa viene inviato: PlayGuard legge l'intero elenco delle copertine da jsDelivr (conservato una settimana), senza nominare alcun gioco; poi chiede quelle copertine a [wsrv.nl](https://wsrv.nl/), un servizio di immagini. wsrv.nl vede l'indirizzo IP della console e le copertine richieste, quindi di quali giochi si tratta; nessun account, tempo di gioco o ID della console. Ogni copertina viene scaricata una sola volta e conservata sulla scheda SD (`config/boreale/playguard/cache/atlas_covers`, al massimo 32 MB, le più vecchie se ne vanno per prime): quelle già presenti appaiono subito le volte successive. Quella scelta viene copiata in `config/boreale/playguard/icons/atlas`, quindi resta anche reinstallando a cache svuotata. Un homebrew non ha una copertina propria in Atlas. Le copertine sono proposte solo qui: l'attività, i giochi installati e le loro verifiche mantengono le icone originali. Dati di [IGDB.com](https://www.igdb.com/).
- **La sua icona da un'immagine della scheda SD** (Ⓐ › *Cambia l'icona*, l'ultima parte, *Immagini della scheda SD*): copia file JPEG o PNG in `config/boreale/playguard/icons` sulla scheda SD (da un PC o via FTP); compaiono in una griglia dopo l'album, in ordine di nome. Un'immagine diventa l'icona con il suo quadrato ritagliato dal centro (L e R lo spostano lungo un'immagine non quadrata), portato a 256 × 256 e scritto come JPEG del menu HOME; l'anteprima mostra il risultato prima che A lo mantenga, Y ripristina quella del `.nro`. Si leggono fino a 40 immagini di 8 MB e 4096 pixel per lato al massimo; ogni altro file (WebP, GIF, un documento) è scartato e contato sotto la griglia, e un'immagine illeggibile lo dice. La cartella viene creata all'apertura del foglio, che indica dove copiare i file finché è vuota.
- **Icone e lingue:** un'icona di un'altra dimensione, un PNG, o un JPEG con dati EXIF o codifica progressiva (il menu HOME li mostra come un "?") diventa un semplice JPEG 256 × 256. I dati di controllo del forwarder dichiarano solo l'inglese americano, la lingua della sua unica icona: così l'icona compare su una console impostata in qualsiasi lingua.
- **All'avvio** (Ⓐ su un forwarder, come le opzioni dei forwarder di sphaira): *Scegli un utente all'avvio* (disattivato per impostazione predefinita) chiede quale utente gioca quando si avvia, come fa un gioco, così il suo tempo di gioco va a quell'utente in *Attività* (il profilo di un genitore lascia le statistiche del bambino come sono); il limite di tempo di gioco della console lo conta comunque, chiunque giochi, come conta ogni gioco. *Screenshot* e *Registrazione video* (attivi per impostazione predefinita) permettono al tasto Cattura di farli. Ogni interruttore chiede il PIN e ricrea il forwarder (lo stesso ID programma), ed è nella cronologia delle modifiche; *Dettagli* li elenca.
- **Proteggi tutti i forwarder con il PIN** e **Reinstalla tutti** (l'icona e la versione di un nuovo `.nro`, il cancello come lo porta questo PlayGuard, uno eliminato dal menu HOME rimesso): con una sola pressione ciascuno.
- **Blocca il menu homebrew** (*Menu homebrew ›*): né l'album né un gioco avviato tenendo premuto R aprono più il menu homebrew, così un homebrew si avvia solo dal suo forwarder, che può chiedere il PIN.
  - **Passo dopo passo:** finché non si può bloccare, Ⓐ elenca i passi, numerati, il successivo in ambra e a una pressione di distanza (*Passo successivo*): un PIN, le patch di firma, il forwarder di PlayGuard, un menu homebrew protetto con il PIN (sphaira trovato in `/switch`, altrimenti hbmenu, creato già protetto in un colpo solo), avviato una volta dal menu HOME; l'elenco ritorna dopo ogni passo che crea un forwarder.
  - Servono due vie di ritorno a PlayGuard dal menu HOME: il suo forwarder, e un forwarder di un menu homebrew (sphaira o hbmenu, dal nome del `.nro`) protetto con il PIN, che tiene ogni homebrew, uno store di homebrew compreso, dietro al PIN. E un PIN sulla console, e le patch di firma di cui i forwarder hanno bisogno. Fino ad allora, Ⓐ dice cosa manca.
  - La via di ritorno del menu conta una volta vista funzionare: avviato una volta dal menu HOME, il PIN inserito al suo cancello (lo dice il registro del cancello, letto quando PlayGuard si apre o blocca). Un menu protetto e mai avviato in quel modo viene indicato come tale.
  - Il blocco mostra i controlli come elenco (una spunta verde acqua per ciò che è pronto, un triangolo ambra o corallo per ciò che non lo è), e chiede di tenere premuto Ⓐ 2 secondi su *Blocca* (o un dito tenuto sopra), con una barra che intanto si riempie; lasciato prima, non cambia nulla. Poi arriva la **scheda di soccorso** (scritta anche in `config/boreale/playguard/rescue.html`, una pagina da aprire e stampare su un computer, nella lingua dell'interfaccia, con il codice QR): come annullarlo da un computer, o con il sysmodule di ripristino quando è installato, e un codice QR verso l'aiuto ([sotto](troubleshooting.md#menu-homebrew-bloccato)); anche *Controlla il menu homebrew* la propone.
  - Su emuMMC (o su un sysMMC con un emuMMC configurato), avverte che il blocco è sulla scheda SD, quindi lo leggono entrambi i sistemi, mentre i forwarder sono di ciascun sistema: l'altro sistema non ha nessuna di queste vie di ritorno.
  - Finché è bloccato, eliminare il forwarder di PlayGuard, o l'ultimo menu protetto (o togliergli il PIN), viene rifiutato: sblocca prima. Eliminare uno di più menu protetti chiede conferma, in corallo, nominando quelli che restano.
  - Prima di bloccare, propone di proteggere in un colpo solo i forwarder creati da PlayGuard non ancora protetti, e dice quali avvierebbero ancora homebrew senza il PIN (un menu non protetto, o uno creato da un'altra app), quali scrivono sulla scheda SD (un gestore di file, un installer come Cyberfoil o Goldleaf, un server FTP: potrebbero modificare il file del blocco), e quando è installato uLaunch (avvia gli homebrew a modo suo, dove il blocco non arriva).
  - Il PIN rifiutato tre volte o più in uno stesso giorno al cancello di un forwarder viene segnalato nella campanella (quale forwarder, il giorno, quante volte).
  - Quando la scrittura di un file non riesce, l'errore dice perché quando può saperlo: la scheda SD piena, o niente scritto su di essa (il suo interruttore di blocco, o il bit di archivio che corregge *Tools* di hekate). Anche un file del collegamento remoto che la scheda SD rifiuta, o la versione di un modulo appena installato, vengono segnalati, e registrati con il motivo.
  - *Controlla il menu homebrew* mostra ciò che leggerà Atmosphère (se l'album e un gioco avviato con R aprono il menu homebrew), le vie di ritorno, le patch di firma, la versione di Atmosphère su cui è stato bloccato e il sysmodule di ripristino; il rapporto di diagnostica riporta lo stesso. Se non è bloccato, lo dice per primo e propone *Blocca*, con i passaggi ancora da fare (la scheda di soccorso resta); un sysmodule di ripristino non aggiornato, il PlayGuard con cui è arrivato e come sostituirlo (*Aggiorna il modulo* quando questa build lo include). Su emuMMC, o su sysMMC con un emuMMC configurato, dice che anche l'altro sistema legge il blocco, senza i forwarder installati qui.
  - Sono alcune righe alla fine di `atmosphere/config/override_config.ini`, tra due commenti di PlayGuard; il resto del file resta com'è, e viene conservato com'era in `config/boreale/playguard/override_config.ini.backup`. Atmosphère legge il file a ogni avvio di un programma: nessun riavvio. Sbloccare toglie le righe, e riscrive i valori di Atmosphère per le chiavi che il resto del file non imposta (Atmosphère tiene ciò che ha letto fino al riavvio della console).
  - Bloccare e sbloccare chiedono il PIN qualunque cosa preveda *Proteggi PlayGuard con il PIN*, e compaiono nella cronologia delle modifiche. Finché è bloccato, PlayGuard controlla a ogni avvio che entrambe le vie di ritorno ci siano ancora; la campanella dice quando una manca. Un blocco tolto dal file fuori da PlayGuard (un computer, un homebrew) viene segnalato nella campanella e nella cronologia delle modifiche; PlayGuard non lo rimette mai da sé, perché eliminare il file è la via di ritorno da un computer. Eliminare un forwarder (Impostazioni di sistema › Gestione dati, dove non viene chiesto alcun PIN) non toglie mai il blocco: toglie solo una via di ritorno.
  - Da un computer: elimina `atmosphere/config/override_config.ini` (o rimetti il backup), poi riavvia la console.
  - Con il sysmodule di ripristino installato (facoltativo, [sysmodule/README.md](../../sysmodule/README.md), in inglese), anche una richiesta `RESCUE` lo toglie all'avvio, e così un aggiornamento di Atmosphère dopo il blocco (le sue patch di firma possono essere in ritardo, e senza di esse nessun forwarder si avvia): il successivo avvio di PlayGuard lo segnala, e propone di bloccarlo di nuovo.
- **Un forwarder eliminato fuori da PlayGuard** (nelle Impostazioni di sistema): segnalato una volta nella cronologia delle modifiche, e nella campanella finché dura, con *Reinstalla* o *Dimentica* sulla sua riga.
- **Patch di firma:** la console avvia un forwarder solo con le patch di firma di fs e del loader (sys-patch, o file sigpatch), con applicato ogni pattern che sys-patch ha per questo firmware. Quando mancano, o sys-patch ne ha tralasciato uno (un sys-patch più vecchio su un firmware più recente), la schermata lo dice sopra l'elenco, nominando ciò che non è patchato, e aggiungere un forwarder, creare quello di PlayGuard o reinstallarli tutti dice prima che il forwarder non si avvierebbe ancora: aggiungerlo comunque (si avvia una volta che le patch sono a posto), o annullare. Anche il blocco del menu homebrew le attende (*Console › Informazioni › Patch dei giochi* dà i dettagli). I file sigpatch lasciati accanto a sys-patch vengono segnalati, e *Console › Informazioni › Patch dei giochi* li mette da parte (spostati, mai eliminati). Ogni forwarder mantiene il loader con cui è stato creato, e uno protetto il badge che porta: a quelli creati da un PlayGuard più vecchio con un altro loader o badge viene proposto di essere ricreati (la campanella, *Protezione › Homebrew protetti*). Il `.nro` resta dov'è; eliminare un forwarder non lo tocca mai.
- **Tempo di gioco:** avviato dalla sua icona, un homebrew funziona come un gioco: il timer lo conta e lo sospende come qualsiasi gioco quando il tempo è scaduto, e *Attività* lo elenca. PlayGuard resta a portata di mano dal menu homebrew.
- **Nei backup delle impostazioni** (*Backup*): ciò che PlayGuard ha creato e se il menu homebrew era bloccato. Ripristinare un backup propone, dopo il resto, di rimettere i forwarder che non sono più nel menu HOME (protetti come prima, con i loro orari e la loro icona); un blocco viene solo segnalato, da rifare da qui.
- Ogni modifica chiede il PIN quando lo prevede *Proteggi PlayGuard con il PIN*, viene rifiutata in modalità sola lettura e compare nella cronologia delle modifiche. Ciò che PlayGuard ha creato viene conservato per sistema (sysMMC / emuMMC), in `forwarders.json`.

## Console — i giochi installati, cosa esegue la console

*[Provalo nel simulatore ›](https://guard.boreale.dev/simulator/?tab=console&utm_source=github&utm_medium=docs)*

Tre righe, ognuna con il suo stato alla fine, in ambra quando qualcosa va controllato:

- **Versioni del sistema**: il firmware, o ciò di cui è uscita una versione più recente. Una schermata a parte: il firmware, Atmosphère, hekate quando è sulla scheda SD e sys-patch quando è installato; Ⓐ apre le note di rilascio di ognuno.
- **Giochi installati**: quanti giochi ha esaminato l'ultimo controllo (*208 giochi, tutti a posto*), o che cosa va controllato, con il numero.
- **Informazioni**: la memoria, o ciò che va controllato. Una schermata a parte: compatibilità, memoria, numero di serie e patch dei giochi.

### Giochi installati

Una riga in fondo alla schermata apre *Tutti i giochi* (ogni gioco giocato, tutti gli utenti, da sempre).

*Giochi installati* trova i giochi che il menu HOME non riesce ad avviare o a mostrare — un'icona che continua a caricare, un "!", una cornice tratteggiata — con ciò che non va e cosa fare, sotto l'icona del gioco, e il numero di giochi installati che hanno un problema.

**Un gioco su scheda** la cui scheda non viene vista dalla console non è un problema: non compare nell'elenco, e una riga sopra di esso chiede di inserire la scheda (se è già nella console, estraila e reinseriscila). Quando la scheda è inserita e la console rifiuta comunque il gioco, o un suo aggiornamento o contenuto aggiuntivo sulla scheda SD o nella memoria della console è danneggiato, compare come gli altri, ma PlayGuard non propone mai di rimuovere l'intero gioco: al massimo il suo aggiornamento o un contenuto aggiuntivo.

**Cosa trova:** nome e icona illeggibili, il gioco stesso mancante dietro il suo aggiornamento, più niente di installato, file mancanti, dati danneggiati rilevati dalla console, un firmware più recente richiesto dal gioco o solo dal suo aggiornamento, chiavi troppo recenti per il firmware, una licenza (ticket) mancante, la console che chiede un aggiornamento che è stato rimosso, la scheda SD illeggibile, un avvio rifiutato dalla console. Quando la console rifiuta una delle domande di PlayGuard su un gioco, il gioco è mostrato come *Controllo incompleto* (un avviso, con solo un nuovo controllo proposto): una chiamata fallita non viene mai presa per qualcosa che manca, e non porta mai a una rimozione.

**L'elenco ha una sezione per ogni via d'uscita**, ognuna con il suo numero e cosa fare, i giochi con lo stesso problema raggruppati (due giochi con lo stesso nome si distinguono per versione o ID titolo):

| Sezione | Cosa contiene |
|---|---|
| **Riparabili qui** | Ciò che PlayGuard ripara |
| **Da verificare** | Dati di cui la console dubita: la verifica dice se reinstallare il gioco |
| **Da reinstallare** | File spariti o inutilizzabili, o dati trovati danneggiati: rimuovi, poi reinstalla |
| **Firmware o scheda SD** | Il gioco è a posto, la console no |

- **Verificare i dati:** ciò che la verifica dei dati ha trovato resta associato al gioco finché non viene installata un'altra versione: danneggiato, passa in *Da reinstallare* come *Danneggiato (verificato)*, con la data e il codice della console; integro, esce dall'elenco. *Verifica questi giochi* verifica tutta la sezione *Da verificare*, un gioco dopo l'altro in un'unica finestra, con le loro copertine sopra (*gioco 2 di 5*), poi dice quanti sono danneggiati, integri o non è stato possibile verificare, con la rimozione di quelli danneggiati a portata di mano.
- **Più giochi insieme:** Ⓨ seleziona dei giochi (un segno di spunta davanti); dal primo selezionato, una riga sopra le sezioni dice quanti sono, e A su di essa seleziona anche un'intera sezione, poi un'unica azione per tutti: verificarne i dati, o rimuoverli (il loro elenco salvato prima, una sola domanda, un solo PIN).
- **Rimuoverne diversi:** le copertine volano via man mano che ogni gioco se ne va (un "!" corallo su quello che resta), la barra, un segmento per gioco (fino a 20); alla fine, quanti ne sono stati rimossi e quanto spazio è stato liberato, e la finestra si chiude da sola. Se ne restano: le loro copertine cerchiate di corallo, e *Riprova* per loro.
- **Sotto *Da reinstallare*,** il loro elenco si può salvare (JSON e testo, nella cartella delle esportazioni: nome, ID titolo, versione, problema), e si possono rimuovere tutti insieme dopo una sola domanda e un solo PIN: prima viene salvato l'elenco, poi i giochi vengono rimossi perché un installer non li conti più come installati.
- **Le azioni:** quando un'azione è la soluzione, è il primo pulsante della finestra; seguono le altre: accettare di nuovo la versione installata (quando la console chiede un aggiornamento rimosso), rimuovere solo l'aggiornamento o un contenuto aggiuntivo, verificare se i dati sono danneggiati (la verifica della console stessa, con il suo avanzamento e Annulla), o rimuovere il gioco.
- Le versioni sono mostrate come le mostra il gioco (*versione 1.4.0*, *aggiornamento n. 4*); dopo una riparazione, un avviso a comparsa dice se il gioco funziona di nuovo. I dati di salvataggio restano sempre; ogni modifica è nella cronologia delle modifiche.
- **Quando controlla:** l'ultimo controllo compare subito; poi vengono ricontrollati solo i giochi la cui voce è cambiata (tutti i giochi una volta al giorno, dopo un aggiornamento del firmware, o con Ⓧ *Controlla di nuovo*), ognuno mostrato appena controllato. Ⓧ *Controlla di nuovo* apre una finestra: le copertine dei giochi sfogliate, una barra e il conteggio; *Annulla* si ferma dopo il gioco in corso, ciò che è stato controllato resta. Se nessun gioco è ancora elencato, le copertine scorrono nel riquadro durante il controllo.
- **Tutto a posto:** un riquadro dice quanti giochi sembrano a posto e quando sono stati controllati, con un solo *Controlla di nuovo* (il piè di pagina non lo ripete) e, sotto, *Tutti i giochi* (ciò che elenca la scheda Attività). Quanto è durato il controllo va nel rapporto di diagnostica, non sullo schermo.
- Più giochi guasti insieme indicano la scheda SD o un gioco installato dall'altra memoria (sysMMC / emuMMC).
- Ⓡ mostra i giochi come **elenco** o come **copertine** (icona, nome e problema; la scelta viene ricordata), come fa *Tutti i giochi*.

### Versioni di sistema e informazioni

- **Firmware, Atmosphère, hekate** (quando il suo `bootloader/update.bin` è sulla scheda SD) **e sys-patch** (quando è installato; la sua versione dal suo `config/sys-patch/log.ini`), ognuno una riga di *Versioni del sistema* con la versione installata, che diventa ambra quando l'ultima ricerca di aggiornamenti ne ha trovata una più recente (conservata sulla scheda SD in `cache/sys_latest.json`, così la riga la mostra subito all'apertura di PlayGuard, prima di ogni nuova ricerca), indicata dopo di essa (*23.0.1 · 23.1.0 disponibile*, con di quante versioni si è indietro quando sono più di una); quando il firmware più recente richiede prima un Atmosphère o un hekate più recente, o non è ancora supportato da loro, lo spiegano le note di rilascio del firmware (Ⓐ) e la campanella. Nella schermata delle note di rilascio, l'avviso del firmware (perché serve un Atmosphère o un hekate più recente) compare solo nella scheda della versione che lo richiede, e una versione più recente del firmware, di Atmosphère o di hekate ha un pulsante per aprire **AIO Switch Updater** (per scaricare o aggiornare) e, per il firmware, **Daybreak** (per installare), ciascuno solo quando il suo `.nro` è sulla scheda SD; PlayGuard gli passa la mano (come fa *L'universo Boréale*) quando è stato avviato dal menu homebrew, altrimenti dice di aprirlo da lì.
- **Note di rilascio:** Ⓐ su ognuno le apre: una scheda per la versione installata, una per ogni versione più recente (al massimo cinque) e versioni più vecchie nelle schede rimaste (sei in tutto; Ⓛ / Ⓡ per passare dall'una all'altra), aperte sulla successiva, con etichette (una spunta per la versione installata, una scintilla per una più recente, il firmware più recente che supporta, correzioni di sicurezza, filtro famiglia modificato), le note come pubblicate (in inglese), *Vedi online* (un codice QR) e quando sono state recuperate. Quelle di Atmosphère, hekate e sys-patch vengono dalle loro release su GitHub (quelle di sys-patch da `impeeza/sys-patch`), quelle del firmware da switchbrew; sono conservate sulla scheda SD per la lettura offline, recuperate di nuovo una volta al giorno (Ⓧ subito).
- **Compatibilità**, in *Informazioni*: se PlayGuard è stato verificato su questo firmware, in ambra se non lo è stato (Ⓐ dice di più). Poi la **memoria** (emuMMC o sysMMC: Ⓐ dice quando l'altro sistema ha un proprio controllo parentale).
- Il **numero di serie reale** della console, con la parte centrale mascherata, su una sola riga (ambra su emuMMC quando Atmosphère non lo oscura, cosa che Ⓐ spiega prima): quando è oscurato, letto dal backup di PRODINFO che Atmosphère conserva in `atmosphere/automatic_backups/` (quello di questa console, in base al suo ID dispositivo, quando la scheda SD ne contiene diversi). Ⓐ lo mostra per intero e dice da dove viene.
- **Patch dei giochi** (sys-patch o file sigpatch, con sys-patch consigliato quando si usano solo file: in ambra quando qualcosa va controllato, che Ⓐ spiega).

## Connessioni — Home Assistant, il tuo server, i componenti, gli altri homebrew

*[Provalo nel simulatore ›](https://guard.boreale.dev/simulator/?tab=connections&utm_source=github&utm_medium=docs)*

Ciò che collega questa console a qualcos'altro, una riga ciascuno con il suo stato alla fine: *Home Assistant*, i tuoi *Server Lantern*, i *Componenti* che PlayGuard installa e *L'universo Boréale*. Ci sono anche le *App collegate* di altri autori e le *App e accessori* che accompagnano PlayGuard.

### Home Assistant

*Home Assistant ›*, la prima riga della scheda *Connessioni*: un collegamento facoltativo con un broker MQTT e Home Assistant sulla tua rete locale, configurato dall'app e disattivato per impostazione predefinita ([la guida a Home Assistant](../home-assistant.md), in inglese). Finché non è configurato, la schermata propone solo *Collega questa console* e *Integrazione di Home Assistant* (codici QR che installano l'integrazione PlayGuard dal Marketplace e aggiungono la console; una volta installata, la sua versione e quella più recente). Poi una riga ciascuno:

- **Connessione**: come sta il collegamento, in diretta. Al suo interno, l'indirizzo, l'utente e la password del broker e il nome della console: la schermata condivisa con gli altri homebrew Boréale.
- **Dati pubblicati**: ciò che va al broker oltre al controllo parentale, un interruttore ciascuno (tempo di gioco, giochi e loro icone, la console, la rete, l'hardware, il numero di serie, i rapporti di diagnostica).
- **Comandi ricevuti**: chiedere sulla console, eseguirli o rifiutarli; e se possono cambiare il tempo di gioco (sì, per impostazione predefinita).
- **Richieste di tempo** (disattivato per impostazione predefinita, si attiva con il PIN): consente al bambino di chiedere altro tempo dalla schermata del bambino. Una volta attivato, la tua risposta da Home Assistant si applica senza conferma sulla console, anche con *Chiedi sulla console*; solo con un broker su Internet senza TLS viene ancora confermata lì. Se i comandi sono rifiutati, lo sono anche le richieste.
- **Sincronizza ora**: tutto viene pubblicato di nuovo.
- **Avanzate**: lo stato completo, il registro (una schermata a parte: filtro, esportazione), l'ID della console, la versione di MQTT, il prefisso dei topic, il rilevamento di Home Assistant (in grigio quando c'è l'integrazione di Home Assistant: decide la sua opzione, Ⓐ dice quale) e, mentre è attivo, il suo prefisso.

### Console collegate

Collega le console su cui gioca lo stesso bambino, per esempio una Switch e una Switch 2: mantengono le stesse impostazioni del tempo di gioco e condividono il limite di ogni giorno. Un collegamento si richiede qui e si accetta sull'altra console, ognuna con il suo PIN.

- **Chi gioca**: indica quale account di una console è la stessa persona di quale account di un'altra. PlayGuard propone gli account con lo stesso nome e non associa nulla senza la tua conferma. Se i nomi sono diversi, Ⓐ su un account offre *Stessa persona di…* o *Lasciare a sé*, e Ⓐ su una persona associata la separa. Gli account di un'altra console compaiono quando questa ha inviato il suo tempo di gioco. La tabella viene cancellata quando le console sono scollegate.
- **Impostazioni del gruppo**: limiti giornalieri, ora della nanna, limite settimanale e pause sono gli stessi su ogni console collegata. Cambiali su una qualsiasi o da Home Assistant: la modifica vale per tutte appena si esce da PlayGuard su di esse. Il tempo extra dato oggi vale per il gruppo e conta una volta sola; *Basta giocare per oggi* resta sulla console in cui lo scegli. Ciò che si gioca su una viene tolto alle altre: con 2 h al giorno, 40 minuti sulla Switch ne lasciano 1 h 20 sulla Switch 2.
- **Margine offline**: Ciò che una console può ancora giocare del tempo comune quando ha perso le altre (niente rete, broker fermo). Nel frattempo le altre console le tengono da parte lo stesso tempo, così il gruppo non gioca mai più del tempo comune. Una console in standby o spenta costa quindi il suo margine alle altre finché non torna. A 0 non si tiene da parte nulla, e una console da sola non gioca più.
- **Parte tenuta per una console mai online**: Una parte del tempo comune tenuta per una console che non è mai online e quindi non può essere collegata: mantiene il proprio limite fisso, e quella parte viene tolta dal tempo comune delle altre.
- L’ora della nanna può cambiare da un giorno all’altro, e sono condivisi anche cosa succede allo scadere del tempo (software sospeso o solo un avviso) e l’allarme di *tempo scaduto*; *Impostazioni del gruppo*, in questa schermata, mostra tutte e tre le cose. Resta sulla console in cui viene dato quando questa è stata fermata per oggi o è bloccata o in un giorno senza limite.
- **I comandi di Home Assistant per tutto il gruppo** (tempo extra, margine offline) vengono eseguiti subito quando la console che li riceve esegue i comandi senza chiedere. Con *Chiedi sulla console*, PlayGuard dice cosa cambia il comando su tutte le console collegate e chiede il PIN dei filtri famiglia; se rifiutato, non cambia nulla da nessuna parte. Anche il tempo extra inviato a una sola console collegata e confermato su di essa vale per il gruppo. Il comando attende che PlayGuard sia aperto su quella console.
- Un collegamento vale quando entrambe le console l’hanno confermato. Con tre console, ogni coppia si collega: accetta le richieste mostrate qui.
- Una console in standby, spenta o senza rete costa alle altre il suo margine offline finché non torna. Il PIN non viene mai condiviso.
- Se l'altra console rifiuta, la riga di quella console dice *Ha rifiutato la richiesta*; Ⓐ lo chiede di nuovo. Un backup completo non ripristina mai il collegamento: se la console del backup era collegata e questa no, il ripristino lo segnala. Chiedi allora il collegamento da una console rimasta nel gruppo, per conservarne le impostazioni; se questa console ne sostituisce un'altra, scollega lì quella vecchia. L'elenco sta in `nand/<system>/group.json`, letto dall'agente ([il protocollo](../sync-protocol.md#files-on-the-sd-card)); la cronologia riporta ogni modifica come *Console collegate*.

### Sul tuo server

- **Sul tuo server** (*Server Lantern ›*): con un tuo server Lantern che conserva i backup delle app (Lantern è ancora una bozza), PlayGuard gli invia questo stesso backup completo, cifrato prima sulla console: il server non può leggerlo. *Cerca in questa rete* (server in `https://`) o *Digita il suo indirizzo* (`https://`, o `http://` per un server della tua rete locale, [senza cifratura](#senza-cifratura)); l'accesso si approva da un telefono o con un codice di invito. Ogni server ha poi un riquadro con il suo stato e una pagina propria: i suoi messaggi, una sezione *Servizi*, il suo nome, i suoi indirizzi, il suo posto nell'elenco e *Rimuovi questo server*.
  - **Servizi**: ciò che quel server può fare con questa console, ognuno attivato o disattivato qui: *Backup crittografati*, quando il server li offre, e *Condivisione con il server*. Una riga dice se il servizio è attivo, disattivato, proposto dal server o richiesto da esso. Un solo server alla volta conserva i backup, che PlayGuard lo usi o no per il resto; attivarli altrove li sposta lì. Un server che richiede i backup lo dice prima di chiedere un codice, e una console già collegata non viene mai bloccata. Disattivare un servizio richiesto che avevi accettato collegandoti avvisa prima: PlayGuard poi non usa più quel server finché non viene riattivato. Ci sono anche i *Messaggi*: per il server in uso, la riga apre la conversazione (le impostazioni dei messaggi sono a un tasto di distanza); per un altro, quelle impostazioni. Anche i *Server associati*, quando il server ne indica, si possono disattivare lì.
  - **Cosa contengono**: *Cosa contengono i miei backup*, nella schermata *Backup crittografati*, permette di scegliere le parti che partono: cronologia di gioco, filtro famiglia, pause e limite settimanale, profili, impostazioni di PlayGuard, nomi scelti, immagini scelte, chi gioca agli homebrew. All'inizio sono tutte selezionate, e il backup resta un unico file. Una parte selezionata che non si riesce a leggere ferma il backup, che lo dice, così nessun backup parte incompleto a tua insaputa. Un server conserva solo un certo numero di backup per console: dopo altrettanti nuovi, quelli più vecchi e più completi spariscono. Ripristinarne uno a cui manca una parte lascia ciò che la console ne ha.
  - **Ripristinare solo una parte**: quando un backup contiene due tipi di dati o più, il ripristino chiede prima quali rimettere, con la loro dimensione. Vengono scaricati solo quelli; poi PlayGuard mostra cosa cambierebbe, come per un file.
  - **Cosa viene detto al server**: nulla, per impostazione predefinita. Un server può chiedere di sapere i tipi di dati in ogni backup e la versione di PlayGuard (mai un nome, un conteggio o una dimensione): lo dice un riquadro, non selezionato quando il server lo offre, selezionato quando lo propone. Un server che lo richiede non accetta nuovi backup senza; quelli che ha si possono ancora ripristinare o rimuovere. I backup restano cifrati in ogni caso. Dove è richiesto, PlayGuard invia da sé e non lascia nulla da finire all'agente della console.
- **Un accesso sospeso:** il riquadro e la pagina del server lo dicono, con il motivo e la data di fine indicati dal suo proprietario, e la conversazione con lui resta aperta a meno che non l'abbia chiusa: puoi leggere e rispondere, mentre backup e condivisione aspettano. Associare di nuovo la console non lo annulla: questa console viene riconosciuta. Un server che non dà un motivo mostra solo la sospensione.
- **Mentre un backup viene inviato**: a che punto è, i suoi passaggi, i byte e i limiti del server, e cosa contiene, parte per parte con la dimensione. Uscire dalla schermata non lo ferma, e non ne parte un secondo; PlayGuard deve restare aperto, perché l'agente in background non invia backup. *Vedi il contenuto* su un backup dell'elenco mostra la stessa cosa. Un codice da approvare su un telefono resta lo stesso quando esci dalla sua schermata e torni, finché è valido, e un accesso sospeso da chi gestisce il server lo dice.
- **Un solo elenco per tutte le app Boréale**: un server aggiunto, a cui hai fatto l'accesso o rimosso qui lo è anche nelle altre (Pulka), con un accesso per server per questa console. Il server elenca la console una volta, con un solo nome, e l'accesso chiede i diritti di tutte le app (libreria e salvataggi compresi). Ciò che accetti di inviare (backup, condivisione) resta proprio di ogni app. PlayGuard parla con un server alla volta, indicato come *In uso qui* nell'elenco: se sono più di uno, *Usa questo server qui* nella pagina di un server sceglie quale. Fare l'accesso a un altro non lo cambia.
- La prima volta PlayGuard chiede il tuo consenso e mostra una **frase di recupero** da scrivere su carta; tre dei suoi gruppi vengono richiesti di nuovo. Senza di essa, e senza una console che la conserva ancora, nessuno può aprire questi backup. Poi ne parte al massimo uno al giorno, all'avvio di PlayGuard se qualcosa è cambiato, o subito con *Esegui il backup ora*. La campana segnala quello che il server rifiuta. Il ripristino segue gli stessi passaggi di un file, anche su un'altra console una volta inserita la frase. Con l'agente installato (Switch 1), un backup ancora in partenza quando PlayGuard viene chiuso lo termina l'agente, e la schermata dice quando puoi chiuderlo. Quello che non è partito resta in attesa in *I miei backup*, con *Invia ora*; all'avvio successivo PlayGuard dice se l'agente l'ha inviato, e dopo tre giorni l'agente rinuncia. Serve un server il cui certificato sia garantito da un'autorità pubblica, non uno la cui chiave è stata fissata.
- Una console che ha fatto l'accesso prima che il suo server conservasse i backup delle app lo rifà una volta per ottenere questo diritto: PlayGuard lo dice. *Interrompi i backup* conserva o cancella quelli sul server; *Rimuovi questo server* rimuove il server, in tutte le app Boréale della console, il che revoca l'accesso di questa console e cancella ciò che condivideva; se non risponde, PlayGuard dice dove rimuovere l'accesso.
- **Messaggi** di chi gestisce quel server, quando li ha: *Messaggi* appare anche lì, dietro il PIN, per leggerli, rispondere e scrivere. PlayGuard cerca i nuovi all'avvio e poi ogni pochi minuti, e li segnala nella campanella; un messaggio può anche apparire come avviso breve o banner nella schermata principale, o a schermo intero all'avvio di PlayGuard se lo permetti per quel server. Mai sopra un gioco, la schermata di blocco, la schermata del bambino o le impostazioni del filtro famiglia. *Impostazioni dei messaggi* decide tutto questo, e il server sa quali hai visto solo se sei d'accordo. Una console collegata prima accede di nuovo per averli: il suo vecchio accesso viene allora revocato dal server. La risposta a una richiesta di gioco resta in quell'elenco, senza avviso.
- **Condivisione con il server**, quando il server lo chiede: una schermata dice cosa invierebbe la console, cosa ne fa il server e per quanto tempo, poi *Attiva tutto*, *Scegli* o *No, grazie*. PlayGuard può dire il sistema (la sua versione, il modello della console, Atmosphère e l'agente Boréale), i minuti giocati per settimana e per gioco, tutti i giocatori insieme, e quali messaggi hai visto. Mai il giorno né l'ora, chi ha giocato, un homebrew o il numero di serie. Niente parte prima del tuo consenso; poi, una volta al giorno al massimo e dopo una modifica. Il PIN è chiesto per accettare, mai per smettere, e ciò che spegni viene cancellato dal server.
- **Cosa richiede un server**: chi lo gestisce può richiedere o proporre parte della condivisione. PlayGuard mostra allora l'elenco prima di chiedere un codice: ciò che è richiesto è bloccato, ciò che è proposto parte da *Sì*, e nulla è accettato finché non rispondi. Se rifiuti, non viene inviato nulla e la console non si collega. Mentre il codice è in attesa, la schermata dice a che punto è e quanto tempo resta. Un server che inizia a richiedere di più a una console collegata lo dice, con la data da cui vale; una volta che vale, la sua schermata indica che aspetta il tuo consenso. *Messaggi* e *Backup crittografati* restano: dicono cosa è in attesa e portano a ciò che il server chiede, e quello che stavi facendo viene poi eseguito di nuovo. *Vedi cosa chiede*, nella pagina del server, fa lo stesso. Se rifiuti, o interrompi qualcosa che richiede, PlayGuard non chiama più quel server, senza segnalare guasti; la stessa riga lo riattiva.
- **Un altro server della stessa persona**: chi gestisce un server può indicare gli altri suoi. PlayGuard lo chiede una volta, con il nome, l'indirizzo e il server che lo indica, subito dopo un accesso o dalla campanella (*Più tardi* lo lascia lì). Con un sì viene aggiunto senza digitare nulla; ciò che condividi viene chiesto di nuovo per esso. Un no viene ricordato e si può cambiare nell'elenco dei server.
- **In manutenzione**: quando chi gestisce il server ne annuncia una, la sua schermata lo dice e fino a quando, con le sue parole. Lo dice anche la campanella, e un breve avviso compare un quarto d'ora prima. Intanto non si perde nulla: l'accesso, i messaggi e i backup restano, PlayGuard richiede da solo e *Riprova* richiede subito.

#### Senza cifratura

PlayGuard usa `https://` e TLS ovunque può, e raggiunge un server o un broker senza di essi solo dopo il tuo consenso.

- **Un server Lantern in `http://`**: accettato solo per un server della tua rete locale, mai per uno su Internet. Digitando il suo indirizzo prima viene chiesto: *Rifiuta*, *Stavolta* o *Sempre per questo server*. Il suo riquadro dice poi *Non cifrato*, e la sua pagina permette di ritirare il consenso. Un server associato in `https://` non viene mai chiamato in `http://`, e ricerca in rete e inviti restano in `https://`. Chi è sulla tua rete può allora leggere ciò che passa, compreso il codice di associazione, e modificare ciò che la console scarica: confronta la chiave mostrata sulla console con quella mostrata dal server quando la approvi.
- **Un broker MQTT senza TLS**: salvarne uno, o disattivare *TLS*, chiede prima: *Rifiuta* o *Sempre*. La password del broker viaggia non cifrata a ogni connessione, e chi la legge può inviare comandi. Un promemoria *Non cifrato* resta poi sulla riga e sulla schermata di Home Assistant; un'impostazione già in uso continua a funzionare.
- **Un broker su Internet senza TLS**: ogni comando viene confermato sulla console, anche con *Eseguili subito*, e le [console collegate](#console-collegate) non si sincronizzano più. L'agente della console deve essere aggiornato per trattenere così i comandi: PlayGuard dice quando è troppo vecchio.

### Componenti

La riga *Componenti* della scheda *Connessioni* nomina i piccoli moduli installati da PlayGuard, o dice in ambra quale ha bisogno di qualcosa. Ⓐ apre il loro elenco: l'**Agente Boréale**, comune a tutti gli homebrew Boréale, che mantiene la connessione al broker mentre PlayGuard è chiuso, riceve i comandi e cerca aggiornamenti; il **modulo di ripristino**, per un PIN dimenticato con un limite di 0 minuti; e, in modalità sviluppatore, lo strumento di misura di Boréale (su una Switch 2 questa schermata c'è solo in modalità sviluppatore, con la build dello strumento per quella console, e c'è solo il controllo dell'orologio dell'agente una volta installato). *Verifica ora* cerca nuove versioni, *Verifica ogni giorno* lo fa da solo. Con l'agente installato, *Agente Boréale: controlli di rete* stabilisce che cosa controlla mentre PlayGuard è chiuso: le versioni più recenti e, una volta al giorno, l'orologio rispetto a un server orario (entrambi attivi per impostazione predefinita); il server orario è lo stesso di *Tempo di gioco › Orologio di rete*, e sceglierlo in un punto cambia entrambi.

Ogni componente ha la sua pagina:

- **cosa è installato e cosa è proposto**: la copia contenuta in PlayGuard (senza computer né connessione), o una versione più recente da GitHub, controllata con il suo checksum prima di sostituire qualcosa;
- **se va con questo PlayGuard**: *Compatibile*, *Compatibile, non ancora provato*, o la versione di PlayGuard richiesta. Quando l'ultima richiede un PlayGuard più recente, viene proposta quella adatta, e *Aggiorna PlayGuard* è sulla stessa pagina. *Versioni e compatibilità* elenca quelle note ([la matrice completa](https://github.com/boreale-labs/boreale-link/blob/main/docs/compatibility.md));
- **tornare alla versione precedente**, conservata sulla scheda SD dopo un aggiornamento, avviare o fermare l'agente, rimuovere.

L'agente viene sostituito sul posto: quando il nuovo non risponde entro 10 secondi, torna quello di prima. Il modulo di ripristino agisce solo quando la console si avvia: *Riavvio necessario* resta finché non è stata riavviata. Ogni modifica chiede il PIN quando lo prevede *Proteggi PlayGuard con il PIN*. Un agente che viene da una build di sviluppo mostra il suo commit (*main 2bef168*), mai il numero di una versione pubblicata.

### App collegate

*App collegate ›* è dove decidi quali app di **altri autori** possono usare il collegamento della console con il tuo broker, tramite l'agente Boréale. Il PIN parentale viene chiesto prima di aprire la schermata e prima di ogni modifica. La riga dice quante sono autorizzate o, in arancione, quante aspettano.

Un'app che chiede per la prima volta aspetta. La sua pagina mostra come si chiama, la versione e come è stata avviata; scegli cosa può fare (**Inviare informazioni** al broker, **Ricevere comandi** da esso), poi *Autorizza* o *Rifiuta*. *Togli l'accesso* chiude la sua connessione e cancella ciò che ha lasciato sul broker. L'agente applica la decisione in pochi secondi. La pagina dice anche cosa ha fatto l'app con l'agente: l'ultima attività (o *Nessuna attività*), l'ultimo rifiuto e le ultime righe nel registro dell'agente, con ciò che ha inviato e i comandi ricevuti. Un'app che si presenta diversamente (dopo alcuni aggiornamenti) chiede di nuovo. La schermata dice anche se l'agente manca, è fermo o è troppo vecchio.

Questo consenso non prova chi sia un'app: quelle avviate dal menu homebrew sembrano tutte uguali, e qualsiasi app può leggere e modificare la scheda SD. Autorizza solo ciò che hai installato tu. Pulka, se installata e in pubblicazione, entra senza chiedere. Gli autori trovano l'interfaccia nella [documentazione di Boréale Link](https://github.com/boreale-labs/boreale-link/blob/main/docs/relay.md) (in inglese).

### App e accessori

*App e accessori ›* elenca ciò che accompagna PlayGuard: homebrew e pagine web **fatti da altri**, ciascuno indicato come *non di Boréale*, e l'integrazione Home Assistant. Ognuno ha il suo indirizzo in un codice QR da scansionare; da questa schermata non si scarica, installa né autorizza nulla. Dice se un'app è sulla scheda SD o già collegata; quando non può saperlo, non dice niente. L'elenco arriva con PlayGuard ed è aggiornato da boreale.dev al massimo una volta al giorno.

### L'universo Boréale

*L'universo Boréale ›* apre la schermata comune a tutti gli homebrew Boréale. Elenca gli altri homebrew della famiglia installati sulla console, man mano che ognuno si aggiunge quando si avvia (`config/boreale/apps/`), con la sua versione, poi i siti di Boréale, ciascuno con ciò a cui serve e, finché non è uscito, il suo stato (anteprima, bozza, in arrivo). Accanto all'elenco, l'indirizzo della riga selezionata compare come codice QR da inquadrare con il telefono; Ⓐ su un sito lo ingrandisce. Ⓐ su un homebrew lo avvia una volta chiuso PlayGuard; quando PlayGuard non è stato avviato dal menu homebrew, un messaggio dice di aprirlo da lì. Un homebrew eliminato dalla scheda SD esce dall'elenco. La riga nomina gli homebrew installati.

## Backup — le copie delle impostazioni, e ciò che PlayGuard ha cambiato

*[Provalo nel simulatore ›](https://guard.boreale.dev/simulator/?tab=backups&utm_source=github&utm_medium=docs)*

Cinque righe: *Cronologia delle modifiche* (quante modifiche sono registrate), *Esegui il backup delle impostazioni* (il giorno dell'ultimo backup, in ambra quando non ce n'è nessuno o nessuno da 30 giorni), *Ripristina un backup…*, *Backup completo* e *Backup da conservare*.

### Cronologia delle modifiche

- Le 500 modifiche più recenti fatte da PlayGuard (limiti, livello limitazioni, PIN, sblocchi, scollegamento, l'orologio, ripristini, pausa o ripresa del conto alla rovescia …) e ciò che ha visto cambiare fuori da lui, raggruppate per giorno (*Oggi*, *Ieri*, poi il giorno e la data), con l'ora e da dove; un limite cambiato per un solo giorno nomina quel giorno.
- Anche una modifica **rifiutata** dalla console è elencata, in ambra, con l'errore della console e ciò che si è tentato (mai rimessa: non è cambiato nulla).
- *Mostra* tiene un solo tipo (tempo di gioco, restrizioni, sicurezza e app, visto fuori da PlayGuard, rifiutato dalla console); *Esporta ciò che è mostrato* lo scrive in `exports/` in CSV, JSON, XLSX o PDF.
- Ⓐ su una modifica la mostra e, per un valore, **rimette quello precedente** — con lo stesso sblocco e lo stesso PIN di ogni modifica, segnalando se nel frattempo è cambiato.
- Ogni modifica conserva la versione di PlayGuard che l'ha fatta (una build di sviluppo: lo dice, con il suo commit e, per la build di una pull request, il suo numero); una modifica registrata da una versione più recente di PlayGuard compare come *Altra modifica*.

### Backup

- **Backup / ripristino delle impostazioni** sulla scheda SD: livello limitazioni, impostazioni personalizzate, modalità VR, sistema di classificazione, limiti giornalieri, l'avviso "Tempo scaduto" (con le azioni avanzate attive), e il blocco grezzo del timer per memoria — mai il PIN.
- Un ripristino elenca ciò che contiene il backup, ogni impostazione con «ora → backup», e lascia scegliere quali riscrivere (quelle che differiscono partono selezionate; quella già uguale è solo elencata). Una sola conferma nomina ciò che verrà scritto; i limiti giornalieri passano ancora dallo sblocco del tempo di gioco. I forwarder non più nel menu HOME sono una voce in più. Niente da cambiare: lo dice e basta, senza sblocco e senza scrivere nulla. Un Sogni d'oro attivo nel backup è elencato come non riscritto.
- **Backup da conservare**: quanti backup delle impostazioni restano sulla scheda SD; il più vecchio viene eliminato dopo ogni nuovo. I backup completi non contano.
- **Tutto in un file** (*Backup completo › Salva tutto in un file*): le impostazioni di PlayGuard, il filtro famiglia, la cronologia di gioco di ogni sistema e account con i totali della console, gli homebrew e chi ci gioca, i nomi e le immagini scelti, i profili, le pause e il limite settimanale. Un solo `.zip` in `config/boreale/playguard/full_backups/`, verificato dopo la scrittura, da copiare su un computer. Mai incluso: il PIN e il modo in cui PlayGuard lo chiede, i server, i token di Home Assistant, Lantern e GitHub.
- **Ripristina da un file…** verifica prima tutto il file: se è danneggiato o fatto da un PlayGuard più recente, viene rifiutato e non cambia nulla. Dice che cosa cambierebbe, lascia scegliere le parti, chiede il PIN e, prima di scrivere, salva ciò che c'è ora nella stessa cartella (restano gli ultimi tre). Sulla console che ha fatto il file (scheda SD persa), la cronologia di gioco torna a essere la sua; su un'altra console, o dopo un ripristino della console, torna come importazione che *Attività › Importa* toglie in un colpo solo. Sei tu a dire quale account di qui è quale; un giorno già presente resta, e lo stesso file due volte non cambia nulla.
- Il tempo giocato prima della cronologia giornaliera torna come una sola cifra per gioco, contata solo nel totale di sempre.
- **Sul tuo server:** lo stesso backup completo, cifrato prima sulla console, può partire verso un server Lantern ([Connessioni](#sul-tuo-server)).

## Preferenze

*[Provalo nel simulatore ›](https://guard.boreale.dev/simulator/?tab=preferences&utm_source=github&utm_medium=docs)*

Ciò che configura PlayGuard stesso: un menu di poche righe, ognuna dice che cosa è impostato ora e apre una breve schermata. Un'impostazione che non fa nulla con le altre così come sono non viene mostrata, e conserva il suo valore. **?** accanto a un nome: il suo aiuto (**ZL**).

- **Aspetto**:
  - **Aspetto**: l'aspetto di PlayGuard, applicato subito. *Orizzonte* è quello di una nuova installazione; un aggiornamento mantiene l'aspetto in uso. Ogni aspetto ha i suoi colori: *Orizzonte* il suo paesaggio, *Boréale* e *Mosaico* la tavolozza *Paesaggio*, a meno che con quell'aspetto non sia stata scelta prima un'altra tavolozza: in tal caso torna con lui. Le tavolozze che non vanno con un aspetto non sono nell'elenco: quelle con un'immagine, *Paesaggio* o un tuo tema, con *Orizzonte* e con l'aspetto del sistema. Impostazioni: `look_extra` e `theme_file` in [config.md](../config.md) (in inglese).
    - *Boréale* ha una barra laterale con tutte le schede.
    - *Mosaico* mette la giornata, la settimana e le regole in grandi riquadri su un paesaggio.
    - *Orizzonte* (predefinito) mostra tutta l'app su un paesaggio, all'alba con il tema chiaro e di notte con quello scuro. **L** e **R** passano fra tre luoghi. *Oggi*: la giornata lungo la riva, ciò che è stato giocato e l'ora della fine, il tempo extra mostrato prima di darlo. *Settimana*: gli ultimi sette giorni in barre, il loro limite punteggiato e accanto i giochi del giorno scelto. *Regole*: il limite di ogni giorno come un arco sulla riva, modificato lì con la levetta e salvato con ＋. **＋** apre le sette sezioni in un pannello, e chiudendo una sezione si torna lì. Nella schermata del bambino la luce attraversa il cielo mentre il tempo passa; all'ora di dormire la casa si spegne sotto la luna.
    - *Nativo* lo veste con l'aspetto del sistema (Switch, Windows, macOS, GNOME), dove Aurore ha un profilo per esso.
  - **La tavolozza**: i colori di PlayGuard (*Predefinita*), le tavolozze incluse (Paesaggio, la notte o l'alba dei siti di Boréale dietro ogni schermata, contrasto elevato scuro e chiaro, Oceano, Ametista, Sabbia, una per ogni stagione e festività, e *Secondo la stagione*, che segue il calendario) o un tema tuo copiato in `config/boreale/playguard/themes/` sulla scheda SD, applicata subito: un file, o una cartella con immagini (uno sfondo dietro ogni schermata, un logo, l'immagine della schermata di caricamento, decorazioni, particelle che fluttuano solo quando *Effetti visivi* consente il movimento). Ogni riga dell'elenco mostra i colori della tavolozza e il suo motivo. Come scriverne uno: [themes.md](../themes.md) (in inglese).
  - **Tema**: scuro per impostazione predefinita, chiaro o quello della console; **Effetti visivi**: vedi sopra.
  - **Decorazioni stagionali** (attive per impostazione predefinita): con *Orizzonte*, il paesaggio si veste delle feste dell'anno, quelle della Sua lingua: a Natale neve, una città illuminata ai piedi delle montagne, il grande albero e ogni tanto una slitta, poi il Capodanno, l'Epifania e le altre, sempre dietro i testi. Gli altri aspetti hanno, dal 1° al 28 dicembre, una ghirlanda di luci in alto, abeti in basso, neve e una slitta. Tutti mostrano un augurio il 24, 25 e 26 dicembre. Disattivate, le schermate restano sobrie qualunque sia il giorno.
  - **Stesso aspetto degli altri homebrew Boréale** (attivo per impostazione predefinita): la lingua, il tema, la dimensione del testo e gli effetti visivi sono condivisi con gli altri homebrew Boréale della console (`config/boreale/prefs.conf`). All'avvio PlayGuard prende quelli scelti da un altro homebrew, e una modifica fatta qui arriva agli altri al loro prossimo avvio. Disattivato, PlayGuard tiene i suoi.
- **Lingua e calendario**:
  - **Lingua**: tutte le lingue della console, o quella della console stessa.
  - **La settimana inizia il**: il primo giorno della settimana, che seguono i giorni del timer, le ore giocate negli ultimi 7 giorni e Sogni d'oro per giorno. Finché non scegli, è il giorno dato dalla lingua (domenica per inglese, francese canadese, giapponese, coreano, portoghese e cinese; lunedì per tedesco, spagnolo, francese, italiano, olandese e russo); cambiarlo sposta i giorni, non i limiti.
- **Testo**: automatica, normale, più grande o molto grande.
- **All'avvio**:
  - **Avvia dalla schermata del bambino**: PlayGuard si apre sulla schermata del bambino (*La schermata del bambino*), disattivato per impostazione predefinita; il genitore entra con Ⓐ e il PIN.
  - **Scheda iniziale**: la scheda su cui si apre PlayGuard (*Oggi* per impostazione predefinita; un valore che questa versione non conosce ripiega su *Oggi*). Non compare mentre la schermata del bambino viene per prima.
  - **L'intro** all'avvio: la schermata di caricamento (la sua icona con l'anello che gira, la barra, il quadrante di Cadran a destra) per 0,8 secondi (attiva per impostazione predefinita; Ⓐ *Salta* la termina, Ⓑ *Esci* chiude PlayGuard, entrambi indicati nei suggerimenti; disattivata, PlayGuard si apre appena è pronto).
- **Controller e riposo**:
  - **Luce dei controller (tasto HOME)** (attiva per impostazione predefinita): mentre è in corso qualcosa di lungo (un aggiornamento, un ripristino, un'importazione di attività) la luce HOME di un Joy-Con destro o di un controller Pro pulsa; lampeggia due volte quando l'operazione è finita bene, tre volte quando è fallita finché non hai visto il messaggio, e resta accesa quando la console va riavviata (il modulo di ripristino è stato aggiornato, i file sigpatch sono stati messi da parte) finché non si riavvia. Attivando l'interruttore si vede un lampeggio. Il controller della modalità portatile non ha la luce HOME.
  - **Feedback aptico (vibrazione del controller)** (attivo per impostazione predefinita): una breve vibrazione quando confermi una scelta importante, e quando un'operazione riesce o fallisce. Mai durante la navigazione.
  - **Tieni la console sveglia (consuma più batteria)** (disattivato per impostazione predefinita): la console non va in standby da sola mentre PlayGuard è aperto. Le operazioni lunghe (un aggiornamento, un ripristino, un'importazione) la tengono sveglia da sole qualunque sia questa impostazione, e la lasciano quando finiscono.
- **Notifiche**: i tipi di notifiche (vedi [sopra](#come-si-comportano-le-voci)), e:
  - **Un promemoria mensile per sostenere PlayGuard** (attivo per impostazione predefinita, mai nel primo mese né subito dopo un aggiornamento; *Non mostrare più* sul promemoria o questo interruttore lo disattiva per sempre, aggiornamenti compresi).
- **Barra laterale**, con un aspetto che ne ha una (*Boréale*, *Nativo*): come si ripiega, e:
  - **Schede della barra laterale**: un interruttore per ogni scheda tranne *Oggi* e *Preferenze*, che restano sempre. Disattivata, la scheda lascia subito la barra laterale (e il separatore sopra di essa quando era l'ultima del suo gruppo); impostazioni e dati restano, e la campanella conta ancora ciò che contiene. Una scheda nascosta che viene aperta da una notifica, da una scorciatoia di *Oggi* o da un altro homebrew Boréale resta visibile fino al prossimo avvio o alla prossima modifica di questi interruttori; con *Scheda iniziale* su una scheda nascosta si apre *Oggi*. Impostazione: `hidden_tabs` in [config.md](../config.md) (in inglese).

Mentre un ripristino, un aggiornamento di un modulo, una pulizia delle sigpatch o un'importazione scrive sulla scheda SD, il tasto HOME è bloccato e una richiesta di chiusura aspetta la fine della scrittura, così la scheda non resta mai scritta a metà.

Un'impostazione che riguarda una sola funzione sta accanto a essa: il tempo extra in *Tempo di gioco*, la riattivazione del filtro famiglia in *Protezione*, il controllo dell'orologio in *Tempo di gioco › Orologio di rete*. La cronologia delle modifiche e i backup hanno la loro scheda, [Backup](#backup--le-copie-delle-impostazioni-e-ciò-che-playguard-ha-cambiato); le modalità di aggiornamento, *Primi passi* e *Registri e rapporti* sono in *Aiuto e info*; il collegamento remoto, i componenti e gli altri homebrew Boréale in *Connessioni*.

## Aiuto e info

*[Provalo nel simulatore ›](https://guard.boreale.dev/simulator/?tab=about&utm_source=github&utm_medium=docs)*

### Versione e aggiornamenti

- In alto, il suo riquadro: il logo, il nome, la versione.
- Il PlayGuard installato, sul riquadro in alto in *Aiuto e info*: versione (in ambra quando ne è uscita una più recente; Ⓐ sul riquadro apre le sue **note di rilascio**).
- **Aggiornamenti**: quando è stata l'ultima ricerca, o la versione più recente, in ambra. La sua schermata ha *Cerca aggiornamenti* per farlo subito, *Cerca aggiornamenti ogni giorno* all'avvio e, quando c'è uno store sulla scheda SD, le due righe seguenti.
- *Aggiorna con*: in PlayGuard, che scarica la versione, la verifica, si sostituisce e si riavvia, oppure sphaira, Homebrew App Store o manualmente (in PlayGuard per impostazione predefinita; chiesto al primo aggiornamento solo quando l'impostazione è vuota). Passare la mano a uno store chiede il PIN come una modifica (*Proteggi PlayGuard con il PIN › Prima di una modifica*), e sempre mentre il menu homebrew è bloccato: uno store avvia qualsiasi homebrew. Installato dall'Homebrew App Store o dall'App Store di sphaira, lì è consigliato lo store, così tiene traccia della versione; quando il suo catalogo non ha ancora la nuova versione (ne pubblica una dopo una verifica, spesso qualche giorno più tardi), PlayGuard lo dice e propone invece di aggiornarsi da sé. *Voce nel menu GitHub di sphaira* (attiva per impostazione predefinita) tiene PlayGuard nel menu *GitHub* di sphaira, che ha ogni versione appena esce: con essa, *Aggiorna con › sphaira* rimanda lì, senza interrogare lo store.
- *Restare al proprio posto quando si installa un pack* (attivo per impostazione predefinita; visibile quando AIO-Switch-Updater o OQB-updater è sulla scheda SD): installare un pack con OQB-updater svuota `/atmosphere/contents/` e cancellerebbe i moduli di PlayGuard (l'agente, il modulo di soccorso). PlayGuard aggiunge i suoi moduli, le sue impostazioni e la cartella comune degli homebrew Boréale all'elenco di ciò che questi installer conservano (`/config/aio-switch-updater/preserve.txt`), all'avvio e ogni volta che un modulo viene installato o rimosso. Le tue righe in quel file non vengono mai modificate; disattivando, vengono tolte solo le righe aggiunte da PlayGuard. Un modulo conservato resta com'è quando un pack cambia Atmosphère: apri poi PlayGuard per verificare che i suoi moduli siano aggiornati.
- Finché è nota una versione più recente, PlayGuard si apre su **PlayGuard X.Y.Z è disponibile** (la sua data e le sue note): *Aggiorna*, o *Più tardi* per 1 giorno, 1 settimana o al massimo 30 giorni.
- Le note di rilascio sono quelle di PlayGuard, sulla stessa schermata di quelle di Atmosphère e hekate in *Console*: dalle sue release su GitHub, una scheda per versione (quella installata, le più recenti, le più vecchie), ognuna con i suoi punti salienti come schede e tutte le modifiche ordinate per argomento, segnate come nuove, migliorate o corrette (i pulsanti in alto, o ZL e ZR, passano da un argomento all'altro), conservate sulla scheda SD per la lettura offline (quelle della versione installata sono anche nell'app, per quando non è stato ancora recuperato nulla).
- Dopo un aggiornamento, PlayGuard si apre una volta su **Novità della X.Y.Z** (gli stessi punti salienti, poi i codici QR).

### Aiuto e diagnostica

*Aiuto e diagnostica ›*, una schermata a parte:

- **Invia un rapporto…** (vedi [Segnalare un problema](troubleshooting.md#segnalare-un-bug)); il suo aiuto (**ZL**) dice che cosa viene inviato.
- **Primi passi** riapre la guida (con un passaggio *Scollega l'app Filtro famiglia* finché è collegata, un passaggio *Riattiva l'avviso "Tempo scaduto"* finché è disattivato, un passaggio *Proteggi PlayGuard* una volta impostato un PIN — la scelta *Proteggi PlayGuard con il PIN* —, e un interruttore per non farla più comparire all'avvio).
- **Esporta un rapporto di diagnostica** sulla scheda SD.
- **Account GitHub**, quello con cui viene inviato un rapporto: compare una volta effettuato l'accesso, o in modalità sviluppatore. Un solo accesso vale per tutte le app Boréale della console, e uscire in una esce da tutte.

*Registri e rapporti ›*, sotto: il registro, che cosa viene registrato e quanto ne resta.

### Sviluppatore

*Sviluppatore ›*, quando la modalità sviluppatore è attiva (sette pressioni di Ⓨ su *Aiuto e info › Versione*; l'interruttore *Modalità sviluppatore* lì la disattiva). La modalità è una sola per tutte le app Boréale della console: le altre si adeguano al prossimo avvio. Una schermata a parte, in sezioni:

- **Sviluppatore**: *Modalità sviluppatore*, *Modalità sola lettura* e l'installazione di un'altra build.
- **Sistema**: le build del firmware, di Atmosphère e di PlayGuard, come è stato avviato PlayGuard (un'applicazione sopra un gioco o dalla sua icona HOME, o un applet) e la sua cartella dei dati.
- **Report**: il rapporto di diagnostica, lo svuotamento della cache e l'eliminazione dei file di log.
- **Misure**: la registrazione del tempo di gioco, le statistiche dei fotogrammi, l'alone di sfondo, la cifratura e il suo benchmark.
- **Firmware**: l'autotest della console, il confronto del blocco del tempo di gioco, di nuovo la schermata del firmware e di nuovo le migrazioni. Vedi [Modalità sviluppatore](troubleshooting.md#modalità-sviluppatore-esaminare-un-nuovo-firmware).

### Crediti

*Crediti e licenza ›*: chi l'ha fatto, su cosa si basa, la sua licenza e il suo codice sorgente come codice QR, in un'unica finestra. Poi come **sostenere PlayGuard** ([GitHub Sponsors](https://github.com/sponsors/JigSawFr), [Ko-fi](https://ko-fi.com/jigsawfr), mostrati come codici QR da scansionare con un telefono), e un piccolo *Made in France* 🇫🇷.

## Sicurezza fin dalla progettazione

**Scrivere il limite di tempo di gioco in sicurezza.** Sovrascrivere la configurazione del timer mentre conta alla rovescia destabilizza Atmosphère. Quindi PlayGuard controlla prima lo stato; se il timer è attivo, la conferma dice che il filtro famiglia verrà sbloccato temporaneamente — con il PIN memorizzato, **non serve ricordarlo**. Una sola pressione allora sblocca, controlla che il sistema confermi davvero lo sblocco, scrive, e **blocca di nuovo subito** (o lo propone, se *Riattiva il filtro famiglia dopo una modifica* è disattivato). Il livello dei servizi ricontrolla lo stato subito prima di scrivere, quindi nessuna schermata può saltare la protezione.

> [!CAUTION]
> Un limite inferiore al tempo già giocato oggi sospende il gioco appena il filtro famiglia viene bloccato di nuovo. La conferma lo dice quando succederebbe.

**Niente più crash con la 22.5.** `pctl:a`, il servizio privilegiato del filtro famiglia, accetta **una sola sessione**. Le vecchie versioni dell'app originale la tenevano aperta, così la richiesta del PIN del menu HOME (o l'applet del PIN) non poteva ottenerla e Atmosphère poteva andare in crash. PlayGuard apre la sessione per ogni azione e la rilascia subito; gli aggiornamenti periodici si fermano mentre l'app è in background. *(Diagnosi del [fork di anbingxi](https://github.com/anbingxi/NX-Pctl-Manager/tree/diag/fw22-5-readonly).)*

**Niente gira in background.** Il limite, il PIN, gli avvisi e la sospensione sono quelli della console; PlayGuard cambia solo le loro impostazioni. Il collegamento remoto facoltativo funziona mentre PlayGuard è aperto, o sempre una volta installato il suo agente facoltativo, ed esegue un comando esattamente come una modifica fatta sulla console (lo stesso sblocco e riblocco, la stessa modalità sola lettura e la stessa cronologia); non può mai eliminare il filtro famiglia, scollegare l'app Filtro famiglia né toccare il PIN.

## Cosa conta come tempo di gioco

Il timer è quello della console: PlayGuard lo legge, non conta nulla da sé. Cosa si sa, e con quale certezza ([parental-controls.md](../parental-controls.md#time-spent-and-time-left), in inglese, riporta le misurazioni):

| Situazione | Conta? | Con quale certezza |
|---|---|---|
| Un gioco in esecuzione | Sì | Misurato (22.0.0) |
| **Un gioco lasciato aperto nel menu HOME** (sospeso in background) | **Sì**: chiudilo, o metti la console in modalità standby | Riferito da genitori ([Arqade](https://gaming.stackexchange.com/questions/398954/)); coerente con le misurazioni (la console conta mentre un'applicazione è aperta) |
| Modalità standby | No | Riferito ([Arqade](https://gaming.stackexchange.com/questions/398954/)); non misurato da PlayGuard |
| **PlayGuard aperto sopra un gioco** (come applicazione) | **Sì**, come quel gioco | Misurato (22.0.0): aprilo con l'utente di un genitore, o dall'album per una rapida occhiata |
| **PlayGuard avviato da un forwarder** (la sua icona nel menu HOME, anch'essa un'applicazione) | **Sì**, con il nome dell'icona | Dedotto: un'applicazione come le altre; non misurato da PlayGuard |
| PlayGuard aperto dall'album (modalità applet) | No | Dedotto: non è un'applicazione, e il tempo fuori dalle applicazioni non sembrava essere contato |
| Mentre il filtro famiglia è sbloccato temporaneamente (anche la pausa di PlayGuard mentre sei al suo interno) | Forse no | Non misurato: questione ancora aperta |
| Dopo un cambio d'orologio | La giornata riparte da zero; dopo un salto indietro il conteggio si ferma finché l'orologio non supera l'ora precedente | Osservato (22.0.0); *Oggi* dice quando la console non sta contando |
