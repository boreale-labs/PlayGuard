<!-- translated from docs/compatibility.md, sha256 a0d2ce244742 -->
# Compatibiliteit

Ondersteunde firmware, Atmosphère en launchers, emuMMC en sysMMC, en hoe PlayGuard zich verhoudt tot een vervangende sysmodule. Terug naar de [README](../../README.md).

## Ondersteunde versies

**Getest op een console** — PlayGuard is hierop gedraaid:

- **Firmware 23.6.0** — Atmosphère 1.12.x
- **Firmware 23.0.1** — Atmosphère 1.12.1
- **Firmware 22.0.0, 22.1.0, 22.5.0** — Atmosphère 1.11.x
- hbmenu, sphaira en de Homebrew App Store

**Zou moeten werken, niet getest** — niets in PlayGuard sluit deze uit, maar nog niemand heeft ze gemeld ([meldingen welkom](https://github.com/boreale-labs/PlayGuard/discussions/categories/console-reports)). Elke firmware heeft een Atmosphère nodig die hem opstart: de vermelde of een nieuwere. De compatibiliteitspagina van de website toont deze meldingen samen met die op de [Bivouac-pagina](https://bivouac.boreale.dev/app/playguard/) van PlayGuard.

- **Firmware 23.0.0** — Atmosphère 1.12.0. Dezelfde opdrachten als 23.0.1 in de tabel van [switchbrew](https://switchbrew.org/wiki/Parental_Control_services).
- **Firmware 21.0.0 → 21.2.0** — Atmosphère 1.10.x. Alle functies.

**Vóór 21.0.0 alles behalve de speeltijdtimer** — beperkingen, pincode, tijdelijk ontgrendelen, activiteit, netwerkklok, smartphone-app en geschiedenis werken. Het instellingenblok van de speeltijdtimer (0x44 bytes) heeft deze opbouw pas sinds 21.0.0, dus zet PlayGuard uit wat erin staat: de daglimieten, het bedtijdalarm, extra tijd en *Alle games blokkeren*.

- **Firmware 20.0.0 → 20.5.0** — Atmosphère 1.9.x
- **Firmware 19.0.x** — Atmosphère 1.8.0
- **Firmware 18.0.0 → 18.1.0** — Atmosphère 1.7.x
- **Firmware 17.0.x** — Atmosphère 1.6.x
- **Firmware 16.0.0 → 16.1.0** — Atmosphère 1.5.x
- **Firmware 15.0.x** — Atmosphère 1.4.x
- **Firmware 14.x** — Atmosphère 1.3.x
- **Firmware 13.x** — Atmosphère 1.1.0 → 1.2.6
- **Firmware 12.x en ouder** — Atmosphère 1.0.0 en ouder

PlayGuard controleert of Atmosphère draait, niet welke versie: wat telt, is de firmware die het opstart. *Console* toont beide.

## Goed om te weten

### Launchers

Starten boven een game (title override) wordt aanbevolen. De app zegt of hij als applicatie (boven een game, of vanuit zijn eigen forwarder in het HOME-menu) of als applet (album) draait. Boven een game telt de console de tijd in PlayGuard als tijd van die game. In de activiteit gaat die naar de gebruiker die bij het starten is gekozen: open het met de gebruiker van een ouder, niet van een kind. De speeltijdtimer is die van de console, dezelfde voor elke gebruiker: hij telt die tijd mee, wie PlayGuard ook opende, tenzij de timer uit staat of de pincode ouderlijk toezicht heeft gepauzeerd ([details](features.md#de-pincode-pauzeert-ouderlijk-toezicht-zolang-je-in-playguard-bent)).

### Vervangende HOME-menu's

Het HOME-menu controleert de grenzen van de console voordat een spel start, dus een vervangend HOME-menu moet dat ook doen. [SwitchU](https://github.com/PoloNX/SwitchU) doet dat vanaf versie 1.4.2: de maker heeft het met PlayGuard getest, en het houdt zich aan de speeltijdgrenzen, de beperkingen bij starten en hervatten, het ontgrendelen door een ouder met de pincode en de vergrendeling als de tijd om is. Andere vervangende menu's zijn niet getest ([meldingen welkom](https://github.com/boreale-labs/PlayGuard/discussions/categories/console-reports)).

### Nintendo Switch 2

Experimenteel, vanaf 1.5.0, en veel minder getest dan op een Switch: bewaar een kopie van je SD-kaart. De releases bevatten `playguard-switch2.zip` voor een Switch 2 met kaiHEN; Atmosphère bestaat daarvoor niet. Ze schrijft zoals op een Switch 1, zonder ontwikkelaarsmodus: de pincode (op het scherm van de console), het niveau en de beperkingen, de speeltijd, extra tijd, opdrachten op afstand en het verwijderen van het ouderlijk toezicht. De klok van de console, het loskoppelen van de telefoonapp en het verwijderen van games zijn daar niet beschikbaar. Een testprogramma controleerde de meeste van deze schrijfacties met firmware 23.0.1; die van PlayGuard zelf zijn op geen enkele console gecontroleerd, en bij andere firmware vraagt het eerst. Niets over Atmosphère (de versies, signaturepatches, forwarders, DNS-omleiding) wordt daar gecontroleerd of getoond. *Verbindingen › Boreale Link* installeert, start, stopt en verwijdert de agent daar, als kaiHEN-plugin; Pulka heeft dezelfde plugin bij zich en toont hetzelfde scherm, en geen van beide zet zijn exemplaar over een nieuwer. Hij heeft kaiHEN 1.0.0 of nieuwer nodig (ouncebrew/kaihen): onder een oudere zegt hij dat, of vraagt hij de console opnieuw te starten als de kaart al bijgewerkt is, en de rest van PlayGuard blijft werken. Ook hij is niet op een console geprobeerd. Op een Switch 2 kan de agent ook kort een melding over het spel tonen (nog 10 minuten, extra tijd, limiet of bedtijd met het alarm uit): standaard uit, aan te zetten op het scherm van de agent, en nog niet op een console geprobeerd. Zijn gedeelde agent is een kaiHEN-plugin die met kaiHEN meestart, wat je op zijn scherm kunt uitzetten. In ontwikkelaarsmodus biedt *Verbindingen › Onderdelen* ook de Switch 2-versie van het meethulpmiddel van Boréale aan; de Switch-agent en de herstelmodule staan daar niet. Loopt de console vast bij het starten van kaiHEN, verwijder dan de map `kaihen/plugins/boreale-link/` van de SD-kaart, of zet er weer een leeg bestand `flags/manual.flag` in.

### Nieuwere firmware

Boven de nieuwste firmware die op een console is getest, opent PlayGuard **alleen-lezen** en controleert het of een nieuwere release hem ondersteunt. Zo ja, dan stelt het voor om bij te werken (in PlayGuard zelf, via sphaira of de Homebrew App Store). Anders kies je: alleen-lezen, alleen-lezen met de ontwikkelaarstools (om de firmware te onderzoeken), of alle functies op eigen risico. De keuze kan worden onthouden voor die firmware en die versie van de app; *Console › Compatibiliteit* brengt het scherm terug. Dat scherm telt ook de meldingen van andere spelers voor deze firmware en dit consolemodel (hoeveel zeggen dat het werkt, met of zonder gewijzigde instelling van het ouderlijk toezicht, hoeveel problemen hadden): ze informeren alleen en ontgrendelen niets. Ze worden bij het openen van het scherm uit een bestand op GitHub gelezen; zonder verbinding zegt het scherm dat en werkt al het andere hetzelfde.

**Bevestigde firmware.** Melden genoeg spelers dat een instelling van ouderlijk toezicht wijzigen werkt op nieuwere firmware, zonder mislukkingen, dan kan de maker van PlayGuard die voor dat consolemodel aan een openbare [bevestigde lijst](../../validated-firmware.json) toevoegen. Bij elke start op nieuwere firmware leest PlayGuard die lijst van GitHub (op de console wordt niets bewaard): staat jouw firmware erop, voor jouw versie van PlayGuard of een oudere, dan zijn alle functies beschikbaar zoals op gecontroleerde firmware, zonder het scherm. Een keuze die PlayGuard moest onthouden, blijft gelden. Zonder verbinding, of als de lijst niet te lezen is, is PlayGuard alleen-lezen en kies je zelf, zoals hierboven. Firmware die van de lijst is gehaald, is bij de volgende start weer alleen-lezen; tot dan gaat de agent door zoals PlayGuard hem achterliet.

### emuMMC en sysMMC

Elk heeft zijn eigen ouderlijk toezicht, en PlayGuard ziet alleen dat van het systeem waarop het draait. Op emuMMC melden *Console* en *Eerste stappen* dat; op sysMMC ook, als er een emuMMC op de SD-kaart is ingesteld. Stel het toezicht op beide in, of verberg het opstartmenu van hekate zodat een kind het andere systeem niet kan kiezen. PlayGuard houdt de geschiedenis, back-ups en toestand van elk systeem gescheiden (de sysMMC en de emuMMC, in `nand/`); de voorkeuren en profielen worden gedeeld.

### Kan de console hierdoor een ban krijgen?

PlayGuard neemt nooit contact op met Nintendo: online bereikt het alleen openbare tijdservers, GitHub (meldingen van andere spelers over nieuwere firmware, updates, en de rapporten die je verstuurt), switchbrew (de nieuwste firmware en de release notes ervan) en het CDN van de Homebrew App Store, `switch.cdn.fortheusers.org` (de versie van PlayGuard die daar staat). Consoles krijgen een ban door custom firmware of een emuMMC die online gaat naar Nintendo ([FAQ van switchbrew](https://switchbrewdocs.readthedocs.io/en/latest/faq.html), in het Engels). Er is geen ban gedocumenteerd die samenhangt met wijzigingen aan ouderlijk toezicht of de klok; dat is geen garantie.

### Een console zonder internet

Daar is PlayGuard voor, en de speeltijdtimer heeft toch een netwerkklok nodig die is ingesteld. Zonder tijdserver om te raadplegen biedt *Speeltijdtimer › Netwerkklok › Tijdsverschil meten* aan om hem in plaats daarvan op de consoleklok in te stellen: controleer eerst de consoleklok, met *Klok synchroniseren via internet* uit, en zet die instelling pas daarna aan (zie [netwerkklok](features.md#geen-enkele-server-antwoordt)).

### Meldingen op de telefoon

Sinds 22.0.0 kan een console die nog aan de app op de telefoon gekoppeld is, de ouder waarschuwen als de pincode op de console wordt ingevoerd ([switchbrew](https://switchbrew.org/wiki/22.0.0), in het Engels). Of de ontgrendelingen van PlayGuard dat ook doen, is niet bekend.

## Waarom PlayGuard

Kinderen houden van videogames, en videogames betekenen schermen: een limiet hoort bij goed voor ze zorgen. Op een ongewijzigde Switch regelde de app van Nintendo op de telefoon dat. Zodra de console custom firmware draait, gaat er een hele nieuwe wereld open — en verdwijnt het ouderlijk toezicht, omdat de app op de telefoon de console niet meer bereikt. Weten hoe lang ze speelden, een limiet instellen, de game laten stoppen zonder ruzie of nog een keer "nog vijf minuutjes": het werd lastig.

De paar hulpmiddelen die er waren, deden het niet goed: activiteitsoverzichten die nauwelijks werden onderhouden en weinig detail gaven, ouderlijk toezicht dat ruw en onaf was. En ik wilde ook geen zelfgemaakte vervanging, of een sysmodule die altijd op de achtergrond draait. Het idee was om **het ouderlijk toezicht van de console zelf zoveel mogelijk te hergebruiken**, met alles wat het al doet — de limiet, de pincode, de waarschuwingen, de onderbreking — en de instellingen ervan terug op de console te brengen. Dat is PlayGuard.

Door het toezicht van de console zelf aan te sturen, gaat ook de deur open naar veel meer: speeltijd doorgeven aan een server thuis, er opdrachten van ontvangen, Home Assistant, automatiseringen. De eerste stap is er, een optionele verbinding met Home Assistant via MQTT ([handleiding](../home-assistant.md), in het Engels); waar het daarna heen kan gaan, staat in [de horizon van de roadmap](../../ROADMAP.md#horizon) (in het Engels).

## PlayGuard of een vervangende sysmodule?

PlayGuard stuurt het ouderlijk toezicht aan dat in de console zit (de dienst `pctl`), offline. De andere aanpak vervangt het door een sysmodule, bijvoorbeeld [NS Parental Control](https://github.com/TristanIsrael/NSParentalControl) (een sysmodule en een Tesla / Ultrahand-overlay).

| | PlayGuard | Een vervangende sysmodule |
|---|---|---|
| **Speeltijdlimiet** | Eén voor de console (de eigen timer van de console) | Eén per gebruikersaccount |
| **Pincode, waarschuwingen, onderbreking** | Die van de console | Zijn eigen |
| **Op de achtergrond** | Niets (de optionele herstel-sysmodule doet alleen iets bij het opstarten, als een `RESCUE`-bestand daarom vraagt; de agent van de verbinding met Home Assistant, ook optioneel, draait alleen als hij is geïnstalleerd) | Een sysmodule, vanaf het opstarten |
| **Na een firmware-update** | Het toezicht van de console blijft werken; PlayGuard opent alleen-lezen tot een versie de firmware ondersteunt | Het toezicht hangt ervan af of de sysmodule nog werkt |
| **Verwijderd van de SD-kaart** | De limieten blijven op de console | Het toezicht verdwijnt mee |

**Een andere limiet nodig voor elk kind?** Kies een vervangende sysmodule — de timer van de console heeft één limiet voor de hele console. Anders behoudt PlayGuard het toezicht van Nintendo en brengt het alleen de instellingen ervan naar de console.
