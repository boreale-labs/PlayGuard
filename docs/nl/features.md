<!-- translated from docs/features.md, sha256 9db205786c3c -->
# Functies

Wat elk tabblad doet, hoe PlayGuard veilig schrijft, en wat de console als speeltijd telt. Nieuw met PlayGuard? Begin met [aan de slag](getting-started.md). Terug naar de [README](../../README.md).

<!-- github-only: the website shows each language's screenshots, in the page's theme -->

De schermafbeeldingen tonen het donkere thema, de standaard van PlayGuard (in het Engels).

| Vandaag | Console |
|---|---|
| ![Vandaag](../../images/screenshots/dashboard.png) | ![Console](../../images/screenshots/console.png) |
| **Speeltijdtimer** | **Speeltijdtimer › een dag bewerken** |
| ![Speeltijdtimer](../../images/screenshots/play_timer.png) | ![Een dag bewerken](../../images/screenshots/per_day.png) |
| **Activiteit** | **Eén game** |
| ![Activiteit](../../images/screenshots/activity.png) | ![Eén game](../../images/screenshots/activity_game.png) |
| **Bescherming › Leeftijdsbeperkingen** | **Speeltijdtimer › Netwerkklok** |
| ![Leeftijdsbeperkingen](../../images/screenshots/restrictions.png) | ![Netwerkklok](../../images/screenshots/clock.png) |
| **Bescherming** | **Voorkeuren** |
| ![Bescherming](../../images/screenshots/protection.png) | ![Voorkeuren](../../images/screenshots/preferences.png) |

## Bediening

| Knop | Wat hij doet |
|---|---|
| ↑/↓ | Verplaatsen |
| Ⓐ | Bevestigen |
| Ⓑ | Terug of annuleren (twee keer in de zijbalk om af te sluiten) |
| Ⓧ | Vernieuwen (op de tabbladen die de console lezen) |
| Ⓨ | Meldingen, vanuit elk tabblad |
| **−** | *Voorkeuren*, vanuit elk tabblad (in de voettekst, als eerste weggelaten wanneer de eigen knoppen van een scherm de ruimte nodig hebben) |
| **L** / **R** | Het vorige of volgende tabblad bovenaan, van het laatste weer naar het eerste |
| **L3** | Raster of lijst, op de schermen met games |
| **ZL**, **ZR** | In *Alle games*: wat er te zien is en in welke volgorde |
| **+** | Slaat de limieten per dag op (en de week die in *Speeltijdtimer* is bewerkt) |
| **ZL** | *Hulp* bij een instelling met een **?** naast de naam |
| **ZR** | *Ongedaan maken*, een paar seconden nadat een wijziging is opgeslagen |

De app is in tabbladen ingedeeld, zoals de systeeminstellingen; elk tabblad heeft hieronder een eigen sectie.

- **Wat mislukt, staat in een dialoogvenster; wat lukt, in een korte melding.** Een dialoogvenster zegt alleen wat nu voor deze console geldt: dat de lopende game zou worden onderbroken, alleen zolang er een game open is; dat de smartphone-app een wijziging zou kunnen overschrijven, alleen zolang die gekoppeld is en kan synchroniseren.
- **De kopregel** geeft op elk tabblad aan wanneer ouderlijk toezicht tijdelijk ontgrendeld is (met de pil), en wanneer de app alleen-lezen is (de pil zegt dan *Alleen-lezen*; acties die zouden schrijven zijn grijs en worden geweigerd, met waar je het uitzet); erop tikken brengt je naar de plek waar je het ongedaan maakt (*Vandaag › Weer inschakelen*, het firmwarescherm of *Ontwikkelaar*). De voettekst toont de knoppen die ze vanuit elk tabblad openen: ⊖ voor *Voorkeuren*, Ⓨ voor de meldingen (met hun aantal).
- **In alleen-lezenmodus** blijven de acties op hun plaats, grijs, en zeggen ze waarom als je erop drukt.

## Het uiterlijk: Cadran

Het uiterlijk van PlayGuard heet Cadran: een smalle balk met iconen voor de tabbladen, een palet in marineblauw of koel wit (volgens het thema), kaarten in plaats van lijsten. De kopregel toont de naam en de versie van de app, en de balk noemt het geopende tabblad. Elk tabblad opent op wat het belangrijkst is (een ring, tegels, kaarten, chips), met de overige instellingen eronder.

