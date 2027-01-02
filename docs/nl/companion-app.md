<!-- translated from docs/companion-app.md, sha256 f60e26483fb5 -->
# PlayGuard en de smartphone-app

PlayGuard brengt deze instellingen naar een gemodde Nintendo Switch (Atmosphère), zonder telefoon en zonder Nintendo-account: een dagelijkse limiet op de speeltijd en een pincode, ingesteld op de console. Kom je van de app van Nintendo? Begin met [de korte gids](nintendo-app.md).

PlayGuard brengt de instellingen van de smartphone-app van Nintendo,
**Nintendo Switch Parental Controls**
([App Store](https://apps.apple.com/app/id1190074407),
[Google Play](https://play.google.com/store/apps/details?id=com.nintendo.znma)),
naar de console zelf. Een console met Atmosphère wordt meestal weggehouden van
de servers van Nintendo, dus de smartphone-app kan hem niet meer bereiken: elke
instelling die de app biedt, moet offline vanuit PlayGuard bereikbaar zijn.

Deze pagina somt op wat de smartphone-app doet (versie 2.6.0, september 2026,
volgens de winkelpagina en de release-opmerkingen), wat PlayGuard al afdekt en
wat nog ontbreekt. Het is de takenlijst voor gelijkwaardigheid: wordt een gat
gedicht, verplaats het dan naar de eerste tabel.

Hoe de instellingen op de console worden opgeslagen, staat in
[parental-controls.md](parental-controls.md).

## Al afgedekt

| Smartphone-app | PlayGuard | Opmerkingen |
|---|---|---|
| Dagelijkse limiet, elke dag dezelfde of één per dag | *Speeltijdtimer* | Plus opgeslagen profielen, en de weekgrafiek als editor |
| "De speeltijd van vandaag verlengen" (+5 min … +1 u, +1 u toegevoegd in 2.4.0); de wijzigingen van vandaag ongedaan maken | *Extra tijd vandaag*, *Vandaag niet meer spelen*; de gewone limiet komt de volgende dag terug | Hoeveelheden in *Speeltijdtimer › Extra tijd*, waaronder +5/+10/+15 |
| Alleen een alarm, of de software onderbreken als de tijd om is | *Speeltijdtimer › Als de tijd om is* | Getoond zodra er een limiet of een bedtijd is ingesteld (zie gat 1) |
| Bedtijdalarm en het tijdstip waarop weer gespeeld mag worden (2.1.0) | *Speeltijdtimer › Bedtijdalarm* | Elke dag, of per dag van de week; het tijdstip waarop weer gespeeld mag worden is voor elke dag hetzelfde (zie gat 2) |
| Beperkingsniveau, leeftijdsclassificatie, classificatie-instantie, berichten op sociale media, communicatie met andere spelers, VR-modus (1.10.0) | *Beperkingen* | |
| Speelgeschiedenis per game | *Activiteit* | Plus per account, totalen aller tijden en export (CSV, JSON, XLSX, PDF) |
| Pincode voor ouderlijk toezicht | *Beveiliging* | Plus de pincode tonen (na bevestiging) en een pincode om PlayGuard zelf te openen; voor een vergeten pincode de herstel-sysmodule |
| De app aan een console koppelen | *Beveiliging › Smartphone-app ontkoppelen…* | PlayGuard kan alleen ontkoppelen, en dat is wat een offline gehouden console nodig heeft |

## Ontbreekt

Het nuttigste eerst. Bij elk punt staat wat het blokkeert.

### 1. Alleen een alarm, of de software onderbreken

**Afgedekt** door *Speeltijdtimer › Als de tijd om is*; blijft hier staan zodat
de nummers van de gaten hieronder gelijk blijven.

- In de API van de app is het `restrictionMode`: `ALARM` of `FORCED_TERMINATION`.
- Op de console is het byte `01` van de header van het speeltijdblok (`0`
  `ALARM`, `1` `FORCED_TERMINATION`), via reverse engineering afgeleid uit de
  `pctl`-sysmodule 22.5.0 (zie [de header](parental-controls.md#de-header-is-de-modi-plus-een-daily-regel)).
- Op een console geverifieerd (2026-10-14): door PlayGuard op alleen
  waarschuwen gezet, waarschuwde de console bij de limiet en ging de game door,
  waarbij de tijd erover werd geteld (1454 onder 0).

### 2. Bedtijd en begintijd per dag van de week

Sinds 2.4.0 stelt de smartphone-app voor elke dag een andere begintijd in
(*Detailed end-of-day settings*), en de regel van elke dag heeft zijn eigen
bedtijd. PlayGuard stelt het bedtijdalarm in voor elke dag of per dag van de
week (maandag tot vrijdag, het weekend, of één dag); het tijdstip waarop weer
gespeeld mag worden is voor elke dag hetzelfde.

- De bedtijdbytes per dag zijn **geverifieerd** op 22.0.0 (2026-10-14: een
  door PlayGuard ingestelde bedtijd, teruggelezen uit het blok en uit
  1954–1959); PlayGuard controleert toch elke bedtijdschrijfactie tegen wat de
  console meldt en maakt die anders ongedaan.
- **Nodig:** een controle op een console: een blok met verschillende bedtijden
  op twee dagen (ingesteld door PlayGuard, of door de smartphone-app) zou
  bevestigen dat de console elke dag die van die dag laat afgaan; en code voor
  een begintijd per dag.

### 3. Uitzonderingen voor bepaalde software

De smartphone-app kan een bepaalde game door het beperkingsniveau laten (bijvoorbeeld
communicatie in slechts één game toestaan). PlayGuard toont hoeveel games op de
lijst voor vrije communicatie staan (commando 1039), maar niet welke.

- De indeling van een lijstitem is maar deels bekend (een applicatie-ID, dan een
  byte `01` waarvan de betekenis open is); de ruwe lijst staat in het
  diagnoserapport.
- **Nodig:** een rapport met een bekende lijst (een of twee games, vanuit de app
  toegevoegd), om de items te ontcijferen. Daarna ze op naam tonen, en dan
  toevoegen en verwijderen.

### 4. Geschiedenis van ingevoerde pincodes

Sinds 2.5.0 toont de smartphone-app wanneer de pincode op de console is
ingevoerd, en kan de ouder een melding krijgen.

- **Onbekend** of de console dit vastlegt op een plek die PlayGuard kan lezen:
  het logboek van speelgebeurtenissen (`pdm:qry`, al gelezen voor
  *Activiteit*) of de dienst voor ouderlijk toezicht zelf.
- **Nodig:** een dump van het logboek van speelgebeurtenissen van een console
  waarop de pincode is ingevoerd, om te zoeken naar een gebeurtenis op dat
  tijdstip.
- Wat PlayGuard al heeft: de eigen wijzigingsgeschiedenis (*Voorkeuren ›
  Wijzigingsgeschiedenis*) legt zijn tijdelijke ontgrendelingen vast, niet die
  vanuit het HOME-menu.

### 5. Maandrapport

De smartphone-app verstuurt een maandelijks activiteitenrapport.

- Niets blokkeert dit: *Activiteit* leest al het hele logboek van
  speelgebeurtenissen. Er is een maandweergave nodig (per game, per account,
  per dag) en dezelfde export.

## Buiten bereik

| Smartphone-app | Waarom niet |
|---|---|
| Pushmeldingen, bediening op afstand, een tweede ouder, tot acht consoles | PlayGuard draait op de console, offline, en niets ervan draait op de achtergrond |
| GameChat-instellingen | Alleen Nintendo Switch 2, waarop Atmosphère niet draait |
| Aankoopbeperkingen | Instellingen van het Nintendo-account, op de servers van Nintendo, niet op de console |

## Gevraagd in de winkelrecensies

Ook niet in de smartphone-app; hier genoteerd omdat ouders ernaar vragen.

| Verzoek | Status |
|---|---|
| Een limiet per account | Niet mogelijk met de speeltijdtimer van de console: één limiet voor de hele console. Een vervangende sysmodule kan het ([vergeleken](compatibility.md)) |
| Een waarschuwing een paar minuten voor het einde, op de console | De eigen waarschuwingen van de console; PlayGuard verandert ze niet |
| Een begintijd waarvoor de console niet gebruikt kan worden | Afgedekt door het tijdstip "weer toegestaan" van de bedtijd; per dag is gat 2 |
| Instellingen wijzigen terwijl de console uit staat, later toegepast | Niet van toepassing: PlayGuard wijzigt de console rechtstreeks |
