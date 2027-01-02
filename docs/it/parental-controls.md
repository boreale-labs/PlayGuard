<!-- translated from docs/parental-controls.md, sha256 01167f7a9516 -->
# Come funziona il filtro famiglia di Switch

PlayGuard è un filtro famiglia per una Nintendo Switch modificata (Atmosphère), senza telefono e senza Nintendo Account: un limite giornaliero di tempo di gioco e un PIN, impostati sulla console. Questa pagina è il riferimento tecnico che c'è dietro.

Ciò che PlayGuard sa del servizio di filtro famiglia della console (`pctl`),
del timer di gioco e degli orologi che gli stanno intorno: cosa dicono i
riferimenti pubblici e cosa è stato trovato sull'hardware durante lo sviluppo di
PlayGuard. È destinato a crescere: ogni rapporto di diagnostica che insegna
qualcosa di nuovo dovrebbe finire qui.

Ogni fatto indica quanto è certo:

- **verificato**: visto su una console, con il firmware su cui è stato visto;
- **osservato**: visto nei rapporti di diagnostica, coerente, ma non provato in tutti i modi;
- **dedotto**: ricavato dalla struttura o da altri fatti, non testato direttamente;
- **sconosciuto**: ancora aperto. Un rapporto di diagnostica che risponda è benvenuto.

