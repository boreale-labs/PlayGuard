<!-- translated from docs/companion-app.md, sha256 f60e26483fb5 -->
# PlayGuard e l'app Filtro famiglia

PlayGuard porta queste impostazioni su una Nintendo Switch modificata (Atmosphère), senza telefono e senza Nintendo Account: un limite giornaliero di tempo di gioco e un PIN, impostati sulla console. Arrivi dall'app di Nintendo? Inizia dalla [guida breve](nintendo-app.md).

PlayGuard porta le impostazioni dell'app di Nintendo,
**Filtro famiglia per Nintendo Switch**
([App Store](https://apps.apple.com/app/id1190074407),
[Google Play](https://play.google.com/store/apps/details?id=com.nintendo.znma)),
direttamente sulla console. Di solito una console con Atmosphère viene tenuta
lontana dai server di Nintendo, quindi l'app non può più raggiungerla: ogni
impostazione che offre dovrebbe essere raggiungibile da PlayGuard, offline.

Questa pagina elenca cosa fa l'app (versione 2.6.0, settembre 2026, dalla sua
pagina nello store e dalle note di versione), cosa PlayGuard copre già e cosa
manca ancora. È la lista delle cose da fare per raggiungere la parità: quando
una lacuna viene colmata, va spostata nella prima tabella.

Il modo in cui le impostazioni sono memorizzate sulla console è descritto in
[parental-controls.md](parental-controls.md).

## Già coperto

| App Filtro famiglia | PlayGuard | Note |
|---|---|---|
| Limite giornaliero di tempo di gioco, uguale ogni giorno o uno per giorno | *Tempo di gioco* | In più profili salvati, e il grafico della settimana come editor |
| "Prolunga il tempo di gioco di oggi" (da +5 min a +1 h, aggiunto nella 2.4.0 per +1 h); annullamento delle modifiche di oggi | *Tempo extra oggi*, *Basta giocare per oggi*; il giorno dopo torna il limite abituale | Quantità in *Tempo di gioco › Tempo extra*, comprese +5/+10/+15 |
| Solo avviso, o sospensione del software, quando il tempo è scaduto | *Tempo di gioco › Quando il tempo è scaduto* | Mostrato una volta impostato un limite o un'ora di andare a letto (vedi lacuna 1) |
| Avviso dell'ora di andare a letto e l'ora dalla quale si può di nuovo giocare (2.1.0) | *Tempo di gioco › Sogni d'oro* | Ogni giorno, o per giorno della settimana; l'ora dalla quale si può di nuovo giocare, una per tutti i giorni (vedi lacuna 2) |
| Livello di limitazioni, classificazione per età, sistema di classificazione, pubblicazione sui social media, comunicazione con altri giocatori, modalità VR (1.10.0) | *Limitazioni* | |
| Cronologia di gioco per gioco | *Attività* | In più per utente, totali di sempre ed esportazione (CSV, JSON, XLSX, PDF) |
| PIN del filtro famiglia | *Sicurezza* | In più la visualizzazione del PIN (chiesto prima) e un PIN per aprire PlayGuard stesso; per un PIN dimenticato, il sysmodule di ripristino |
| Collegamento dell'app a una console | *Sicurezza › Scollega l'app Filtro famiglia* | PlayGuard può solo scollegare, che è ciò di cui ha bisogno una console tenuta offline |

## Mancante

In ordine di utilità. Per ciascuna voce è indicato cosa la blocca.

### 1. Solo avviso, o sospensione del software

**Coperto** da *Tempo di gioco › Quando il tempo è scaduto*; resta qui perché i
numeri delle lacune seguenti non cambino.

- Nell'API dell'app è `restrictionMode`: `ALARM` o `FORCED_TERMINATION`.
- Sulla console è il byte `01` dell'intestazione del blocco del timer (`0`
  `ALARM`, `1` `FORCED_TERMINATION`), ricavato dal reverse engineering del
  sysmodule `pctl` 22.5.0 (vedi [l'intestazione](parental-controls.md#lintestazione-contiene-i-modi-più-una-regola-giornaliera)).
- Verificato su una console (2026-10-14): impostata da PlayGuard sul solo
  avviso, la console ha avvisato al limite e il gioco è continuato, con il
  tempo oltre il limite conteggiato (1454 sotto 0).

### 2. Ora di andare a letto e ora di ripresa per giorno della settimana

Dalla 2.4.0 l'app permette un'ora di ripresa diversa per ogni giorno
(*impostazioni dettagliate di fine giornata*), e la regola di ogni giorno ha la
propria ora di andare a letto. PlayGuard imposta l'avviso per tutti i giorni o
per giorno della settimana (da lunedì a venerdì, il fine settimana o un singolo
giorno); l'ora dalla quale si può di nuovo giocare, una per tutti i giorni.

- I byte dell'ora di andare a letto per giorno sono **verificati** sul 22.0.0
  (2026-10-14: un'ora impostata da PlayGuard, riletta dal blocco e da
  1954–1959); PlayGuard controlla comunque ogni scrittura dell'ora di andare a
  letto rispetto a ciò che riporta la console, e altrimenti la annulla.
- **Serve:** un controllo su console: un blocco con ore di andare a letto
  diverse in due giorni (impostate da PlayGuard o dall'app) confermerebbe che la
  console suona a quella di ciascun giorno; e il codice per un'ora di ripresa
  per giorno.

### 3. Eccezioni per software specifici

L'app può far passare un certo gioco attraverso il livello di limitazioni (per
esempio, consentire la comunicazione in un solo gioco). PlayGuard mostra quanti
giochi sono nell'elenco di comunicazione libera (comando 1039) ma non quali.

- Il formato delle voci dell'elenco è noto solo in parte (un ID applicazione,
  poi un byte `01` il cui significato è da chiarire); l'elenco grezzo è nel
  rapporto di diagnostica.
- **Serve:** un rapporto con un elenco noto (uno o due giochi aggiunti
  dall'app), per decodificare le voci. Poi mostrarle per nome, e quindi
  aggiungerle e rimuoverle.

### 4. Cronologia degli inserimenti del PIN

Dalla 2.5.0 l'app mostra quando il PIN è stato inserito sulla console e può
avvisare il genitore.

- **Non si sa** se la console lo registri in un posto che PlayGuard può leggere:
  il registro degli eventi di gioco (`pdm:qry`, già letto per *Attività*) o il
  servizio del filtro famiglia stesso.
- **Serve:** un dump del registro degli eventi di gioco di una console su cui è
  stato inserito il PIN, cercando un evento a quell'ora.
- Cosa PlayGuard ha già: la sua cronologia delle modifiche (*Preferenze ›
  Cronologia delle modifiche*) registra i propri sblocchi temporanei, non quelli
  fatti dal menu HOME.

### 5. Rapporto mensile

L'app invia un rapporto mensile sulle attività.

- Nulla lo blocca: *Attività* legge già tutto il registro degli eventi di gioco.
  Servono una vista mensile (per gioco, per utente, per giorno) e la stessa
  esportazione.

## Fuori ambito

| App Filtro famiglia | Perché no |
|---|---|
| Notifiche push, controllo remoto, un secondo genitore, fino a otto console | PlayGuard gira sulla console, offline, e niente di suo resta in esecuzione in background |
| Impostazioni di GameChat | Solo Nintendo Switch 2, su cui Atmosphère non gira |
| Limitazioni sugli acquisti | Impostazioni del Nintendo Account, sui server di Nintendo, non sulla console |

## Richieste nelle recensioni dello store

Non ci sono nemmeno nell'app di Nintendo; annotate qui perché i genitori le
chiedono.

| Richiesta | Stato |
|---|---|
| Un limite per utente | Impossibile con il timer della console: un solo limite per tutta la console. Lo fa un sysmodule sostitutivo ([confronto](compatibility.md)) |
| Un avviso pochi minuti prima della fine, sulla console | Gli avvisi propri della console; PlayGuard non li modifica |
| Un'ora di inizio prima della quale la console non si può usare | Coperta dall'ora di ripresa dopo l'ora di andare a letto; per giorno è la lacuna 2 |
| Impostazioni cambiate a console spenta, applicate dopo | Non applicabile: PlayGuard modifica direttamente la console |
