<!-- translated from docs/parental-controls.md, sha256 01167f7a9516 -->
# Hoe het ouderlijk toezicht van de Switch werkt

PlayGuard is ouderlijk toezicht voor een gemodde Nintendo Switch (Atmosphère), zonder telefoon en zonder Nintendo-account: een dagelijkse limiet op de speeltijd en een pincode, ingesteld op de console. Deze pagina is de technische naslag erachter.

Wat PlayGuard weet over de dienst voor ouderlijk toezicht van de console
(`pctl`), de speeltijdtimer en de klokken eromheen: wat de openbare bronnen
zeggen, en wat op hardware is gevonden tijdens het bouwen van PlayGuard. De
pagina is bedoeld om te groeien: elk diagnoserapport dat iets nieuws leert,
hoort hier terecht te komen.

Bij elk feit staat hoe zeker het is:

- **geverifieerd**: op een console gezien, met de firmware waarop het is gezien;
- **waargenomen**: gezien in diagnoserapporten, consistent, maar niet op elke manier geprobeerd;
- **afgeleid**: uit de indeling of uit andere feiten afgeleid, niet rechtstreeks getest;
- **onbekend**: nog open. Een diagnoserapport dat het beantwoordt, is welkom.

De code is de referentie voor de details: `library/boreale-link/modules/playguard/core/pctl_ops.c` (commandotabel,
sessiebeheer), `library/boreale-link/modules/playguard/core/pure.h` (het speeltijdblok),
`library/boreale-link/modules/playguard/core/time_ops.h` (klokken), `sysmodule/rescue/source/main.c` (herstel).
Openbare referentie: [switchbrew, Parental Control services](https://switchbrew.org/wiki/Parental_Control_services).

## De dienst en zijn sessie

- PlayGuard draait onder Atmosphère, waar `pctlInitialize` van libnx uitkomt op
  een geprivilegieerde sessie `pctl:a` / `pctl:s`. De geprivilegieerde commando's
  (instellingen, pincode, schrijven van de speeltijdtimer) werken alleen daar.
- `pctl:a` accepteert **één enkele sessie**. Die vasthouden terwijl het systeem
  hem wil (de pincodevraag van het HOME-menu, de applet `pctlauth`) maakte
  Atmosphère instabiel (geverifieerd, 22.5.0). PlayGuard opent daarom een
  sessie, doet één stuk werk en sluit hem, elke keer, ook bij fouten.
- De pincode-applet (`pctlauth`, om de pincode te registreren, wijzigen of
  vragen) opent zijn eigen geprivilegieerde sessie: die van PlayGuard moet eerst
  gesloten worden.
- Een misvormd verzoek laat de dienst de sessie verbreken (`0xF601`): het
  volgende commando heeft een nieuwe nodig (`pctl_ops_reinit`).

## Beperkingen

| Commando | Wat | Opmerkingen |
|---|---|---|
| 1031 `IsRestrictionEnabled` | ouderlijk toezicht aan | `false` zolang er geen pincode is ingesteld (waargenomen, 22.0.0) |
| 1032 / 1033 `Get/SetSafetyLevel` | 0 geen, 1 aangepast, 2 jong kind, 3 kind, 4 tiener | |
| 1034 `GetSafetyLevelSettings(level)` | wat een voorinstelling beperkt | 22.0.0: niveau 2 → leeftijd 7, sns 1, comm 1; niveau 3 → 12, 1, 1; niveau 4 → 16, 0, 0 (waargenomen) |
| 1035 / 1036 `GetCurrentSettings` / `SetCustomSafetyLevelSettings` | 3 bytes: leeftijdsgrens, berichten op sociale media beperkt, vrije communicatie beperkt | 1036 geldt alleen bij het aangepaste niveau |
| 1037 / 1038 `Get/SetDefaultRatingOrganization` | classificatie-instantie, < 13 | 6 is PEGI op een Europese console (waargenomen) |
| 1039 / 1044 applicatielijst voor vrije communicatie | aantal, dan items van 16 bytes | item: applicatie-ID (u64, LE), dan `01` en zeven nullen (waargenomen); de betekenis van de `01` is onbekend |
| 1062 / 1063 beperking van stereoscopisch zicht (3D) | bool | volgt de tijdelijke ontgrendeling: `false` terwijl ontgrendeld, `true` weer vergrendeld (waargenomen, 22.0.0) |
| 1903 / 1904 lijst van vrijgestelde applicaties (debug) | aantal, dan items | tot nu toe altijd leeg |
| 1406 `GetSettingsLastUpdated` | POSIX-tijd | **mislukt altijd met `0x0001188E`** op de testconsole (waargenomen, 22.0.0 en 23.0.1); de oorzaak is onbekend |
| 1403 `IsPairingActive` | smartphone-app gekoppeld | |
| 1043 `DeleteSettings` | wist de pincode en elke beperking | **kan niet ongedaan worden gemaakt** |
| 1941 `DeletePairing` | ontkoppelt de smartphone-app | |
| 1601 / 1602 / 1603 | | geven op een gewone console `0x00010A8E` terug: niet bruikbaar (de sysmodule 22.5.0 geeft die code wanneer de sessie een rechtenbit mist, via reverse engineering door [NX-Pctl-Manager](https://github.com/tailiang2008/NX-Pctl-Manager/blob/main/docs/pctl-reverse-engineering.md)) |

## Pincode en tijdelijke ontgrendeling

- 1206 `GetPinCodeLength`: 0 betekent geen pincode.
- 1208 `GetPinCode`: de pincode komt terug in een **HIPC-pointerbuffer**
  (`SfBufferAttr_HipcPointer`), met NUL afgesloten. PlayGuard logt of meldt de
  inhoud nooit.
- 1201 `UnlockRestrictionTemporarily` (geverifieerd, 22.1.0), twee valkuilen:
  - de buffer moet een HIPC-pointerbuffer zijn; een map-alias-buffer, of geen
    buffer, laat de dienst de sessie verbreken (`0xF601`);
  - de pincode moet met NUL afgesloten worden meegegeven (`length + 1` bytes);
    alleen de cijfers worden geweigerd met `0xF80E`.
  - Uit de sysmodule 22.5.0, via reverse engineering door
    [NX-Pctl-Manager](https://github.com/tailiang2008/NX-Pctl-Manager/blob/main/docs/pctl-reverse-engineering.md):
    de pincodecontrole antwoordt `0x0000F08E` (2142-0120) bij een verkeerde
    pincode of een die niet 4 tot 8 cijfers heeft, en `0x0001088E` (2142-0132)
    als er geen pincode geregistreerd is. PlayGuard benoemt beide, nog niet op
    een console gecontroleerd.
- 1006 `IsRestrictionTemporaryUnlocked` bevestigt de ontgrendeling. 1201 kan
  slagen terwijl 1006 nog `false` geeft: PlayGuard controleert dat, en
  vergrendelt weer met 1007 `RevertRestrictionTemporaryUnlocked` als het dat
  niet kan vaststellen.
- Terwijl tijdelijk ontgrendeld geeft 1453 `IsPlayTimerEnabled` `false`
  (waargenomen, 22.0.0).
- Een herstart van de console beëindigt een tijdelijke ontgrendeling: de console
  komt vergrendeld terug, met of zonder PlayGuard (waargenomen, 23.0.1).
- De pincode registreren of wijzigen gaat via de applet `pctlauth`; het
  rechtstreekse commando `SetPinCode` wordt geweigerd.
- De herstel-sysmodule gebruikt bij het opstarten dezelfde reeks 1208 → 1201,
  zonder applet en zonder scherm, zodat hij ook werkt terwijl de speeltijdtimer
  elk programma blokkeert.

## De speeltijdtimer

### Commando's

| Commando | Wat | Opmerkingen |
|---|---|---|
| 1453 `IsPlayTimerEnabled` | timer aan | `true` zelfs met een blok met alleen nullen en geen pincode; `false` terwijl tijdelijk ontgrendeld (waargenomen, 22.0.0) |
| 1455 `IsRestrictedByPlayTimer` | de timer blokkeert nu het spelen | blijft `false` voorbij de limiet zolang de console alleen waarschuwt (`ALARM`); `true` daarna bij onderbreken, ook terwijl tijdelijk ontgrendeld (waargenomen, 2026-10-14) |
| 1454 `GetPlayTimerRemainingTime` | TimeSpan, **nanoseconden**, met teken | de limiet van vandaag min de gespeelde tijd; 0 als vandaag geen limiet heeft; **onder 0** zodra er meer is gespeeld dan de limiet (console waarschuwt alleen, of ouderlijk toezicht ontgrendeld): min de tijd erover, 1454 + 1952 blijft de limiet (waargenomen, 22.0.0, 2026-10-14: -224 s en 224 s op een dag van 0 minuten) |
| 1952 `GetPlayTimerSpentTimeForTest` | TimeSpan, nanoseconden | vandaag gespeelde tijd, zie hieronder |
| 1459 `GetPlayTimerRemainingTimeDisplayInfo` [20.0.0+] | 0x20 bytes | indeling deels bekend, zie hieronder |
| 1458 / 1953 alarm uitgeschakeld (lezen / instellen voor debug) | bool | zolang ingesteld, verschijnt het alarm "Tijd is om" niet |
| 1451 / 1452 `Start/StopPlayTimer` | | |
| 1954 `IsBedtimeAlarmEnabled` [18.0.0+] | bool | de bedtijd van vandaag |
| 1956 / 1957 bedtijdalarm uur / minuut [18.0.0+] | elk u8 | |
| 1958 / 1959 bedtijd "weer toegestaan" uur / minuut [20.0.0+] | elk u8 | |
| 1960 `GetExtraPlayingTimeForDebug` [20.0.0+] | | tot nu toe altijd 0 |
| 145601 `GetPlayTimerSettings` | 0x44 bytes [grootte vanaf 21.0.0] | het blok hieronder |
| 195101 `SetPlayTimerSettingsForDebug` | 0x44 bytes | schrijft het blok |
| 1460 `GetWatcherStatusDisplayInfo` [23.0.0+] | 1 byte in, 0x18 bytes uit | met 0: de eerste 0x18 bytes van 1459 (waargenomen, 23.0.1); de rest van de indeling en de invoer zijn onbekend |

**Roep nooit 1456 of 1951 aan**: dat zijn de "oude" varianten van 18.0.0–20.5.0
en ze sluiten de sessie op 21.0.0+.

### Veilig schrijven

Instellingen schrijven terwijl de timer aftelt, maakt Atmosphère instabiel.
Elke schrijfactie van PlayGuard voor de speeltijdtimer leest in zijn eigen
sessie vlak voor het schrijven 1453 / 1455 / 1006 opnieuw, en weigert zolang de
timer aan staat of blokkeert en niet tijdelijk ontgrendeld is.

Zonder geregistreerde pincode schrijft 195101 niets en antwoordt toch OK (de
sysmodule 22.5.0, via reverse engineering door
[NX-Pctl-Manager](https://github.com/tailiang2008/NX-Pctl-Manager/blob/main/docs/pctl-reverse-engineering.md)):
de schrijfacties voor limiet, bedtijd en "als de tijd om is" lezen eerst 1206
en weigeren met "geen pincode" (een 1206 die niet gelezen kan worden, laat de
schrijfactie doorgaan; het teruglezen vangt een overgeslagen schrijfactie
alsnog). Dezelfde sysmodule antwoordt `0x00010E8E` (2142-0135) zolang zijn
instellingenbeheerder nog niet is ingericht.

### Het instellingenblok (145601 / 195101)

0x44 bytes: vier modusbytes, de dagelijkse regel en zeven dagen van 8 bytes,
zondag tot zaterdag.

```
offset  size  field
0x00     4    modi
0x04     8    dagelijkse regel (timerMode DAILY)
0x0C     8    zondag
0x14     8    maandag
 ...
0x3C     8    zaterdag
```

De header, uit de `pctl`-sysmodule 22.5.0 via reverse engineering door
[NX-Pctl-Manager](https://github.com/tailiang2008/NX-Pctl-Manager/blob/main/docs/pctl-reverse-engineering.md)
(de veldentabel van zijn eigen instellingenbestand, `enabled`, `mode`,
`weekUsed`, dan de regels, en de namen van de serialisatie voor de
serversynchronisatie voor bytes 1 en 2). Hij komt overeen met elk blok dat
PlayGuard heeft gezien (`01 01 01 00`); byte `01` op `0` (`ALARM`) is op een
console geverifieerd (2026-10-14), `DAILY` nog niet:

| Byte | Waargenomen | Betekenis |
|---|---|---|
| `00` | `01` | `enabled`: pctl wist hem bij een 195101-schrijfactie en zet hem pas weer als de netwerkklok de tijd geeft |
| `01` | `01` | `restrictionMode`: `0` `ALARM` (alleen een waarschuwing), `1` `FORCED_TERMINATION` (de software wordt onderbroken) |
| `02` | `01` | `timerMode`: `0` `DAILY` (de dagelijkse regel, elke dag), `1` `EACH_DAY_OF_THE_WEEK` (de zeven dagen) |
| `03` | `00` | gereserveerd |
| `04..0B` | `00 00 00 06 00 00 00 00` | de dagelijkse regel, in het formaat van een dag. De `06` ervan (byte `07`) blijft in het "uit"-blok, maar is ook in `00` zien veranderen terwijl de limieten bleven (waargenomen, 22.0.0, tussen 20:10 en 20:44 op 2026-10-09; wat hem veranderde is niet bekend) |

Wat PlayGuard ermee doet (`library/boreale-link/modules/playguard/core/pure.c`): in de modus `DAILY` zijn de
getoonde limieten en bedtijden die van de dagelijkse regel, voor elke dag (de
zeven dagen worden door de console genegeerd). Een schrijfactie die zo'n blok
wijzigt, zet het eerst op `EACH_DAY_OF_THE_WEEK`, waarbij elke dag de dagelijkse
regel krijgt (dagen met alleen nullen als er niets aan staat), zodat de console
hetzelfde doet als voorheen, op de wijziging na; terugschrijven wat gelezen is,
laat het zoals het is. `restrictionMode` blijft bij die schrijfacties zoals
gelezen; *Speeltijdtimer › Als de tijd om is* toont en wijzigt hem, alleen byte
`01`, zodra er een limiet of een bedtijd is ingesteld (het "uit"-blok bestaat
uit alleen nullen, en de volgende limiet geeft het de waargenomen
`01 01 01 00`). De schrijfactie wordt teruggelezen, en het blok wordt
teruggezet als de console het niet behoudt.

De byte-voor-byte-lezing van een echt blok staat onder
[Een diagnoserapport lezen](#een-diagnoserapport-lezen).

Eén dag (8 bytes):

| Byte | Veld | Status |
|---|---|---|
| +0 | bedtijd aan | **geverifieerd, 22.0.0** |
| +1, +2 | bedtijdalarm uur, minuut | **geverifieerd, 22.0.0** |
| +3, +4 | spelen weer toegestaan, uur, minuut (standaard 06:00) | **geverifieerd, 22.0.0** |
| +5 | vlag "deze dag heeft een limiet" | geverifieerd |
| +6, +7 | de limiet van die dag in minuten, u16 LE | **geverifieerd, 22.0.0** |

- Een dag zonder limiet: vlag 0, minuten 0. Een dag met de vlag aan en 0
  minuten is een echte **limiet van 0 minuten**: die dag niet spelen. PlayGuard
  schrijft die voor een dag die op 0 is gezet.
- Alles nul behalve byte `07` van de header (`06`): geen limiet en geen bedtijd.
  PlayGuard schrijft alleen nullen voor "op geen enkele dag een limiet", het
  enige "uit"-blok dat werkend is gezien. 1453 geeft met dat blok nog steeds
  `true` (waargenomen, 22.0.0).
- De bedtijdbytes komen overeen met de dagelijkse instellingen van de
  smartphone-app (`timeToPlayInOneDay`, `bedtime.enabled`, `endingTime`,
  `startingTime`). Geverifieerd op 22.0.0 (2026-10-14): met 22:30, spelen weer
  toegestaan om 09:00, ingesteld door PlayGuard, leest elke dag
  `01 16 1E 09 00` (aan, 22, 30, 9, 0) en melden 1954 / 1956 / 1957 / 1958 /
  1959 aan, 22:30 en 09:00. Een bedtijdschrijfactie wordt nog steeds
  gecontroleerd tegen 1954 / 1956 / 1957 en ongedaan gemaakt als de console het
  er niet mee eens is.

Wat PlayGuard als deze indeling accepteert (`pt_plausible`, `library/boreale-link/modules/playguard/core/pure.c`):
in elke dag en in de dagelijkse regel `04..0B` de schakelaars voor bedtijd en
limiet `0` of `1`, uren onder 24, minuten onder 60, de limiet 0 tot 1440
minuten (of `FFFF`). De vier modusbytes worden niet gecontroleerd, daar komt
dus elke waarde door (een modus ongelijk aan nul wordt als `1` gelezen). Alleen
wat de indeling niet kan bevatten, wordt geweigerd, zodat een nog niet geziene
instelling van de smartphone-app PlayGuard niet blokkeert. Een blok dat
afvalt (een firmware die de indeling heeft veranderd, of onzin), wordt niet
getoond, en elke schrijfactie van de speeltijdtimer weigert het zonder te
schrijven (*de speeltijdinstellingen van de console hebben een formaat dat
PlayGuard niet begrijpt*); het diagnoserapport bevat het toch, byte voor byte.

Hoe het minutenveld is bevestigd (22.0.0, 2026-10-09): het blok is als
referentie opgeslagen (Ontwikkelaar › Speeltijdblok vergelijken), zondag en
zaterdag zijn in PlayGuard van 120 naar 180 minuten gewijzigd, en daarna is het
blok opnieuw gelezen. Slechts twee bytes veranderden: `0x12` en `0x42`, beide
`78` → `B4`. De header, de vlaggen en de bedtijdbytes bleven zoals ze waren.

### De header is de modi plus een "daily"-regel

Dit was een hypothese, nu bevestigd door de sysmodule (hierboven). De API van de
smartphone-app, zoals nagebouwd door opensourceclients
([pynintendoparental](https://github.com/pantherale0/pynintendoparental),
gebruikt door Home Assistant, en
[switch-parental-controls](https://github.com/udondan/switch-parental-controls)),
beschrijft de speeltijdtimer met:

- `restrictionMode`: `ALARM` (alleen een alarm) of `FORCED_TERMINATION` (de
  software wordt onderbroken);
- `timerMode`: `DAILY` (één regel voor elke dag) of `EACH_DAY_OF_THE_WEEK`;
- `dailyRegulations`: die ene regel, en `eachDayOfTheWeekRegulations`: zeven,
  elk met een limiet en een bedtijd.

Dat zijn precies acht regels en een paar modi, en het blok bevat:

- 12 headerbytes = **4 modusbytes + één regel van 8 bytes**;
- bytes `04..0B` volgen het dagformaat tot op de byte, tot en met de `06` van de
  standaardtijd 06:00 "weer toegestaan" op hun +3, wat geen ander headerveld
  zou verklaren;
- die `06` blijft als al het andere is gewist, als een standaardwaarde. Hij is
  ook in `00` zien veranderen terwijl elke limiet bleef: een waarde die kan
  veranderen, zoals een uur "weer toegestaan" van een regel die niemand
  gebruikt.

Het vermoeden was dus: bytes `00..03` bevatten de modi en bytes `04..0B` de
`DAILY`-regel. De sysmodule plaatst ze: byte `01` is `restrictionMode`, byte
`02` `timerMode`.

Nog te controleren op een console (met het blok eerst opgeslagen en daarna
teruggezet): zet een limiet in de regel `04..0B`, zet byte `02` op 0 en lees dan
1454 / 1459: de resterende tijd zou de dagelijkse regel moeten volgen. Voor
`restrictionMode`: laat de tijd één keer aflopen met elke waarde van byte `01`
en noteer of de software wordt onderbroken.

### Gespeelde tijd en resterende tijd

Waargenomen op 22.0.0, 2026-10-09 (een vrijdag, limiet 120 minuten):

- 1454 + 1952 = de limiet van vandaag, elke keer: 1645 + 5555, 1560 + 5640 en
  1428 + 5772 seconden, allemaal 7200 s = 120 min.
- Limieten van andere dagen wijzigen laat de resterende tijd van vandaag
  ongemoeid.
- 1952 loopt in echte tijd zolang er een applicatie draait, **PlayGuard
  inbegrepen**: +85 s tussen twee rapporten met 85 s ertussen, +132 s voor
  132 s.
- Het telt ook zonder limiet en zonder pincode (+370 s in 370 s, elke dag
  leeg).
- Het groeide over twee uur maar met 354 s, waarvan een deel tijdelijk
  ontgrendeld: tijd buiten applicaties, of terwijl ontgrendeld, lijkt niet te
  tellen (afgeleid; niet apart gemeten).

**De klok wijzigen zet de gespeelde tijd terug op nul** (waargenomen, 22.0.0,
2026-10-09, de rapporten van de avond):

| Wanneer (gebruikersklok, lokaal) | Wat er gebeurde | 1952 gespeeld | 1454 over |
|---|---|---|---|
| 20:10 | | 5772 s | 1428 s |
| ertussen | automatische correctie aangezet: de gebruikersklok springt 1411 s **vooruit**, naar de netwerkklok | | |
| 21:08 | | **54 s** | 7146 s |
| 21:08 → 20:45 | PlayGuard stelt de netwerkklok in via NTP: de gebruikersklok volgt, 1387 s **terug** | | |
| 20:45:14 | | **0 s** | 7200 s |
| 20:45:27 | | 0 s | 7200 s |
| 20:46:22 | PlayGuard de hele tijd open | **0 s** | 7200 s |

- Na de sprong vooruit begon de dag opnieuw: 54 s geteld sindsdien, terwijl de
  rapporten meer dan 1900 s uit elkaar lagen. Of de sprong zelf of iets anders
  ertussen hem op nul zette, is afgeleid, niet zeker.
- De sprong terug zette hem meteen op nul, en de tijd **werd daarna niet meer
  geteld** (55 s met PlayGuard open, nog steeds 0). Waarschijnlijke verklaring,
  nog te bevestigen: de console telt vanaf een referentietijd die nu in de
  toekomst ligt (21:08) en wacht tot de klok die passeert.
- Beide zetten de resterende tijd terug op de volle limiet: de klok wijzigen is
  een manier om de speeltijdtimer te omzeilen, en PlayGuards eigen
  *Speeltijdtimer › Netwerkklok* doet dat.

Wanneer de gespeelde tijd vanzelf op nul gaat (middernacht lokale tijd, of het
tijdstip "weer toegestaan"), is nog niet bevestigd.

Wat PlayGuard hiermee doet:

- **Toestand van de timer** (`source/action/timer_health_logic.cpp`): omdat zijn
  eigen tijd telt terwijl het als applicatie draait, moet de resterende tijd
  dalen zolang het op het scherm staat. Met de timer aan, een limiet boven 0
  vandaag, niet bereikt, niet tijdelijk ontgrendeld en PlayGuard niet vanuit
  het album geopend, leidt een resterende tijd die in ongeveer 90 s op het
  scherm niet met 5 s is veranderd ertoe dat *Vandaag* en de Speeltijdtimer
  zeggen dat de console niet telt. De waarschijnlijke oorzaken die het noemt,
  komen van hierboven (een teruggezette klok) en van gebruikers van andere
  hulpmiddelen ([NX-Pctl-Manager #2](https://github.com/tailiang2008/NX-Pctl-Manager/issues/2),
  een nooit ingestelde netwerkklok; #3 en #7, een net geschreven limiet). Nog
  niet op een console gezien: afgeleid uit de tabel hierboven.
- **Wijzigingen buiten PlayGuard** ([config.md](../config.md#watchjson)): de
  gespeelde tijd, genomen als de limiet van vandaag min de resterende tijd
  (samen vormen ze de limiet), die op dezelfde dag daalt; de gebruikersklok die
  verschuift ten opzichte van de monotone klok; limieten die afwijken van wat
  PlayGuard het laatst zag.

### Als de tijd om is

**Een door PlayGuard geschreven limiet wordt door de console gehandhaafd**
(geverifieerd, 22.0.0, 2026-10-09): zodra de tijd van vandaag op was, toonde het
systeem zijn schermvullende bericht "tijdslimiet bereikt, vandaag niet meer
spelen" (in het Frans: *Vous avez atteint la limite de temps de jeu et ne pouvez
plus jouer aujourd'hui*), met slechts twee keuzes: *Slaapstand* en *Ouderlijk
toezicht uitschakelen* (de tweede vraagt om de pincode).

- Geen keuze "doorgaan": het onderbreekgedrag (`FORCED_TERMINATION`), wat byte
  `01` van dat blok (`01`) zegt.
- PlayGuard zegt dus op basis van die byte wat de console bij de limiet doet:
  altijd "Tijd is om", daarna wordt de game onderbroken, of alleen een
  waarschuwing zodra "alleen alarm" is ingesteld (in de telefoonapp, of *Als de
  tijd om is*; een limiet onder de al gespeelde tijd waarschuwt dan niet voor
  onderbreking). `ALARM` geverifieerd op een console (2026-10-14): bij de limiet
  waarschuwde de console en ging de game door; 1455 bleef `false` en 1454 zakte
  onder 0, met de tijd boven de limiet, die *Vandaag* en het tabblad
  Speeltijdtimer tonen. Onderbreken kan niet-opgeslagen voortgang kosten
  (Nintendo: [instellingen voor de tijdslimiet](https://www.nintendo.com/sg/parents/switch/time/settings.html)),
  dus de bevestigingen zeggen dat, en *Vandaag niet meer spelen* kan 5 minuten
  wachten.
- De pincodevraag achter *Ouderlijk toezicht uitschakelen* is die van het
  systeem: een kind dat de pincode kent, komt daar voorbij de limiet.

### 1459 `GetPlayTimerRemainingTimeDisplayInfo`

0x20 bytes. Waargenomen op 22.0.0:

| Offset | Grootte | Waarde |
|---|---|---|
| 0x00 | 1 | `02` als vandaag een limiet heeft, `00` zonder |
| 0x01..0x0F | | nullen |
| 0x10 | 8 | de resterende tijd in nanoseconden, dezelfde waarde als 1454 |
| 0x18..0x1F | | nullen |

Zonder enige limiet zijn alle 0x20 bytes nul. Wat de eerste byte betekent (een
weergavestatus? welk bericht het HOME-menu toont?) is **onbekend**: een rapport
met de tijd op, of een paar minuten ervoor, zou het moeten uitwijzen.

## Klokken

De speeltijdtimer telt per dag, dus de klokken van de console doen ertoe.

- De dienst `time:s` geeft de gebruikersklok (wat het HOME-menu toont), de
  netwerkklok en de lokale klok, in UTC-POSIX-seconden.
- 100 `IsStandardUserSystemClockAutomaticCorrectionEnabled`: staat die uit, dan
  volgt de gebruikersklok de netwerkklok niet. PlayGuard weigert dan een gemeten
  tijd naar de netwerkklok te schrijven, zodat de instelling van het systeem de
  baas blijft. De uitzondering is een console die door geen enkele tijdserver
  wordt beantwoord: *Netwerkklok instellen op de consoleklok…*
  (`time_clock_set_to_user`, bepaald door
  `source/action/offline_clock_logic.cpp`) schrijft de gebruikersklok, in
  dezelfde sessie gelezen, naar de netwerkklok, ook met de correctie uit. De
  gebruikersklok is de bron en verschuift niet; de correctie daarna aanzetten
  zou hem op zijn plaats moeten laten, omdat beide klokken gelijk zijn
  (afgeleid uit de sprong hieronder; nog niet op een console geprobeerd).
- 200 `IsStandardNetworkSystemClockAccuracySufficient`.
- Op de testconsole liep de netwerkklok 1411 s (23,5 min) voor op de
  gebruikersklok, met automatische correctie uit en onvoldoende nauwkeurigheid
  (waargenomen, 22.0.0, 2026-10-09). De netwerkklok was de verkeerde: zodra de
  automatische correctie aan stond, sprong de gebruikersklok ernaartoe, en de
  netwerkklok instellen via NTP (europe.pool.ntp.org, daarna fr.pool.ntp.org)
  zette beide 1387 s terug, geverifieerd door terug te lezen. 200 gaf daarna
  `true`.
- Met automatische correctie aan volgt de gebruikersklok meteen een door
  PlayGuard geschreven netwerkklok (dezelfde waarde in het rapport dat vlak
  daarna is gemaakt).

## Een diagnoserapport lezen

Het rapport drukt ruw af wat elk commando teruggeeft. Drie gewoonten maken het
leesbaar:

- **Little-endian.** Elk getal dat de console stuurt, is opgeslagen met de
  laagste byte eerst. `78 00` is `0x0078` = 120; `00 C8 6E 7B 4C 01 00 00` is
  `0x0000014C7B6EC800`.
- **TimeSpan is in nanoseconden.** Deel door 1 000 000 000:
  `0x0000014C7B6EC800` = 1 428 000 000 000 ns = 1428 s = 23 min 48 s.
- **`rc=0x00000000` is geslaagd.** Al het andere is een
  Horizon-resultaatcode; de waarde erna is dan betekenisloos (het rapport drukt
  `-` af).

### Een item van de lijst voor vrije communicatie (1044)

Het rapport drukt één regel per item af: de applicatie-ID, dan de acht bytes
erna zoals teruggegeven (`0100C9A00ECE6000  01 00 00 00 00 00 00 00`). Byte voor
byte:

```
00 60 CE 0E A0 C9 00 01   01   00 00 00 00 00 00 00
└──────── u64 LE ───────┘  │   └────── nullen ─────┘
 applicatie 0100C9A00ECE6000   onbekend, altijd 01
```

### Het speeltijdblok, byte voor byte

Het blok van het rapport van 20:10 (22.0.0, 2026-10-09), zoals het rapport het
afdrukt:

```
01 01 01 00 00 00 00 06 00 00 00 00 00 00 00 06
00 01 B4 00 00 00 00 06 00 01 00 00 00 00 00 06
00 01 00 00 00 00 00 06 00 01 00 00 00 00 00 06
00 01 00 00 00 00 00 06 00 01 78 00 00 00 00 06
00 01 B4 00
```

Opgedeeld in zijn velden in plaats van rijen van 16:

```
offset  bytes                     field
0x00    01 01 01 00               modi: enabled, FORCED_TERMINATION, EACH_DAY_OF_THE_WEEK
0x04    00 00 00 06 00 00 00 00   de dagelijkse regel (ongebruikt in deze modus)
0x0C    00 00 00 06 00 01 B4 00   zondag     limiet aan, 0x00B4 = 180 min
0x14    00 00 00 06 00 01 00 00   maandag    limiet aan, 0 min: niet spelen
0x1C    00 00 00 06 00 01 00 00   dinsdag    limiet aan, 0 min
0x24    00 00 00 06 00 01 00 00   woensdag   limiet aan, 0 min
0x2C    00 00 00 06 00 01 00 00   donderdag  limiet aan, 0 min
0x34    00 00 00 06 00 01 78 00   vrijdag    limiet aan, 0x0078 = 120 min
0x3C    00 00 00 06 00 01 B4 00   zaterdag   limiet aan, 0x00B4 = 180 min
```

Eén dag, veld voor veld (zondag hierboven):

```
00   00   00   06   00   01   B4 00
│    │    │    │    │    │    └───┴── limiet, minuten, u16 LE: 0x00B4 = 180   geverifieerd
│    │    │    │    │    └─────────── limietvlag: 1 = deze dag heeft limiet   geverifieerd
│    │    │    │    └──────────────── spelen weer toegestaan, minuut: 00      geverifieerd
│    │    │    └───────────────────── spelen weer toegestaan, uur: 06         geverifieerd
│    │    └────────────────────────── bedtijdalarm, minuut                    geverifieerd
│    └─────────────────────────────── bedtijdalarm, uur                       geverifieerd
└──────────────────────────────────── bedtijd aan                             geverifieerd
```

De code (`library/boreale-link/modules/playguard/core/pure.h`) leest hetzelfde blok als 34 u16 in plaats van
bytes. De `header=0101 0001` van het rapport zijn de eerste twee: bytes `01 01`,
dan `01 00`. Omdat de header 12 bytes is, liggen de u16 van een dag schrijlings
over zijn velden: `[+0]` = `0x0600` van een dag zijn zijn bytes +2 en +3
(alarmminuut, uur "weer toegestaan"), `[+1]` = `0x0100` zijn bytes +4 en +5
(minuut "weer toegestaan", limietvlag), `[+2]` zijn minuten.

De ochtendrapporten (geen pincode, geen limiet) tonen het blok "alles uit":

```
0x00    00 00 00 00               header: alles nul
0x04    00 00 00 06 00 00 00 00   alleen de 06 is over
0x0C    00 00 00 00 00 00 00 00   zondag … zaterdag: alles nul
 …
```

### 1459, byte voor byte

Uit hetzelfde rapport van 20:10:

```
0x00  02 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
      └ 02: vandaag heeft een limiet (00 zonder; andere waarden onbekend)
0x10  00 C8 6E 7B 4C 01 00 00 00 00 00 00 00 00 00 00
      └──────── u64 LE ───────┘
       0x0000014C7B6EC800 ns = 1428 s, de waarde die 1454 teruggaf
```

## Nog open

- 1406 `GetSettingsLastUpdated` mislukt met `0x0001188E`: waarom?
- Een console in de modus `DAILY`, om byte `02` op hardware te bevestigen (die
  komt uit de sysmodule, niet uit een blok dat PlayGuard heeft gezien).
- Bedtijden die van dag tot dag verschillen, ingesteld vanuit de smartphone-app
  (het antwoord van de console is alleen voor die van vandaag gecontroleerd).
- De eerste byte van 1459; de invoer van 1460 en wat verschilt van 1459
  (23.0.0+).
- Wanneer de gespeelde tijd vanzelf op nul gaat; hoe lang hij bevroren blijft
  nadat de klok is teruggezet (tot de klok de oude tijd passeert?).
- Wat byte `07` van de header van `06` naar `00` heeft gebracht.
- De byte `01` van elk item in de lijst voor vrije communicatie.
- Of de gespeelde tijd telt terwijl tijdelijk ontgrendeld (de app zegt dat het
  *mogelijk* niet zo is). PlayGuards pauze terwijl de ouder erin zit, rekent
  erop dat niet wordt geteld: vergelijk 1454 voor en na een paar minuten
  pauze.
- Of een game die open blijft in het HOME-menu telt (ouders melden van wel; het
  past bij "zolang er een applicatie open is") en de slaapstand niet: niet
  gemeten door PlayGuard.
- Of een vanuit het HOME-menu ingevoerde pincode ergens wordt vastgelegd waar
  PlayGuard kan lezen (de smartphone-app toont dit sinds 2.5.0; zie
  [companion-app.md](companion-app.md)).

## Hoe je een bevinding toevoegt

1. Zet de ontwikkelaarstools aan, maak een diagnoserapport, verander één ding,
   maak er nog een. Bij het speeltijdblok sla je eerst de referentie op
   (Ontwikkelaar › Speeltijdblok vergelijken): het volgende rapport somt elke
   veranderde byte op.
   Voor wat in de loop van de tijd verandert (de gespeelde tijd, 1459, een
   reset om middernacht) zet je in plaats daarvan *Ontwikkelaar ›
   Speeltijdtimer vastleggen* aan: elke 30 s één CSV-regel in
   `logs/play_timer/log.csv` zolang PlayGuard open is (zijn eigen tijd telt,
   dus de tijd loopt ook met alleen PlayGuard af). De twee hexkolommen worden
   alleen geschreven als ze veranderen. De laatste kolom, `event`, zegt waarom
   een regel buiten de tik van 30 s is geschreven: `recording started`, elke
   wijziging die PlayGuard doet, verwoord zoals in zijn wijzigingsgeschiedenis
   (`limits per_day [120 …] -> [180 …]`, `clock`, `unlock` …), vlak erna
   geschreven, en `play not counted for 1800 s` wanneer de gespeelde tijd (1952)
   sinds de vorige regel minstens 60 s minder is verschoven dan de
   gebruikersklok: de console in slaapstand, de game gesloten of het HOME-menu
   ertussen, omdat PlayGuard zelf dan niet draait. De twee metingen die op het
   gat volgen, zijn het bewijs. Een klok die in de Systeeminstellingen vooruit
   is gezet, leest hetzelfde. Om te testen dat de slaapstand niet telt: noteer
   1952, zet de console een paar minuten in de slaapstand, open PlayGuard weer
   en lees de eerste regel erna. Voor de reset van de dag (1952 gaat omlaag) is
   er geen regel. Wat buiten PlayGuard gebeurt (Systeeminstellingen, de in het
   HOME-menu getypte pincode), wordt niet benoemd: noteer het. De laatste 48 KB
   gaan mee met *Rapport online versturen*. PlayGuard draait niet op de
   achtergrond: het vastleggen stopt terwijl een game open is, en terwijl de
   console in slaapstand staat.
2. Noteer de firmware, de datum en precies wat er tussen de twee is veranderd.
3. Voeg het feit hier toe met zijn status, en werk het commentaar bij naast de
   code die het gebruikt.