Il codice fa fede per i dettagli: `library/boreale-link/modules/playguard/core/pctl_ops.c` (tabella
dei comandi, gestione della sessione), `library/boreale-link/modules/playguard/core/pure.h` (il blocco del timer),
`library/boreale-link/modules/playguard/core/time_ops.h` (orologi), `sysmodule/rescue/source/main.c` (ripristino).
Riferimento pubblico: [switchbrew, Parental Control services](https://switchbrew.org/wiki/Parental_Control_services).

## Il servizio e la sua sessione

- PlayGuard gira sotto Atmosphère, dove `pctlInitialize` di libnx arriva a una
  sessione privilegiata `pctl:a` / `pctl:s`. I comandi privilegiati
  (impostazioni, PIN, scritture del timer) funzionano solo lì.
- `pctl:a` accetta **una sola sessione**. Tenerla mentre il sistema la vuole
  (la richiesta del PIN del menu HOME, l'applet `pctlauth`) rendeva Atmosphère
  instabile (verificato, 22.5.0). PlayGuard quindi apre una sessione, fa un
  lavoro e la chiude, ogni volta, anche in caso di errori.
- L'applet del PIN (`pctlauth`, usato per registrare, cambiare o chiedere il
  PIN) apre una propria sessione privilegiata: prima va chiusa quella di
  PlayGuard.
- Una richiesta malformata fa chiudere la sessione al servizio (`0xF601`): il
  comando successivo ne richiede una nuova (`pctl_ops_reinit`).

## Limitazioni

| Comando | Cosa | Note |
|---|---|---|
| 1031 `IsRestrictionEnabled` | filtro famiglia attivo | `false` finché non è impostato un PIN (osservato, 22.0.0) |
| 1032 / 1033 `Get/SetSafetyLevel` | 0 nessuno, 1 personalizzato, 2 bambino piccolo, 3 bambino, 4 adolescente | |
| 1034 `GetSafetyLevelSettings(level)` | cosa limita un livello predefinito | 22.0.0: livello 2 → età 7, sns 1, comm 1; livello 3 → 12, 1, 1; livello 4 → 16, 0, 0 (osservato) |
| 1035 / 1036 `GetCurrentSettings` / `SetCustomSafetyLevelSettings` | 3 byte: età di classificazione, pubblicazione sui social limitata, comunicazione libera limitata | 1036 si applica solo al livello personalizzato |
| 1037 / 1038 `Get/SetDefaultRatingOrganization` | ente di classificazione, < 13 | 6 è PEGI su una console europea (osservato) |
| 1039 / 1044 elenco delle applicazioni a comunicazione libera | numero, poi voci di 16 byte | voce: ID applicazione (u64, LE), poi `01` e sette zeri (osservato); il significato di `01` è sconosciuto |
| 1062 / 1063 limitazione della visione stereoscopica (3D) | bool | segue lo sblocco temporaneo: `false` mentre è sbloccato, `true` una volta ribloccato (osservato, 22.0.0) |
| 1903 / 1904 elenco delle applicazioni esentate (debug) | numero, poi voci | finora sempre vuoto |
| 1406 `GetSettingsLastUpdated` | ora POSIX | **fallisce sempre con `0x0001188E`** sulla console di prova (osservato, 22.0.0 e 23.0.1); la causa è sconosciuta |
| 1403 `IsPairingActive` | app Filtro famiglia collegata | |
| 1043 `DeleteSettings` | cancella il PIN e tutte le limitazioni | **non si può annullare** |
| 1941 `DeletePairing` | scollega l'app Filtro famiglia | |
| 1601 / 1602 / 1603 | | restituiscono `0x00010A8E` su una console normale: non utilizzabili (il sysmodule 22.5.0 restituisce quel codice quando alla sessione manca un bit di capacità, secondo il reverse engineering di [NX-Pctl-Manager](https://github.com/tailiang2008/NX-Pctl-Manager/blob/main/docs/pctl-reverse-engineering.md)) |

## PIN e sblocco temporaneo

- 1206 `GetPinCodeLength`: 0 significa nessun PIN.
- 1208 `GetPinCode`: il PIN torna in un **buffer puntatore HIPC**
  (`SfBufferAttr_HipcPointer`), terminato da NUL. PlayGuard non registra né
  riporta mai il suo contenuto.
- 1201 `UnlockRestrictionTemporarily` (verificato, 22.1.0), due trappole:
  - il buffer deve essere un buffer puntatore HIPC; un buffer map-alias, o
    nessun buffer, fa chiudere la sessione al servizio (`0xF601`);
  - il PIN va passato terminato da NUL (`length + 1` byte); le sole cifre
    vengono rifiutate con `0xF80E`.
  - Dal sysmodule 22.5.0, secondo il reverse engineering di
    [NX-Pctl-Manager](https://github.com/tailiang2008/NX-Pctl-Manager/blob/main/docs/pctl-reverse-engineering.md):
    il suo controllo del PIN risponde `0x0000F08E` (2142-0120) per un PIN errato
    o che non ha da 4 a 8 cifre, e `0x0001088E` (2142-0132) quando nessun PIN è
    registrato. PlayGuard li nomina entrambi, non ancora controllati su una
    console.
- 1006 `IsRestrictionTemporaryUnlocked` conferma lo sblocco. 1201 può riuscire
  mentre 1006 legge ancora `false`: PlayGuard controlla, e riblocca con 1007
  `RevertRestrictionTemporaryUnlocked` quando non riesce a capirlo.
- Durante lo sblocco temporaneo, 1453 `IsPlayTimerEnabled` legge `false`
  (osservato, 22.0.0).
- Un riavvio della console termina lo sblocco temporaneo: la console torna
  bloccata, con o senza PlayGuard (osservato, 23.0.1).
- La registrazione o la modifica del PIN passa dall'applet `pctlauth`; il
  comando diretto `SetPinCode` viene rifiutato.
- Il sysmodule di ripristino usa la stessa sequenza 1208 → 1201 all'avvio, senza
  applet e senza schermo, quindi funziona anche mentre il timer blocca ogni
  programma.

## Il timer di gioco

### Comandi

| Comando | Cosa | Note |
|---|---|---|
| 1453 `IsPlayTimerEnabled` | timer attivo | `true` anche con un blocco tutto a zero e senza PIN; `false` durante lo sblocco temporaneo (osservato, 22.0.0) |
| 1455 `IsRestrictedByPlayTimer` | il timer sta bloccando il gioco adesso | resta `false` oltre il limite mentre la console avvisa soltanto (`ALARM`); `true` oltre il limite quando sospende, anche durante lo sblocco temporaneo (osservato, 2026-10-14) |
| 1454 `GetPlayTimerRemainingTime` | TimeSpan, **nanosecondi**, con segno | il limite di oggi meno il tempo trascorso; 0 quando oggi non ha limite; **sotto 0** una volta giocato più del limite (la console avvisa soltanto, o il filtro famiglia è sbloccato): meno il tempo in eccesso, 1454 + 1952 resta il limite (osservato, 22.0.0, 2026-10-14: -224 s e 224 s in un giorno da 0 minuti) |
| 1952 `GetPlayTimerSpentTimeForTest` | TimeSpan, nanosecondi | tempo trascorso oggi, vedi sotto |
| 1459 `GetPlayTimerRemainingTimeDisplayInfo` [20.0.0+] | 0x20 byte | struttura nota in parte, vedi sotto |
| 1458 / 1953 avviso disattivato (lettura / impostazione per debug) | bool | quando è impostato, l'avviso "tempo scaduto" non compare |
| 1451 / 1452 `Start/StopPlayTimer` | | |
| 1954 `IsBedtimeAlarmEnabled` [18.0.0+] | bool | l'ora di andare a letto di oggi |
| 1956 / 1957 ora / minuto dell'avviso di andare a letto [18.0.0+] | u8 ciascuno | |
| 1958 / 1959 ora / minuto dalla quale si può di nuovo giocare [20.0.0+] | u8 ciascuno | |
| 1960 `GetExtraPlayingTimeForDebug` [20.0.0+] | | finora sempre 0 |
| 145601 `GetPlayTimerSettings` | 0x44 byte [dimensione 21.0.0+] | il blocco qui sotto |
| 195101 `SetPlayTimerSettingsForDebug` | 0x44 byte | scrive il blocco |
| 1460 `GetWatcherStatusDisplayInfo` [23.0.0+] | in 1 byte, out 0x18 byte | con 0: i primi 0x18 byte di 1459 (osservato, 23.0.1); il resto della struttura e il suo input sono sconosciuti |

**Non chiamare mai 1456 o 1951**: sono le varianti "vecchie" di 18.0.0–20.5.0 e
chiudono la sessione su 21.0.0+.

### Scrivere in sicurezza

Scrivere le impostazioni mentre il timer sta contando destabilizza Atmosphère.
Ogni scrittura del timer da parte di PlayGuard rilegge 1453 / 1455 / 1006 nella
propria sessione subito prima di scrivere, e rifiuta mentre il timer è attivo o
sta limitando e non è sbloccato temporaneamente.

Senza un PIN registrato, 195101 non scrive nulla e risponde comunque OK (il
sysmodule 22.5.0, secondo il reverse engineering di
[NX-Pctl-Manager](https://github.com/tailiang2008/NX-Pctl-Manager/blob/main/docs/pctl-reverse-engineering.md)):
le scritture del limite, dell'ora di andare a letto e di "quando il tempo è
scaduto" leggono prima 1206 e rifiutano con "no PIN" (un 1206 che non si riesce a
leggere lascia procedere la scrittura; la rilettura intercetta comunque una
scrittura saltata). Lo stesso sysmodule risponde `0x00010E8E` (2142-0135) finché
il suo gestore delle impostazioni non è ancora pronto.

### Il blocco delle impostazioni (145601 / 195101)

0x44 byte: quattro byte di modo, la regola giornaliera e sette giorni di 8 byte,
da domenica a sabato.

```
offset  size  field
0x00     4    modes
0x04     8    daily rule (timerMode DAILY)
0x0C     8    Sunday
0x14     8    Monday
 ...
0x3C     8    Saturday
```

L'intestazione, dal sysmodule `pctl` 22.5.0 secondo il reverse engineering di
[NX-Pctl-Manager](https://github.com/tailiang2008/NX-Pctl-Manager/blob/main/docs/pctl-reverse-engineering.md)
(la tabella dei campi del suo file di impostazioni, `enabled`, `mode`,
`weekUsed`, poi le regole, e i nomi dei byte 1 e 2 del serializzatore per la
sincronizzazione con il server). Corrisponde a ogni blocco visto da PlayGuard
(`01 01 01 00`); il byte `01` a `0` (`ALARM`) è stato verificato su una console
(2026-10-14), `DAILY` non ancora:

| Byte | Osservato | Significato |
|---|---|---|
| `00` | `01` | `enabled`: pctl lo azzera a una scrittura 195101, e lo reimposta solo quando l'orologio di rete fornisce l'ora |
| `01` | `01` | `restrictionMode`: `0` `ALARM` (solo un avviso), `1` `FORCED_TERMINATION` (il software viene sospeso) |
| `02` | `01` | `timerMode`: `0` `DAILY` (la regola giornaliera, tutti i giorni), `1` `EACH_DAY_OF_THE_WEEK` (i sette giorni) |
| `03` | `00` | riservato |
| `04..0B` | `00 00 00 06 00 00 00 00` | la regola giornaliera, nel formato di un giorno. Il suo `06` (byte `07`) resta nel blocco "spento", ma è stato visto diventare `00` con i limiti invariati (osservato, 22.0.0, tra le 20:10 e le 20:44 del 2026-10-09; non si sa cosa l'abbia cambiato) |

Cosa ne fa PlayGuard (`library/boreale-link/modules/playguard/core/pure.c`): in modalità `DAILY` i limiti e
le ore di andare a letto mostrati sono quelli della regola giornaliera, per tutti
i giorni (i sette giorni sono ignorati dalla console). Una scrittura che modifica
un blocco del genere lo sposta prima in `EACH_DAY_OF_THE_WEEK`, assegnando a ogni
giorno la regola giornaliera (giorni tutti a zero quando non ha nulla di attivo),
così la console fa come prima tranne che per la modifica; riscrivere ciò che è
stato letto lo lascia com'è. `restrictionMode` viene conservato com'è letto da
quelle scritture; *Tempo di gioco › Quando il tempo è scaduto* lo mostra e lo
cambia, il solo byte `01`, una volta impostato un limite o un'ora di andare a
letto (il blocco "spento" è tutto zeri, e il limite successivo gli dà
l'osservato `01 01 01 00`). La scrittura viene riletta, e il blocco rimesso a
posto quando la console non la conserva.

La lettura byte per byte di un blocco reale è in
[Leggere un rapporto di diagnostica](#leggere-un-rapporto-di-diagnostica).

Un giorno (8 byte):

| Byte | Campo | Stato |
|---|---|---|
| +0 | ora di andare a letto attiva | **verificato, 22.0.0** |
| +1, +2 | ora, minuto dell'avviso di andare a letto | **verificato, 22.0.0** |
| +3, +4 | gioco di nuovo consentito, ora, minuto (06:00 per impostazione predefinita) | **verificato, 22.0.0** |
| +5 | flag "questo giorno ha un limite" | verificato |
| +6, +7 | limite di quel giorno in minuti, u16 LE | **verificato, 22.0.0** |

- Un giorno senza limite: flag 0, minuti 0. Un giorno con il flag attivo e 0
  minuti è un vero **limite di 0 minuti**: quel giorno non si gioca. PlayGuard lo
  scrive per un giorno impostato a 0.
- Tutto a zero tranne il byte `07` dell'intestazione (`06`): nessun limite e
  nessuna ora di andare a letto. PlayGuard scrive tutti zeri per "nessun limite
  in nessun giorno", l'unico blocco "spento" visto funzionare. 1453 legge
  comunque `true` con quel blocco (osservato, 22.0.0).
- I byte dell'ora di andare a letto corrispondono alle impostazioni giornaliere
  dell'app (`timeToPlayInOneDay`, `bedtime.enabled`, `endingTime`,
  `startingTime`). Verificato sul 22.0.0 (2026-10-14): con le 22:30, gioco di
  nuovo consentito alle 09:00, impostati da PlayGuard, ogni giorno legge
  `01 16 1E 09 00` (attivo, 22, 30, 9, 0) e 1954 / 1956 / 1957 / 1958 / 1959
  riportano attivo, 22:30 e 09:00. Una scrittura dell'ora di andare a letto viene
  comunque controllata rispetto a 1954 / 1956 / 1957 e annullata quando la
  console non è d'accordo.

Cosa PlayGuard accetta come questa struttura (`pt_plausible`, `library/boreale-link/modules/playguard/core/pure.c`):
in ogni giorno e nella regola giornaliera `04..0B`, gli interruttori dell'ora di
andare a letto e del limite a `0` o `1`, ore sotto 24, minuti sotto 60, il limite
da 0 a 1440 minuti (o `FFFF`). I quattro byte di modo non vengono controllati,
quindi lì passa qualsiasi valore (un modo diverso da zero viene letto come `1`).
Viene rifiutato solo ciò che la struttura non può contenere, così un'impostazione
dell'app mai vista non blocca PlayGuard. Un blocco che non passa (un firmware che
ha cambiato la struttura, o dati spazzatura) non viene mostrato, e ogni scrittura
del timer lo rifiuta senza scrivere (*the console's play-timer settings are in a
format PlayGuard does not understand*); il rapporto di diagnostica lo contiene
comunque, byte per byte.

Come è stato confermato il campo dei minuti (22.0.0, 2026-10-09): il blocco è
stato salvato come riferimento (Sviluppatore › Confronta blocco tempo di gioco),
domenica e sabato sono stati cambiati da 120 a 180 minuti in PlayGuard, poi il
blocco è stato riletto. Sono cambiati solo due byte: `0x12` e `0x42`, entrambi
`78` → `B4`. L'intestazione, i flag e i byte dell'ora di andare a letto sono
rimasti com'erano.

### L'intestazione contiene i modi più una regola giornaliera

Era un'ipotesi, ora confermata dal sysmodule (sopra). L'API dell'app Filtro
famiglia, così come riprodotta dai client open source
([pynintendoparental](https://github.com/pantherale0/pynintendoparental),
usato da Home Assistant, e
[switch-parental-controls](https://github.com/udondan/switch-parental-controls)),
descrive il timer di gioco con:

- `restrictionMode`: `ALARM` (solo un avviso) o `FORCED_TERMINATION` (il
  software viene sospeso);
- `timerMode`: `DAILY` (una regola per tutti i giorni) o `EACH_DAY_OF_THE_WEEK`;
- `dailyRegulations`: quella regola, e `eachDayOfTheWeekRegulations`: sette,
  ciascuna con un limite e un'ora di andare a letto.

Sono esattamente otto regole e qualche modo, e il blocco contiene:

- 12 byte di intestazione = **4 byte di modo + una regola di 8 byte**;
- i byte `04..0B` seguono il formato di un giorno al byte, fino al `06` dell'ora
  predefinita 06:00 di "gioco di nuovo consentito" nella loro posizione +3, che
  nessun altro campo dell'intestazione spiegherebbe;
- quel `06` resta quando tutto il resto è azzerato, come un valore predefinito. È
  stato anche visto diventare `00` mentre tutti i limiti restavano: un valore che
  può cambiare, come potrebbe fare l'ora di "gioco di nuovo consentito" di una
  regola che nessuno usa.

L'ipotesi era quindi: i byte `00..03` contengono i modi e i byte `04..0B` la
regola `DAILY`. Il sysmodule li colloca: il byte `01` è `restrictionMode`, il
byte `02` `timerMode`.

Vale ancora la pena controllare su una console (salvando prima il blocco e
rimettendolo dopo): mettere un limite nella regola `04..0B`, impostare il byte
`02` a 0, poi leggere 1454 / 1459: il tempo rimanente dovrebbe seguire la regola
giornaliera. Per `restrictionMode`, lasciare scadere il tempo una volta con
ciascun valore del byte `01` e annotare se il software viene sospeso.

### Tempo trascorso e tempo rimanente

Osservato su 22.0.0, 2026-10-09 (un venerdì, limite 120 minuti):

- 1454 + 1952 = il limite di oggi, ogni volta: 1645 + 5555, 1560 + 5640 e
  1428 + 5772 secondi, tutti 7200 s = 120 min.
- Cambiare il limite di altri giorni non tocca il tempo rimanente di oggi.
- 1952 avanza in tempo reale mentre un'applicazione è in esecuzione,
  **PlayGuard compreso**: +85 s tra due rapporti a 85 s di distanza, +132 s in
  132 s.
- Conta anche senza un limite impostato e senza PIN (+370 s in 370 s, tutti i
  giorni vuoti).
- È cresciuto solo di 354 s in due ore, in parte sbloccato temporaneamente: il
  tempo fuori dalle applicazioni, o mentre è sbloccato, sembra non contare
  (dedotto; non misurato separatamente).

**Cambiare l'orologio azzera il tempo trascorso** (osservato, 22.0.0,
2026-10-09, i rapporti della sera):

| Quando (orologio utente, locale) | Cosa è successo | 1952 trascorso | 1454 rimanente |
|---|---|---|---|
| 20:10 | | 5772 s | 1428 s |
| nel frattempo | correzione automatica attivata: l'orologio utente salta di 1411 s **in avanti**, sull'orologio di rete | | |
| 21:08 | | **54 s** | 7146 s |
| 21:08 → 20:45 | PlayGuard imposta l'orologio di rete da NTP: l'orologio utente segue, 1387 s **indietro** | | |
| 20:45:14 | | **0 s** | 7200 s |
| 20:45:27 | | 0 s | 7200 s |
| 20:46:22 | PlayGuard aperto per tutto il tempo | **0 s** | 7200 s |

- Dopo il salto in avanti il giorno è ripartito da capo: 54 s contati da allora,
  su più di 1900 s di distanza tra i rapporti. Che l'abbia azzerato il salto
  stesso o qualcos'altro nel frattempo è dedotto, non certo.
- Il salto indietro l'ha azzerato subito, e il tempo ha poi **smesso di
  contare** (55 s con PlayGuard aperto, ancora 0). Spiegazione probabile, da
  confermare: la console conta da un orario di riferimento che ora è nel futuro
  (21:08) e aspetta che l'orologio lo superi.
- Entrambi hanno riportato il tempo rimanente al limite pieno: cambiare
  l'orologio è un modo per aggirare il timer, e lo fa anche la stessa
  *Tempo di gioco › Orologio di rete* di PlayGuard.

Quando il tempo trascorso si azzeri da solo (a mezzanotte, ora locale, o all'ora
di "gioco di nuovo consentito") non è ancora confermato.

Cosa ne fa PlayGuard:

- **Salute del timer** (`source/action/timer_health_logic.cpp`): poiché il suo
  stesso tempo conta mentre gira come applicazione, il tempo rimanente deve
  diminuire mentre è sullo schermo. Con il timer attivo, un limite superiore a 0
  oggi non raggiunto, senza sblocco temporaneo e con PlayGuard non aperto
  dall'album, un tempo rimanente che non si è mosso di 5 s in circa 90 s sullo
  schermo fa dire a *Oggi* e a Tempo di gioco che la console non sta contando. Le
  cause probabili che indica vengono da quanto sopra (un orologio portato
  indietro) e dagli utenti di altri strumenti
  ([NX-Pctl-Manager #2](https://github.com/tailiang2008/NX-Pctl-Manager/issues/2),
  un orologio di rete mai impostato; #3 e #7, un limite appena scritto). Non
  ancora visto su una console: dedotto dalla tabella sopra.
- **Modifiche fatte fuori da PlayGuard** ([config.md](../config.md#watchjson)): il
  tempo trascorso, calcolato come il limite di oggi meno il tempo rimanente
  (sommati danno il limite), che diminuisce nello stesso giorno; l'orologio
  utente che si muove rispetto all'orologio monotono; limiti diversi da quelli
  che PlayGuard ha visto per ultimi.

### Quando il tempo finisce

**Un limite scritto da PlayGuard viene applicato dalla console** (verificato,
22.0.0, 2026-10-09): esaurito il tempo di oggi, il sistema ha mostrato il suo
messaggio a schermo intero di limite di tempo raggiunto, oggi non si può più
giocare (in francese: *Vous avez atteint la limite de temps de jeu et ne pouvez
plus jouer aujourd'hui*), con due sole scelte: *Modalità riposo* e *Disattiva il
filtro famiglia* (la seconda chiede il PIN).

- Nessuna scelta "continua": è il comportamento di sospensione
  (`FORCED_TERMINATION`), che è ciò che dice il byte `01` di quel blocco (`01`).
- Perciò PlayGuard ricava da quel byte cosa fa la console al limite: "Tempo
  scaduto" sempre, poi il gioco sospeso, oppure solo un avviso quando è impostato
  "solo avviso" (nell'app per telefono, o in *Quando il tempo è scaduto*; un
  limite inferiore al tempo già giocato allora non avvisa di alcuna
  sospensione). `ALARM` verificato su una console (2026-10-14): al limite la
  console ha avvisato e il gioco è continuato; 1455 è rimasto `false` e 1454 è
  sceso sotto 0, del tempo oltre il limite, che *Oggi* e la scheda Tempo di gioco
  mostrano. La sospensione può far perdere i progressi non salvati (Nintendo:
  [impostazioni del limite di tempo](https://www.nintendo.com/sg/parents/switch/time/settings.html)),
  perciò le conferme lo dicono, e *Basta giocare per oggi* può aspettare 5 minuti.
- La richiesta del PIN dietro *Disattiva il filtro famiglia* è quella del
  sistema: un bambino che conosce il PIN supera il limite lì.

### 1459 `GetPlayTimerRemainingTimeDisplayInfo`

0x20 byte. Osservato su 22.0.0:

| Offset | Dimensione | Valore |
|---|---|---|
| 0x00 | 1 | `02` quando oggi ha un limite, `00` senza |
| 0x01..0x0F | | zeri |
| 0x10 | 8 | il tempo rimanente in nanosecondi, lo stesso valore di 1454 |
| 0x18..0x1F | | zeri |

Senza alcun limite, tutti gli 0x20 byte sono a zero. Cosa significhi il primo
byte (uno stato di visualizzazione? quale messaggio mostra il menu HOME?) è
**sconosciuto**: un rapporto preso a tempo esaurito, o pochi minuti prima,
dovrebbe dirlo.

## Orologi

Il timer di gioco conta per giorno, quindi gli orologi della console contano.

- Il servizio `time:s` fornisce l'orologio utente (quello che mostra il menu
  HOME), l'orologio di rete e l'orologio locale, in secondi POSIX UTC.
- 100 `IsStandardUserSystemClockAutomaticCorrectionEnabled`: quando è
  disattivata, l'orologio utente non segue l'orologio di rete. In quel caso
  PlayGuard rifiuta di scrivere un'ora misurata sull'orologio di rete, così resta
  l'impostazione propria del sistema. L'eccezione è una console a cui nessun
  server dell'ora risponde: *Imposta l'orologio di rete sull'orologio della
  console* (`time_clock_set_to_user`, deciso da
  `source/action/offline_clock_logic.cpp`) scrive l'orologio utente, letto nella
  stessa sessione, sull'orologio di rete, anche con la correzione disattivata.
  L'orologio utente è la fonte e non si sposta; attivare la correzione in seguito
  dovrebbe allora lasciarlo dov'è, essendo i due orologi uguali (dedotto dal
  salto qui sotto; non ancora provato su una console).
- 200 `IsStandardNetworkSystemClockAccuracySufficient`.
- Sulla console di prova l'orologio di rete era avanti di 1411 s (23,5 min)
  rispetto all'orologio utente, con la correzione automatica disattivata e
  precisione insufficiente (osservato, 22.0.0, 2026-10-09). Era l'orologio di
  rete a essere sbagliato: attivata la correzione automatica, l'orologio utente
  è saltato su di esso, e impostando l'orologio di rete da NTP
  (europe.pool.ntp.org, poi fr.pool.ntp.org) entrambi sono tornati indietro di
  1387 s, verificato rileggendoli. 200 ha poi letto `true`.
- Con la correzione automatica attiva, l'orologio utente segue subito un
  orologio di rete scritto da PlayGuard (stesso valore nel rapporto preso subito
  dopo).

## Leggere un rapporto di diagnostica

Il rapporto stampa ciò che ogni comando restituisce, grezzo. Tre abitudini lo
rendono leggibile:

- **Little-endian.** Ogni numero inviato dalla console è memorizzato con il byte
  meno significativo per primo. `78 00` è `0x0078` = 120;
  `00 C8 6E 7B 4C 01 00 00` è `0x0000014C7B6EC800`.
- **TimeSpan è in nanosecondi.** Dividi per 1 000 000 000:
  `0x0000014C7B6EC800` = 1 428 000 000 000 ns = 1428 s = 23 min 48 s.
- **`rc=0x00000000` è successo.** Qualsiasi altro valore è un codice di
  risultato Horizon; il valore che segue è allora privo di senso (il rapporto
  stampa `-`).

### Una voce dell'elenco di comunicazione libera (1044)

Il rapporto stampa una riga per voce: l'ID applicazione, poi gli otto byte
successivi così come restituiti (`0100C9A00ECE6000  01 00 00 00 00 00 00 00`).
Byte per byte:

```
00 60 CE 0E A0 C9 00 01   01   00 00 00 00 00 00 00
└──────── u64 LE ───────┘  │   └─────── zeri ──────┘
 application 0100C9A00ECE6000  sconosciuto, sempre 01
```

### Il blocco del timer, byte per byte

Il blocco del rapporto delle 20:10 (22.0.0, 2026-10-09), come lo stampa il
rapporto:

```
01 01 01 00 00 00 00 06 00 00 00 00 00 00 00 06
00 01 B4 00 00 00 00 06 00 01 00 00 00 00 00 06
00 01 00 00 00 00 00 06 00 01 00 00 00 00 00 06
00 01 00 00 00 00 00 06 00 01 78 00 00 00 00 06
00 01 B4 00
```

Diviso nei suoi campi anziché in righe da 16:

```
offset  bytes                     field
0x00    01 01 01 00               modi: enabled, FORCED_TERMINATION, EACH_DAY_OF_THE_WEEK
0x04    00 00 00 06 00 00 00 00   la regola giornaliera (non usata in questo modo)
0x0C    00 00 00 06 00 01 B4 00   domenica    limite attivo, 0x00B4 = 180 min
0x14    00 00 00 06 00 01 00 00   lunedì      limite attivo, 0 min: non si gioca
0x1C    00 00 00 06 00 01 00 00   martedì     limite attivo, 0 min
0x24    00 00 00 06 00 01 00 00   mercoledì   limite attivo, 0 min
0x2C    00 00 00 06 00 01 00 00   giovedì     limite attivo, 0 min
0x34    00 00 00 06 00 01 78 00   venerdì     limite attivo, 0x0078 = 120 min
0x3C    00 00 00 06 00 01 B4 00   sabato      limite attivo, 0x00B4 = 180 min
```

Un giorno, campo per campo (la domenica sopra):

```
00   00   00   06   00   01   B4 00
│    │    │    │    │    │    └───┴── limite, minuti, u16 LE: 0x00B4 = 180   verificato
│    │    │    │    │    └─────────── flag limite: 1 = il giorno ha limite   verificato
│    │    │    │    └──────────────── gioco di nuovo consentito, minuto: 00  verificato
│    │    │    └───────────────────── gioco di nuovo consentito, ora: 06     verificato
│    │    └────────────────────────── avviso di andare a letto, minuto       verificato
│    └─────────────────────────────── avviso di andare a letto, ora          verificato
└──────────────────────────────────── ora di andare a letto attiva           verificato
```

Il codice (`library/boreale-link/modules/playguard/core/pure.h`) legge lo stesso blocco come 34 u16 invece che
come byte. L'`header=0101 0001` del rapporto sono i primi due: byte `01 01`,
poi `01 00`. Poiché l'intestazione è di 12 byte, gli u16 di un giorno stanno a
cavallo dei suoi campi: `[+0]` di un giorno = `0x0600` sono i suoi byte +2 e +3
(minuto dell'avviso, ora di gioco di nuovo consentito), `[+1]` = `0x0100` i byte
+4 e +5 (minuto di gioco di nuovo consentito, flag limite), `[+2]` i suoi minuti.

I rapporti del mattino (senza PIN, senza limite) mostrano il blocco "tutto
spento":

```
0x00    00 00 00 00               intestazione: tutta a zero
0x04    00 00 00 06 00 00 00 00   resta solo lo 06
0x0C    00 00 00 00 00 00 00 00   domenica … sabato: tutto a zero
 …
```

### 1459, byte per byte

Dallo stesso rapporto delle 20:10:

```
0x00  02 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
      └ 02: oggi ha un limite (00 senza; altri valori sconosciuti)
0x10  00 C8 6E 7B 4C 01 00 00 00 00 00 00 00 00 00 00
      └──────── u64 LE ───────┘
       0x0000014C7B6EC800 ns = 1428 s, il valore restituito da 1454
```

## Ancora aperto

- 1406 `GetSettingsLastUpdated` fallisce con `0x0001188E`: perché?
- Una console in modalità `DAILY`, per confermare il byte `02` sull'hardware
  (viene dal sysmodule, non da un blocco visto da PlayGuard).
- Ore di andare a letto diverse da un giorno all'altro, impostate dall'app (la
  risposta della console è stata controllata solo per quella di oggi).
- Il primo byte di 1459; l'input di 1460 e cosa lo distingue da 1459 (23.0.0+).
- Quando il tempo trascorso si azzera da solo; per quanto resta fermo dopo che
  l'orologio è tornato indietro (finché l'orologio supera il vecchio orario?).
- Cosa ha cambiato il byte `07` dell'intestazione da `06` a `00`.
- Il byte `01` di ogni voce dell'elenco di comunicazione libera.
- Se il tempo trascorso conta durante lo sblocco temporaneo (l'app dice che
  *potrebbe* non contare). La pausa di PlayGuard mentre il genitore è al suo
  interno si basa sul fatto che non conti: confrontare 1454 prima e dopo qualche
  minuto di pausa.
- Se un gioco lasciato aperto nel menu HOME conta (i genitori riferiscono di sì;
  è coerente con "mentre un'applicazione è aperta") e la modalità riposo no: non
  misurato da PlayGuard.
- Se un PIN inserito dal menu HOME viene registrato da qualche parte che
  PlayGuard può leggere (l'app lo mostra dalla 2.5.0; vedi
  [companion-app.md](companion-app.md)).

## Come aggiungere una scoperta

1. Attiva gli strumenti per sviluppatori, prendi un rapporto di diagnostica,
   cambia una sola cosa, prendine un altro. Per il blocco del timer, salva prima
   il riferimento (Sviluppatore › Confronta blocco tempo di gioco): il rapporto
   successivo elenca ogni byte cambiato.
   Per ciò che cambia nel tempo (il tempo trascorso, 1459, un azzeramento a
   mezzanotte), attiva invece *Sviluppatore › Registra il tempo di gioco*: una
   riga CSV ogni 30 s in `logs/play_timer/log.csv` mentre PlayGuard è aperto (il
   suo stesso tempo conta, quindi il tempo scorre anche con il solo PlayGuard).
   Le due colonne esadecimali vengono scritte solo quando cambiano. L'ultima
   colonna, `event`, dice perché una riga è stata scritta fuori dal ritmo dei
   30 s: `recording started`, ogni modifica fatta da PlayGuard, nelle parole
   della sua cronologia delle modifiche (`limits per_day [120 …]
   -> [180 …]`, `clock`, `unlock` …), scritta subito dopo, e
   `play not counted for 1800 s` quando il tempo trascorso (1952) si è mosso
   almeno 60 s in meno dell'orologio utente rispetto alla riga precedente: la
   console in riposo, il gioco chiuso o il menu HOME nel frattempo, dato che
   PlayGuard stesso in quel momento non è in esecuzione. Le due letture che
   seguono il vuoto sono la prova. Un orologio spostato in avanti nelle
   Impostazioni di sistema si legge allo stesso modo. Per verificare che il
   riposo non conti: annota 1952, metti la console in riposo per qualche minuto,
   riapri PlayGuard e leggi la prima riga successiva. Non c'è una riga per
   l'azzeramento del giorno (1952 che scende). Ciò che viene fatto fuori da
   PlayGuard (Impostazioni di sistema, il PIN digitato nel menu HOME) non viene
   nominato: annotalo tu. Gli ultimi 48 KB vengono inviati con *Invia un
   rapporto online*. PlayGuard non gira in background: la registrazione si ferma
   mentre un gioco è aperto e mentre la console è in riposo.
2. Annota il firmware, la data ed esattamente cosa è cambiato tra i due.
3. Aggiungi qui il fatto con il suo stato e aggiorna il commento accanto al
   codice che lo usa.