- **De pil in de kopregel** zegt waar het tabblad over gaat (*Ouderlijk toezicht actief*, *Timer actief*…); zolang ouderlijk toezicht ontgrendeld is, zegt ze dat op elk tabblad, en erop tikken opent *Vandaag › Weer inschakelen*; zolang het voor jou gepauzeerd is (zie [hieronder](#de-pincode-pauzeert-ouderlijk-toezicht-zolang-je-in-playguard-bent)), zegt ze rustig *Ouderlijk toezicht gepauzeerd*, en erop tikken legt uit wat dat is. Secundaire tekst is nooit kleiner dan 15 px, zodat je hem vanaf de bank op een tv kunt lezen. De klok in de voettekst toont uren en minuten (*16:00*).
- **Dialoogvensters** zijn kaarten met hun knoppen als pillen, de bevestiging in blauwgroen (in koraalrood als ze iets verwijdert of stopt).
  - De keuzes openen als een kaart boven de knopaanwijzingen, de huidige keuze op zacht blauwgroen met een vinkje. De blauwgroene rand hoort overal alleen bij de focus: een niveau, een account, een geldende keuze houdt de zachte vulling.
  - Een lang dialoogvenster vervaagt onderaan zolang er meer volgt, en de waarschuwing erin (een game die op het punt staat te worden onderbroken) komt eerst, in een oranje kaart.
  - Een mislukking heeft als titel wat er mislukt is, de foutcode klein onder de reden, en biedt *Rapport versturen* aan als dat helpt.
  - Meldingen verschijnen als kaarten onder de kopregel, met een blauwgroen vinkje voor wat is gedaan en een oranje teken voor wat is geweigerd.
- **De andere schermen** krijgen dezelfde look: de editor per dag van een profiel toont de week zoals in *Speeltijdtimer* (op dezelfde manier bewerkt, de snelle waarden als tegels); *Geïnstalleerde games* en *Alle games* zetten hun regels in kaarten; *Profielen* en *Hulp en diagnose* geven elke regel een eigen icoon.
- **Tekstgrootte** (*Voorkeuren*, of **AA** in de kopregel):
  - *Automatisch*, de standaard, maakt alle tekst 25 % groter zolang de console in het dock staat, op de tv, en zet hem terug in handheldmodus; *Groter* houdt hem altijd groter, *Zeer groot* maakt hem 50 % groter, *Normaal* nooit.
  - De namen van de tabbladen in de zijbalk groeien mee, ook met 25 %; de titel, het label en de datum van de kopregel en de knopaanwijzingen en de klok van de voettekst groeien iets minder (15 tot 20 %), omdat hun regels al vol zijn. Een naam die in een taal te lang is voor zijn ruimte wordt iets kleiner getekend, nooit kleiner dan op normale grootte, in plaats van afgekapt. De namen van de beperkingsniveaus houden hun grootte, die al groot zijn.
  - Het verandert meteen, op elk scherm, zonder herstart.
  - De 25 % komen van een 55"-tv in 4K: de kleinste tekst (15 px) is dan 14,6 mm hoog in hoofdletters, 20′ gezichtshoek op 2,5 m, waar lezen comfortabel is (16′ in normale grootte, het absolute minimum).
- **Visuele effecten** (*Voorkeuren › Uiterlijk*): *Automatisch: volledig op de tv* houdt de achtergrondgloed en elke beweging van het uiterlijk zolang de console in het dock staat: de schermen en hun regels die op hun plek schuiven, de ring die zichzelf tekent en naar een nieuwe waarde glijdt, het kloppen van de ring op het kinderscherm in de laatste minuten, de kleine reacties op een druk op een knop. In de hand (handheld of in tafelmodus, opladend of niet) laat het ze allemaal weg, en de console terug in het dock zetten brengt ze terug. *Altijd volledig*, de standaard, houdt ze ook in de hand. *Minder beweging* laat elke beweging die alleen voor de show is weg, ook in het dock, en houdt de gloed: voor wie beweging vermoeiend vindt.
- **Zijbalk** (*Voorkeuren*): *Automatisch: open om een tabblad te kiezen*, de standaard, houdt de zijbalk ingeklapt tot zijn pictogrammen zolang een tabblad de focus heeft, zodat het tabblad de ruimte krijgt; terug op de zijbalk (Ⓑ of ← vanuit een tabblad, of een tik op een pictogram) klapt hij met de namen open over het tabblad heen, en klapt weer in zodra je een tabblad binnengaat (→, Ⓐ of een tik op het tabblad). Het tabblad houdt in beide gevallen zijn breedte: eronder verschuift niets. *Altijd open* houdt de namen naast de pictogrammen, zoals voorheen; *Alleen pictogrammen* houdt alleen de pictogrammen, met bredere tabbladen. Ingeklapt staat de oranje badge van een tabblad op de hoek van zijn pictogram.
- **Logboeken en rapporten** (*Hulp en info*): *Logboek van de app openen* opent het logboek als een terminal (dat van de agent of van de app: tijd, niveau, module, tekst; scrollen, filteren op niveau, module of zoekterm, exporteren). *Opgenomen niveau* is Fout, Waarschuwing, Info, Debug of Uitgebreid (Debug en Uitgebreid alleen zolang de ontwikkelaarsmodus aan staat): Fout en Waarschuwing zeggen wat mislukte of werd geweigerd, Info elke wijziging aan een instelling, een profiel, een back-up of een forwarder, Debug de beslissingen (welke games zijn gecontroleerd, welk bestand is bewaard of opzij gezet), Uitgebreid elke lees- en schrijfactie; *Grootte van een logbestand* en *Oudere bestanden bewaard* regelen de rotatie van de logbestanden van de app en de agent. *Bewaarde rapporten*, *Rapporten verwijderen na* en *Ruimte voor rapporten* stellen in hoeveel opgeslagen rapporten, crashbestanden, sessielogs en links van online verstuurde rapporten er bewaard blijven.
- **Hulp bij een instelling:** een **?** naast de naam van een instelling betekent dat er meer te lezen is. **ZL** (*Hulp* in de voettekst) of een tik op het teken opent die: wat de instelling doet, wat ze in de praktijk verandert, een advies en wat goed is om te weten. Openen verandert niets; ZL, Ⓑ of *OK* sluit de hulp. Instellingen waarvan de naam alles zegt, hebben er geen.
- **Ongedaan maken:** nadat een wijziging is opgeslagen, blijft **ZR** *Ongedaan maken* een paar seconden in de voettekst staan: het opent die wijziging in de wijzigingsgeschiedenis, om de vorige waarde terug te zetten. Een lege wijzigingsgeschiedenis zegt dat in een kaart.

## Meldingen — wat je aandacht vraagt, vanuit elk tabblad

Een bel in de kopregel, links van de versie, verzamelt wat de ouder moet doen; Ⓨ opent de lijst vanuit elk tabblad De badge telt elke melding in de lijst, te doen of ter informatie (*5* bij twee dingen te doen en drie nieuwere releases): oranje zolang er iets te doen is, grijs als er alleen informatie is. Een melding als gelezen markeren of negeren haalt haar uit de telling. De badges van de tabbladen tellen alleen de meldingen te doen die bij een tabblad horen, dus hun som kan lager zijn dan het getal op de bel: de lijst zegt dat op de eerste regel (*7 meldingen, 4 op tabbladen*).

Links van de bel staan de taal (de code, *FR*, *EN*…) en het thema (een zon voor licht, een maan voor donker, een half gevulde cirkel als het de console volgt), en daarna de tekstgrootte (**AA**, met de grote A in blauwgroen zolang de tekst groter is): een tik opent dezelfde lijst als in *Voorkeuren*, en **−** opent *Voorkeuren* vanuit elk tabblad. Een nieuw thema of een nieuw palet geldt meteen op elk scherm, zonder dat er iets opnieuw wordt opgebouwd; een nieuwe taal ook, waarbij elk scherm op hetzelfde tabblad opnieuw wordt opgebouwd met de focus op dezelfde regel, Chinees en zijn eigen lettertype inbegrepen. De lijst met thema's eindigt met het palet ([hieronder](#voorkeuren)).

### Te doen

Elk met een oranje waarschuwingsteken, in oranje geteld op de bel; een melding blijft staan tot ze is opgelost:

- nog geen pincode, of een pincode die iedereen als eerste zou proberen (0000, 1234, 1212, 2580…: beoordeeld op de console, nooit getoond);
- een pincode op de console terwijl PlayGuard zelf zonder pincode opent (*PlayGuard beveiligen met de pincode* op *Nooit*);
- ouderlijk toezicht tijdelijk ontgrendeld (*Weer inschakelen*);
- extra tijd van een eerdere dag die nog moet worden teruggezet;
- het alarm "Tijd is om" uit;
- wijzigingen buiten PlayGuard;
- een console die geen speeltijd telt;
- een onnauwkeurige netwerkklok.

### Ter informatie

Elk met een "i", geteld op de bel; kan als gelezen worden gemarkeerd:

- een limiet die op een eerdere dag met *Vandaag niet meer spelen* is verlaagd en nog laag staat (*Terugzetten*);
- een nieuwe versie geïnstalleerd (*Wat is er nieuw*; na een update ter plekke blijft de vorige build bewaard), of een nieuwere versie van PlayGuard;
- een online verstuurd rapport (*Link tonen*), of PlayGuard de vorige keer onverwacht gesloten (*Rapport versturen*);
- de speeltijd van de week (elke 7 dagen tot je het leest; met de vergelijking met de week ervoor, per dag), en een limiet die op twee of meer van de afgelopen 7 dagen is overschreden terwijl de console alleen waarschuwt;
- een back-up van de instellingen die nog moet worden gemaakt (nog geen, of geen in 30 dagen);
- alle games al een week geblokkeerd;
- een nieuw gebruikersaccount;
- de smartphone-app gekoppeld;
- de netwerkklok die bij het opstarten niet klopte.

### Console

De meldingen over de console in plaats van over het ouderlijk toezicht komen als laatste, op één regel die Ⓐ opent (meteen open als er verder niets is). Ze tellen mee op de bel zoals de andere (de badge van het tabblad Console telt alleen wat te doen is):

- geïnstalleerde games die niet kunnen starten (*Geïnstalleerde games controleren*), gamepatches die moeten worden nagekeken;
- een bijna volle SD-kaart (minder dan 500 MB);
- een bestand van PlayGuard zelf dat niet opzij kon worden gezet of niet naar de SD-kaart kon worden geschreven;
- een onderdeel waarvoor iets te doen is: een nieuwere agent of herstelmodule om te plaatsen, of de console die voor de herstelmodule opnieuw moet opstarten, tot dat is gebeurd (*Openen* toont het in *Verbindingen › Onderdelen*);
- een build die niet helemaal opstartte en waarvan is teruggegaan (*Rapport versturen*).

Ter informatie: een build waarvan is teruggegaan, een firmware die niet met deze versie is getest, een nieuwere versie van Atmosphère, hekate of de firmware (gelezen uit de controles van de agent wanneer die ze doet (standaard aan, *Verbindingen › Onderdelen*), anders door PlayGuard bij het opstarten op de achtergrond gecontroleerd als de laatste controle meer dan een dag oud is; de melding over de firmware zegt dat je moet wachten tot Atmosphère hem ondersteunt), een nieuwere release van de Home Assistant-integratie (zodra die heeft gemeld welke versie Home Assistant draait: *Wat is er nieuw* toont wat er sindsdien is veranderd en de QR-code die haar in de Marketplace opent), het serienummer dat op emuMMC niet is afgeschermd, het eigen ouderlijk toezicht van het andere systeem, een bestand van PlayGuard zelf dat beschadigd werd gevonden en opzij is gezet (een korte melding bij het opstarten verwijst ernaar). Ook hier: de Boréale-agent die van de SD-kaart verdwenen is zonder via PlayGuard te zijn verwijderd (met de laatste dag waarop hij is gezien); Ⓐ opent het tabblad *Verbindingen* om hem opnieuw te installeren. Als een andere homebrew of jijzelf hem met opzet hebt verwijderd, markeer de melding dan als gelezen.

### De andere Boréale-homebrews

Onder de eigen meldingen van PlayGuard krijgt elke andere op de console geïnstalleerde Boréale-homebrew die iets te melden heeft een sectie onder zijn naam: wat hij downloadt, wat mislukte, wat daar op jou wacht (te doen of mislukt in oranje). Ⓐ op een daarvan start die homebrew op het genoemde scherm zodra PlayGuard sluit; is PlayGuard niet vanuit het homebrewmenu gestart, dan zegt een bericht dat je hem daar moet openen. Niets van de andere homebrew draait in PlayGuard. Wat daar te doen of mislukt is, telt op de bel mee met dat van PlayGuard zelf, en wordt elke minuut opnieuw gelezen zolang het hoofdscherm open is; *Voorkeuren › Meldingen › Meldingen van de andere Boréale-homebrews* zet de secties en hun telling uit. Omgekeerd verschijnen de meldingen van PlayGuard in hun bellen, en er een daar openen start PlayGuard op het tabblad waar je hem afhandelt. Eén keer per dag zoekt de controle op de eigen update van PlayGuard ook naar een nieuwere release van elke andere geïnstalleerde Boréale-homebrew, en bewaart het antwoord in `config/boreale/updates.conf`: een homebrew met een nieuwere release krijgt een eigen regel in die lijst (*Pulka 1.4 is beschikbaar*), en Ⓐ erop opent *Hulp en info*. De homebrews lezen dat bestand in plaats van elk zelf het netwerk te vragen; een controle die het netwerk niet bereikt, laat het laatste antwoord staan.

### Hoe meldingen zich gedragen

- Elke sectie toont haar meldingen in een vaste volgorde, welke controle ook als eerste klaar was.
- **In de zijbalk** telt een oranje badge naast de naam van een tabblad de meldingen die te doen zijn, op de plek waar ze worden opgelost: het tabblad Bescherming (geen pincode, een zwakke pincode, PlayGuard zonder pincode, tijdelijk ontgrendeld), de Speeltijdtimer (het alarm uit, de console die niet telt, de netwerkklok), *Vandaag* (wijzigingen buiten PlayGuard, extra tijd om terug te zetten), de Console (de meldingen hierboven). Genegeerde meldingen en meldingen ter informatie worden niet geteld.
- In het tabblad staat dezelfde badge op de regel waar elke melding wordt opgelost (*Netwerkklok*, *Games*, *Opslag*, *Gamepatches*; *Pincode ›* (in Bescherming: opent *Pincode instellen of wijzigen*, *PlayGuard beveiligen met de pincode*); *Geavanceerd* van de Speeltijdtimer voor het alarm), en het tabblad opent op de eerste daarvan. Een regel zonder eigen waarde zegt ervoor, in oranje, waarvoor de badge is (*Makkelijk te raden*, *Niet nauwkeurig*).
- **Ⓐ** op een melding voert de oplossing uit (*Inschakelen*, *Instellen*, *Bijwerken*…) of opent het tabblad waar je het oplost. Een melding verdwijnt vanzelf zodra wat ze meldt is opgelost.
- **Ⓧ** markeert een melding ter informatie als gelezen; **Ⓨ** markeert ze allemaal. Een melding die als gelezen is gemarkeerd, blijft gelezen bij de volgende start, tot de tekst ervan verandert.
- **Negeren:** een paar meldingen die te doen zijn, kun je met Ⓧ negeren, na een bevestiging en de pincode: een pincode die iedereen als eerste zou proberen, PlayGuard dat zonder pincode opent, het alarm "Tijd is om" uit, een bijna volle SD-kaart (nooit: geen pincode, ontgrendeld toezicht, de klok, de speeltijdtimer die niet telt of de bestanden van PlayGuard zelf). Een genegeerde melding telt niet meer mee en staat als laatste onder *Genegeerd*, waar Ⓐ hem weer laat meetellen. Hij komt vanzelf terug na 30 dagen (tenzij *Genegeerde waarschuwingen na 30 dagen weer meetellen* uit staat), zodra wat hij meldt is opgelost en daarna opnieuw gebeurt, of, voor de pincode, bij een nieuwe pincode met een andere lengte.
- **Recente berichten**, onderaan de lijst: de laatste tien berichten die PlayGuard sinds de start even heeft getoond, elk met het tijdstip; Ⓐ toont er een opnieuw. Ze worden nooit meegeteld, en bij de volgende start is de lijst weer leeg.
- *Voorkeuren › Meldingen* zet drie soorten uit: nieuwe versies van Atmosphère, hekate en firmware; de speeltijd van de week; herinneringen (back-ups, tweede systeem, games op slot).
- De toestand erachter wordt gelezen als PlayGuard start, elke minuut op het hoofdscherm, en elke 5 s zolang *Vandaag* wordt getoond.

## Vandaag — de dag in één oogopslag

*[Probeer het in de simulator ›](https://guard.boreale.dev/simulator/?utm_source=github&utm_medium=docs)*

### De ring en de lijn

**De resterende tijd** als ring: een dag zonder spelen toont *Niet spelen*, niet *0 min*; de extra tijd die vandaag is gegeven, verschijnt als lichter segment aan het einde, en de ring schuift naar elke nieuwe waarde.

Daaronder wat het spelen het eerst stopt:

- vóór het einde van de tijd of het bedtijdalarm de rest van de dag als lijn, met het huidige moment links, elk ervan een markering met het tijdstip (*16:40 tijd om*, *21:00 bedtijd*), blauwgroen tot de eerste, oranje in de laatste 15 minuten;
- anders in woorden: het bedtijdalarm zodra de tijd van de dag op is, wanneer er weer gespeeld mag worden; zolang ouderlijk toezicht ontgrendeld is, de limiet van vandaag gepauzeerd en waarom.

### De acties

- **Extra tijd**, de hoeveelheden op één rij (+15 min, +30 min, +1 u), elk op één druk afstand, dan **…** voor elke andere (een duur, een andere dag): een geselecteerde hoeveelheid schuift het einde van de tijd op de lijn op (*met 15 min extra*), of zegt bij de markering van het bedtijdalarm dat dat toch eerst komt; de eerste springt eruit in blauwgroen zodra er 15 min of minder over is, of niets meer. Extra tijd van een eerdere dag die nooit is teruggezet, wordt teruggezet door de volgende extra tijd of *Vandaag niet meer spelen*, in dezelfde schrijfactie, zodat de limiet niet verhoogd blijft.
- **Stoppen voor vandaag**, **Aan het kind tonen**.
- **Limiet vandaag…**: de limiet van vandaag ter plekke gekozen, geschreven na één bevestiging.
- **Het geldende profiel**, met zijn naam, zodra er een profiel is opgeslagen (*Profielen…* als er geen overeenkomt): Ⓐ toont ze, het geldende aangevinkt, om na één bevestiging een ander toe te passen (de dagen die veranderen), of *Profielen beheren…*.
- Zolang ouderlijk toezicht ontgrendeld is, komt **Weer inschakelen** eerst, over de hele breedte van de rij, en gaat *Extra tijd* opzij.
- Staat er op geen enkele dag een limiet, dan opent **Limieten van de week instellen** de week in *Speeltijdtimer*.

### De kaarten en pillen

- Het **bedtijdalarm** (wanneer er weer gespeeld mag worden, of over hoelang het afgaat als de console het niet zegt; uit, *Uit* in het groot en Ⓐ *Instellen*), **ouderlijk toezicht** en de **netwerkklok**, als kaarten.
- De toestand van de console als **pillen**:
  - één zegt of de DNS-omleiding van Atmosphère de servers van Nintendo blokkeert, en Ⓐ erop welke en wat dat verandert: geen synchronisatie voor de smartphone-app, geen netwerkklok die zichzelf instelt;
  - een andere, geopend als applicatie, dat de tijd in PlayGuard meetelt: als die game wanneer het boven een game is geopend (*Vanuit een game geopend*), onder de naam van zijn icoon wanneer het via een forwarder in het HOME-menu is gestart (*Via zijn HOME-pictogram geopend*), met Ⓐ hoe;
  - een game die open blijft in het HOME-menu, verschijnt als oranje pil (*telt door*, met Ⓐ waarom), als de pil over de eigen tijd van PlayGuard het niet al zegt;
  - geen van beide zolang ouderlijk toezicht voor jou gepauzeerd is: de tijd die je hier doorbrengt, is dan niet die van het kind.
- De pillen zetten eerst wat de ouder nodig heeft (oranje, met een driehoek), dan wat aan staat (blauwgroen, met een vinkje), dan de rest (grijs, met een stip): de vorm zegt het net zo goed als de kleur.
- Wat in orde is en wat alleen wordt gemeld, valt samen in één pil na de pillen die de ouder nodig hebben (*✓ 3 controles in orde*); Ⓐ erop toont ze, zolang het tabblad open is.
- Onder de pillen de extra tijd die nog moet worden teruggezet (Ⓐ zet hem terug) en het alarm "Tijd is om" zolang het uit staat (Ⓐ zet het weer aan).

### Het uiterlijk om mee te beginnen

Bij de eerste start wordt gevraagd welk uiterlijk PlayGuard krijgt: *Horizon* (vooraf gekozen), *Boréale* of *Mozaïek*, elk met een afbeelding van het hoofdscherm, in het thema dat in gebruik is. Ⓐ neemt het uiterlijk met de focus, daarna opent *Eerste stappen*; Ⓑ laat het voor later, met Horizon. Het eigen uiterlijk van de Switch blijft in *Voorkeuren › Uiterlijk* staan, bij de drie andere.

Na een update vanaf een versie die dit niet vroeg (1.4.0 of ouder) komt hetzelfde scherm één keer, na *Wat is er nieuw*: het uiterlijk dat in gebruik is, is gemarkeerd, *Horizon* is als nieuw gemarkeerd, en Ⓑ laat het uiterlijk en de kleuren zoals ze waren. Als er meerdere van deze schermen na elkaar komen, toont een regel bovenaan de stappen en waar je bent.

### Eerste stappen

Zolang de pincode en de limieten van de week niet zijn ingesteld, toont een kaart boven de kaarten de drie stappen (de pincode, een daglimiet, de netwerkklok), elk blauwgroen aangevinkt zodra hij gedaan is of oranje omcirkeld, met hoeveel er gedaan zijn (*1 van 3*); Ⓐ op een stap voert die ter plekke uit.

### Telt de console?

De tijd van PlayGuard zelf telt mee zolang het als applicatie draait, dus met een limiet vandaag moet de resterende tijd dalen zolang het open is. Is die ongeveer 90 s op het scherm niet veranderd (timer aan, een limiet vandaag, niet ontgrendeld of voor jou gepauzeerd, niet geopend vanuit het album), dan meldt een oranje regel onder de gespeelde tijd *De console telt op dit moment geen speeltijd*, met de waarschijnlijke oorzaken:

- de klok is teruggezet (later telt hij weer);
- de netwerkklok is nooit ingesteld (*Speeltijdtimer › Netwerkklok*);
- er is net een limiet geschreven (start een game voor een minuut en kijk dan opnieuw).

De regel verdwijnt zodra de resterende tijd weer verandert. De Speeltijdtimer meldt het ook.

### Buiten PlayGuard gewijzigd

De speeltijd van vandaag die op dezelfde dag opnieuw begint (een klokwijziging doet dat), de klok van de console die meer dan 5 minuten is verzet, limieten die afwijken van wat PlayGuard het laatst zag (de app op de telefoon, een ander hulpmiddel): een oranje kaart boven de ring tot je die verbergt (Ⓐ) of tot de volgende dag, en een vermelding in de wijzigingsgeschiedenis. PlayGuard draait niet op de achtergrond: het ziet alleen wat er veranderde terwijl het open was, of sinds het de vorige keer open was, wanneer het de console opnieuw leest.

### Instellingen zijn verplaatst

De instellingen van PlayGuard staan in zeven onderdelen, in elk uiterlijk dezelfde: Speeltijdtimer, Bescherming, Console, Verbindingen, Back-ups, Voorkeuren, Hulp en info. *Boréale* en *Native* hebben ze in de zijbalk, onder *Vandaag* en *Activiteit*; *Mozaïek* in tegels; *Horizon* in het paneel van **＋**, elk met een paar woorden over wat erin staat.

Na een update vanaf een versie waarin ze ergens anders stonden, zegt een scherm één keer waar ze naartoe zijn, na *Wat is er nieuw* en de keuze van een uiterlijk: alleen wat is verplaatst sinds de versie die je had staat erin, onder de naam van het onderdeel. Een eerste installatie toont het nooit. Het tabblad waarop PlayGuard start, de tabbladen die in de zijbalk verborgen zijn en de snelkoppelingen verhuizen vanzelf mee.

### Bij de limiet

De console toont "Tijd is om" en onderbreekt daarna de game (geen "doorgaan") of waarschuwt alleen: *Als de tijd om is* toont welke van de twee en laat je dat wijzigen, zodra er een limiet of een bedtijd is ingesteld ([details, in het Engels](../parental-controls.md#when-the-time-runs-out)).

### Extra tijd en vandaag niet meer spelen

- **Extra tijd vandaag**: standaard +15 min, +30 min, +1 u.
- **Vandaag niet meer spelen**: limiet 0 voor alleen vandaag, *Nu* of *Over 5 minuten* als de gespeelde tijd bekend is (de limiet wordt dan de gespeelde tijd + 5 min, tijd om op te slaan). Bij de vergrendeling verschijnt "Tijd is om" van de console, en niet-opgeslagen voortgang kan verloren gaan — de bevestiging zegt dat.
- **De volgende dag** — bij het opstarten, of om middernacht als de app open is — zet PlayGuard de gewone limiet terug:
  - na extra tijd vanzelf, zonder vraag en zonder pincode (het verlaagt de limiet alleen, net als ouderlijk toezicht weer inschakelen), en het ontgrendelt even als de timer telt om meteen weer te vergrendelen. Het wacht zolang het niet kan schrijven (alleen-lezenmodus, een firmware die het niet ondersteunt, *Alle games blokkeren* aan) en, een week later op dezelfde dag, zolang de lagere limiet de lopende game zou stoppen (dan de dag erna). Wil je op een dag meer tijd houden, wijzig dan de limiet van die dag;
  - na *Vandaag niet meer spelen* vraagt het of het 0 moet houden of de limiet moet terugzetten (met de pincode, zoals elke wijziging die een limiet verhoogt), of zet het de limiet terug zoals elke wijziging (*Speeltijdtimer › Extra tijd › Limiet vanzelf terug na "Vandaag niet meer spelen"*); het terugzetten van "geen limiet" wordt altijd gevraagd.
- **Extra tijd op een andere dag** (*Extra tijd › Een andere dag…*, aan het einde van de lijst): morgen of een van de vijf dagen daarna, elk met zijn limiet erbij, dan de hoeveelheid. De limiet van die dag wordt nu verhoogd, alleen voor die datum, en vanzelf teruggezet (het verlaagt de limiet alleen) de volgende keer dat PlayGuard wordt geopend nadat de dag voorbij is — niet op een console waarop PlayGuard niet wordt geopend; daar houdt ook dezelfde dag van de week erna hem. Eén tegelijk: de lijst biedt dan aan om hem te verwijderen (de limiet meteen terug). Een wijziging van de limiet van die dag in de tussentijd (de week, een profiel…) gaat voor: er wordt niets teruggezet.
- **Het scherm ‘Tijd is om’ van de console**, als er een bedtijd is ingesteld: na een wijziging die weer tijd geeft, laat de console dat scherm staan. PlayGuard sluit het door de bedtijd van vandaag 5 seconden uit te zetten en weer in te stellen, zodra het ouderlijk toezicht weer vergrendeld is (niet tijdens de bedtijd). De bedtijd wordt eerst op de SD-kaart genoteerd en komt ook terug als PlayGuard tussendoor wordt afgesloten.

### Het kinderscherm

*Aan het kind tonen* op *Vandaag*, om de console over te dragen:

- alleen de resterende tijd (zolang ouderlijk toezicht ontgrendeld is, de limiet van vandaag, gepauzeerd), wanneer het spelen eindigt (*Eindigt rond 16:40*; als het bedtijdalarm eerst komt, telt de ring in plaats daarvan daarnaar af, *45 min tot bedtijd*, zoals in het laatste uur van een dag zonder limiet), de bedtijd en wat er gebeurt als de tijd om is;
- groot genoeg om vanaf de andere kant van de kamer op de tv te lezen; de tekst houdt zijn grootte, welke tekstgrootte ook is ingesteld (alleen de titel en de voettekst volgen die, zoals op elk scherm);
- in de laatste 5 minuten (van het spelen of vóór de bedtijd) wordt het einde oranje en pulseert de ring langzaam; de bedtijd wordt oranje in de laatste 30;
- Ⓐ en Ⓨ, de knoppen van de ouder, staan klein rechtsboven, zodat de voettekst alleen die van het kind toont;
- Ⓐ opent PlayGuard, de schermen van de ouder, met de pincode; Ⓨ geeft van daaruit extra tijd, na de pincode (de hoeveelheden van *Extra tijd*, terwijl het kinderscherm blijft staan); Ⓑ sluit PlayGuard af, zonder iets te vragen;
- Ⓧ *Om meer tijd vragen*, de knop van het kind: het kiest een van de hoeveelheden van *Extra tijd* en de ouder krijgt het verzoek in Home Assistant, om het van overal toe te kennen of te weigeren. Daarvoor moet *Tijdverzoeken* (standaard uit) eerst met de pincode worden aangezet (*Home Assistant › Ontvangen opdrachten*): tot dan legt de knop dat alleen uit en verstuurt niets. Het scherm zegt hoe het verzoek ervoor staat (wacht, toegekend, geweigerd, geen antwoord). Eén verzoek tegelijk, alleen op een dag met een limiet; het vervalt na 30 minuten of om middernacht, en na een weigering of verval duurt het 5 minuten voor het volgende.
- zolang ouderlijk toezicht nog tijdelijk ontgrendeld is (*Tijdelijk ontgrendelen*), begint het scherm met het aanbod om het weer in te schakelen als PlayGuard sluit (*Inschakelen bij afsluiten*) of het ontgrendeld te laten: gevraagd wanneer het kinderscherm verschijnt, niet wanneer het kind weggaat;
- met *Voorkeuren › Bij het opstarten › Starten op het kindscherm* opent PlayGuard erop, in plaats van het vergrendelscherm van *Om PlayGuard te openen* (de pincode wordt door Ⓐ en Ⓨ gevraagd): de controles bij het opstarten en hun schermen (een nieuwe versie, de firmware, de eerste stappen) wachten tot de ouder binnenkomt.

Met grotere tekst past *Vandaag* nog steeds op één scherm: de regel boven de kop noemt alleen nog de dag en zijn limiet (*DONDERDAG · 2 u*), de knoppen en de kaarten staan iets dichter op elkaar. Het wordt elke 5 s vernieuwd (Ⓧ vernieuwt nu).

## Activiteit — wie wat speelde, en hoe lang

*[Probeer het in de simulator ›](https://guard.boreale.dev/simulator/?tab=activity&utm_source=github&utm_medium=docs)*

Tijd per game **vandaag**, in de **afgelopen 7 dagen** en **in totaal**, uit het activiteitenlog van de console zelf — voor alle accounts of voor **één gebruikersaccount** (de accounts als chips bovenaan, als de console er meerdere heeft). PlayGuard start op het laatst getoonde account, of op het account dat bij *Account dat eerst wordt getoond* is gekozen (alle accounts, of één; onderaan het tabblad, bij *Alle games*).

### Bovenaan

- De accounts als chips, de periode en *Exporteren*.
- Vandaag, de afgelopen 7 dagen en altijd als cijfers. Onder de afgelopen 7 dagen de vergelijking met de 7 ervoor, per dag: ▲ *20 min meer per dag dan vorige week* in oranje, ▼ minder in blauwgroen, *zoals vorige week* bij hoogstens 5 minuten verschil.
- De vier meest gespeelde games als kaarten (Ⓐ opent er een); over de afgelopen 7 dagen zegt de game die het meest meer is gespeeld dan de week ervoor met hoeveel, vanaf een half uur (▲ *2 u meer dan vorige week*).
- Niets gespeeld in de periode: een kaart zegt dat, met *Totaal bekijken* als er iets te zien is.

Daaronder openen twee regels elk een eigen scherm: *Samenvatting* en *Speeltijden, afgelopen 7 dagen*.

### Grafieken en samenvatting

- **Een grafiek van de afgelopen zeven dagen** (vandaag rechts, een legenda eronder), met de limiet van deze week voor elke dag als lijn en de tijd daarboven in oranje, gemarkeerd met !; de totalen van vandaag, van de week en van altijd.
- **Een samenvatting** over de gekozen periode (vandaag, de afgelopen 7 dagen, de **afgelopen 30 dagen** of altijd), voor het getoonde account: gemiddelde per dag, de meest gespeelde game, de gespeelde dagen en de drukste (afgelopen 7 dagen), de gemiddelde sessie (altijd).
- **Speeltijden, afgelopen 7 dagen**: een vakje voor elk uur van elke dag, vanaf de dag waarop de week begint (*Voorkeuren › Taal en kalender*; in het grootste deel van Europa standaard maandag), hoe feller hoe meer er is gespeeld (alle games, het getoonde account); dan de sessies (spelen met pauzes korter dan 5 minuten is één sessie, ook als er van game wordt gewisseld) en hun gemiddelde lengte, de langste en de dag ervan, de twee drukste uren na elkaar, en de tijd gespeeld tussen 21:00 en 06:00.

### Alle games en de pagina van een game

- **Alle games**, op een eigen scherm: elke game die in de periode is gespeeld, de meest gespeelde eerst, als **raster van covers** of als **lijst** (L3 wisselt, en de keuze wordt onthouden), met de cijfers van de geselecteerde game altijd bovenaan: het icoontje en de naam, de speeltijd in de periode, in totaal, het aantal keer gestart en de laatste keer gespeeld. Ⓧ kiest de periode (het tabblad Activiteit volgt). Een regel eronder opent *Console › Geïnstalleerde games*. **ZL** toont alles, alleen de games of alleen de homebrew, elk met het aantal; **ZR** sorteert op speeltijd, laatst gespeeld of naam (een titel zonder naam komt achteraan). Beide staan op het scherm, met *Standaard* zodra er een is veranderd; het opent altijd met alles, in de volgorde gekozen bij *Voorkeuren*.
- Icoontjes worden rond de geselecteerde game gelezen (niet in appletmodus, om geheugen te sparen); een grijze controller staat er tot er een binnenkomt, en bij een game zonder icoontje.
- Een grote bibliotheek toont de eerste 50 games, dan *Alle games tonen* (hoogstens 100 games in appletmodus); de export bevat ze altijd allemaal. PlayGuard leest hoogstens 256 games (die van deze week eerst): daarboven melden het tabblad Activiteit, Alle games en de export (niet CSV) dat er enkele ontbreken, en het totaal van altijd laat ze weg.
- **Ⓐ op een game:** laatst en eerst gespeeld, het aantal keer gestart en de leeftijdsclassificatie, de cijfers van vandaag, van de afgelopen zeven dagen en van altijd, de zeven dagen als staven. Daarna elk een regel: *Sessies*, *Maand per maand* en *Per gebruikersaccount* (hun lijsten, elk op een eigen scherm), *Naam en afbeelding*; een homebrew heeft eerst *Gespeeld door*. Verwijderde games houden hun totale cijfers, zelfs een game die werd verwijderd voordat PlayGuard was geïnstalleerd, zolang het speellog van de console hem nog noemt, en hun naam zodra PlayGuard die heeft gezien (anders *Verwijderde game* en de titel-ID). De eigen programma's van de console (het HOME-menu, het Album, de Nintendo eShop…) tellen nooit als games: verschijnt de titel-ID van een ervan, dan wordt het bij zijn naam genoemd in plaats van als onbekende game, en een applet die een nieuwere firmware toevoegt en die PlayGuard nog niet kent, heet *Systeemapplet* met zijn titel-ID.
- **Sessies** (Ⓐ op een game, dan *Sessies*): wanneer hij is gespeeld, sessie voor sessie. Het aantal sessies en hun gemiddelde duur, de langste, de tijd per dag van de week als staven, en dan de laatste 50, elk met dag, begin- en eindtijd, duur en het account dat speelde. In de cijfers van één account staan alleen de eigen sessies, zonder de naam van iemand anders; een homebrew die aan een account is gegeven telt als spel van dat account. Pauzes van minder dan 5 minuten horen bij de sessie, tenzij een ander account het overneemt. Alles komt uit het speellogboek van de console zodra het scherm opent, met een percentage voor de voortgang: de console wist na verloop van tijd de oudste regels, dus het scherm zegt wanneer het logboek begint, en imports en oudere dagen hebben geen sessies.
- **Naam wijzigen** (Ⓐ op een game, dan *Naam en afbeelding › Naam wijzigen*): een eigen naam voor een game of een homebrew, bijvoorbeeld een verwijderde die geen naam meer heeft. Activiteit, de geïnstalleerde games, de bel en de exports van wat die schermen tonen gebruiken hem (in de exports blijft de titel-ID ernaast staan). *Oorspronkelijke naam herstellen* toont die naam en zet hem met één druk terug. De pincode wordt gevraagd zoals bij elke wijziging. Er wordt niets naar de console geschreven: het HOME-menu, de forwarders, de wijzigingsgeschiedenis, het logboek per dag en *Home Assistant* houden de oorspronkelijke naam. Een homebrew houdt de gekozen naam als zijn forwarder opnieuw wordt gemaakt, en twee homebrews met dezelfde gekozen naam staan op één regel.
- **Afbeelding wijzigen** (Ⓐ op een game, daarna *Naam en afbeelding › Afbeelding wijzigen*): een eigen afbeelding in plaats van het pictogram van een game of homebrew, bijvoorbeeld voor een verwijderde game zonder pictogram. Zet JPEG- of PNG-bestanden (hoogstens 8 MB, 4096 pixels per zijde en 8 megapixels) in `config/boreale/playguard/icons` op de SD-kaart, of kies een screenshot uit het album; bestanden met de naam van de game of zijn titel-ID komen eerst. L en R verschuiven het vierkant dat bewaard blijft als de afbeelding niet vierkant is. De Activiteit, de geïnstalleerde games en hun controles gebruiken ze. PlayGuard bewaart een kleine kopie (256 × 256): een grote afbeelding vertraagt geen enkele lijst en het bestand mag weg; ontbreekt de kopie of is ze beschadigd, dan komt het oorspronkelijke pictogram vanzelf terug. *Oorspronkelijk pictogram herstellen* zet het met één druk terug. De pincode wordt gevraagd zoals bij elke wijziging. Er wordt niets naar de console geschreven: het HOME-menu, de forwarders en *Home Assistant* houden het oorspronkelijke pictogram. Een homebrew houdt zijn afbeelding wanneer zijn forwarder opnieuw wordt gemaakt. Niet in de appletmodus, die geen pictogrammen toont.
- **Homebrews** (een forwarder in het HOME-menu: die van PlayGuard zelf, die PlayGuard heeft gemaakt, die een andere app heeft gemaakt) tellen in Activiteit mee zoals games, omdat de speeltijdtimer van de console hun tijd telt: elk onder de naam van zijn homebrew, *PlayGuard* voor die van PlayGuard zelf, de naam die PlayGuard het laatst zag voor een die sindsdien is verwijderd, anders *Homebrew* en de titel-ID. De verbinding met Home Assistant publiceert alleen de games bij naam; de tijd van de homebrews gaat daar als één totaal heen. De console opent geen account in een forwarder, dus deze tijd staat bij *Alle accounts*, maar in niemands eigen cijfers. Op een console met meerdere accounts wijst *Activiteit › Wie de homebrews speelt* (of *Gespeeld door* op het scherm van de homebrew) elke homebrew toe aan het account dat hem speelt: alle tijd, vroeger en later, telt dan mee in de Activiteit van dat account. Twee forwarders met dezelfde naam (opnieuw gemaakt, of door een andere app gemaakt) staan op één regel. Dit verandert alleen wat Activiteit toont: de limieten, de weeklimiet, de gegevens van de console en het dagjournaal blijven zoals ze zijn. Home Assistant volgt deze keuze en toont ook de tijd van de homebrew bij dat account, vandaag en deze week. Een account dat van de console is verwijderd, heeft geen homebrew meer. Dit kan ook bij het maken van een forwarder in *Bescherming › Beveiligde homebrews* (*Wie speelt …?*, gevraagd na de naam) of in het menu van de forwarder; bij een naam die al is toegewezen wordt het niet opnieuw gevraagd. Met *Bij het starten een gebruiker kiezen* hoef je hier niets te kiezen: de console houdt dan bij wie er speelde. Als je dit aanzet, vervalt de toewijzing, zodat geen speeltijd dubbel telt.

### Accounts

- Speeltijd van een game die bij geen enkel gebruikersaccount hoort (sommige games vragen er nooit om, of het account is sindsdien verwijderd), verschijnt als *Zonder account*, vanaf een minuut.
- Een gebruikersaccount dat PlayGuard nog nooit zag, wordt 30 dagen in oranje gemarkeerd op het tabblad (*Nieuw account sinds …*: een nieuw account is een bekende manier om opnieuw te beginnen) en vastgelegd in de wijzigingsgeschiedenis; de accounts die er al waren toen PlayGuard ze voor het eerst opsomde, worden niet gemarkeerd.

### Exporteren

- **Exporteren naar de SD-kaart** (*Exporteren*) als CSV, JSON, XLSX (Excel) of PDF, één kolom per dag, en daarna de afgelopen 7 dagen, de afgelopen 30 dagen en altijd.
- **Het dagjournaal** (*Exporteren › Het dagjournaal*): elke dag die PlayGuard heeft bewaard, één regel per dag, game en account, in dezelfde vier formaten. PlayGuard voegt bij elke lezing van de speelgegevens de zes volledige dagen vóór vandaag toe aan zijn eigen geschiedenis (op de SD-kaart, één bestand per jaar en systeem). Het leest ook het hele speellogboek van de console één keer, daarna één keer per week, en voegt de oudere dagen toe die in zijn geschiedenis ontbreken, ook per account: een dag waarop de app niet is geopend gaat niet verloren, zolang de console hem nog heeft (die wist na verloop van tijd zijn oudste gegevens). CSV en JSON zijn het [formaat `activity-daily`](../config.md#activity-daily-the-play-time-history-to-exchange), leesbaar voor een spreadsheet of een ander hulpmiddel.
- **Importeren** (*Importeren*, links van *Exporteren*): leest een dagbestand, een JSON of CSV in het [formaat `activity-daily`](../config.md#activity-daily-the-play-time-history-to-exchange), uit `sd:/config/boreale/playguard/import/` (een spreadsheet van een andere console, een eerdere export, een script), of de geschiedenis van het andere systeem zelf (*Van het andere systeem*, op een console met een sysMMC en een emuMMC). Een voorvertoning zegt hoeveel regels er zijn gelezen, welke periode en games ze bestrijken, hoeveel er nieuw zijn, hoeveel dagen al gegevens hebben en welke regels worden overgeslagen en waarom; er wordt niets geschreven tot je bevestigt. De eigen metingen van de console gaan altijd voor een bestand; van twee imports blijft de eerste. Een import is één geheel: *Gedane imports* toont ze, en elk haal je er in één stap uit. Geïmporteerde dagen vullen het geschiedenisbestand en de export ervan; ze wijzigen nooit een limiet.
- **Dit jaar** en **Hele geschiedenis** (in de lijst met periodes, bij *Afgelopen 30 dagen*): dezelfde kaarten, samenvatting en *Alle games* over de gedateerde geschiedenis die PlayGuard op de SD-kaart bewaart (de volledige dagen van de console, bij elke start van de app gelezen, en wat je hebt geïmporteerd), met het spelen van vandaag erbij. Ze gaat zo ver terug als het speellogboek van de console toen PlayGuard het voor het eerst las. Het eigen scherm van een game toont de laatste twaalf maanden. *Totaal* blijft het eigen totaal van de console plus wat imports toevoegden, met het geïmporteerde deel apart genoemd (*waarvan 3 u geïmporteerd*): een import die dagen bestrijkt die de console al in zijn totaal meetelde, telt dubbel, importeer dus wat de console nooit heeft gezien. Een import zonder account verschijnt alleen onder *Alle accounts*. Geen van beide periodes wordt geëxporteerd of naar Home Assistant gestuurd.
- Opent meteen met de laatst gelezen cijfers (bewaard op de SD-kaart tussen twee starts), op de achtergrond vernieuwd als ze ouder zijn dan een minuut; Ⓧ leest ze nu opnieuw, met een laadindicator.
- De tijden zijn bij benadering als de klok van de console is gewijzigd.

### De activiteit van gekoppelde consoles

Met [gekoppelde consoles](#gekoppelde-consoles) verschijnt naast de accounts een label **Deze console**. Het biedt *Deze console*, *Alle gekoppelde consoles*, één console of één persoon (de accounts die onder *Wie speelt* zijn gekoppeld). Een losse console toont hier niets van.

- De cijfers, de weekbalken, *Per console*, *Wie speelde* en de games zijn die van de hele groep in de gekozen periode. Elk cijfer zegt welk deel van welke console komt; een game op twee consoles is één regel.
- Niets wordt dubbel geteld: de dag van een console komt alleen van die console, en tijd uit een bestand telt niet mee voor de groep.
- Een afwezige console staat in amber met de datum van haar laatste nieuws: wat ze tot dan speelde, telt mee. Dagen die een console nooit stuurde, gelden als ontbrekend, niet als niet gespeeld.
- Ⓐ op een console toont alleen die; nog eens, allemaal. Ⓐ op een game die op meerdere consoles is gespeeld zegt hoeveel op elk.
- Op een dag die van de broker is gelezen worden games niet per persoon uitgesplitst: de totalen zijn compleet en het scherm zegt dat.

Hoeveel geschiedenis van de andere consoles bewaard wordt, kies je onder [Gekoppelde consoles](#gekoppelde-consoles) (*Speeltijd van de andere consoles*).

## Speeltijdtimer — de week is de editor

*[Probeer het in de simulator ›](https://guard.boreale.dev/simulator/?tab=play_timer&utm_source=github&utm_medium=docs)*

### De week bewerken

Ⓐ op een dag bewerkt hem:

| Knop | Tijdens het bewerken |
|---|---|
| ↑/↓ | Met 15 min wijzigen, per uur zodra je ze ingedrukt houdt |
| ←/→ | Naar de volgende dag |
| Ⓛ | Naar maandag–vrijdag kopiëren |
| Ⓡ | Naar het weekend kopiëren |
| Ⓨ | Geen limiet |
| Ⓧ | Een exacte duur (*Een duur invoeren…*: ↑/↓ per 15 min, per uur zodra je ze ingedrukt houdt, Ⓛ/Ⓡ per 5 min, met OK geselecteerd) |
| Ⓐ of Ⓑ | Het bewerken beëindigen (Ⓐ zegt welke dag: *Klaar met maandag*; er is nog niets opgeslagen) |

- Met aanraken wordt een aangetikte dag bewerkt, waarna een tik op de boven- of onderkant hem met 15 min wijzigt.
- De wijzigingen worden samen opgeslagen, met **+** of *Opslaan*, zoals in de editor per dag (de bevestiging toont de gewijzigde dagen, voor → na); *Verwerpen* draait ze terug. De wijzigingen blijven staan als je naar een ander scherm gaat, ook naar de editor per dag; sluit je PlayGuard terwijl er nog wijzigingen openstaan, dan vraagt het of je ze wilt opslaan.
- In de balk van elke dag de tijd die de laatste keer op die dag van de week is gespeeld (vandaag inbegrepen, alle accounts). Boven de limiet is de balk vol en de bovenkant koraalrood, voor hetzelfde deel als de tijd boven de limiet van de gespeelde tijd is; een legenda onder de week zegt dat (*limiet overschreden*), en ook de limiet staat in koraalrood. De dagen na vandaag tonen het spelen van vorige week, vager (geselecteerd: *Vorige vrijdag: 2 u 10 gespeeld van 2 u*).
- Een gewijzigde dag die nog niet is opgeslagen heeft zijn limiet in oranje en een oranje rand om zijn balk; onder de week de cijfers van de geselecteerde dag (*donderdag: 1 u 20 gespeeld van 2 u*).
- Boven de week, in oranje, een bereikte limiet en wat de console dan doet, of een console die geen speeltijd telt.
- `0` minuten betekent *die dag niet spelen*; *Speeltijdlimiet verwijderen* zet de timer uit.

### De regels, elk op één regel

Elke regel zegt wat er is ingesteld en opent een eigen kort scherm; wat nu geen effect heeft, wordt niet getoond. Met een zijbalk (*Boréale*, *Native*) komt de week eerst, boven de regels; de andere uiterlijken hebben hem in *Limieten per dag*, en *Horizon* ook in zijn *Regels*.

- **Limieten per dag ›** de week, bewerkt zoals hierboven, met de snelle instellingen: *Elke dag dezelfde limiet*, *Maandag t/m vrijdag…*, *Weekend…* (een korte lijst of een exacte duur, *Een duur invoeren…*), en de **profielen**. Er wordt niets geschreven vóór *Opslaan*. Zolang *Alle games blokkeren* aan staat, zegt de regel dat en opent hij *Bescherming*, waar je het uitzet.
- **Weeklimiet ›** een budget voor de hele week ([hieronder](#weeklimiet)). De Boréale-agent voert dit en de oogpauzes uit: als hij niet is geïnstalleerd, zegt de regel *Agent installeren* en opent hij *Verbindingen › Onderdelen*; een eerder ingestelde limiet of eerder ingestelde pauzes blijven bewaard en tonen *niet toegepast* in oranje.
- **Bedtijd ›** het alarm, per dag van de week, en vanaf wanneer er weer gespeeld mag worden ([hieronder](#bedtijdalarm)).
- **Als de tijd om is**: de software onderbreken of alleen waarschuwen; getoond zodra er een limiet of bedtijd is ingesteld. Wat elke keuze doet, staat in de hulp. Wie *Software onderbreken* kiest terwijl de oogpauzes aan staan, krijgt te lezen dat ze dan niet meer werken.
- **Oogpauzes ›** ([hieronder](#pauzes-voor-de-ogen)): niet getoond zolang de timer de software onderbreekt, tenzij ze aan staan (in oranje: dan doen ze niets).
- **Extra tijd ›** de aangeboden tijden en het terugzetten van de gewone limiet.
- **Netwerkklok ›** en of hij nauwkeurig is, omdat de limieten erop rekenen ([hieronder](#netwerkklok)).
- **Geavanceerd ›** de acties van de debugklasse, en *Limiet verwijderen* (via de geschiedenis ongedaan te maken).

Elke bevestiging toont de dagen die veranderen, voor → na. Zolang ouderlijk toezicht tijdelijk ontgrendeld is, wordt speeltijd *mogelijk* niet geteld: dat is nog een open vraag ([docs, in het Engels](../parental-controls.md#still-open)).

### Pauzes voor de ogen

*Speeltijdtimer › Oogpauzes* vraagt om een pauze na een tijd aaneengesloten spelen (*Herinner me na*: uit, 30, 45, 60 of 90 min, of een andere duur van 5 min tot 4 u), voor een pauze die vanaf een minimale lengte meetelt (*Een pauze duurt minstens*: 5, 10 of 15 min, of een andere van 1 min tot 1 u, altijd korter dan de speeltijd). Een typische dag: twee uur in vier blokken van 30 minuten, met 5 minuten ertussen. In de ontwikkelaarsmodus krijgen de lijsten korte waarden erbij (2, 5 en 10 min voor de speeltijd, 1 en 2 min voor de pauze) en neemt *Anders…* een speeltijd vanaf 2 min, om de pauzes zonder wachten te proberen; de console houdt zijn limieten in hele minuten, dus niets onder een minuut.

- **Hoe het werkt.** De console heeft één limiet per dag en er kan niets over een game worden getekend, dus de herinnering is het eigen bericht *Tijd is om* van de console: de Boréale-agent zet de limiet van de dag op het einde van het lopende blok, en daarna terug zodra er een pauze is genomen of de game erna is doorgegaan (een speeltijd later komt de volgende herinnering). Een pauze is dat de speeltijd minstens de duur van de pauze niet oploopt, om welke reden ook: het HOME-menu, de slaapstand of de console uitgeschakeld. Tijd in slaapstand telt niet als spelen, dus rusten in slaapstand kost niets. Komt de echte daglimiet eerst, dan is dat gewoon de limiet.
- **Heeft *Als de tijd om is › Alleen waarschuwen* nodig**, anders zou de console de game bij elke herinnering stoppen (het scherm zegt dat), en het alarm "Tijd is om" aan (*Speeltijdtimer › Geavanceerd*), anders toont de console geen bericht. De agent moet geïnstalleerd zijn (*Verbindingen › Onderdelen*): PlayGuard draait niet terwijl er op de console wordt gespeeld.
- **De app Nintendo Switch Ouderlijk toezicht ziet de limiet veranderen** bij elk blok: ongeveer één schrijfactie per blok, vier voor twee uur in blokken van 30 minuten.
- **Waar het wordt bewaard:** in `rules.json` van de map van het systeem (`breaks`, [formaten](../contributing/formats.md)), elke keer opnieuw gelezen, dus een wijziging vanuit Home Assistant (*Pause interval*, *Pause length*) is de getoonde. De eerste keer wordt het bestand begonnen met de huidige week van de console als de week die de ouder heeft ingesteld.

### Profielen

- **Profielen** opgeslagen op de SD-kaart: een profiel toepassen (een profiel dat al geldt, zegt dat gewoon), bewerken, hernoemen of verwijderen; de huidige limieten opslaan of een nieuw profiel maken.
- Elke naam, in elk schrift (*École*, *周末*, *Выходные* …) — een naam zonder Latijnse letters krijgt een eigen bestandsnaam, en twee namen die hetzelfde bestand zouden opleveren, worden opgemerkt.
- **Gepland profiel** (*Profielen › Gepland profiel*): *Met Home Assistant*. PlayGuard draait alleen terwijl het open is, dus kan het niet zelf op de juiste dag van profiel wisselen: Home Assistant doet dat wel, vanuit een agenda of de schoolvakanties, zodra *Verbindingen › Home Assistant* de console ermee verbindt (een automatisering die zijn keuzelijst *Profiel* instelt; [de Home Assistant-handleiding](../home-assistant.md), in het Engels). Een profiel dat met een eerdere versie is gepland, wordt nog steeds aangeboden als zijn periode begint, en de regel wijzigt, verwijdert of beëindigt het nog steeds.

### Bedtijdalarm

- Het tijdstip van het alarm (16:00 tot 23:45, of *Uit*) en wanneer er weer gespeeld mag worden (05:00 tot 09:00), elke dag hetzelfde, ingesteld met de stick: omhoog en omlaag een kwartier, L en R een uur.
- Of, met *Per dag* (Ⓨ ook in het dialoogvenster van het alarm), voor maandag tot vrijdag, het weekend of één dag, terwijl de andere dagen hun eigen tijd houden (elke groep dagen met het tijdstip erbij). Als de dagen verschillen, geeft de regel elke groep dagen, en de week in *Speeltijdtimer* toont het alarm van elke dag onder de naam ervan.
- De plek ervan in de instellingen van de speeltijdtimer, afgeleid uit de instellingen van de smartphone-app, is op een console geverifieerd (22.0.0); PlayGuard wijzigt het toch pas als de console meldt wat PlayGuard daar leest, controleert na de wijziging het antwoord van de console en zet de vorige instellingen terug als dat afwijkt.

### Instellingen voor extra tijd en Geavanceerd

- **Extra tijd:** de aangeboden hoeveelheden (+15/+30/+1 u, +10/+20/+30 min …) en de gewone limiet zonder vragen terugzetten na *Vandaag niet meer spelen* (extra tijd wordt altijd zonder vragen teruggezet). Beide gebeuren de volgende keer dat PlayGuard wordt geopend, vanaf de volgende dag: een console waarop het niet wordt geopend, houdt de limiet van die dag.
- **Geavanceerd ›**, een eigen scherm: *Limiet verwijderen*, als laatste en apart, zodra een dag er een heeft; de schakelaar voor de acties van de debugklasse en, zolang die aan staat, het alarm "Tijd is om" aan/uit en het aftellen pauzeren / hervatten. Met dezelfde schakelaar kan een back-up of de geschiedenis het alarm terugzetten. Met *Als de tijd om is › Alleen waarschuwen* is dat alarm het enige dat zegt dat de tijd om is: het heeft dan geen schakelaar en blijft aan. PlayGuard zet het aan als je *Alleen waarschuwen* kiest, en vanzelf als het merkt dat het uit staat (het zegt dat, en de geschiedenis bewaart het).

### Weeklimiet

*Weeklimiet ›*, een eigen scherm, stelt een speeltijdbudget in voor de hele week, naast de limiet van elke dag: hooguit 1 u per dag en 5 u in de week, bijvoorbeeld, met de dagen vrij te kiezen. Geen van beide limieten wordt overschreden.

- Het budget is *Uit*, 3 u, 5 u, 7 u, 10 u of een andere duur; het wijzigen vraagt om de pincode zoals elke verhoging van een limiet. De week begint op de dag die *Voorkeuren › Taal en kalender › De week begint op* geeft.
- Het scherm toont wat er deze week is gespeeld (alle accounts) tegenover het budget, wat er over is, en de dagen die het budget verlaagt (*Donderdag: 40 min in plaats van 1 u*). Is er niets meer over, dan stopt het spelen tot de eerste dag van de week.
- De console bewaart maar één limiet per weekdag, dus het budget werkt door de limiet van een dag te verlagen: de limiet van vandaag is de kleinste van die van de dag zelf en wat er van de week over is, en de komende dagen worden vooruit verlaagd, zodat middernacht gedekt is. De agent (de module op de achtergrond) doet het, één keer per dag en elke keer dat het budget verandert; zonder hem houdt niets de week binnen het budget: het scherm zegt dat en biedt aan hem te installeren, het budget voor later te bewaren of het uit te zetten, maar niet om een ander te kiezen.
- Zolang er een budget geldt, is de week in *Speeltijdtimer* de week die je hebt ingesteld, niet die welke het budget heeft verlaagd; opslaan bewaart ook de week die het budget ervoor vasthoudt (de limieten liggen nooit boven het budget). *Uit* zet je week meteen terug. Een week die op een andere manier is ingesteld (*Elke dag dezelfde limiet*, de limiet van vandaag, een profiel, een back-up, iets ongedaan maken vanuit de geschiedenis, *Limiet verwijderen*) wordt ook de week die jij hebt ingesteld, en de vraag zegt wat de weeklimiet ervan overlaat. De app Nintendo Switch Ouderlijk toezicht ziet de limiet van de dag veranderen.
- De instellingen staan in `nand/<system>/rules.json` (`week_budget_min`, `week_first_day`), gelezen door de agent; de Geschiedenis vermeldt de schrijfacties als *Weeklimiet*.
- Home Assistant stelt het in met het getal *Weekly limit* (minuten, 0 = geen) en ziet *Played this week* en *Left this week*. De opdracht wijzigt alleen het budget, of PlayGuard nu open is of de agent haar aanneemt; de limieten volgen bij de volgende lezing van de agent (binnen een minuut). Een daglimiet, een week of een profiel dat Home Assistant stuurt, wordt de week die jij hebt ingesteld, net als op de console, en de weeklimiet houdt de dagen er nog steeds onder.

### Netwerkklok

*Netwerkklok ›*, een eigen scherm — de klok waarop de speeltijdtimer vertrouwt. Een console die de servers van Nintendo nooit bereikt, houdt deze klok onnauwkeurig, en dat verstoort de speeltijdtimer.

- **Consoleklok en netwerkklok**, tijdzone, nauwkeurigheid. Als de DNS-omleiding van Atmosphère (`atmosphere/hosts`) de tijdserver van Nintendo (`aauth-lp1.ndas.srv.nintendo.net`) ergens anders heen stuurt, kan de console zijn netwerkklok niet meer zelf instellen: dit scherm, de melding bij de bel en de kaart op *Vandaag* zeggen dat en verwijzen naar de meting hieronder.
- **Kies een openbare NTP-server** (≈ 50 ingebouwd, per regio, of je eigen server).
- **Meten** tegen 3 servers (mediaan; een oranje waarschuwing als ze het oneens zijn): een dialoogvenster toont het resultaat — hoeveel de netwerkklok voor- of achterloopt, groot, de tijd van de servers naast die van de netwerkklok, het antwoord van elke server — en stelt de netwerkklok van daaruit in. Een meting blijft 2 minuten bruikbaar, met een aftelling onder *Netwerkklok instellen* (niet aangeboden zolang de console de internettijd niet volgt, omdat ze het zou weigeren). De bevestiging zegt het: de klok wijzigen zet de speeltijd van vandaag terug op nul, dus de hele limiet is weer beschikbaar.
- **Een controle van de netwerkklok bij het opstarten**, standaard aan (*Netwerkklok › Netwerkklok controleren bij het opstarten*): een te-doen bij de bel en een korte melding als hij een minuut of meer afwijkt, vanaf 5 s alleen een info bij de bel; hij stelt de klok nooit in. *Netwerkklok* toont bij het openen diezelfde meting, zonder opnieuw te hoeven meten. Onder de netwerkklok staat hoeveel hij afwijkt van de tijdserver die erbij genoemd wordt, in oranje vanaf 5 s, en rechts de tijd van die server zelf, die ernaast meeloopt (een streepje tot er is gemeten). De consoleklok volgt de netwerkklok zolang *Klok synchroniseren via internet* aan staat: dan vormen ze samen één kaart, *Console*. Staat dat uit, of verschillen ze, dan heeft elk een eigen kaart. *niet gesynchroniseerd* is iets anders: de console zegt zelf dat haar netwerkklok niet door de server van Nintendo en ook niet door PlayGuard is ingesteld, hoe goed hij ook loopt. *Speeltijdtimer › Netwerkklok* zegt ook of hij nauwkeurig is.

#### Geen enkele server antwoordt

Op een console zonder internet wordt *Consoleklok gebruiken* aangeboden in het dialoogvenster van het resultaat, en *Netwerkklok instellen op de consoleklok* onder de meting (en op de kaart van de netwerkklok op *Vandaag*, nadat de meting daar mislukt), achter dezelfde bevestiging.

- PlayGuard heeft niets anders om de consoleklok mee te vergelijken: de bevestiging toont de tijd ervan en vraagt je die eerst met een telefoon of een horloge te controleren, en een consoleklok van vóór 2026 (nooit ingesteld) wordt geweigerd.
- Met *Klok synchroniseren via internet* uit blijft de consoleklok waar hij is, en als je die instelling daarna aanzet, springt hij niet meer; staat ze aan, dan volgt de consoleklok de netwerkklok al, dus zegt de bevestiging dat je haar moet uitzetten en de tijd met de hand moet instellen als die verkeerd is.
- Alleen de klok wordt geschreven, niet het ouderlijk toezicht, dus er hoeft niets te worden ontgrendeld (de pincode van *PlayGuard beveiligen met de pincode* geldt nog wel); zoals elke klokwijziging zet het de speeltijd van vandaag terug op nul.
- Nog niet op een console geprobeerd.

## Bescherming — leeftijdsbeperkingen, de pincode, ontgrendelen, homebrews

*[Probeer het in de simulator ›](https://guard.boreale.dev/simulator/?tab=protection&utm_source=github&utm_medium=docs)*

Eén regel per onderwerp, met de status aan het eind; elke regel opent een eigen kort scherm, en wat nu geen effect heeft, wordt niet getoond.

- **Leeftijdsbeperkingen ›** het geldende niveau ([hieronder](#leeftijdsbeperkingen)).
- **Pincode ›** ingesteld of niet; in oranje als er iets van je nodig is (geen pincode, een makkelijk te raden pincode, PlayGuard dat zonder pincode opent).
  - **Op het pincodescherm:** de pincode instellen of wijzigen (pincodescherm van het systeem), tonen, PlayGuard ermee beveiligen, er opnieuw om vragen, ouderlijk toezicht pauzeren zolang je in PlayGuard bent. Zonder pincode alleen de manier om er een in te stellen.
  - **Pincode tonen**: na een waarschuwing en de pincode zelf, die elke keer wordt gevraagd; vastgelegd in de geschiedenis, daarna wordt een nieuwe pincode aangeboden.
- **Alle games blokkeren**, een schakelaar ([hieronder](#alle-games-blokkeren)).
- **Beveiligde homebrews ›** de homebrews in het HOME-menu, welke ervan om de pincode vragen, en de vergrendeling van het homebrewmenu zelf ([hieronder](#forwarders)). De regel zegt *Menu vergrendeld* of *Menu open*; niets zonder pincode.
- **App Ouderlijk toezicht ›** alleen zolang hij gekoppeld is; in oranje als de volgende synchronisatie de limieten zou overschrijven.
- **Tijdelijk ontgrendelen:** heft elke beperking op tot je ze weer inschakelt of tot de console opnieuw start. Niet getoond zonder pincode, en ook niet zolang er al ontgrendeld is.
- **Geavanceerd ›** *Ouderlijk toezicht na een wijziging weer inschakelen* (of PlayGuard ouderlijk toezicht vanzelf weer inschakelt meteen na een wijziging waarvoor het ontgrendeld moest worden, standaard aan; staat het uit, dan zegt de regel *Blijft uit na een wijziging* in oranje) en, als laatste en apart, [*Ouderlijk toezicht wissen*](#ouderlijk-toezicht-wissen).

### Leeftijdsbeperkingen

*Bescherming › Leeftijdsbeperkingen*, een eigen scherm: wat de games mogen zijn en doen, los van de tijd.

- **Het beperkingsniveau:** Jong kind, Kind, Tiener en Aangepast naast elkaar als tegels, elk met wat het beperkt (een koraalrood hangslot voor beperkt, anders een groen vinkje, en de geïnstalleerde games die het blokkeert; Ⓐ stelt het in; geldt *Aangepast* al, dan opent Ⓐ de instellingen ervan); *Geen* eronder. Het geldende niveau zegt *✓ Huidig*; de blauwgroene rand staat alleen waar de focus is. Wat een niveau beperkt (leeftijdsgrens, berichten plaatsen, communicatie), wordt nog eens gemeld voordat het wordt ingesteld; *Geen* vraagt het in koraalrood, omdat het elke beperking opheft.
- **Aangepaste instellingen ›** leeftijdsclassificatie, berichten op sociale media en communicatie met anderen, op een eigen kort scherm; de regel staat er zolang *Aangepast* het geldende niveau is (die van een vast niveau staan in zijn tegel en veranderen alleen met het niveau). *Aangepast* komt terug met de instellingen die het had: ze worden opgesomd voordat het wordt ingesteld, daarna opent hun scherm.
- **Classificatie-instantie** (PEGI, ESRB, USK, CERO …): de lijst zegt voor welke landen elke instantie classificeert (PEGI: het grootste deel van Europa, ESRB: de Verenigde Staten, Canada en Latijns-Amerika, USK: Duitsland, PEGI BBFC: het Verenigd Koninkrijk…).
- **Geblokkeerde geïnstalleerde games:** hoeveel van de geïnstalleerde games het geldende niveau blokkeert op hun leeftijdsclassificatie (*3 van 15*), waarbij Ⓐ ze toont met hun classificatie (*PEGI 16*); de tegel van elk niveau zegt het ook (*Geblokkeerde games · 3*).
  - De classificaties zijn die van elke game zelf (de controlegegevens van de game, gelezen door de controle van de geïnstalleerde games bij het opstarten of via *Console › Geïnstalleerde games*), volgens de instantie die de console gebruikt.
  - Een game die deze instantie niet classificeert, telt niet mee, en ook de uitzonderingen die in de smartphone-app zijn ingesteld niet.
  - Het scherm van een game in Activiteit toont de classificatie, en *geblokkeerd op het huidige niveau* als dat zo is.
- **VR-modus.** De games die mogen communiceren staan ruw in het diagnoserapport, tot hun lijst wordt begrepen.

### Alle games blokkeren

*Bescherming › Alle games blokkeren*: één schakelaar die de limiet van elke dag op 0 zet, zodat er een pincode nodig is om een game te starten — een lichte blokkade zonder leeftijdsclassificatie of communicatiebeperkingen.

- Het blokkeert het starten van games, niet het HOME-menu, en heeft een pincode nodig: zonder pincode, of vóór firmware 21.0.0, wordt het niet getoond.
- De vorige limieten komen terug als je het uitzet.
- Zolang het aan staat, worden *extra tijd* en *vandaag niet meer spelen* geweigerd, en vervangen limieten die op een andere manier worden ingesteld (een profiel, een back-up, de geschiedenis…) het.

### PlayGuard beveiligen met de pincode

De pincode in PlayGuard zelf:

| Instelling | Effect |
|---|---|
| *Nooit* | Geen pincode in PlayGuard (de bel meldt het zolang de console er een heeft) |
| *Vóór een wijziging* | Iedereen kan kijken, alleen de ouder wijzigt iets |
| *Om PlayGuard te openen* (standaard bij een nieuwe installatie) | Een vergrendelscherm bij het opstarten |

- Eenmaal ingevoerd, geldt de pincode tot PlayGuard wordt gesloten; *Na 5 minuten opnieuw om de pincode vragen* (standaard aan) vraagt er daarna opnieuw om, en brengt het vergrendelscherm van *Om PlayGuard te openen* terug als PlayGuard na 5 min of langer op de achtergrond weer op de voorgrond komt.
- Gecontroleerd in de servicelaag, dus geen enkele wijziging slaat het over; opnieuw vergrendelen vraagt er nooit om. *Pincode tonen* vraagt er elke keer om, in elke modus en zelfs vlak nadat hij is ingevoerd, en een ontbrekend of beschadigd `config.json` geldt als *Om PlayGuard te openen*.
- De console toont boven haar pincodescherm het laatste beeld van de app, wazig: PlayGuard tekent daarvoor een effen beeld in de kleuren van zijn thema, met de reden waarom de pincode wordt gevraagd (*Om PlayGuard te openen*, *Om een instelling te wijzigen*, *Om de pincode te tonen*), zodat het beveiligde scherm er niet achter te zien is.
#### De pincode pauzeert ouderlijk toezicht zolang je in PlayGuard bent

- Alleen met *Bescherming › Pincode › Ouderlijk toezicht pauzeren zolang ik in PlayGuard ben* aan (standaard aan; staat het uit, dan laat het invoeren van de pincode ouderlijk toezicht zoals het is, en telt de tijd in PlayGuard als speeltijd). Aanzetten vraagt om de pincode.
- Zodra de pincode is ingevoerd (het vergrendelscherm van *Om PlayGuard te openen*, de eerste wijziging met *Vóór een wijziging*, de weg terug vanaf het kinderscherm…), ontgrendelt PlayGuard ouderlijk toezicht tijdelijk, zodat de tijd die je erin doorbrengt niet van de speeltijd van het kind afgaat; *Vanuit een game geopend* verdwijnt uit Vandaag.
- De pil in de kopregel zegt *Ouderlijk toezicht gepauzeerd*, in blauwgroen; erop tikken legt uit wat dat is, met *Nu weer aanzetten* (daarna niet opnieuw gepauzeerd tot de pincode weer wordt ingevoerd). Vandaag toont de dag zoals die voor het kind is, en de tegel Beveiliging zegt *Ouderlijk toezicht gepauzeerd*, zonder waarschuwing.
- Het gaat vanzelf weer aan zodra PlayGuard wordt verlaten (HOME-menu, slaapstand) of gesloten, ook via het HOME-menu (het afsluiten wacht erop), en zolang het kinderscherm of het vergrendelscherm wordt getoond. Terug in PlayGuard, terwijl de pincode nog geldt, pauzeert het weer.
- Niet vanuit het album (de tijd telt daar niet, en er kan een game open blijven op de achtergrond), niet in alleen-lezen-modus, en nooit bovenop een ontgrendeling met *Tijdelijk ontgrendelen*, die blijft zoals ze is.
- Vastgelegd zoals elke ontgrendeling: stopt PlayGuard zonder opnieuw te vergrendelen, dan vergrendelt het bij de volgende start opnieuw, en een herstart van de console doet het vanzelf. Het steunt erop dat de tijd niet telt zolang er ontgrendeld is, afgeleid maar nog niet gemeten ([hieronder](#wat-telt-als-speeltijd)).
- **Het homebrewmenu vergrendelen** doe je in *Bescherming › Beveiligde homebrews › Homebrewmenu*, na de controles (zie [Forwarders](#forwarders)); aangeboden zodra er een pincode is, omdat de vergrendeling erom vraagt.
- **Afsluiten** terwijl ouderlijk toezicht nog ontgrendeld is, vraagt of het weer moet worden vergrendeld (*Weer inschakelen en afsluiten* sluit ook de game waarboven PlayGuard werd geopend, terug naar het HOME-menu in plaats van hbmenu); wordt PlayGuard in plaats daarvan via het HOME-menu gesloten, dan vergrendelt het bij de volgende start opnieuw, en een herstart van de console vergrendelt vanzelf. De eigen pauze van PlayGuard vraagt niets: die eindigt wanneer PlayGuard sluit.

### Smartphone-app

- Op een eigen scherm (*Bescherming › App Ouderlijk toezicht*): of de app Nintendo Switch Ouderlijk toezicht gekoppeld is, de laatste synchronisatie, en **ontkoppelen** (anders overschrijft de volgende synchronisatie de limieten die hier zijn ingesteld: zolang de app gekoppeld is, vermeldt elke wijziging die PlayGuard laat bevestigen dat).
- Als de DNS-omleiding van Atmosphère (`atmosphere/hosts`) de server voor ouderlijk toezicht van Nintendo ergens anders heen stuurt, kan de app niet synchroniseren: PlayGuard toont dan hier *synchronisatie geblokkeerd (DNS)* en noemt de app nergens anders (geen opmerking in de dialoogvensters, geen melding bij de bel, geen stap in de eerste stappen, geen pil op *Vandaag*, geen hulp bij het ontcijferen, en bij het ontkoppelen wordt niet gezegd wat de app zou overschrijven).
- Zolang de app gekoppeld is en kan synchroniseren, opent *Vóór het ontkoppelen: twee instellingen ontcijferen* de vergelijking van het blok (zie [CONTRIBUTING.md](../../CONTRIBUTING.md#no-code-needed), in het Engels).

### Ouderlijk toezicht wissen

*Bescherming › Geavanceerd*. Twee bevestigingen, onomkeerbaar; eerst wordt een back-up van de instellingen opgeslagen.

### Forwarders

*Bescherming › Beveiligde homebrews*: een homebrew in het HOME-menu, met zijn icoon en zijn naam, van daaruit gestart als een game (een NRO-forwarder, zoals sphaira ze maakt), en wat om de pincode vraagt.

- **De lijst per groep:** die van PlayGuard zelf, de andere die het heeft gemaakt (beveiligd of niet, in één kaart), die een andere app heeft gemaakt, die niet meer in het HOME-menu staan. Een woord aan het eind van elke regel: *Pincode*, *Pincode, met eigen regels* (uren of de daglimiet), *Zonder pincode*, of wat aandacht vraagt, in oranje (gepauzeerd, `.nro` weg, opnieuw te maken). Een beveiligde heeft een hangslot op zijn icoon (een vinkje voor een menu dat werkend door zijn poort is gezien), een die hier zonder de pincode is gemaakt een open hangslot in oranje.
- **Daaronder twee regels, elk een scherm:** *Homebrewmenu ›* (vergrendeld of open, in oranje als het vergrendeld is en er iets mis is) en *Regels ›*, zodra een homebrew om de pincode vraagt. Zonder pincode op de console komt *Pincode instellen* eerst.
- **Het scherm van het homebrew-menu** begint met een kaart: vergrendeld of open, zijn wegen terug (de forwarder van PlayGuard, de beveiligde menu's, die nog nooit vanuit het HOME-menu zijn gestart), wat het nog zonder de pincode opent, en of de herstel-sysmodule is geïnstalleerd. Ⓐ erop toont wat eraan te doen is, elk met één druk (de volgende stap naar een vergrendeling, een forwarder die het zonder de pincode opent beveiligen of verwijderen, *Alles opnieuw installeren*). Daaronder: *Homebrewmenu vergrendelen*, *Alle forwarders beveiligen met de pincode* zolang een hier gemaakte zonder start, *Homebrewmenu controleren* en *Noodblad*.
- **Ⓨ** opent dit deel van de handleiding (een QR-code). Na het verwijderen of vergeten van een forwarder, of het wijzigen van zijn uren zonder de pincode, *Vraag om de pincode* of *Dicht zodra de speeltijd van vandaag op is*, kan **ZR** hem nog een paar seconden terugzetten (opnieuw geïnstalleerd met hetzelfde programma-ID, of de instelling zoals ze was).
- **PlayGuard** met één druk, zolang het niet in het HOME-menu staat: zijn eigen icoon en naam, waarbij de forwarder de `.nro` start waarvandaan PlayGuard is geopend.
- **Andere homebrew**: elke `.nro` in de map `/switch` van de SD-kaart (en één map dieper), van A tot Z met uitgever, versie en map, de al in het HOME-menu staande gemarkeerd, waarbij eerst om de naam wordt gevraagd (die van de `.nro` zelf, om te houden of te wijzigen), en daarna bevestigd met wat het HOME-menu zal tonen: het icoon, de naam en de uitgever. Het icoon is dat van de `.nro`, omgezet naar de JPEG van 256 × 256 die het HOME-menu toont als het een andere grootte heeft of een PNG is (een controller in de plaats ervan als de `.nro` er geen heeft), zoals sphaira dat doet. Een pad met een spatie wordt tussen aanhalingstekens aan de homebrew doorgegeven. Een **32-bits** `.nro` (een die begint met een A32-sprong, zeldzaam: de loader van de forwarder start alleen 64-bits programma's) wordt meteen geweigerd, met de reden, voordat PlayGuard iets vraagt: zijn forwarder zou in het HOME-menu staan en nooit openen. Daartoe horen de drie 32-bits indelingen van de Xenosphere-homebrews (een `XEN0`-record in de MOD0 van de `.nro`: Vita32, Ctr32, Big32), die een 32-bits loader nodig hebben die de forwarder van PlayGuard niet heeft. De vierde, **Low39** (een 64-bits programma in een adresruimte van 39 bits), wordt geaccepteerd, en zijn forwarder wordt ervoor gemaakt: een adresruimte van 39 bits en vier cores. Een homebrew die op drie cores is ingesteld, start rechtstreeks vanuit een forwarder met vier cores, en andersom: de loader start de `.nro` in zijn eigen proces en start niets opnieuw.
- **De forwarders in het HOME-menu**, elk met zijn icoon: die PlayGuard heeft gemaakt (Ⓐ: details, naam wijzigen, uitgever wijzigen, versie wijzigen, naam, uitgever en versie van de `.nro` gebruiken, opnieuw installeren, verwijderen) en die een andere app heeft gemaakt (details, verwijderen). Ⓐ opent een blad in secties (*Deze forwarder*, *Bij het starten*, *Beveiliging*, *Installeren en verwijderen*) onder zijn icoon en zijn staat, elke regel met zijn icoon en wat er nu is ingesteld (zijn uren; een schakelaar voor *Vraag om de pincode*, *Dicht zodra de speeltijd van vandaag op is* en elke startoptie), *Verwijderen* in rood; B of een aanraking erbuiten sluit het. *Details* toont zijn regels op dezelfde manier, en daarna zijn uitgever, versie, `.nro` en programma-ID; Ⓐ op een regel (of de uitgever) wijzigt die, zoals in het blad. Een forwarder waarvan de `.nro` weg is, meldt dat; een die in de systeeminstellingen is verwijderd, blijft in de lijst staan tot hij opnieuw wordt geïnstalleerd of vergeten. Opnieuw installeren houdt zijn programma-ID, dus het item in het HOME-menu wordt vervangen, niet verdubbeld; een forwarder die een ander hulpmiddel voor dezelfde `.nro` heeft gemaakt, wordt ook vervangen. *Versie wijzigen* stelt de versie in die het HOME-menu ervoor toont (afdrukbare tekens, hoogstens 15; leeggemaakt komt die van de `.nro` terug), en *Naam, uitgever en versie van de .nro gebruiken* geeft na een naamswijziging terug wat de `.nro` over zichzelf zegt; beide houden het programma-ID, het icoon, de beveiliging en haar regels, en elk wordt in het logboek genoteerd.
- **Opslaan als NSP-bestand** (Ⓐ › *Opslaan als NSP-bestand*, voor een forwarder die PlayGuard heeft gemaakt): de forwarder zoals hij nu is (icoon, naam, uitgever, beveiliging en regels) geschreven als `.nsp` in `config/boreale/playguard/nsp/`, genoemd naar zijn naam en programma-ID, om te bewaren of in een ander hulpmiddel te openen. Er wordt niets geïnstalleerd of onthouden; een elders geïnstalleerde NSP start alleen met dezelfde signaturepatches. Eerst helemaal geschreven en dan hernoemd, zodat er na een stroomuitval nooit een afgekapt bestand onder zijn naam staat.
- **Beveiligd met de pincode** (Ⓐ › *Beveiligen met de pincode*, voor een forwarder die PlayGuard heeft gemaakt, behalve zijn eigen): gestart vanuit het HOME-menu opent de forwarder eerst een kleine poort (`config/boreale/playguard/gate.nro`, een paar honderd kilobyte die PlayGuard uit zijn eigen bestanden schrijft), die meteen het pincodescherm van de console toont, en daarna de homebrew zodra de pincode klopt; B gaat daar terug naar het HOME-menu. Rond het pincodescherm dat van de poort zelf: het icoon en de naam van de homebrew, *Protected by PlayGuard*, en hoe het afliep (starten, binnen zijn vrije uren, pincode niet ingevoerd), opgebouwd als het laadscherm van PlayGuard, in zijn taal en thema (*Voorkeuren*) (`make gate-preview` tekent het op een computer). Hij houdt zijn programma-ID en zijn icoon, en de wijzigingsgeschiedenis vermeldt het. Zijn regel zegt *Pincode*, of *Pincode, met eigen regels* zodra hij die heeft; *Details* (Ⓐ) somt ze op. Er moet een pincode op de console staan. *Niet meer om de pincode vragen* vraagt er eerst om, wat *PlayGuard beveiligen met de pincode* ook zegt, en dat geldt ook voor hem verwijderen en hem opnieuw maken zonder de pincode (*Een forwarder toevoegen* voor dezelfde `.nro`). Het beveiligt alleen het icoon in het HOME-menu: de `.nro` start nog steeds vanuit het homebrew-menu, tenzij dat vergrendeld is (hieronder). Een forwarder die door een eerdere PlayGuard is beveiligd, start PlayGuard zelf als zijn poort, wat nog steeds werkt; *Alles opnieuw installeren* zet hem over op de kleine poort.
  - **Uren zonder pincode** (Ⓐ op een beveiligde): elke dag, maandag tot en met vrijdag of het weekend, van het ene uur tot het andere (ook over middernacht heen), of *Maandag tot vrijdag, en het weekend apart* (een tijdvak voor elk); *Details* zegt wanneer. Ze instellen vraagt om de pincode. Ze volgen de consoleklok, die de systeeminstellingen kunnen veranderen: zodra die meer dan 5 minuten van de netwerkklok afwijkt, vraagt de poort er toch om de pincode (*Geen vrije uren: de klok van de console wijkt af van de netwerkklok*), en ook wanneer de netwerkklok niet gelezen kan worden om dat te controleren (*Geen vrije uren: netwerkklok niet leesbaar*); *Speeltijdtimer › Netwerkklok* zet beide goed, ook op een console zonder internet.
  - **Uren waarop het nooit opent** (Ⓐ op een beveiligde), op dezelfde manier ingesteld: de poort zegt dan *Niet op dit moment* en de uren, en gaat terug naar het HOME-menu, ook als de pincode is ingevoerd (bedtijd voor homebrew). Ze gaan voor de uren zonder de pincode. Wijkt de consoleklok meer dan 5 minuten af van de netwerkklok, dan blijft hij dicht zodra een van beide klokken erin valt, en een pauze na weigeringen telt op de netwerkklok en op de doorlopende klok van de console (die geen instelling verzet), zodat de tijd verzetten ze niet omzeilt.
  - **Dicht zodra de speeltijd van vandaag op is** (Ⓐ op een beveiligde): als de speeltijdtimer van de console vandaag geen tijd meer heeft, zegt de poort *De speeltijd van vandaag is op* en gaat terug naar het HOME-menu, met of zonder pincode. Uit tenzij ingesteld.
  - **De regels staan in de forwarder, niet op de SD-kaart:** de uren, de daglimiet en de pauze na weigeringen gaan in de eigen gegevens van de forwarder (in de opslag van de console), zodat een computer geen vrije uren kan toevoegen door een bestand te bewerken; er één wijzigen maakt de forwarder opnieuw, in een paar seconden. De forwarder bewaart ook de SHA-256 van de poort (`config/boreale/playguard/gate-<hash>.nro`): een poort die op de SD-kaart is gewijzigd, wordt niet gestart (fout 2347-0100, [problemen oplossen](troubleshooting.md#een-beveiligde-forwarder-toont-fout-2347-0100)). Een forwarder die door een eerdere PlayGuard is beveiligd, leest zijn regels van de kaart: zijn uren zonder de pincode worden dan niet gerespecteerd, en de bel biedt *Opnieuw maken* aan.
  - **Een pauze na geweigerde pincodes** (*Regels › Pauze na geweigerde pincodes*): vijf weigeringen achter elkaar (B op het pincodescherm) en de forwarder vraagt er 15 minuten lang niet meer om, terwijl de poort zegt tot wanneer; 3, 5 of 10 pogingen en 15 minuten of een uur, of nooit. De bel zegt welke forwarder gepauzeerd is, zijn regel ook (tot wanneer); *Pauze opheffen* (Ⓐ erop, de pincode wordt gevraagd) laat hem meteen weer vragen. Elke pauze en elke opgeheven pauze staat in de wijzigingsgeschiedenis.
  - **Elke poging staat in de wijzigingsgeschiedenis**: geopend met de pincode, geopend binnen zijn uren, of geweigerd (B op het pincodescherm), op het tijdstip waarop het gebeurde; de pogingen van één soort op één dag voor één forwarder vormen één item, met hun tijdstippen. De poort noteert ze op de SD-kaart; PlayGuard leest ze bij zijn volgende start. *Back-ups › Tonen › Homebrew en forwarders* toont alleen deze, de forwarders en de vergrendeling.
  - **Pogingen deze week** (in *Back-ups › Wijzigingsgeschiedenis* en onder *Regels*): voor de laatste zeven dagen de openingen van elke forwarder, zijn weigeringen en op welke dagen, en de keren dat hij niet opende; vier weken bewaard. Als de weigeringen van deze week meer dan het dubbele zijn van die van de week ervoor (minstens vijf), meldt de bel dat.
  - **Het scherm van de poort zegt meer:** zijn uren zonder de pincode terwijl het erom vraagt, en de weigeringen van die dag tot dan toe (in oranje) terwijl het erom vraagt en na een weigering, onder *Vraag een ouder om de pincode in te voeren*. Na *Protected by PlayGuard* een icoon voor elke regel die hij meedraagt: een open hangslot (uren zonder de pincode), een vierkant (uren waarin hij nooit opent), een timer (de speeltijd van vandaag). Na een weigering probeert Ⓐ het opnieuw en gaat Ⓑ terug naar het HOME-menu (net als 15 seconden wachten), totdat de pauze na weigeringen begint. Het zegt ook tot wanneer hij zonder de pincode opent, wanneer een pauze afloopt (*over 12 min*), de resterende speeltijd van vandaag (met *Dicht zodra de speeltijd van vandaag op is*) en de foutcode als het pincodescherm niet kan openen. De rand van het icoon krijgt de kleur van hoe het afliep. Mocht de poort ooit blijven hangen op weg naar de homebrew, dan stopt hij na 10 seconden, terug naar het HOME-menu, in plaats van de console op zijn scherm te laten staan.
  - **Het openingsscherm** (*Regels › Openingsscherm*): gestart vanuit het HOME-menu opent de poort de homebrew eerst zoals PlayGuard zichzelf opent: gecentreerd op het nachtblauw met de wijzerplaat van Cadran rechts, het icoon van de homebrew boven een zachte blauwgroene gloed, zijn naam, *Protected by PlayGuard*, een balk die volloopt en onderaan het beeldmerk van PlayGuard met zijn draaiende ring. Daarna het pincodescherm van de console, en de homebrew meteen zodra de pincode klopt (binnen zijn vrije uren, direct na de balk). Het duurt 0,8 seconden, zoals de intro, tenzij ingesteld op 2, 3 of 5 seconden, of *Uit* (meteen het pincodescherm); Ⓐ of Ⓑ slaat de rest over, en opnieuw proberen na een weigering toont het niet nog eens. Het wordt bij elke start van de SD-kaart gelezen (`config/boreale/playguard/gate_wait.txt`), dus het wijzigen maakt de forwarders niet opnieuw.
- **Zijn icoon uit de bibliotheek van PlayGuard of uit het album** (Ⓐ › *Pictogram wijzigen*): eerst dat van de `.nro` en de 35 iconen van PlayGuard, één per soort homebrew (emulators, games, opslagdata, bestanden, installers, overlays, cheats, mods, streaming, video, muziek…, in de kleuren van PlayGuard), met vooraan het icoon dat de naam doet vermoeden (*Opslagdata* voor JKSV, *Emulators* voor RetroArch); dan de nieuwste 30 schermafbeeldingen van het album in een raster, elk als het icoon dat ze zou geven, het gebruikte aangevinkt, met X van het ene deel naar het andere; ernaast het icoon dat het HOME-menu nu toont en het icoon dat het zal tonen, de game waarin de schermafbeelding is gemaakt en wanneer (*Vandaag*, *Gisteren*, tot op de seconde als er twee in dezelfde minuut zijn gemaakt). L en R verschuiven het vierkant van het icoon over de schermafbeelding (vijf plaatsen, van de linkerrand tot de rechterrand), Y neemt weer dat van de `.nro`, A het geselecteerde: het wordt de JPEG van 256 × 256 voor het HOME-menu. Opnieuw installeren houdt het, met zijn kader. Een forwarder die met de pincode is beveiligd, draagt het schild van PlayGuard met een sleutelgat in de hoek van zijn icoon, welk icoon het ook is, op een hoek verlicht door het noorderlicht en met een fijne rand in zijn kleuren, zodat het HOME-menu laat zien welke PlayGuard bewaakt; de voorvertoning toont het ook.
- **Zijn pictogram uit de cover van een game** (Ⓐ › *Pictogram wijzigen*, het deel *Gamecovers (Atlas)*, na de pictogrammen van PlayGuard): de covers die [Atlas](https://atlas.boreale.dev/nl/?utm_source=github&utm_medium=docs) kent van de games die op deze console zijn gespeeld, de meest gespeelde eerst (hoogstens 40, één per game). Er wordt niets opgevraagd vóór *Covers tonen*, dat eerst zegt wat er wordt verstuurd: PlayGuard leest de hele coverlijst bij jsDelivr (een week bewaard), zonder een game te noemen; daarna vraagt het die covers aan [wsrv.nl](https://wsrv.nl/), een afbeeldingendienst. wsrv.nl ziet het IP-adres van de console en de gevraagde covers, en dus om welke games het gaat; geen account, speeltijd of console-ID. Elke cover wordt één keer gedownload en op de SD-kaart bewaard (`config/boreale/playguard/cache/atlas_covers`, hoogstens 32 MB, de oudste gaan eerst weg): wat er al staat, verschijnt de volgende keren meteen. De gekozen cover wordt gekopieerd naar `config/boreale/playguard/icons/atlas`, zodat opnieuw installeren hem behoudt, ook met een geleegde cache. Een homebrew heeft geen eigen cover in Atlas. De covers worden alleen hier aangeboden: de activiteit, de geïnstalleerde games en hun controles houden de oorspronkelijke pictogrammen. Gegevens van [IGDB.com](https://www.igdb.com/).
- **Zijn pictogram uit een afbeelding op de SD-kaart** (Ⓐ › *Pictogram wijzigen*, het laatste deel, *Afbeeldingen van de SD-kaart*): zet JPEG- of PNG-bestanden in `config/boreale/playguard/icons` op de SD-kaart (vanaf een pc of via FTP); ze verschijnen na het album als raster, op naam. Een afbeelding wordt het pictogram met zijn vierkant uit het midden (L en R verschuiven het langs een niet-vierkante afbeelding), geschaald naar 256 × 256 en weggeschreven als de JPEG van het HOME-menu; het voorbeeld toont het resultaat voordat A het bewaart, Y haalt dat van de `.nro` terug. Tot 40 afbeeldingen van hoogstens 8 MB en 4096 pixels per zijde worden gelezen; elk ander bestand (WebP, GIF, een document) blijft buiten beschouwing en wordt onder het raster geteld, en een onleesbare afbeelding meldt dat. De map wordt gemaakt als het blad opent, en zolang ze leeg is, zegt het blad waar de bestanden heen moeten.
- **Iconen en talen:** een icoon van een andere grootte, een PNG, of een JPEG met EXIF-gegevens of progressieve codering (het HOME-menu toont die als een "?") wordt een gewone JPEG van 256 × 256. De controlegegevens van de forwarder vermelden alleen Amerikaans Engels, de taal van zijn enige icoon: zo verschijnt het icoon op een console die op elke taal is ingesteld.
- **Bij het starten** (Ⓐ op een forwarder, zoals de forwarderopties van sphaira): *Bij het starten een gebruiker kiezen* (standaard uit) vraagt bij het starten wie er speelt, zoals een game dat doet, zodat zijn speeltijd in *Activiteit* die van die gebruiker is (het eigen profiel van een ouder laat de statistieken van het kind zoals ze zijn); de speeltijdlimiet van de console telt hem toch mee, wie er ook speelt, zoals hij elke game meetelt. *Schermafbeeldingen* en *Video-opname* (standaard aan) laten de opnameknop ze maken. Elke schakelaar vraagt om de pincode, maakt de forwarder opnieuw (hetzelfde programma-ID) en staat in de wijzigingsgeschiedenis; *Details* vermeldt ze.
- **Alle forwarders beveiligen met de pincode** en **Alles opnieuw installeren** (het icoon en de versie van een nieuwe `.nro`, de poort zoals deze PlayGuard hem meebrengt, een uit het HOME-menu verwijderde forwarder teruggezet): elk met één druk.
- **Homebrewmenu vergrendelen** (*Homebrewmenu ›*): noch het album noch een game die wordt gestart terwijl R ingedrukt wordt gehouden, opent nog het homebrew-menu, dus een homebrew start alleen nog vanaf zijn forwarder, die om de pincode kan vragen.
  - **Stap voor stap:** zolang het niet kan worden vergrendeld, toont Ⓐ de stappen, genummerd, de volgende in oranje en met één druk bereikbaar (*Volgende stap*): een pincode, de signaturepatches, de forwarder van PlayGuard, een homebrew-menu beveiligd met de pincode (sphaira als het in `/switch` staat, anders hbmenu, in één keer beveiligd gemaakt), één keer gestart vanuit het HOME-menu; de lijst komt terug na elke stap die een forwarder maakt.
  - Het vraagt twee wegen terug naar PlayGuard vanuit het HOME-menu: zijn eigen forwarder, en een forwarder van een homebrew-menu (sphaira of hbmenu, naar de naam van de `.nro`) beveiligd met de pincode, die elke homebrew, ook een homebrewwinkel, achter een pincode houdt. En een pincode op de console, en de signaturepatches die forwarders nodig hebben. Tot dan zegt Ⓐ wat er ontbreekt.
  - De weg terug via het menu telt zodra hij werkend is gezien: één keer gestart vanuit het HOME-menu, met de pincode ingevoerd bij zijn poort (het logboek van de poort zegt dat, gelezen als PlayGuard opent of vergrendelt). Een menu dat beveiligd is maar nooit zo is gestart, wordt als zodanig vermeld.
  - Vergrendelen toont de controles als lijst (een blauwgroen vinkje voor wat klaar is, een oranje of koraalrode driehoek voor wat dat niet is), en vraagt om Ⓐ 2 seconden ingedrukt te houden op *Vergrendelen* (of er een vinger op te houden), terwijl een balk zich vult; laat je eerder los, dan verandert er niets. Daarna komt het **herstelblad** (ook geschreven naar `config/boreale/playguard/rescue.html`, een pagina om op een computer te openen en af te drukken, in de taal van de interface, met de QR-code): hoe je het ongedaan maakt vanaf een computer, of met de herstel-sysmodule als die is geïnstalleerd, en een QR-code naar de hulp ([hieronder](troubleshooting.md#homebrewmenu-vergrendeld)); *Homebrewmenu controleren* heeft het ook.
  - Op emuMMC (of een sysMMC waarop een emuMMC is ingesteld) waarschuwt het dat de vergrendeling op de SD-kaart staat, zodat beide systemen haar lezen, terwijl de forwarders per systeem zijn: het andere systeem heeft geen van deze wegen terug.
  - Zolang het vergrendeld is, wordt het verwijderen van de eigen forwarder van PlayGuard, of van het laatste beveiligde menu (of het weghalen van zijn pincode), geweigerd: ontgrendel eerst. Het verwijderen van een van meerdere beveiligde menu's vraagt eerst om bevestiging, in koraalrood, met de namen van de menu's die overblijven.
  - Vóór het vergrendelen biedt het aan om de forwarders die PlayGuard heeft gemaakt en die nog niet beveiligd zijn, in één keer te beveiligen, en zegt het welke nog homebrew zouden starten zonder de pincode (een menu dat niet beveiligd is, of een dat een andere app heeft gemaakt), welke naar de SD-kaart schrijven (een bestandsbeheerder, een installer zoals Cyberfoil of Goldleaf, een FTP-server: die zouden het bestand van de vergrendeling kunnen wijzigen), en wanneer uLaunch is geïnstalleerd (dat start homebrew op zijn eigen manier, waar de vergrendeling niet bij komt).
  - Een pincode die op één dag drie keer of vaker is geweigerd bij de poort van een forwarder, wordt in de bel gemeld (welke forwarder, de dag, hoe vaak).
  - Als het schrijven van een bestand mislukt, zegt de foutmelding waarom wanneer dat te achterhalen is: de SD-kaart is vol, of er kan helemaal niets op worden geschreven (de schrijfbeveiligingsschakelaar, of de archiefbit die *Tools* van hekate herstelt). Een bestand voor de verbinding op afstand dat de SD-kaart weigert, of de versie van een zojuist geïnstalleerde module, wordt ook gemeld en met de reden in het logboek gezet.
  - *Homebrewmenu controleren* toont wat Atmosphère zal lezen (of het album en een game die met R is gestart het homebrew-menu openen), de wegen terug, de signaturepatches, de versie van Atmosphère waarop het is vergrendeld en de herstel-sysmodule; het diagnoserapport bevat hetzelfde. Niet vergrendeld, zegt het dat eerst en biedt het *Vergrendelen* aan, met de stappen die nog te doen zijn (het herstelblad blijft); bij een verouderde herstel-sysmodule de PlayGuard waarmee die kwam en hoe je hem vervangt (*Module bijwerken* als deze build hem meebrengt). Op emuMMC, of op sysMMC met een ingestelde emuMMC, zegt het dat het andere systeem de vergrendeling ook leest, zonder de forwarders die hier zijn geïnstalleerd.
  - Het zijn een paar regels aan het einde van `atmosphere/config/override_config.ini`, tussen twee opmerkingen van PlayGuard; de rest van het bestand blijft zoals het is, en wordt zoals het was bewaard in `config/boreale/playguard/override_config.ini.backup`. Atmosphère leest het bestand bij elke start van een programma: geen herstart nodig. Ontgrendelen haalt de regels weg en schrijft de eigen waarden van Atmosphère terug voor de sleutels die de rest van het bestand niet instelt (Atmosphère houdt wat het heeft gelezen tot de console opnieuw opstart).
  - Vergrendelen en ontgrendelen vragen om de pincode, wat *PlayGuard beveiligen met de pincode* ook zegt, en staan in de wijzigingsgeschiedenis. Zolang het vergrendeld is, controleert PlayGuard bij elke start of beide wegen terug er nog zijn; de bel meldt het als er een verdwenen is. Een vergrendeling die buiten PlayGuard uit het bestand is gehaald (een computer, een homebrew), wordt gemeld in de bel en de wijzigingsgeschiedenis; PlayGuard zet haar nooit vanzelf terug, want het bestand verwijderen is de weg terug vanaf een computer. Een forwarder verwijderen (Systeeminstellingen › Gegevensbeheer, waar geen pincode wordt gevraagd) heft de vergrendeling nooit op: het neemt alleen een weg terug weg.
  - Vanaf een computer: verwijder `atmosphere/config/override_config.ini` (of zet de back-up terug) en start de console daarna opnieuw op.
  - Met de herstel-sysmodule geïnstalleerd (optioneel, [sysmodule/README.md](../../sysmodule/README.md), in het Engels) heft een `RESCUE`-verzoek haar ook op bij het opstarten, en dat doet ook een update van Atmosphère sinds de vergrendeling (de signaturepatches kunnen achterlopen, en zonder die patches start geen enkele forwarder): de volgende start van PlayGuard meldt het, en biedt aan om opnieuw te vergrendelen.
- **Een forwarder die buiten PlayGuard is verwijderd** (in de systeeminstellingen): één keer gemeld in de wijzigingsgeschiedenis, en in de bel zolang dat zo blijft, met *Opnieuw installeren* of *Vergeten* in zijn regel.
- **Signaturepatches:** de console start een forwarder alleen met signaturepatches voor fs en loader (sys-patch of sigpatch-bestanden), met elk patroon toegepast dat sys-patch voor deze firmware heeft. Als ze ontbreken, of als sys-patch er een heeft overgeslagen (een oudere sys-patch op een nieuwere firmware), meldt het scherm dat boven de lijst, met wat er niet gepatcht is, en toevoegen, die van PlayGuard zelf maken of ze allemaal opnieuw installeren zegt eerst dat de forwarder nog niet zou starten: toch toevoegen (hij start zodra de patches er zijn), of annuleren. Het homebrewmenu vergrendelen wacht ook op ze (*Console › Informatie › Gamepatches* geeft de details). sigpatch-bestanden die naast sys-patch zijn achtergebleven, worden gemeld, en *Console › Informatie › Gamepatches* zet ze opzij (verplaatst, nooit verwijderd). Elke forwarder houdt de loader waarmee hij is gebouwd: en een beveiligde de badge die hij draagt: voor die van een oudere PlayGuard met een andere loader of badge wordt aangeboden ze opnieuw te maken (de bel, *Bescherming › Beveiligde homebrews*). De `.nro` blijft waar hij is; een forwarder verwijderen raakt hem nooit aan.
- **Speeltijd:** gestart vanaf zijn icoon draait een homebrew als een game: de speeltijdtimer telt hem mee en schort hem op zoals elke game zodra de tijd om is, en *Activiteit* toont hem. PlayGuard blijft bereikbaar via het homebrew-menu.
- **In de back-ups van de instellingen** (*Back-ups*): wat PlayGuard heeft gemaakt en of het homebrew-menu vergrendeld was. Een back-up terugzetten biedt, na de rest, aan om de forwarders terug te zetten die niet meer in het HOME-menu staan (beveiligd zoals ze waren, met hun uren en icoon); een vergrendeling wordt alleen gemeld, en moet hier opnieuw worden ingesteld.
- Elke wijziging vraagt om de pincode als *PlayGuard beveiligen met de pincode* dat doet, wordt in de alleen-lezenmodus geweigerd en staat in de wijzigingsgeschiedenis. Wat PlayGuard heeft gemaakt, wordt per systeem (sysMMC / emuMMC) bewaard, in `forwarders.json`.

## Console — de geïnstalleerde games, wat de console draait

*[Probeer het in de simulator ›](https://guard.boreale.dev/simulator/?tab=console&utm_source=github&utm_medium=docs)*

Drie regels, elk met de status aan het eind, in oranje als er iets moet worden nagekeken:

- **Systeemversies**: de firmware, of waarvan een nieuwere release uit is. Een eigen scherm: de firmware, Atmosphère, hekate als het op de SD-kaart staat en sys-patch als het is geïnstalleerd; Ⓐ opent de release-opmerkingen van elk.
- **Games**: hoeveel games de laatste controle heeft bekeken (*208 games, alle in orde*), of wat moet worden nagekeken, met het aantal.
- **Informatie**: de opslag, of wat moet worden nagekeken. Een eigen scherm: compatibiliteit, opslag, serienummer en gamepatches.

### Geïnstalleerde games

Een regel onderaan het scherm opent *Alle games* (elke gespeelde game, alle accounts, altijd).

*Games* vindt de games die het HOME-menu niet kan starten of tonen — een icoon dat blijft laden, een "!", een gestippeld kader — met wat er mis is en wat je moet doen, onder het icoon van de game, en hoeveel geïnstalleerde games een probleem hebben.

**Een game op een gamekaart** waarvan de console de kaart niet ziet, is geen probleem: hij staat niet in de lijst, en een regel erboven vraagt de kaart te plaatsen (zit hij al in de console, haal hem er dan uit en plaats hem terug). Zit de kaart erin en weigert de console de game toch, of is een update of extra inhoud ervan op de SD-kaart of in het consolegeheugen beschadigd, dan staat hij in de lijst zoals de andere, maar PlayGuard biedt nooit aan de hele game te verwijderen: hooguit de update of extra inhoud.

**Wat het vindt:** naam en icoon onleesbaar, de game zelf ontbreekt achter zijn update, niets meer geïnstalleerd, ontbrekende bestanden, beschadigde data die de console vond, een nieuwere firmware die de game of alleen zijn update nodig heeft, sleutels die te nieuw zijn voor de firmware, een ontbrekende licentie (ticket), de console die om een verwijderde update vraagt, een onleesbare SD-kaart, een start die de console weigert. Weigert de console een van de eigen vragen van PlayGuard over een game, dan wordt de game getoond als *Controle onvolledig* (een waarschuwing, met alleen opnieuw controleren als aanbod): een mislukte aanroep wordt nooit als iets ontbrekends opgevat en leidt nooit tot verwijderen.

**De lijst heeft een sectie per oplossing**, elk met het aantal en wat je moet doen, de games met hetzelfde probleem bij elkaar (twee games met dezelfde naam worden onderscheiden door hun versie of titel-ID):

| Sectie | Wat erin staat |
|---|---|
| **Hier te repareren** | Wat PlayGuard herstelt |
| **Te controleren** | Data die de console verdenkt: de controle zegt of je de game opnieuw moet installeren |
| **Opnieuw installeren** | Bestanden weg of onbruikbaar, of data beschadigd gevonden: verwijderen en opnieuw installeren |
| **Firmware of SD-kaart** | De game is in orde, de console niet |

- **Data controleren:** wat de datacontrole vond, blijft bij de game tot er een andere versie wordt geïnstalleerd: beschadigd, dan gaat hij naar *Opnieuw installeren* als *Beschadigd (gecontroleerd)*, met de datum en de code van de console; intact, dan verdwijnt hij uit de lijst. *Deze spellen controleren* controleert de hele sectie *Te controleren*, de ene game na de andere in één dialoogvenster, met hun covers erboven (*spel 2 van 5*), en zegt dan hoeveel er beschadigd, intact of niet te controleren zijn, met het verwijderen van de beschadigde binnen handbereik.
- **Meerdere games tegelijk:** Ⓨ selecteert games (een vinkje ervoor); vanaf de eerste geselecteerde zegt een regel boven de secties hoeveel het er zijn, en A daarop selecteert ook een hele sectie, daarna één actie voor allemaal: hun data controleren, of ze verwijderen (eerst wordt hun lijst opgeslagen, één vraag, één pincode).
- **Meerdere verwijderen:** de covers zweven weg zodra elke game verdwijnt (een koraalrood "!" op een die blijft), de balk een segment per game (tot 20); aan het eind hoeveel er zijn verwijderd en hoeveel ruimte dat vrijmaakte, en het dialoogvenster sluit vanzelf. Blijven er over: hun covers koraalrood omrand, en *Opnieuw proberen* voor die games.
- **Onder *Opnieuw installeren*** kun je hun lijst opslaan (JSON en tekst, in de exportmap: naam, titel-ID, versie, probleem), en ze allemaal tegelijk verwijderen na één vraag en één pincode: eerst wordt de lijst opgeslagen, daarna worden de games verwijderd zodat een installatieprogramma ze niet meer als geïnstalleerd telt.
- **De acties:** als één actie de oplossing is, is die de eerste knop van het dialoogvenster; de andere volgen: de geïnstalleerde versie weer accepteren (als de console om een verwijderde update vraagt), alleen de update of extra content verwijderen, de data op beschadiging controleren (de eigen controle van de console, met de voortgang en Annuleren), of de game verwijderen.
- Versies worden getoond zoals de game ze toont (*versie 1.4.0*, *update nr. 4*); na een reparatie zegt een korte melding of de game weer werkt. Opgeslagen spelgegevens blijven altijd staan; elke wijziging staat in de wijzigingsgeschiedenis.
- **Wanneer het controleert:** de laatste controle verschijnt meteen; daarna worden alleen de games waarvan de vermelding is veranderd opnieuw gecontroleerd (alle games één keer per dag, na een firmware-update, of met Ⓧ *Opnieuw controleren*), elk getoond zodra hij is gecontroleerd. Ⓧ *Opnieuw controleren* opent een dialoogvenster: de covers van de games die worden doorgebladerd, een balk en het aantal; *Annuleren* stopt na de game die bezig is, wat is gecontroleerd blijft. Staat er nog geen game in de lijst, dan trekken de covers tijdens de controle door de kaart voorbij.
- **Alles in orde:** een kaart zegt hoeveel games er goed uitzien en wanneer ze zijn gecontroleerd, met één *Opnieuw controleren* (de voettekst herhaalt het niet) en daaronder *Alle games* (wat het tabblad Activiteit toont). Hoe lang de controle duurde, staat in het diagnoserapport, niet op het scherm.
- Meerdere kapotte games tegelijk wijzen op de SD-kaart of op een game die vanaf de andere opslag (sysMMC / emuMMC) is geïnstalleerd.
- Ⓡ toont de games als **lijst** of als **covers** (icoon, naam en probleem; de keuze wordt onthouden), zoals *Alle games* dat doet.

### Systeemversies en informatie

- **Firmware, Atmosphère, hekate** (als zijn `bootloader/update.bin` op de SD-kaart staat) **en sys-patch** (als het is geïnstalleerd; zijn versie uit zijn `config/sys-patch/log.ini`), elk een regel van *Systeemversies* met de geïnstalleerde versie, die oranje wordt als de laatste updatecontrole een nieuwere release vond (op de SD-kaart bewaard in `cache/sys_latest.json`, zodat de regel het meteen toont als PlayGuard opent, vóór elke nieuwe controle), met die versie erbij (*23.0.1 · 23.1.0 beschikbaar*, met hoeveel versies achter als het er meer dan één zijn); als de nieuwste firmware eerst een nieuwere Atmosphère of hekate nodig heeft, of door die nog niet wordt ondersteund, zeggen de release-opmerkingen van de firmware (Ⓐ) en de meldingenbel waarom. Op het scherm met release-opmerkingen verschijnt de waarschuwing van de firmware (waarom die een nieuwere Atmosphère of hekate nodig heeft) alleen op het tabblad van de versie die het nodig heeft, en bij een nieuwere versie van de firmware, Atmosphère of hekate staat een knop om **AIO Switch Updater** (om te downloaden of bij te werken) en, voor de firmware, **Daybreak** (om te installeren) te openen, elk alleen als zijn `.nro` op de SD-kaart staat; PlayGuard geeft het aan hem over (zoals *Het Boréale-universum* doet) als het vanuit het homebrewmenu is gestart, anders zegt het dat je hem daar moet openen.
- **Release-opmerkingen:** Ⓐ op elk ervan opent ze: een tabblad voor de geïnstalleerde versie, één voor elke nieuwere (hoogstens vijf) en oudere in de overige tabbladen (zes in totaal; Ⓛ / Ⓡ wisselen ertussen), geopend op de volgende versie, met labels (een vinkje voor de geïnstalleerde versie, een glinstering voor een nieuwere, de nieuwste firmware die wordt ondersteund, beveiligingsfixes, ouderlijk toezicht gewijzigd), de opmerkingen zoals gepubliceerd (in het Engels), *Online bekijken* (een QR-code) en wanneer ze zijn opgehaald. Die van Atmosphère, hekate en sys-patch komen uit hun GitHub-releases (die van sys-patch uit `impeeza/sys-patch`), die van de firmware van switchbrew; ze worden op de SD-kaart bewaard om offline te lezen en één keer per dag opnieuw opgehaald (Ⓧ nu).
- **Compatibiliteit**, in *Informatie*: of PlayGuard op deze firmware is gecontroleerd, in oranje als dat niet zo is (Ⓐ zegt meer). Daarna de **opslag** (emuMMC of sysMMC: Ⓐ zegt wanneer het andere systeem een eigen ouderlijk toezicht heeft).
- Het **echte serienummer** van de console, met het midden gemaskeerd, op één regel (oranje op emuMMC als Atmosphère het niet afschermt, wat Ⓐ eerst uitlegt): als het is afgeschermd, gelezen uit de PRODINFO-back-up die Atmosphère in `atmosphere/automatic_backups/` bewaart (die van deze console, op zijn apparaat-ID, als de SD-kaart er meerdere bevat). Ⓐ toont het helemaal en waar het vandaan komt.
- **Gamepatches** (sys-patch of sigpatch-bestanden, met sys-patch als aanbeveling als er alleen bestanden worden gebruikt: in oranje als er iets moet worden nagekeken, wat Ⓐ uitlegt).

## Verbindingen — Home Assistant, je server, de onderdelen, de andere homebrews

*[Probeer het in de simulator ›](https://guard.boreale.dev/simulator/?tab=connections&utm_source=github&utm_medium=docs)*

Wat deze console met iets anders verbindt, elk op een eigen regel met de status aan het eind: *Home Assistant*, een eigen *Lantern-server*, de *Onderdelen* die PlayGuard installeert en *Het Boréale-universum*. Ook de *Gekoppelde apps* van andere makers en de *Apps en hulpjes* die bij PlayGuard horen staan hier.

### Home Assistant

*Home Assistant ›*, de eerste regel van het tabblad *Verbindingen*: een optionele verbinding met een MQTT-broker en Home Assistant op je lokale netwerk, ingesteld vanuit de app en standaard uit ([de Home Assistant-handleiding](../home-assistant.md), in het Engels). Tot het is ingesteld, biedt het scherm alleen *Deze console verbinden* en *Home Assistant-integratie* (QR-codes die de PlayGuard-integratie vanuit de Marketplace installeren en de console toevoegen; eenmaal geïnstalleerd, de versie en de nieuwere release ervan). Daarna elk een regel:

- **Verbinding**: hoe de verbinding ervoor staat, live. Daarachter het adres, de gebruiker en het wachtwoord van de broker en de naam van de console: het scherm dat de andere Boréale-homebrews delen.
- **Gepubliceerde gegevens**: wat er naast ouderlijk toezicht naar de broker gaat, elk met een schakelaar (speeltijd, games en hun iconen, de console, het netwerk, de hardware, het serienummer, de diagnoserapporten).
- **Ontvangen opdrachten**: op de console vragen, uitvoeren of weigeren; en of ze de speeltijd mogen wijzigen (standaard wel).
- **Tijdverzoeken** (standaard uit, aan te zetten met de pincode): het kind kan vanaf het kinderscherm om meer tijd vragen. Staat het aan, dan geldt je antwoord uit Home Assistant zonder vraag op de console, ook bij *Vragen op de console*; alleen met een broker op internet zonder TLS wordt het daar nog bevestigd. Worden opdrachten geweigerd, dan ook de verzoeken.
- **Nu synchroniseren**: alles wordt opnieuw gepubliceerd.
- **Geavanceerd**: de volledige status, het logboek (een eigen scherm: filteren, exporteren), de id van de console, de MQTT-versie, het voorvoegsel van de topics, de detectie door Home Assistant (grijs zodra de Home Assistant-integratie er is: dan beslist haar eigen optie, Ⓐ zegt welke) en, zolang die aan staat, het voorvoegsel ervan.

### Gekoppelde consoles

Koppel de consoles waarop hetzelfde kind speelt, bijvoorbeeld een Switch en een Switch 2: ze houden dezelfde speeltijdinstellingen en delen de limiet van elke dag. Een koppeling vraag je hier aan en accepteer je op de andere console, elk met zijn eigen pincode.

- **Wie speelt**: geeft aan welk account van de ene console dezelfde persoon is als welk account van een andere. PlayGuard stelt accounts met dezelfde naam voor en koppelt niets zonder je bevestiging. Bij verschillende namen biedt Ⓐ op een account *Dezelfde persoon als…* of *Apart houden*, en Ⓐ op een gekoppelde persoon haalt ze uit elkaar. De accounts van een andere console verschijnen zodra die zijn speeltijd heeft gestuurd. De tabel wordt gewist als de consoles worden ontkoppeld.
- **Instellingen van de groep**: daglimieten, bedtijd, weeklimiet en pauzes zijn op elke gekoppelde console hetzelfde. Wijzig ze op een willekeurige console of in Home Assistant: de wijziging geldt voor allemaal zodra PlayGuard daar is verlaten. Extra tijd die vandaag wordt gegeven geldt voor de groep en telt één keer; *Vandaag niet meer spelen* blijft op de console waar je het kiest. Wat op de ene wordt gespeeld, gaat van de andere af: met 2 u per dag laten 40 minuten op de Switch nog 1 u 20 over op de Switch 2.
- **Offlinebuffer**: Wat een console nog van de gedeelde tijd mag spelen als ze de andere kwijt is (geen netwerk, broker uit). Intussen houden de andere consoles dezelfde tijd voor haar apart, zodat de groep nooit meer speelt dan de gedeelde tijd. Een console in slaapstand of uitgeschakeld kost de andere dus haar buffer tot ze terug is. Bij 0 wordt niets apart gehouden, en speelt een console alleen niets meer.
- **Deel voor een console die nooit online is**: Een deel van de gedeelde tijd voor een console die nooit online is en dus niet gekoppeld kan worden: ze houdt haar eigen vaste limiet, en dat deel gaat van de gedeelde tijd van de andere af.
- De bedtijd mag per dag verschillen, en ook wat er gebeurt als de tijd om is (software onderbroken of alleen een waarschuwing) en het alarm *‘Tijd is om’* worden gedeeld; *Groepsinstellingen* op dit scherm toont alle drie. Ze blijft op de console waar ze wordt gegeven als die voor vandaag gestopt of vergrendeld is of op een dag zonder limiet.
- **Opdrachten van Home Assistant voor de hele groep** (extra tijd, offlinebuffer) worden meteen uitgevoerd als de console die ze ontvangt opdrachten zonder vragen uitvoert. Bij *Vragen op de console* zegt PlayGuard wat de opdracht op alle gekoppelde consoles verandert en vraagt het de pincode van het ouderlijk toezicht; bij weigeren verandert er nergens iets. Extra tijd die naar één gekoppelde console is gestuurd en daar bevestigd, geldt ook voor de groep. De opdracht wacht tot PlayGuard op die console open is.
- Een koppeling geldt zodra beide consoles ze hebben bevestigd. Met drie consoles wordt elk paar gekoppeld: aanvaard de verzoeken die hier staan.
- Een console in slaapstand, uitgeschakeld of zonder netwerk kost de andere zijn offlinebuffer tot hij terug is. De pincode wordt nooit gedeeld.
- Weigert de andere console, dan staat op de regel van die console *Heeft het verzoek geweigerd*; Ⓐ vraagt opnieuw. Een volledige back-up zet de koppeling nooit terug: was de console van de back-up gekoppeld en deze niet, dan meldt het terugzetten dat. Vraag de koppeling dan aan vanaf een console die nog in de groep zit, zodat de instellingen van de groep behouden blijven; vervangt deze console een andere, ontkoppel daar dan de oude.

### Op je eigen server

- **Op je eigen server** (*Lantern-server*): met een eigen Lantern-server die back-ups van apps bewaart (Lantern is nog een concept), stuurt PlayGuard er diezelfde volledige back-up naartoe, eerst op de console versleuteld: de server kan hem niet lezen. *Een server verbinden*, dan *Zoeken op dit netwerk* of *Zijn adres invoeren* (alleen `https://`), daarna keur je de aanmelding goed op een telefoon of met een uitnodigingscode. *Versleutelde back-ups* verschijnt alleen als de server ze aanbiedt. Op de pagina van de server, onder *Diensten*: Ook *Berichten* staat daar: bij de gebruikte server opent de regel het gesprek (de berichtinstellingen zijn één knop verder), bij een andere die instellingen. *Partnerservers* kunnen daar ook uit, als de server er noemt.
- **Maar een deel terugzetten**: bevat een back-up twee soorten gegevens of meer, dan vraagt herstellen eerst welke terug moeten, met hun grootte. Alleen die worden gedownload; daarna laat PlayGuard zien wat er zou veranderen, zoals bij een bestand.
- De eerste keer vraagt PlayGuard je akkoord en toont het een **herstelzin** om op papier te schrijven; drie groepen ervan worden opnieuw gevraagd. Zonder die zin, en zonder een console die hem nog heeft, kan niemand deze back-ups openen. Daarna vertrekt er hooguit één per dag, als PlayGuard start en er iets veranderd is, of meteen met *Nu een back-up maken*. Weigert de server er een, dan zegt de bel het. Terugzetten gaat in dezelfde stappen als bij een bestand, ook op een andere console zodra de zin is ingevoerd. Met de agent geïnstalleerd (Switch 1) maakt de agent een back-up af die nog onderweg is wanneer PlayGuard wordt afgesloten, en het scherm zegt wanneer je het mag sluiten. Een die niet weg kon, wacht in *Mijn back-ups*, met *Nu versturen*; bij de volgende start zegt PlayGuard of de agent hem heeft verstuurd, en na drie dagen geeft die het op. Dit vraagt een server met een certificaat waar een openbare instantie voor instaat, niet een server waarvan de sleutel is vastgepind.
- Een console die zich aanmeldde voordat zijn server back-ups van apps bewaarde, meldt zich één keer opnieuw aan om dat recht te krijgen: PlayGuard zegt het. *De back-ups stoppen* bewaart of wist die op de server; *Deze server loskoppelen* vergeet de server, die de toegang van deze console intrekt en wist wat ze deelde; antwoordt hij niet, dan zegt PlayGuard waar je de toegang verwijdert.
- **Berichten** van wie die server beheert, als hij ze heeft: *Berichten* verschijnt daar ook, achter de pincode, om ze te lezen, te antwoorden en te schrijven. PlayGuard zoekt nieuwe berichten bij het starten en daarna om de paar minuten, en meldt ze in de bel; een bericht kan ook als korte melding of banner op het hoofdscherm verschijnen, of op het hele scherm bij het starten van PlayGuard als je dat voor die server toestaat. Nooit over een spel, het vergrendelscherm, het kinderscherm of de instellingen van het ouderlijk toezicht. *Berichtinstellingen* bepaalt dit allemaal, en de server hoort alleen welke je hebt gezien als je daarmee instemt. Een console die eerder was aangemeld, meldt zich opnieuw aan om ze te krijgen: de oude toegang wordt dan van de server ingetrokken. Het antwoord op een spelverzoek blijft in die lijst, zonder melding.
- **Delen met de server**, als de server erom vraagt: één scherm zegt wat de console zou versturen, wat de server ermee doet en hoelang, en dan *Alles aanzetten*, *Kiezen* of *Nee, bedankt*. PlayGuard kan het systeem noemen (zijn versie, het model van de console, Atmosphère en de Boréale-agent), de gespeelde minuten per week en per spel, alle spelers samen, en welke berichten je zag. Nooit de dag of het uur, wie er speelde, een homebrew of het serienummer. Niets vertrekt voordat je instemt; daarna hoogstens één keer per dag en na een wijziging. De pincode wordt gevraagd om in te stemmen, nooit om te stoppen, en wat je uitzet, wordt van de server gewist.
- **Wat een server vereist**: wie hem beheert, kan een deel van het delen vereisen of voorstellen. PlayGuard toont dan de lijst voordat er een code wordt gevraagd: wat vereist is, ligt vast, wat voorgesteld is, staat op *Ja*, en niets is geaccepteerd tot je antwoordt. Weiger je, dan wordt er niets verzonden en maakt de console geen verbinding. Terwijl de code wacht, zegt het scherm hoe ver het is en hoeveel tijd er resteert. Gaat een server later meer vragen van een verbonden console, dan zegt hij dat, met de datum vanaf wanneer het telt; daarna meldt zijn scherm dat hij op je akkoord wacht, berichten en back-ups zijn verborgen, en *Bekijken wat hij vraagt* haalt hem terug. Weiger je, of stop je iets wat hij vereist, dan benadert PlayGuard die server niet meer, zonder een storing te melden; dezelfde regel haalt hem terug.
- **In onderhoud**: kondigen de beheerders van de server onderhoud aan, dan zegt het scherm ervan dat en tot wanneer, in hun woorden. De bel zegt het ook, en een kwartier van tevoren verschijnt een korte melding. Intussen gaat niets verloren: de toegang, de berichten en de back-ups blijven bewaard, PlayGuard vraagt het vanzelf opnieuw en *Opnieuw proberen* vraagt het meteen.

### Onderdelen

De regel *Onderdelen* van het tabblad *Verbindingen* noemt de kleine modules die PlayGuard heeft geïnstalleerd, of zegt in oranje welke iets nodig heeft. Ⓐ opent de lijst: de **Boréale-agent**, gedeeld door elke Boréale-homebrew, die de verbinding met de broker in stand houdt als PlayGuard gesloten is, opdrachten ontvangt en op updates controleert; de **herstelmodule**, voor een vergeten pincode bij een limiet van 0 minuten; en, in de ontwikkelaarsmodus, het meethulpmiddel van Boréale. *Nu controleren* zoekt naar nieuwe versies, *Elke dag controleren* doet dat vanzelf. Met de agent geïnstalleerd bepaalt *Boréale-agent: netwerkcontroles* wat hij opzoekt terwijl PlayGuard gesloten is: nieuwere versies en één keer per dag de klok vergeleken met een tijdserver (beide standaard aan); de tijdserver is dezelfde als bij *Speeltijdtimer › Netwerkklok*, en hem op de ene plek kiezen wijzigt beide.

Elk onderdeel heeft zijn pagina:

- **wat is geïnstalleerd en wat wordt aangeboden**: de kopie die PlayGuard meebrengt (geen computer en geen verbinding nodig), of een nieuwere release van GitHub, gecontroleerd tegen haar controlesom voordat ze iets vervangt;
- **of het bij deze PlayGuard past**: *Compatibel*, *Compatibel, nog niet getest*, of de versie van PlayGuard die het nodig heeft. Als de nieuwste een nieuwere PlayGuard nodig heeft, wordt in plaats daarvan de passende aangeboden, en op dezelfde pagina staat hoe je PlayGuard bijwerkt. *Versies en compatibiliteit* toont de bekende versies ([de hele matrix](https://github.com/boreale-labs/boreale-link/blob/main/docs/compatibility.md));
- **teruggaan naar de vorige versie**, na een update op de SD-kaart bewaard, de agent starten of stoppen, verwijderen.

De agent wordt ter plekke vervangen: antwoordt de nieuwe niet binnen 10 seconden, dan wordt de vorige teruggezet. De herstelmodule werkt pas bij het opstarten van de console: *Herstart nodig* blijft staan tot die opnieuw is opgestart. Elke wijziging vraagt om de pincode als *PlayGuard beveiligen met de pincode* dat doet. Een agent uit een ontwikkelbuild toont zijn commit (*main 2bef168*), nooit het nummer van een release.

### Gekoppelde apps

*Gekoppelde apps ›* is waar je beslist welke apps van **andere makers** de verbinding van de console met je broker mogen gebruiken, via de Boréale-agent. De oudercode wordt gevraagd voordat het scherm opent en voor elke wijziging. De regel toont hoeveel er zijn toegestaan of, in oranje, hoeveel er wachten.

Een app die voor het eerst vraagt, wacht. Haar pagina toont hoe ze zichzelf noemt, haar versie en hoe ze is gestart; je kiest wat ze mag (**Informatie versturen** naar de broker, **Opdrachten ontvangen** ervan), daarna *Toestaan* of *Weigeren*. *Toegang intrekken* sluit haar verbinding en wist wat ze op de broker achterliet. De agent past een besluit binnen enkele seconden toe. De pagina zegt ook wat de app met de agent deed: haar laatste activiteit (of *Geen activiteit*), de laatste weigering en haar nieuwste regels in het logboek van de agent, met wat ze verstuurde en de opdrachten die ze kreeg. Een app die zich anders voorstelt (na sommige updates) vraagt opnieuw. Het scherm zegt ook wanneer de agent ontbreekt, stilstaat of te oud is.

Deze toestemming bewijst niet wie een app is: apps die uit het homebrewmenu starten zien er allemaal hetzelfde uit, en elke app kan de SD-kaart lezen en wijzigen. Sta alleen toe wat je zelf hebt geïnstalleerd. Pulka wordt, als ze geïnstalleerd is en publiceert, zonder vragen toegelaten. Makers vinden de interface in de [documentatie van Boréale Link](https://github.com/boreale-labs/boreale-link/blob/main/docs/relay.md) (in het Engels).

### Apps en hulpjes

*Apps en hulpjes ›* toont wat bij PlayGuard hoort: homebrews en webpagina's **van anderen**, elk gemerkt als *niet van Boréale*, en de Home Assistant-integratie. Elk heeft zijn adres als QR-code om te scannen; vanaf dit scherm wordt niets gedownload, geïnstalleerd of toegestaan. Het zegt of een app op de SD-kaart staat of al gekoppeld is; kan het dat niet weten, dan zegt het niets. De lijst komt met PlayGuard mee en wordt hoogstens eens per dag van boreale.dev vernieuwd.

### Het Boréale-universum

*Het Boréale-universum ›* opent het scherm dat alle Boréale-homebrews delen. Het toont de andere homebrews van de familie die op de console zijn geïnstalleerd, zoals elk zichzelf bij het starten toevoegt (`config/boreale/apps/`), met hun versie, daarna de sites van Boréale, elk met waar hij voor dient en, zolang hij nog niet uit is, zijn status (preview, concept, binnenkort). Naast de lijst staat het adres van de gekozen regel als QR-code om met een telefoon te scannen; Ⓐ op een site vergroot hem. Ⓐ op een homebrew start die zodra PlayGuard is gesloten; is PlayGuard niet vanuit het homebrewmenu gestart, dan zegt een melding dat je hem daar moet openen. Een homebrew die van de SD-kaart is verwijderd, verdwijnt uit de lijst. De regel noemt de geïnstalleerde homebrews.

## Back-ups — de kopieën van de instellingen, en wat PlayGuard heeft gewijzigd

*[Probeer het in de simulator ›](https://guard.boreale.dev/simulator/?tab=backups&utm_source=github&utm_medium=docs)*

Vijf regels: *Wijzigingsgeschiedenis* (hoeveel wijzigingen er zijn vastgelegd), *Back-up van de instellingen maken* (de dag van de laatste back-up, in oranje als er geen is of geen in de laatste 30 dagen), *Back-up terugzetten…*, *Volledige back-up* en *Bewaarde back-ups*.

### Wijzigingsgeschiedenis

- De nieuwste 500 wijzigingen die PlayGuard heeft gedaan (limieten, beperkingsniveau, pincode, ontgrendelingen, ontkoppelen, de klok, terugzettingen, het aftellen pauzeren of hervatten …) en wat het buiten zichzelf zag veranderen, per dag gegroepeerd (*Vandaag*, *Gisteren*, daarna de dag en de datum), met het tijdstip en de bron; een limiet die voor één dag is gewijzigd, noemt die dag.
- Een wijziging die de console **weigerde**, staat er ook, in oranje, met de foutmelding van de console en wat er werd geprobeerd (nooit terugzetten: er is niets veranderd).
- *Tonen* houdt één soort over (speeltijd, beperkingen, beveiliging en app, gezien buiten PlayGuard, geweigerd door de console); *Getoonde exporteren* schrijft dat naar `exports/` als CSV, JSON, XLSX of PDF.
- Ⓐ op een wijziging toont haar en, voor een waarde, **zet de vorige terug** — met hetzelfde ontgrendelen en dezelfde pincode als elke wijziging, en met de melding als de waarde sindsdien is veranderd.
- Elke wijziging bewaart de PlayGuard-versie die haar deed (een ontwikkelbuild: als zodanig vermeld, met zijn commit en, voor de build van een pull request, het nummer daarvan); een wijziging die door een nieuwere versie van PlayGuard is vastgelegd, verschijnt als *Andere wijziging*.

### Back-ups

- **Back-up maken / terugzetten van de instellingen** op de SD-kaart: beperkingsniveau, aangepaste instellingen, VR-modus, classificatie-instantie, daglimieten, het alarm "Tijd is om" (met de geavanceerde acties aan), en ter registratie het ruwe blok van de speeltijdtimer — nooit de pincode.
- Een terugzetting toont wat de back-up bevat, elke instelling met "nu → back-up", en laat kiezen wat wordt teruggeschreven (wat verschilt, staat eerst aangevinkt; wat al gelijk is, wordt alleen getoond). Eén bevestiging noemt wat er wordt geschreven; de daglimieten gaan nog steeds via het ontgrendelen van de speeltijd. De forwarders die niet meer in het HOME-menu staan, zijn één item extra. Niets te veranderen: dan zegt het dat gewoon, zonder ontgrendelen en zonder iets te schrijven. Een bedtijdalarm dat in de back-up aanstond, staat erbij als niet teruggeschreven.
- **Bewaarde back-ups**: hoeveel back-ups van de instellingen op de SD-kaart blijven; na elke nieuwe wordt de oudste verwijderd. De volledige back-ups tellen niet mee.
- **Alles in één bestand** (*Volledige back-up › Alles in één bestand opslaan*): de instellingen van PlayGuard, het ouderlijk toezicht, de speelgeschiedenis van elk systeem en account met de totalen van de console, de homebrews en wie ze speelt, de gekozen namen en afbeeldingen, de profielen, de pauzes en de weeklimiet. Eén `.zip` in `config/boreale/playguard/full_backups/`, na het schrijven gecontroleerd, om naar een computer te kopiëren. Nooit erin: de pincode en hoe PlayGuard ernaar vraagt, de servers, de tokens van Home Assistant, Lantern en GitHub.
- **Terugzetten uit een bestand…** controleert eerst het hele bestand: is het beschadigd of gemaakt door een nieuwere PlayGuard, dan wordt het geweigerd en verandert er niets. Het zegt wat er zou veranderen, laat de onderdelen aanvinken, vraagt de pincode en slaat vóór het schrijven op wat er nu is, in dezelfde map (de laatste drie blijven). Op de console die het bestand maakte (SD-kaart kwijt) wordt de speelgeschiedenis weer die van de console zelf; op een andere console, of na een reset, komt die terug als import die *Activiteit › Importeren* in één keer verwijdert. U zegt welk account hier welk is; een dag die er al is, blijft, en hetzelfde bestand twee keer verandert niets.
- De tijd van vóór de geschiedenis per dag komt terug als één cijfer per spel, dat alleen in het totaal aller tijden meetelt.
- **Op je eigen server:** dezelfde volledige back-up, eerst op de console versleuteld, kan naar een Lantern-server gaan ([Verbindingen](#op-je-eigen-server)).

## Voorkeuren

*[Probeer het in de simulator ›](https://guard.boreale.dev/simulator/?tab=preferences&utm_source=github&utm_medium=docs)*

Wat PlayGuard zelf instelt: een menu van een paar regels, die elk zeggen wat er nu is ingesteld en een kort scherm openen. Een instelling die niets doet met de andere zoals ze zijn, wordt niet getoond en houdt haar waarde. **?** naast een naam: de hulp erbij (**ZL**).

- **Uiterlijk**:
  - **Uiterlijk**: het uiterlijk van PlayGuard, meteen toegepast. *Horizon* is dat van een nieuwe installatie; een update houdt het uiterlijk dat in gebruik is. Elk uiterlijk komt met zijn kleuren: *Horizon* met zijn eigen landschap, *Boréale* en *Mozaïek* met het palet *Landschap*, tenzij bij dat uiterlijk eerder een ander palet is gekozen: dan komt dat mee terug. De paletten die niet bij een uiterlijk passen, staan niet in de lijst: die met een afbeelding, *Landschap* of een eigen thema, bij *Horizon* en bij het uiterlijk van het systeem. Instellingen: `look_extra` en `theme_file` in [config.md](../config.md).
    - *Boréale* heeft een zijbalk met alle tabbladen.
    - *Mozaïek* zet de dag, de week en de regels in grote tegels op een landschap.
    - *Horizon* (de standaard) toont de hele app op een landschap, bij dageraad met het lichte thema en 's nachts met het donkere. **L** en **R** gaan tussen drie plekken. *Vandaag*: de dag langs de oever, wat er gespeeld is en wanneer het ophoudt, extra tijd als voorbeeld voordat je die geeft. *Week*: de laatste zeven dagen als staven, hun limiet gestippeld, ernaast de games van de gekozen dag. *Regels*: de limiet van elke dag als boog op de oever, daar met de stick aangepast en met ＋ bewaard. **＋** opent de zeven onderdelen in een paneel, en wie een onderdeel sluit, komt daar terug. Op het kinderscherm trekt het licht langs de hemel terwijl de tijd verstrijkt; bij bedtijd gaat het huis uit onder de maan.
    - *Native* geeft het het uiterlijk van het systeem (Switch, Windows, macOS, GNOME), waar Aurore er een profiel voor heeft.
  - **Het palet**: de eigen kleuren van PlayGuard (*Standaard*), de paletten die erbij zitten (Landschap, de nacht of de dageraad van de websites van Boréale achter elk scherm, hoog contrast donker en licht, Oceaan, Amethist, Zand, één voor elk seizoen en elke feestdag, en *Volgens het seizoen*, dat de kalender volgt) of een eigen thema, gekopieerd naar `config/boreale/playguard/themes/` op de SD-kaart, meteen toegepast: een bestand, of een map met afbeeldingen (een achtergrond achter elk scherm, een logo, de afbeelding van het laadscherm, versieringen, deeltjes die alleen zweven als *Visuele effecten* beweging toestaat). Elke regel van de lijst toont de kleuren van het palet en het motief ervan. Hoe je er een schrijft: [themes.md](../themes.md) (in het Engels).
  - **Thema**: standaard donker, licht of dat van de console; **Visuele effecten**: zie hierboven.
  - **Seizoensdecor** (standaard aan): met *Horizon* draagt het landschap de feesten van het jaar, die van uw taal: met Kerstmis sneeuw, een verlichte stad aan de voet van de bergen, de grote boom en af en toe een slee, daarna Nieuwjaar, Driekoningen en de andere, altijd achter de teksten. De andere weergaven hebben van 1 tot 28 december een lichtslinger langs de bovenkant, sparren langs de onderkant, sneeuw en een slee. Allemaal tonen ze een wens op 24, 25 en 26 december. Uit: de schermen blijven strak, welke dag het ook is.
  - **Hetzelfde uiterlijk als de andere Boréale-homebrews** (standaard aan): taal, thema, tekstgrootte en visuele effecten worden gedeeld met de andere Boréale-homebrews op de console (`config/boreale/prefs.conf`). Bij het opstarten neemt PlayGuard over wat een andere homebrew koos, en een wijziging hier bereikt de andere wanneer ze weer starten. Uit: PlayGuard houdt zijn eigen.
- **Taal en kalender**:
  - **Taal**: elke taal van de console, of die van de console zelf.
  - **De week begint op**: de eerste dag van de week, die de dagen van de speeltijdtimer, de speeltijden van de afgelopen 7 dagen en de bedtijdalarmen per dag volgen. Tot je kiest, is het de dag die de taal geeft (zondag voor Engels, Canadees Frans, Japans, Koreaans, Portugees en Chinees; maandag voor Duits, Spaans, Frans, Italiaans, Nederlands en Russisch); het wijzigen verplaatst de dagen, niet de limieten.
- **Tekstgrootte**: automatisch, normaal, groter of zeer groot.
- **Bij het opstarten**:
  - **Starten op het kindscherm**: PlayGuard opent op het kinderscherm (*Het kinderscherm*), standaard uit; de ouder komt binnen met Ⓐ en de pincode.
  - **Starttabblad**: het tabblad waarop PlayGuard opent (standaard *Vandaag*; een waarde die deze versie niet kent, valt terug op *Vandaag*). Niet getoond zolang het kinderscherm eerst komt.
  - **De intro** bij het opstarten: het laadscherm (zijn icoon met de draaiende ring, de balk, de wijzerplaat van Cadran rechts) gedurende 0,8 seconden (standaard aan; Ⓐ *Overslaan* beëindigt het, Ⓑ *Afsluiten* sluit PlayGuard, beide in de knopaanwijzingen; uit: PlayGuard opent zodra het klaar is).
- **Controllers en slaapstand**:
  - **Controllerlampje (HOME-knop)** (standaard aan): terwijl iets langs loopt (een update, een terugzetting, een import van activiteit) knippert het HOME-lampje van een rechter Joy-Con of een Pro Controller pulserend; het flitst twee keer als de taak goed afliep, knippert drie keer als ze mislukte tot je het bericht hebt gezien, en blijft branden als de console opnieuw moet opstarten (de herstelmodule is bijgewerkt, sigpatch-bestanden zijn opzij gezet) tot hij dat doet. De schakelaar aanzetten toont één flits. De eigen controller van de handheld heeft geen HOME-lampje.
  - **Haptische feedback (trilling van de controller)** (standaard aan): een korte trilling als je een belangrijke keuze bevestigt, en als een taak klaar is of mislukt. Nooit bij navigeren.
  - **Console wakker houden (gebruikt meer batterij)** (standaard uit): de console gaat niet vanzelf in slaapstand zolang PlayGuard open is. Lange taken (een update, een terugzetting, een import) houden hem uit zichzelf wakker, wat dit ook zegt, en laten los als ze klaar zijn.
- **Meldingen**: de soorten meldingen (zie [hierboven](#hoe-meldingen-zich-gedragen)), en:
  - **Een maandelijkse herinnering om PlayGuard te steunen** (standaard aan, nooit in de eerste maand en niet meteen na een update; *Niet meer tonen* op de herinnering of deze schakelaar zet haar voorgoed uit, ook na updates).
- **Zijbalk**, bij een uiterlijk dat er een heeft (*Boréale*, *Native*): hoe hij inklapt, en:
  - **Tabbladen in de zijbalk**: een schakelaar voor elk tabblad behalve *Vandaag* en *Voorkeuren*, die altijd blijven. Uit: het tabblad verdwijnt meteen uit de zijbalk (en de scheidingslijn erboven als het het laatste van zijn groep was); de instellingen en gegevens blijven bewaard, en de bel telt nog steeds wat het bevat. Een verborgen tabblad dat een melding, een snelkoppeling op *Vandaag* of een andere Boréale-homebrew opent, wordt getoond tot de volgende start of de volgende wijziging van deze schakelaars; *Starttabblad* op een verborgen tabblad opent in plaats daarvan *Vandaag*. Instelling: `hidden_tabs` in [config.md](../config.md).

Terwijl een terugzetting, een module-update, een sigpatch-opruiming of een import naar de SD-kaart schrijft, is de HOME-knop geblokkeerd en wacht een verzoek om te sluiten op het einde van de schrijfactie, zodat de kaart nooit half geschreven achterblijft.

Een instelling die bij één functie hoort, staat bij die functie: extra tijd in *Speeltijdtimer*, ouderlijk toezicht weer inschakelen in *Bescherming*, de klokcontrole in *Speeltijdtimer › Netwerkklok*. De wijzigingsgeschiedenis en de back-ups hebben hun eigen tabblad, [Back-ups](#back-ups--de-kopieën-van-de-instellingen-en-wat-playguard-heeft-gewijzigd); hoe het bijwerkt, *Eerste stappen* en *Logboeken en rapporten* staan in *Hulp en info*; de verbinding op afstand, de onderdelen en de andere Boréale-homebrews in *Verbindingen*.

## Hulp en info

*[Probeer het in de simulator ›](https://guard.boreale.dev/simulator/?tab=about&utm_source=github&utm_medium=docs)*

### Versie en updates

- Bovenaan zijn kaart: het logo, de naam, de versie.
- De geïnstalleerde PlayGuard, op de kaart bovenaan *Hulp en info*: versie (in oranje als er een nieuwere is; Ⓐ op de kaart opent de **release-opmerkingen**).
- **Updates**: wanneer er voor het laatst is gezocht, of de nieuwere release, in oranje. Het scherm heeft *Op updates controleren* om nu te zoeken, *Elke dag op updates controleren* bij het starten en, als er een store op de SD-kaart staat, de twee regels hieronder.
- *Bijwerken met*: in PlayGuard, dat de release downloadt, controleert, zichzelf vervangt en herstart, of sphaira, Homebrew App Store of met de hand (standaard in PlayGuard; alleen bij de eerste update gevraagd als de instelling leeg is). Overdragen aan een store vraagt om de pincode zoals een wijziging (*PlayGuard beveiligen met de pincode › Vóór een wijziging*), en altijd zolang het homebrew-menu vergrendeld is: een store start elke homebrew. Geïnstalleerd vanuit de Homebrew App Store of de App Store van sphaira is de store daar de aanbevolen weg, zodat hij de versie bijhoudt; als zijn catalogus de nieuwe release nog niet heeft (hij publiceert er een na een controle, vaak een paar dagen later), zegt PlayGuard dat en biedt het aan om in plaats daarvan ter plekke bij te werken. *Vermelding in het GitHub-menu van sphaira* (standaard aan) houdt PlayGuard in het menu *GitHub* van sphaira, dat elke release heeft zodra ze uit is: daarmee wijst *Bijwerken met › sphaira* daarheen, zonder de store te vragen.
- *Blijven staan wanneer een pack wordt geïnstalleerd* (standaard aan; zichtbaar wanneer AIO-Switch-Updater of OQB-updater op de SD-kaart staat): een pack installeren met OQB-updater leegt `/atmosphere/contents/` en zou de modules van PlayGuard wissen (de agent, de herstelmodule). PlayGuard zet zijn modules, zijn instellingen en de gedeelde map van de Boréale-homebrews op de lijst van wat die installers bewaren (`/config/aio-switch-updater/preserve.txt`), bij het starten en telkens wanneer een module wordt geïnstalleerd of verwijderd. Je eigen regels in dat bestand worden nooit gewijzigd; uitgeschakeld worden alleen de regels verwijderd die PlayGuard heeft toegevoegd. Een bewaarde module blijft zoals ze is wanneer een pack Atmosphère wijzigt: open daarna PlayGuard om te controleren of de modules up-to-date zijn.
- Zolang er een nieuwere release bekend is, opent PlayGuard op **PlayGuard X.Y.Z is beschikbaar** (de datum en de opmerkingen): *Bijwerken*, of *Later* voor 1 dag, 1 week of hoogstens 30 dagen.
- De release-opmerkingen zijn die van PlayGuard zelf, op hetzelfde scherm als die van Atmosphère en hekate in *Console*: uit de GitHub-releases, een tabblad per versie (de geïnstalleerde, de nieuwere, de oudere), elk met de hoogtepunten als kaarten en alle wijzigingen gesorteerd op onderwerp, gemarkeerd als nieuw, beter of opgelost (met de knoppen erboven, of ZL en ZR, ga je van het ene onderwerp naar het andere), bewaard op de SD-kaart om offline te lezen (die van de geïnstalleerde versie zitten ook in de app, voor als er nog niets is opgehaald).
- Na een update opent PlayGuard één keer op **Nieuw in X.Y.Z** (dezelfde hoogtepunten, daarna de QR-codes).

### Hulp en diagnose

*Hulp en diagnose ›*, een eigen scherm:

- **Rapport versturen…** (zie [Een fout melden](troubleshooting.md#een-bug-melden)); de hulp erbij (**ZL**) zegt wat er wordt verstuurd.
- **Eerste stappen** opent de gids opnieuw (met een stap *Smartphone-app ontkoppelen* zolang die gekoppeld is, een stap *Alarm "Tijd is om" weer inschakelen* zolang het uit staat, een stap *PlayGuard beveiligen* zodra er een pincode is — de keuze *PlayGuard beveiligen met de pincode* —, en een schakelaar zodat de gids niet meer bij het opstarten verschijnt).
- **Een diagnoserapport exporteren** naar de SD-kaart.
- **GitHub-account**, waarmee een rapport wordt verstuurd: getoond zodra je bent aangemeld, of in de ontwikkelaarsmodus. Eén aanmelding geldt voor elke Boréale-app op de console, en je in één app afmelden meldt je in allemaal af.

*Logboeken en rapporten ›*, eronder: het logboek, wat er wordt vastgelegd en hoeveel ervan blijft.

### Ontwikkelaar

*Ontwikkelaar ›*, zodra de ontwikkelaarsmodus aan staat (zeven keer Ⓨ op *Hulp en info › Versie*; de schakelaar *Ontwikkelaarsmodus* daar zet hem uit). De modus geldt voor elke Boréale-app op de console: de andere volgen bij hun volgende start. Een eigen scherm, in secties:

- **Ontwikkelaar**: *Ontwikkelaarsmodus*, *Alleen-lezenmodus* en een andere build installeren.
- **Systeem**: de firmware, de builds van Atmosphère en PlayGuard, hoe PlayGuard is gestart (een applicatie boven een game of vanuit zijn HOME-pictogram, of een applet) en zijn gegevensmap.
- **Rapporten**: het diagnoserapport, de cache wissen en de logbestanden verwijderen.
- **Metingen**: de speeltijdtimer vastleggen, beeldstatistieken, de achtergrondgloed, versleuteling en haar benchmark.
- **Firmware**: de zelftest van de console, de vergelijking van het speeltijdblok, het firmwarescherm opnieuw en de migraties opnieuw. Zie [Ontwikkelaarsmodus](troubleshooting.md#ontwikkelaarsmodus-een-nieuwe-firmware-onderzoeken).

### Met dank aan

*Dankwoord en licentie ›*: wie het heeft gemaakt, waarop het voortbouwt, de licentie en de broncode als QR-code, in één dialoogvenster. Daarna hoe je **PlayGuard steunt** ([GitHub Sponsors](https://github.com/sponsors/JigSawFr), [Ko-fi](https://ko-fi.com/jigsawfr), getoond als QR-codes om met een telefoon te scannen), en een klein *Made in France* 🇫🇷.

## Veilig ontworpen

**De speeltijdlimiet veilig schrijven.** De configuratie van de timer overschrijven terwijl die aftelt, maakt Atmosphère instabiel. Daarom controleert PlayGuard eerst de toestand; als de timer actief is, zegt de bevestiging dat ouderlijk toezicht tijdelijk wordt ontgrendeld — met de opgeslagen pincode, **je hoeft hem niet te onthouden**. Eén druk ontgrendelt dan, controleert of het systeem de ontgrendeling echt meldt, schrijft, en **vergrendelt meteen weer** (of stelt dat voor, als *Ouderlijk toezicht na een wijziging weer inschakelen* uit staat). De servicelaag controleert de toestand opnieuw vlak voor het schrijven, dus geen enkel scherm kan de beveiliging overslaan.

> [!CAUTION]
> Een limiet onder de tijd die vandaag al is gespeeld, onderbreekt de game zodra ouderlijk toezicht weer is vergrendeld. De bevestiging zegt het als dat zou gebeuren.

**Geen crashes meer op 22.5.** `pctl:a`, de bevoorrechte dienst voor ouderlijk toezicht, accepteert **één enkele sessie**. Oudere builds van de oorspronkelijke app hielden die open, waardoor de pincodevraag van het HOME-menu (of de pincode-applet) haar niet kon krijgen en Atmosphère kon crashen. PlayGuard opent de sessie voor elke actie en geeft haar meteen vrij; periodieke vernieuwingen pauzeren zolang de app op de achtergrond staat. *(Diagnose door [de fork van anbingxi](https://github.com/anbingxi/NX-Pctl-Manager/tree/diag/fw22-5-readonly).)*

**Niets draait op de achtergrond.** De limiet, de pincode, de waarschuwingen en de onderbreking zijn die van de console zelf; PlayGuard wijzigt alleen hun instellingen. De optionele verbinding op afstand werkt terwijl PlayGuard open is, of altijd zodra de optionele agent ervan is geïnstalleerd, en voert een opdracht precies zo uit als een wijziging op de console (hetzelfde ontgrendelen en opnieuw vergrendelen, dezelfde alleen-lezenmodus en geschiedenis); ze kan nooit het ouderlijk toezicht wissen, de smartphone-app ontkoppelen of aan de pincode komen.

## Wat telt als speeltijd

De speeltijdtimer is die van de console: PlayGuard leest hem, het telt zelf niets. Wat bekend is, en hoe zeker ([parental-controls.md](../parental-controls.md#time-spent-and-time-left), in het Engels, bevat de metingen):

| Situatie | Telt het? | Hoe zeker |
|---|---|---|
| Een game die draait | Ja | Gemeten (22.0.0) |
| **Een game die open blijft in het HOME-menu** (onderbroken op de achtergrond) | **Ja**: sluit hem, of zet de console in de slaapstand | Gemeld door ouders ([Arqade](https://gaming.stackexchange.com/questions/398954/)); past bij de metingen (de console telt zolang er een applicatie open is) |
| Slaapstand | Nee | Gemeld ([Arqade](https://gaming.stackexchange.com/questions/398954/)); niet gemeten door PlayGuard |
| **PlayGuard geopend boven een game** (als applicatie) | **Ja**, als die game | Gemeten (22.0.0): open het met de gebruiker van een ouder, of vanuit het album om snel te kijken |
| **PlayGuard gestart via een forwarder** (zijn icoon in het HOME-menu, ook een applicatie) | **Ja**, onder de naam van het icoon | Afgeleid: een applicatie zoals elke andere; niet gemeten door PlayGuard |
| PlayGuard geopend vanuit het album (appletmodus) | Nee | Afgeleid: het is geen applicatie, en tijd buiten applicaties leek niet te tellen |
| Zolang ouderlijk toezicht tijdelijk ontgrendeld is (ook de pauze van PlayGuard zolang je erin bent) | Misschien niet | Niet gemeten: nog een open vraag |
| Nadat de klok is gewijzigd | De dag begint opnieuw; na een sprong terug stopt de telling tot de klok het oude tijdstip voorbij is | Waargenomen (22.0.0); *Vandaag* meldt wanneer de console niet telt |
