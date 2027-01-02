<!-- translated from docs/compatibility.md, sha256 a0d2ce244742 -->
# Compatibilité

Firmwares, Atmosphère et lanceurs pris en charge, emuMMC et sysMMC, et la comparaison avec un sysmodule de remplacement. Retour au [README](../../README.md).

## Versions prises en charge

**Testé sur console** — PlayGuard a tourné sur :

- **Firmware 23.6.0** — Atmosphère 1.12.x
- **Firmware 23.0.1** — Atmosphère 1.12.1
- **Firmware 22.0.0, 22.1.0, 22.5.0** — Atmosphère 1.11.x
- hbmenu, sphaira et le Homebrew App Store

**Devrait fonctionner, non testé** — rien dans PlayGuard ne l'empêche, mais personne ne l'a encore signalé ([retours bienvenus](https://github.com/boreale-labs/PlayGuard/discussions/categories/console-reports)). Chaque firmware demande un Atmosphère qui le démarre : celui indiqué ou un plus récent. La page de compatibilité du site montre ces retours avec ceux laissés sur la [fiche Bivouac](https://bivouac.boreale.dev/app/playguard/) de PlayGuard.

- **Firmware 23.0.0** — Atmosphère 1.12.0. Mêmes commandes que 23.0.1 dans la table de [switchbrew](https://switchbrew.org/wiki/Parental_Control_services).
- **Firmware 21.0.0 → 21.2.0** — Atmosphère 1.10.x. Toutes les fonctions.

**Avant 21.0.0, tout sauf le temps de jeu** — restrictions, code PIN, déverrouillage temporaire, activité, horloge réseau, application mobile et historique fonctionnent. Le bloc de réglages du minuteur (0x44 octets) n'a cette structure que depuis 21.0.0, donc PlayGuard désactive ce qui en dépend : les limites quotidiennes, l'alarme du coucher, le temps en plus et *Bloquer tous les jeux*.

- **Firmware 20.0.0 → 20.5.0** — Atmosphère 1.9.x
- **Firmware 19.0.x** — Atmosphère 1.8.0
- **Firmware 18.0.0 → 18.1.0** — Atmosphère 1.7.x
- **Firmware 17.0.x** — Atmosphère 1.6.x
- **Firmware 16.0.0 → 16.1.0** — Atmosphère 1.5.x
- **Firmware 15.0.x** — Atmosphère 1.4.x
- **Firmware 14.x** — Atmosphère 1.3.x
- **Firmware 13.x** — Atmosphère 1.1.0 → 1.2.6
- **Firmware 12.x et antérieur** — Atmosphère 1.0.0 et antérieur

PlayGuard vérifie qu'Atmosphère tourne, pas sa version : c'est le firmware qu'il démarre qui compte. *Console* affiche les deux.

## À savoir

### Lanceurs

Le lancement par-dessus un jeu (title override) est recommandé. L'application indique si elle tourne en application (par-dessus un jeu, ou depuis son propre forwarder sur le menu HOME) ou en applet (album). Par-dessus un jeu, la console compte le temps passé dans PlayGuard comme celui de ce jeu. Dans l'activité, il va au compte choisi au lancement : ouvrez-le avec le compte d'un parent, pas celui d'un enfant. Le minuteur est celui de la console, le même pour tous les comptes : il compte ce temps quel que soit le compte, sauf minuteur désactivé ou contrôle parental mis en pause par le code PIN ([détails](features.md#le-code-pin-met-le-contrôle-parental-en-pause-pendant-votre-visite)).

### Menus HOME de remplacement

C'est le menu HOME qui vérifie les limites de la console avant de lancer un jeu : un menu HOME de remplacement doit donc le faire aussi. [SwitchU](https://github.com/PoloNX/SwitchU) le fait depuis sa version 1.4.2 : son auteur l'a testé avec PlayGuard, et il respecte les limites de temps de jeu, les restrictions au lancement et à la reprise, le déverrouillage par un parent avec le code PIN et le verrouillage quand le temps est écoulé. Les autres menus de remplacement n'ont pas été testés ([vos retours sont bienvenus](https://github.com/boreale-labs/PlayGuard/discussions/categories/console-reports)).

### Nintendo Switch 2

Expérimentale, à partir de la 1.5.0, et bien moins essayée que sur Switch : gardez une copie de votre carte SD. Les releases contiennent `playguard-switch2.zip` pour une Switch 2 sous kaiHEN ; Atmosphère n'existe pas pour elle. Elle écrit comme sur une Switch 1, sans mode développeur : le code PIN (sur l'écran de la console), le niveau et ses restrictions, le temps de jeu, le temps en plus, les ordres à distance et la suppression du contrôle parental. L'horloge de la console, la dissociation de l'application du téléphone et la suppression de jeux n'y sont pas disponibles. Une sonde a vérifié la plupart de ces écritures sur le firmware 23.0.1 ; celles de PlayGuard lui-même n'ont été vérifiées sur aucune console, et sur un autre firmware il demande avant d'écrire. Rien de ce qui touche à Atmosphère (versions, correctifs de signature, forwarders, redirection DNS) n’y est vérifié ni affiché. *Connexions › Boreale Link* y installe, démarre, arrête et retire l'agent, sous forme de plugin kaiHEN ; Pulka embarque le même plugin et montre le même écran, et aucune des deux applications ne pose sa copie sur une plus récente ; il faut kaiHEN 1.0.0 ou après (ouncebrew/kaihen) : sous une version plus ancienne, il le dit, ou demande de redémarrer la console quand la carte est déjà à jour, et le reste de PlayGuard continue de fonctionner. Lui non plus n'a été essayé sur aucune console. L'agent peut aussi y afficher une courte carte par-dessus le jeu (plus que 10 minutes, temps ajouté, limite ou coucher quand l'alarme est coupée) : désactivé par défaut, à activer sur l'écran de l'agent, et pas encore essayé sur console. Son agent partagé est un plugin kaiHEN qui démarre avec kaiHEN, ce que son écran permet de désactiver. En mode développeur, *Connexions › Composants* propose aussi la version Switch 2 de la sonde de console Boréale ; ni l'agent de la Switch ni le module de secours n'y figurent. Si la console se fige au lancement de kaiHEN, supprimez le dossier `kaihen/plugins/boreale-link/` de la carte SD, ou remettez-y un fichier vide `flags/manual.flag`.

### Firmware plus récent

Au-delà du plus récent firmware testé sur console, PlayGuard s'ouvre **en lecture seule** et vérifie si une version plus récente le prend en charge. Si c'est le cas, il propose de mettre à jour (dans PlayGuard même, avec sphaira ou le Homebrew App Store). Sinon, vous choisissez : lecture seule, lecture seule avec les outils développeur (pour diagnostiquer le firmware), ou toutes les fonctions à vos risques. Le choix peut être mémorisé pour ce firmware et cette version de l'application ; *Console › Compatibilité* rouvre l'écran. Cet écran compte aussi les retours d'autres joueurs pour ce firmware et ce modèle de console (combien disent que ça marche, avec ou sans réglage du contrôle parental modifié, combien ont eu des problèmes) : ils informent seulement et ne débloquent rien. Ils sont lus dans un fichier sur GitHub à l'ouverture de l'écran ; hors ligne, l'écran le dit et tout le reste fonctionne pareil.

**Firmware validé.** Quand assez de joueurs signalent que changer un réglage du contrôle parental fonctionne sur un firmware plus récent, sans aucun échec, l'auteur de PlayGuard peut l'ajouter à une [liste validée](../../validated-firmware.json) publique, pour ce modèle de console. À chaque lancement sur un firmware plus récent, PlayGuard lit cette liste sur GitHub (rien n'est gardé sur la console) : si votre firmware y figure, pour votre version de PlayGuard ou une plus ancienne, toutes les fonctions sont disponibles comme sur un firmware vérifié, sans l'écran. Un choix que vous avez fait mémoriser reste appliqué. Hors ligne, ou si la liste est illisible, PlayGuard est en lecture seule et vous choisissez, comme ci-dessus. Un firmware retiré de la liste repasse en lecture seule au lancement suivant ; d'ici là, l'agent continue comme PlayGuard l'a laissé.

### emuMMC et sysMMC

Chacune a son propre contrôle parental, et PlayGuard ne voit que celui du système sur lequel il tourne. En emuMMC, *Console* et *Premiers pas* le signalent ; en sysMMC aussi, quand une emuMMC est configurée sur la carte SD. Réglez le contrôle parental sur les deux, ou masquez le menu de démarrage d'hekate pour qu'un enfant ne puisse pas choisir l'autre système. PlayGuard garde à part l'historique, les sauvegardes et l'état de chaque système (le sysMMC et l'emuMMC, dans `nand/`) ; les préférences et les profils sont communs.

### Risque de bannissement ?

PlayGuard ne contacte jamais Nintendo : en ligne, il ne joint que des serveurs de temps publics, GitHub (les retours d'autres joueurs sur un firmware plus récent, mises à jour, et les rapports que vous envoyez), switchbrew (le dernier firmware et ses notes de version) et le CDN du Homebrew App Store, `switch.cdn.fortheusers.org` (la version de PlayGuard qu'il propose). Ce qui fait bannir une console, c'est un firmware modifié ou une emuMMC qui se connecte à Nintendo ([FAQ switchbrew](https://switchbrewdocs.readthedocs.io/en/latest/faq.html), en anglais). Aucun bannissement lié à un changement du contrôle parental ou de l'horloge n'est documenté ; ce n'est pas une garantie.

### Une console sans Internet

C'est la cible de PlayGuard, et le minuteur a quand même besoin d'une horloge réseau réglée. Sans serveur de temps à interroger, *Temps de jeu › Horloge réseau › Mesurer l'écart* propose de la régler sur l'horloge de la console à la place : vérifiez d'abord l'horloge de la console, avec *Synchroniser l'horloge via Internet* désactivé, et n'activez ce réglage qu'ensuite (voir [horloge réseau](features.md#aucun-serveur-ne-répond)).

### Notifications sur le téléphone

Depuis 22.0.0, une console encore associée à l'application mobile peut prévenir le parent quand le code PIN est saisi sur la console ([switchbrew](https://switchbrew.org/wiki/22.0.0), en anglais). On ne sait pas si les déverrouillages de PlayGuard la déclenchent.

## Pourquoi PlayGuard

Les enfants aiment les jeux vidéo, et les jeux vidéo, ce sont des écrans : les limiter fait partie de prendre soin d'eux. Sur une Switch d'origine, l'application mobile de Nintendo s'en chargeait. En passant la console sous firmware personnalisé, le champ des possibles s'ouvre — mais le contrôle parental saute, car l'application mobile n'atteint plus la console. Savoir combien de temps ils ont joué, fixer une limite, faire arrêter le jeu sans bataille ni éternel « encore cinq minutes » devenait compliqué.

Les rares outils existants ne faisaient pas l'affaire : un suivi d'activité peu maintenu et peu détaillé, un contrôle parental peu développé et inabouti. Je ne voulais pas non plus d'un remplacement maison, ni d'un sysmodule qui tourne en permanence en arrière-plan. L'objectif : **réutiliser au maximum le contrôle parental de la console**, avec tout ce qu'il sait déjà faire — la limite, le code PIN, les avertissements, la suspension — et ramener ses réglages sur la console. C'est PlayGuard.

Piloter le contrôle parental de la console ouvre aussi la porte à bien plus : remonter le temps de jeu vers un serveur à la maison, recevoir des ordres, Home Assistant, des automatisations. La première étape est là, un lien facultatif avec Home Assistant par MQTT ([guide](../home-assistant.fr.md)) ; la suite possible est dans [l'horizon de la feuille de route](../../ROADMAP.md#horizon) (en anglais).

## PlayGuard ou un sysmodule de remplacement ?

PlayGuard pilote le contrôle parental intégré à la console (le service `pctl`), hors ligne. L'autre approche le remplace par un sysmodule, par exemple [NS Parental Control](https://github.com/TristanIsrael/NSParentalControl) (un sysmodule et un overlay Tesla / Ultrahand).

| | PlayGuard | Un sysmodule de remplacement |
|---|---|---|
| **Limite de temps de jeu** | Une pour la console (le minuteur de la console) | Une par compte utilisateur |
| **Code PIN, avertissements, suspension** | Ceux de la console | Les siens |
| **En arrière-plan** | Rien (le sysmodule de récupération optionnel n'agit qu'au démarrage, quand un fichier `RESCUE` le demande ; l'agent du lien Home Assistant, facultatif lui aussi, ne fonctionne qu'une fois installé) | Un sysmodule, dès le démarrage |
| **Après une mise à jour du firmware** | Le contrôle de la console continue de fonctionner ; PlayGuard s'ouvre en lecture seule jusqu'à une version qui prend le firmware en charge | Le contrôle dépend du bon fonctionnement du sysmodule |
| **Supprimé de la carte SD** | Les limites restent sur la console | Le contrôle disparaît avec lui |

**Besoin d'une limite différente pour chaque enfant ?** Choisissez un sysmodule de remplacement — le minuteur de la console n'a qu'une limite pour toute la console. Sinon, PlayGuard garde le contrôle parental de Nintendo et ramène simplement ses réglages sur la console.
