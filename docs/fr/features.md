<!-- translated from docs/features.md, sha256 12c9af16d9f4 -->
# Fonctions

Ce que fait chaque onglet, comment PlayGuard écrit sans risque, et ce que la console compte comme temps de jeu. Nouveau sur PlayGuard ? Commencez par la [prise en main](getting-started.md). Retour au [README](../../README.md).

<!-- github-only: the website shows each language's screenshots, in the page's theme -->

Les captures montrent le thème sombre, celui par défaut (en anglais).

| Aujourd'hui | Console |
|---|---|
| ![Aujourd'hui](../../images/screenshots/dashboard.png) | ![Console](../../images/screenshots/console.png) |
| **Temps de jeu** | **Temps de jeu › un jour en modification** |
| ![Temps de jeu](../../images/screenshots/play_timer.png) | ![Un jour en modification](../../images/screenshots/per_day.png) |
| **Activité** | **Un jeu** |
| ![Activité](../../images/screenshots/activity.png) | ![Un jeu](../../images/screenshots/activity_game.png) |
| **Protection › Restrictions d'âge** | **Temps de jeu › Horloge réseau** |
| ![Restrictions d'âge](../../images/screenshots/restrictions.png) | ![Horloge réseau](../../images/screenshots/clock.png) |
| **Protection** | **Préférences** |
| ![Protection](../../images/screenshots/protection.png) | ![Préférences](../../images/screenshots/preferences.png) |

## Commandes

| Bouton | Ce qu'il fait |
|---|---|
| ↑/↓ | Déplacer |
| Ⓐ | Valider |
| Ⓑ | Retour ou annuler (deux fois sur la barre latérale pour quitter) |
| Ⓧ | Actualiser (sur les onglets qui relisent la console) |
| Ⓨ | Notifications, depuis n'importe quel onglet |
| **−** | *Préférences*, depuis n'importe quel onglet (dans le pied de page, laissé de côté en premier quand les touches d'un écran ont besoin de la place) |
| **L** / **R** | L'onglet d'avant ou d'après en haut, en boucle du dernier au premier |
| **L3** | Grille ou liste, sur les écrans de jeux |
| **ZL**, **ZR** | Dans *Tous les jeux* : ce qui est affiché, et dans quel ordre |
| **+** | Enregistre les limites par jour (et la semaine modifiée dans *Temps de jeu*) |
| **ZL** | *Aide* sur un réglage qui porte un **?** à côté de son nom |
| **ZR** | *Annuler*, pendant quelques secondes après l'enregistrement d'une modification |

L'application est organisée en onglets, comme les paramètres de la console ; chacun a sa section ci-dessous.

- **Ce qui a échoué est dit dans une boîte de dialogue, ce qui a réussi dans une notification.** Un dialogue ne dit que ce qui s'applique à cette console maintenant : que le jeu en cours serait suspendu, seulement quand un jeu est ouvert ; que l'application compagnon pourrait écraser une modification, seulement quand elle est associée et peut se synchroniser.
- **L'en-tête** montre l'état du contrôle parental par une icône à côté de la cloche : un bouclier quand il est actif, un cadenas ouvert quand il est déverrouillé temporairement, un triangle quand il est désactivé, un signe de pause quand PlayGuard le met en pause lui-même (l'apparence *Mosaïque*, sans cloche, le dit en mots). La toucher mène là où on l'annule ou le règle. Un déverrouillage temporaire n'est pas une notification. Quand l'application est en lecture seule, la pastille de l'en-tête dit *Lecture seule*, les actions qui écriraient sont grisées et refusées en disant où la désactiver ; la toucher mène à l'écran du firmware ou à *Développeur*. Le pied de page indique les touches qui les ouvrent depuis n'importe quel onglet : ⊖ pour les *Préférences*, Ⓨ pour les notifications (avec leur nombre).
- **En lecture seule**, les actions restent à leur place, grisées, et disent pourquoi quand on les choisit.

## L'apparence : Cadran

L'apparence de PlayGuard s'appelle Cadran : une barre d'icônes pour les onglets, une palette bleu nuit ou blanc froid (selon le thème), des cartes au lieu des listes. L'en-tête affiche le nom de l'appli et sa version, et la barre nomme l'onglet ouvert. Chaque onglet s'ouvre sur l'essentiel (un anneau, des tuiles, des cartes, des puces), ses autres réglages en dessous.

- **La pastille de l'en-tête** dit de quoi parle l'onglet (*Contrôle parental actif*, *Temps de jeu actif*…) ; contrôle parental déverrouillé, elle le dit sur chaque onglet, et la toucher ouvre *Aujourd'hui › Réactiver* ; en pause pendant votre visite (voir [plus bas](#le-code-pin-met-le-contrôle-parental-en-pause-pendant-votre-visite)), elle dit *Contrôle parental en pause*, sans alerte, et la toucher explique ce que c'est. Le texte secondaire ne descend jamais sous 15 px, pour se lire depuis le canapé sur une télé. L'horloge du pied de page affiche les heures et les minutes (*16:00*).
- **Les dialogues** sont des cartes aux boutons en pilules, la confirmation en turquoise (en corail quand elle supprime ou arrête quelque chose).
  - Les choix s'ouvrent en carte au-dessus des aides, le choix actuel sur un turquoise léger avec sa coche. Le contour turquoise n'est qu'au focus, partout : un niveau, un compte, un choix en vigueur garde le fond léger.
  - Un long dialogue s'estompe en bas tant que la suite continue, et son avertissement (une partie sur le point d'être suspendue) vient en premier, dans une carte orange.
  - Un échec a pour titre ce qui a échoué, le code d'erreur en petit sous la raison, et propose *Envoyer un rapport* quand c'est utile.
  - Les messages apparaissent en cartes sous l'en-tête, avec une coche turquoise pour ce qui a été fait et une marque orange pour ce qui a été refusé.
- **Les autres écrans** prennent la même allure : l'éditeur par jour d'un profil montre la semaine comme *Temps de jeu* (modifiée de la même façon, les remplissages rapides en tuiles) ; *Jeux installés* et *Tous les jeux* mettent leurs lignes en cartes ; *Profils* et *Aide et diagnostic* donnent son icône à chaque ligne.
- **Taille du texte** (*Préférences*, ou **AA** dans l'en-tête) :
  - *Automatique*, par défaut, agrandit tous les textes de 25 % quand la console est sur sa station, sur la TV, et les remet en mode portable ; *Plus grande* les garde agrandis, *Très grande* les agrandit de 50 %, *Normale* jamais.
  - Les noms d'onglets de la barre latérale grandissent aussi, de 25 % eux aussi ; le titre, la pastille et la date de l'en-tête, les touches et l'heure du pied de page grandissent un peu moins (de 15 à 20 %), leurs lignes étant déjà pleines. Un nom trop long pour sa place dans une langue est dessiné un peu plus petit, jamais plus petit qu'en taille normale, plutôt que coupé. Les noms des niveaux de *Restrictions* gardent leur taille, déjà grands.
  - Le changement est immédiat, sur tous les écrans, sans relancer.
  - Les 25 % viennent d'une TV 55" en 4K : le plus petit texte (15 px) y fait alors 14,6 mm de haut en capitales, 20′ d'arc à 2,5 m, où la lecture est confortable (16′ en taille normale, le strict minimum).
- **Effets visuels** (*Préférences › Apparence*) : *Automatique : complets sur la TV* garde le halo de fond et chaque mouvement de l'interface tant que la console est sur son dock : les écrans et leurs lignes qui prennent place, l'anneau qui se trace et glisse vers une nouvelle valeur, le battement de l'anneau de l'écran enfant dans ses dernières minutes, les petites réponses à une pression. En main (en portable ou sur son pied, chargée ou non), il les retire tous, et remettre la console sur le dock les fait revenir. *Toujours complets*, par défaut, les garde aussi en main. *Mouvements réduits* retire chaque mouvement décoratif, sur le dock aussi, et garde le halo : pour qui le mouvement fatigue.
- **Barre latérale** (*Préférences*) : *Automatique : ouverte pour choisir un onglet*, par défaut, garde la barre latérale sur ses icônes tant qu'un onglet a le focus, pour lui laisser la place ; revenu sur la barre (Ⓑ ou ← depuis un onglet, ou un toucher sur une icône), elle s'ouvre par-dessus l'onglet avec les noms, et se replie dès qu'on entre dans un onglet (→, Ⓐ ou un toucher sur l'onglet). L'onglet garde sa largeur dans les deux cas : rien ne bouge dessous. *Toujours ouverte* garde les noms à côté des icônes, comme avant ; *Icônes seules* ne garde que les icônes, les onglets plus larges. Repliée, la pastille ambre d'un onglet se place sur le coin de son icône.
- **Journaux et rapports** (*Aide et à propos*) : *Ouvrir le journal de l'app* ouvre le journal comme un terminal (celui de l'agent ou de l'app : heure, niveau, module, texte ; défilement, filtre par niveau, module ou recherche, export). *Niveau enregistré* va d'Erreur à Verbeux (Debug et Verbeux seulement quand le mode développeur est actif) : Erreur et Avertissement disent ce qui a échoué ou été refusé, Info chaque changement d'un réglage, d'un profil, d'une sauvegarde ou d'un forwarder, Debug les décisions (quels jeux ont été vérifiés, quel fichier a été gardé ou mis de côté), Verbeux chaque lecture et écriture ; *Taille d'un fichier de journal* et *Anciens fichiers gardés* règlent la rotation des journaux de l'app et de l'agent. *Rapports conservés*, *Supprimer les rapports après* et *Place pour les rapports* règlent combien de rapports enregistrés, de fichiers de plantage, de journaux de session et de liens de rapports envoyés en ligne sont gardés.
- **Aide sur un réglage :** un **?** à côté du nom d'un réglage dit qu'il y a une explication. **ZL** (*Aide* dans le pied de page) ou un toucher sur la marque l'ouvre : ce que fait le réglage, ce qu'il change en pratique, un conseil et ce qu'il est bon de savoir. L'ouvrir ne modifie rien ; ZL, Ⓑ ou *OK* la ferme. Les réglages dont le nom suffit n'en ont pas.
- **Annuler :** après l'enregistrement d'une modification, **ZR** *Annuler* reste quelques secondes dans le pied de page : il ouvre cette modification dans l'historique, pour remettre la valeur précédente. Un historique vide le dit dans une carte.

## Notifications — ce qui demande votre attention, depuis n'importe quel onglet

Une cloche dans l'en-tête, à gauche de la version, regroupe ce qui demande l'intervention du parent ; Ⓨ ouvre la liste depuis n'importe quel onglet. Son badge compte toutes les entrées de la liste, à faire ou pour information (*5* pour deux choses à faire et trois versions plus récentes) : orange tant qu'une est à faire, gris quand il n'y a que de l'information. Marquer une entrée comme lue, ou en ignorer une, la retire du compte. Les badges des onglets ne comptent que les entrées à faire qui relèvent d'un onglet : leur somme peut être inférieure au nombre de la cloche, et la liste le dit sur sa première ligne (*7 notifications, dont 4 sur des onglets*).

À gauche de la cloche, la langue (son code, *FR*, *EN*…) et le thème (un soleil pour clair, une lune pour sombre, un cercle à moitié plein quand il suit la console), puis la taille du texte (**AA**, son grand A en turquoise quand le texte est agrandi) : un appui ouvre la même liste que dans *Préférences*, et **−** ouvre les *Préférences* depuis n'importe quel onglet. Un nouveau thème ou une nouvelle palette prend effet tout de suite sur chaque écran, sans rien refaire ; une nouvelle langue aussi, chaque écran refait sur le même onglet avec la sélection sur la même ligne, chinois et sa police compris. La liste des thèmes finit par la palette ([plus bas](#préférences)).

### À faire

Chacune avec un triangle orange, comptée en orange sur la cloche ; elle reste jusqu'à ce que ce soit réglé :

- pas encore de code PIN, ou un code PIN que n'importe qui essaierait en premier (0000, 1234, 1212, 2580… : vérifié sur la console, jamais affiché) ;
- un code PIN sur la console alors que PlayGuard s'ouvre sans lui (*Protéger PlayGuard par le code PIN* sur *Jamais*) ;
- le contrôle parental déverrouillé temporairement (*Réactiver*) ;
- du temps en plus d'un jour précédent à retirer ;
- l'alarme « temps écoulé » désactivée ;
- des modifications faites en dehors de PlayGuard ;
- la console qui ne compte pas le temps de jeu ;
- une horloge réseau imprécise.

### Pour information

Chacune avec un « i », comptée sur la cloche ; elle peut être marquée comme lue :

- une limite encore abaissée par *Arrêter le jeu pour aujourd'hui* un jour précédent (*Remettre*) ;
- une nouvelle version installée (*Nouveautés* ; après une mise à jour sur place, la version précédente gardée), ou une nouvelle version de PlayGuard ;
- un rapport envoyé en ligne (*Afficher le lien*), ou PlayGuard fermé de façon inattendue la dernière fois (*Envoyer un rapport*) ;
- le temps de jeu de la semaine (tous les 7 jours jusqu'à lecture ; avec la comparaison par jour avec la semaine d'avant), et une limite dépassée deux jours ou plus sur les 7 derniers quand la console se contente de prévenir ;
- une sauvegarde des réglages à faire (aucune, ou aucune depuis 30 jours) ;
- tous les jeux bloqués depuis une semaine ;
- un nouveau compte utilisateur ;
- l'application mobile associée ;
- l'horloge réseau trouvée décalée au lancement.

### Console

Les entrées qui concernent la console plutôt que le contrôle parental viennent en dernier, sur une ligne que Ⓐ ouvre (ouverte d'emblée quand il n'y a rien d'autre). Elles sont comptées sur la cloche comme les autres (la pastille de l'onglet Console ne compte que celles à faire) :

- des jeux installés qui ne peuvent pas démarrer (*Vérifier les jeux installés*), des patchs de jeux à vérifier ;
- la carte SD presque pleine (moins de 500 Mo) ;
- un fichier de PlayGuard qui n'a pas pu être mis de côté ou écrit sur la carte SD ;
- un composant qui a quelque chose à faire : un agent ou un module de secours plus récent à installer, ou la console à redémarrer pour le module de secours, jusqu'à ce qu'elle l'ait été (*Ouvrir* le montre dans *Connexions › Composants*) ;
- une version qui n'a pas fini de démarrer et dont PlayGuard est revenu (*Envoyer un rapport*).

Celles pour information : un retour à la version précédente, un firmware non testé avec cette version, une nouvelle version d'Atmosphère, de hekate ou du firmware (lue dans les vérifications de l'agent quand il en fait (actives par défaut, *Connexions › Composants*), sinon vérifiée par PlayGuard en arrière-plan au démarrage quand la dernière vérification a plus d'un jour ; l'entrée du firmware conseille d'attendre qu'Atmosphère le prenne en charge), une nouvelle version de l'intégration Home Assistant (une fois qu'elle a indiqué la version que Home Assistant utilise : *Nouveautés* montre ce qui a changé depuis et le QR code qui l'ouvre dans la Marketplace), le numéro de série non masqué sur emuMMC, le contrôle parental propre à l'autre système, un fichier de PlayGuard trouvé endommagé et mis de côté (une notification au lancement y renvoie). Là aussi : l'agent Boréale disparu de la carte SD sans avoir été supprimé depuis PlayGuard (extraire à nouveau les fichiers d'Atmosphère peut l'enlever), avec le dernier jour où il a été vu ; Ⓐ ouvre l'onglet *Connexions* pour le réinstaller. Si un autre homebrew ou vous-même l'avez supprimé exprès, marquez l'entrée comme lue.

### Les autres homebrews Boréale

Sous les entrées de PlayGuard, chaque autre homebrew Boréale installé sur la console qui a quelque chose à dire a sa section, à son nom : ce qu'il télécharge, ce qui a échoué, ce qui vous attend chez lui (à faire ou en échec en orange). Ⓐ sur une entrée lance ce homebrew à l'écran qu'elle indique, une fois PlayGuard fermé ; quand PlayGuard n'a pas été lancé depuis le menu des homebrews, un message invite à l'ouvrir depuis ce menu. Rien de l'autre homebrew ne s'exécute dans PlayGuard. Ce qui est à faire ou en échec chez lui est compté sur la cloche avec les entrées de PlayGuard, relu chaque minute tant que l'écran principal est ouvert ; *Préférences › Notifications › Les notifications des autres homebrews Boréale* masque ces sections et leur compte. En retour, les entrées de PlayGuard s'affichent dans leurs cloches, et en ouvrir une lance PlayGuard sur l'onglet où elle se règle. Une fois par jour, la vérification de la mise à jour de PlayGuard cherche aussi une version plus récente de chaque autre homebrew Boréale installé, et garde la réponse dans `config/boreale/updates.conf` : un homebrew qui a une version plus récente a sa propre ligne dans cette liste (*Pulka 1.4 est disponible*), et Ⓐ dessus ouvre *Aide et à propos*. Les homebrews lisent ce fichier au lieu d'interroger chacun le réseau ; une vérification qui n'atteint pas le réseau laisse la dernière réponse en place.

### Comportement des entrées

- Chaque section liste ses entrées dans un ordre fixe, quelle que soit la vérification qui a fini la première.
- **Dans la barre latérale**, une pastille ambre à côté du nom d'un onglet compte ses entrées à faire, là où elles se règlent : l'onglet Protection (pas de code PIN, un code PIN trop simple, PlayGuard sans son code PIN, déverrouillé temporairement), Temps de jeu (l'alarme désactivée, la console qui ne compte pas, l'horloge réseau), *Aujourd'hui* (des changements faits hors de PlayGuard, du temps en plus à retirer), la Console (ses entrées ci-dessus). Les entrées ignorées et celles pour information ne sont pas comptées.
- Dans l'onglet, la même pastille est sur la ligne où chacune se règle (*Horloge réseau*, *Jeux installés*, *Stockage*, *Patchs de jeux* ; *Code PIN ›* (dans Protection : la ligne ouvre *Définir ou changer le code PIN*, *Protéger PlayGuard par le code PIN*) ; *Avancé* du Temps de jeu pour l'alarme), et l'onglet s'ouvre sur la première d'entre elles. Une ligne sans valeur propre dit à quoi sert la pastille, en orange, juste avant (*Facile à deviner*, *Imprécise*).
- **Ⓐ** sur une entrée fait la correction (*L'activer*, *La régler*, *Mettre à jour*…) ou ouvre l'onglet où elle se fait. Une entrée disparaît d'elle-même une fois réglé ce qu'elle signale.
- **Ⓧ** marque une entrée pour information comme lue ; **Ⓨ** les marque toutes. Une entrée marquée comme lue le reste au lancement suivant, jusqu'à ce que son texte change.
- **Ignorer :** quelques entrées à faire peuvent être ignorées avec Ⓧ, après une confirmation et le code PIN : un code PIN que tout le monde essaierait en premier, PlayGuard qui s'ouvre sans le code PIN, l'alarme « temps écoulé » désactivée, la carte SD presque pleine (jamais l'absence de PIN, le contrôle parental déverrouillé, l'horloge, le minuteur qui ne compte pas ni les fichiers de PlayGuard). Une entrée ignorée n'est plus comptée et s'affiche en dernier sous *Ignorés*, où Ⓐ la fait compter de nouveau. Elle revient d'elle-même 30 jours plus tard (sauf si *Rappeler les avertissements ignorés après 30 jours* est désactivé), dès que le problème a été corrigé puis se reproduit, ou, pour le code PIN, avec un nouveau code d'une autre longueur.
- **Messages récents**, à la fin de la liste : les dix derniers messages que PlayGuard a affichés un instant depuis son lancement, chacun avec son heure ; Ⓐ en réaffiche un. Ils ne sont jamais comptés, et la liste repart de zéro au lancement suivant.
- *Préférences › Notifications* désactive trois types : versions d'Atmosphère, de hekate et du firmware ; temps de jeu de la semaine ; rappels (sauvegardes, second système de la console, jeux bloqués).
- L'état derrière est relu au lancement de PlayGuard, toutes les minutes sur l'écran principal, et toutes les 5 s tant qu'*Aujourd'hui* est affiché.

## Aujourd'hui — la journée en un coup d'œil

*[L'essayer dans le simulateur ›](https://guard.boreale.dev/simulator/?utm_source=github&utm_medium=docs)*

### L'anneau et la ligne

**Le temps restant** en anneau : un jour sans jeu dit *Pas de jeu*, pas *0 min* ; le temps en plus donné aujourd'hui y forme un segment plus clair à son extrémité, et l'anneau glisse vers chaque nouvelle valeur.

Dessous, ce qui arrêtera le jeu en premier :

- avant la fin du temps ou l'alarme du coucher, le reste de la journée sur une ligne, maintenant à gauche, chacune d'elles une marque avec son heure (*16:40 temps écoulé*, *21:00 coucher*), en sarcelle jusqu'à la première, en orange dans ses 15 dernières minutes ;
- sinon en mots : l'alarme du coucher une fois le temps du jour épuisé, l'heure où le jeu est de nouveau permis ; contrôle parental déverrouillé, la limite du jour en pause et pourquoi.

### Les actions

- **Temps en plus**, ses montants sur une rangée (+15 min, +30 min, +1 h), chacun à portée d'un appui, puis **…** pour tout autre (une durée, un autre jour) : un montant sélectionné déplace la fin du temps sur la ligne (*avec 15 min de plus*), ou dit sur la marque de l'alarme du coucher qu'elle arrive d'abord ; le premier ressort en sarcelle dès qu'il reste 15 min ou moins, ou plus rien.
- **Fini pour aujourd'hui**, **Écran enfant**.
- **Limite du jour…** : la limite du jour choisie sur place, écrite après une confirmation.
- **Le profil en vigueur**, par son nom, dès qu'un profil est enregistré (*Profils…* quand aucun ne correspond) : Ⓐ les liste, celui en vigueur coché, pour en appliquer un autre après une confirmation (les jours qui changent), ou *Gérer les profils…*.
- Contrôle parental déverrouillé, **Réactiver** passe en premier, sur toute la largeur, et *Temps en plus* s'efface.
- Sans limite sur aucun jour, **Définir les limites de la semaine** ouvre la semaine de *Temps de jeu*.

### Les cartes et les pastilles

- L'**alarme du coucher** (l'heure où le jeu est de nouveau permis, ou dans combien de temps elle sonne quand la console ne le dit pas ; désactivée, *Désactivée* en grand et Ⓐ *La régler*), le **contrôle parental** et l'**horloge réseau**, en cartes.
- L'état de la console en **pastilles** :
  - l'une dit si la redirection DNS d'Atmosphère bloque les serveurs de Nintendo, et Ⓐ dessus lesquels et ce que cela change : plus de synchro pour l'application mobile, une horloge réseau qui ne se règle plus seule ;
  - une autre, ouvert en application, que le temps passé dans PlayGuard est décompté : comme ce jeu quand il est ouvert par-dessus un jeu (*Ouvert depuis un jeu*), sous le nom de son icône quand il est lancé par un forwarder du menu HOME (*Ouvert par son icône HOME*), Ⓐ disant comment ;
  - un jeu laissé ouvert sur le menu HOME apparaît en pastille orange (*toujours décompté*, Ⓐ disant pourquoi), quand la pastille sur le temps de PlayGuard lui-même ne le dit pas déjà ;
  - ni l'une ni l'autre quand le contrôle parental est en pause pendant votre visite : le temps passé ici n'est alors pas celui de l'enfant.
- Les pastilles mettent d'abord ce qui demande le parent (orange, avec un triangle), puis ce qui est actif (sarcelle, avec une coche), puis le reste (gris, avec un point) : la forme le dit autant que la couleur.
- Ce qui va bien et ce qui est seulement signalé se replient en une pastille après celles qui demandent le parent (*✓ 3 vérifications OK*) ; Ⓐ dessus les affiche, tant que l'onglet reste ouvert.
- Sous les pastilles, le temps en plus encore à retirer (Ⓐ le retire) et l'alarme « temps écoulé » tant qu'elle est désactivée (Ⓐ la réactive).

### L'apparence de départ

Le premier lancement demande quelle apparence adopter : *Horizon* (proposée d'office), *Boréale* ou *Mosaïque*, chacune avec une image de son écran principal, dans le thème en place. Ⓐ prend celle qui est sélectionnée, puis *Premiers pas* s'ouvre ; Ⓑ remet le choix à plus tard, avec Horizon. L'apparence native de la Switch reste dans *Préférences › Apparence*, avec les trois autres.

Après une mise à jour depuis une version qui ne le demandait pas (1.4.0 ou avant), le même écran vient une seule fois, après *Nouveautés* : l'apparence en place est signalée, *Horizon* est marquée comme nouvelle, et Ⓑ garde l'apparence et les couleurs telles qu'elles étaient. Quand plusieurs de ces écrans se suivent, une ligne en haut montre les étapes et celle où vous êtes.

### Premiers pas

Tant que le code PIN et les limites de la semaine ne sont pas définis, une carte au-dessus des cartes liste les trois étapes (le code PIN, une limite quotidienne, l'horloge réseau), chacune cochée en sarcelle une fois faite ou cerclée d'orange, avec combien sont faites (*1 sur 3*) ; Ⓐ sur l'une la fait sur place.

### La console décompte-t-elle ?

Le temps de PlayGuard lui-même compte quand il tourne comme une application : avec une limite aujourd'hui, le temps restant doit donc baisser tant qu'il est ouvert. S'il n'a pas bougé pendant environ 90 s à l'écran (minuteur actif, limite aujourd'hui, ni déverrouillage ni pause pendant votre visite, pas d'ouverture depuis l'album), une ligne orange sous le temps joué indique *La console ne décompte pas le temps de jeu en ce moment*, avec les causes probables :

- l'horloge a été reculée (le décompte reprendra plus tard) ;
- l'horloge réseau n'a jamais été réglée (*Temps de jeu › Horloge réseau*) ;
- une limite vient d'être écrite (lancez un jeu une minute, puis vérifiez).

Elle disparaît dès que le temps restant bouge de nouveau. *Temps de jeu* l'indique aussi.

### Modifié en dehors de PlayGuard

Le temps de jeu du jour reparti de zéro le même jour (un changement d'horloge fait cela), l'horloge de la console déplacée de plus de 5 minutes, des limites différentes de celles que PlayGuard a vues en dernier (l'application mobile, un autre outil) : une carte orange au-dessus de l'anneau jusqu'à ce qu'elle soit masquée (Ⓐ) ou jusqu'au lendemain, et une entrée dans l'historique des modifications. PlayGuard ne tourne pas en arrière-plan : il ne voit que ce qui a changé pendant qu'il était ouvert, ou depuis sa dernière ouverture, quand il relit la console.

### Les réglages ont bougé

Les réglages de PlayGuard sont en sept rubriques, les mêmes dans toutes les apparences : Temps de jeu, Protection, Console, Connexions, Sauvegardes, Préférences, Aide et à propos. *Boréale* et *Native* les ont dans la barre latérale, sous *Aujourd'hui* et *Activité* ; *Mosaïque* en tuiles ; *Horizon* dans le panneau de **＋**, chacune avec quelques mots sur ce qu'elle contient.

Après une mise à jour depuis une version qui les avait ailleurs, un écran dit une fois où ils sont passés, après *Nouveautés* et le choix d'une apparence : seul ce qui a bougé depuis votre version est listé, sous le nom de sa rubrique. Une première installation ne l'affiche jamais. L'onglet de démarrage, les onglets masqués de la barre latérale et les raccourcis suivent d'eux-mêmes.

### À la limite

La console affiche « temps écoulé », puis suspend le jeu (sans « continuer ») ou se contente de prévenir : *Quand le temps est écoulé* indique lequel et permet de le changer, une fois une limite ou une heure du coucher réglée ([détails, en anglais](../parental-controls.md#when-the-time-runs-out)).

### Temps en plus et arrêt du jeu pour aujourd'hui

- **Temps en plus aujourd'hui** : +15 min, +30 min, +1 h par défaut.
- **Arrêter le jeu pour aujourd'hui** : limite à 0 pour aujourd'hui seulement, *maintenant* ou *dans 5 minutes* quand le temps joué est connu (la limite devient alors le temps joué + 5 min, le temps de sauvegarder). Au reverrouillage, le « temps écoulé » de la console apparaît, et la progression non sauvegardée peut être perdue — la confirmation le signale.
- **Le lendemain** — au lancement, ou à minuit si l'application est ouverte — PlayGuard remet la limite habituelle :
  - après du temps en plus, de lui-même, sans question ni code PIN (il ne fait que baisser la limite, comme la réactivation du contrôle parental), en déverrouillant un instant si le minuteur décompte et en reverrouillant aussitôt. Il attend tant qu'il ne peut pas écrire (mode lecture seule, firmware non pris en charge, *Bloquer tous les jeux* activé) et, une semaine plus tard le même jour, tant que la limite plus basse arrêterait le jeu en cours (alors le lendemain). Pour garder plus de temps un jour donné, changez la limite de ce jour ;
  - après *Arrêter le jeu pour aujourd'hui*, il demande s'il faut garder 0 ou remettre la limite (avec le code PIN, comme tout changement qui relève une limite), ou la remet comme tout changement (*Temps de jeu › Temps en plus › Remettre la limite d'office après un arrêt du jeu*) ; remettre « sans limite » est toujours demandé.
- **Du temps en plus un autre jour** (*Temps en plus › Un autre jour…*, en fin de liste) : demain ou l'un des cinq jours suivants, chacun avec sa limite, puis la durée. La limite de ce jour est relevée tout de suite, pour cette date seulement, et remise d'elle-même (elle ne fait que baisser) à la prochaine ouverture de PlayGuard une fois la journée passée — pas sur une console où PlayGuard n'est pas ouvert, où le même jour suivant la garde aussi. Un seul à la fois : la liste propose alors de le retirer (sa limite remise aussitôt). Une modification de la limite de ce jour entre-temps (la semaine, un profil…) l'emporte : rien n'est remis.
- **L'écran « temps écoulé » de la console**, quand un coucher est réglé : après un changement qui redonne du temps, la console garde cet écran. PlayGuard le ferme en coupant le coucher du jour 5 secondes puis en le remettant, une fois le contrôle parental reverrouillé (pas pendant les heures du coucher). Le coucher est d'abord noté sur la carte SD : il revient même si PlayGuard est fermé entre-temps.

### L'écran enfant

*Écran enfant* sur *Aujourd'hui*, pour confier la console :

- seulement le temps restant (contrôle parental déverrouillé, la limite du jour, en pause), l'heure de fin (*Fin vers 16:40* ; quand l'alarme du coucher arrive avant, l'anneau fait le compte à rebours jusqu'à elle, *45 min avant le coucher*, comme dans la dernière heure d'un jour sans limite), le coucher et ce qui se passe quand le temps est écoulé ;
- fait pour se lire de l'autre bout de la pièce, sur la TV ; son texte garde sa taille quelle que soit la taille du texte (seuls le titre et le pied de page la suivent, comme sur tous les écrans) ;
- dans les 5 dernières minutes (de jeu ou avant le coucher), la fin passe en orange et l'anneau pulse lentement ; le coucher passe en orange dans ses 30 dernières ;
- Ⓐ et Ⓨ, les touches du parent, sont indiquées en petit en haut à droite, pour que le pied de page ne montre que celle de l'enfant ;
- Ⓐ ouvre PlayGuard, les écrans du parent, avec le code PIN ; Ⓨ donne du temps en plus depuis là, après le code PIN (les montants de *Temps en plus*, l'écran enfant restant affiché) ; Ⓑ quitte PlayGuard, sans rien demander ;
- tant que le contrôle parental est déverrouillé temporairement (*Déverrouiller temporairement*), l'écran s'ouvre en proposant de le réactiver à la fermeture de PlayGuard (*Réactiver à la fermeture*) ou de le laisser déverrouillé : demandé à l'arrivée sur l'écran enfant, pas quand l'enfant le quitte ;
- avec *Préférences › Au démarrage › Démarrer sur l'écran enfant*, PlayGuard s'ouvre dessus, à la place de l'écran verrouillé de *Pour ouvrir PlayGuard* (son code PIN est demandé par Ⓐ et Ⓨ) : les vérifications du démarrage et leurs écrans (nouvelle version, firmware, premiers pas) attendent l'entrée du parent.

En texte plus grand, *Aujourd'hui* tient toujours sur un écran : la ligne au-dessus du titre ne dit plus que le jour et sa limite (*JEUDI · 2 h*), les boutons et les cartes se resserrent un peu. Actualisation toutes les 5 s (Ⓧ pour actualiser tout de suite).

## Activité — qui a joué à quoi, et combien de temps

*[L'essayer dans le simulateur ›](https://guard.boreale.dev/simulator/?tab=activity&utm_source=github&utm_medium=docs)*

Temps passé sur chaque jeu **aujourd'hui**, sur les **7 derniers jours** et **depuis toujours**, lu dans le journal d'activité de la console — pour tous les comptes ou **un seul compte utilisateur** (les comptes en puces en haut, quand la console en a plusieurs). PlayGuard s'ouvre sur le dernier compte affiché, ou sur celui choisi dans *Compte affiché en premier* (tous les comptes, ou un seul ; en bas de l'onglet, avec *Tous les jeux*).

### En haut

- Les comptes en puces, la période et *Exporter*.
- Aujourd'hui, les 7 derniers jours et depuis toujours en chiffres. Sous les 7 derniers jours, la comparaison avec les 7 d'avant, par jour : ▲ *20 min de plus par jour que la semaine d'avant* en orange, ▼ de moins en sarcelle, *comme la semaine d'avant* à 5 minutes près.
- Les quatre jeux les plus joués en cartes (Ⓐ en ouvre un) ; sur les 7 derniers jours, celui qui a le plus augmenté par rapport à la semaine d'avant le dit, dès une demi-heure (▲ *2 h de plus que la semaine d'avant*).
- Rien de joué sur la période : une carte le dit, avec *Voir depuis toujours* quand il y a quelque chose à voir.

Puis une ligne pour chacune des suites, sur son propre écran : *Tous les jeux*, *Résumé*, *Heures de jeu, 7 derniers jours*.

### Résumé et heures de jeu

- ***Résumé*** s'ouvre sur **un graphique des sept derniers jours** (aujourd'hui à droite, une légende dessous), avec la limite de cette semaine pour chaque jour en trait et le temps au-delà en orange, marqué !. Dessous, les chiffres sur la période choisie, que l'on peut y changer (aujourd'hui, les 7 derniers jours, les **30 derniers jours** ou depuis toujours), pour le compte affiché : moyenne par jour, le jeu le plus joué, les jours joués et le plus chargé (7 derniers jours), la session moyenne (depuis toujours).
- ***Heures de jeu, 7 derniers jours*** : un carré par heure de chaque jour, à partir du jour où la semaine commence (*Préférences › Langue et calendrier* ; lundi par défaut dans une grande partie de l'Europe), plus il est vif plus on a joué (tous les jeux, le compte affiché) ; puis les sessions (le jeu entrecoupé de pauses de moins de 5 minutes compte pour une session, changement de jeu compris) et leur durée moyenne, la plus longue et son jour, les deux heures d'affilée les plus jouées, et le temps joué entre 21:00 et 06:00.

### Tous les jeux et la page d'un jeu

- **Tous les jeux**, sur un écran à part : chaque jeu joué sur la période, les plus joués d'abord, en **grille de jaquettes** ou en **liste** (L3 bascule, et le choix est gardé), avec les chiffres du jeu sélectionné toujours en haut : son icône et son nom, le temps sur la période, depuis toujours, les lancements et la dernière partie. Ⓧ choisit la période (l'onglet Activité suit). Sur un ordinateur, taper les premières lettres d'un nom va au jeu, ici comme dans *Jeux installés*. Une ligne sous eux ouvre *Console › Jeux installés*. **ZL** affiche tout, les jeux seuls ou les homebrews seuls, chacun avec son nombre ; **ZR** les range par temps de jeu, dernière partie ou nom (un titre sans nom vient en dernier). Les deux sont dits à l'écran, avec *Par défaut* dès que l'un a changé ; l'écran s'ouvre toujours sur tout, dans l'ordre choisi dans *Préférences › Au démarrage*.
- Les icônes sont lues autour du jeu sélectionné (pas en mode applet, pour économiser la mémoire) ; une manette grise les remplace en attendant, et pour un jeu qui n'en a pas.
- Une grande bibliothèque affiche ses 50 premiers jeux, puis *Afficher tous les jeux* (100 jeux au plus en mode applet) ; l'export les contient toujours tous. PlayGuard lit 256 jeux au plus (ceux de la semaine d'abord) : au-delà, l'onglet Activité, Tous les jeux et l'export (sauf CSV) signalent qu'il en manque, et le total depuis toujours ne les compte pas.
- **Ⓐ sur un jeu :** dernière et première parties, lancements et classification d'âge, les chiffres du jour, des sept derniers jours et depuis toujours, et les sept jours en barres. Puis une ligne pour chaque suite : *Sessions*, *Mois par mois* et *Par compte utilisateur* (leurs listes, chacune sur son écran), *Nom et image* ; un homebrew a d'abord *Joué par*. Les jeux supprimés gardent leurs chiffres depuis toujours, même un jeu supprimé avant l'installation de PlayGuard tant que le journal de jeu de la console le cite encore, et leur nom dès que PlayGuard l'a vu (sinon *Jeu supprimé* et son ID de titre). Les programmes de la console elle-même (le menu HOME, l'Album, le Nintendo eShop…) ne comptent jamais comme des jeux : si l'ID de titre de l'un d'eux apparaît, il est appelé par son nom plutôt que comme un jeu inconnu, et un applet qu'un firmware plus récent ajoute et que PlayGuard ne connaît pas encore s'appelle *Applet système* avec son ID de titre.
- **Sessions** (Ⓐ sur un jeu, puis *Sessions*) : quand il a été joué, session par session. Le nombre de sessions et leur durée moyenne, la plus longue, le temps par jour de la semaine en barres, puis les 50 dernières, chacune avec son jour, ses heures de début et de fin, sa durée et le compte qui a joué. Dans les chiffres d'un compte, seules ses propres sessions sont là, sans le nom de personne d'autre ; un homebrew attribué à un compte compte comme son jeu. Une pause de moins de 5 minutes reste dans la session, sauf si un autre compte prend la suite. Tout est lu dans le journal de jeu de la console à l'ouverture de l'écran, un pourcentage disant où il en est : la console efface ses entrées les plus anciennes avec le temps, l'écran dit donc quand le journal commence, et les imports et les jours plus anciens n'ont pas de sessions.
- **Renommer** (Ⓐ sur un jeu, puis *Nom et image › Renommer*) : votre propre nom pour un jeu ou un homebrew, par exemple un jeu supprimé depuis et resté sans nom. L'Activité, les jeux installés, la cloche et les exports de ce que montrent ces écrans l'utilisent (les exports gardent l'ID de titre à côté). *Rétablir le nom d'origine*, qui affiche ce nom, y revient en un geste. Le code PIN est demandé comme pour tout changement. Rien n'est écrit dans la console : le menu HOME, les forwarders, l'historique des changements, le journal par jour et *Home Assistant* gardent le nom d'origine. Un homebrew garde le nom choisi quand son forwarder est refait, et deux homebrews de même nom choisi n'ont qu'une ligne.
- **Changer l'image** (Ⓐ sur un jeu, puis *Nom et image › Changer l'image*) : votre propre image à la place de l'icône d'un jeu ou d'un homebrew, par exemple un jeu supprimé depuis et resté sans icône. Déposez des fichiers JPEG ou PNG (8 Mo, 4096 pixels de côté et 8 mégapixels au plus) dans `config/playguard/icons` sur la carte SD, ou prenez une capture d'écran de l'album ; les fichiers qui portent le nom du jeu ou son ID de titre viennent en premier. L et R déplacent le carré gardé le long d'une image qui n'est pas carrée. L'Activité, les jeux installés et leurs vérifications l'utilisent. PlayGuard en garde une petite copie (256 × 256) : une grande image ne ralentit aucune liste et le fichier peut être supprimé ; si la copie manque ou est abîmée, l'icône d'origine revient d'elle-même. *Rétablir l'icône d'origine* y revient en un geste. Le code PIN est demandé comme pour tout changement. Rien n'est écrit dans la console : le menu HOME, les forwarders et *Home Assistant* gardent l'icône d'origine. Un homebrew garde son image quand son forwarder est refait. Absent du mode applet, qui n'affiche aucune icône.
- **Les homebrews** (un forwarder du menu HOME : celui de PlayGuard, ceux qu'il a créés, ceux d'une autre application) comptent dans l'Activité comme les jeux, puisque le minuteur de la console compte leur temps : chacun sous le nom de son homebrew, *PlayGuard* pour le sien, le dernier nom que PlayGuard a vu pour un forwarder supprimé depuis, sinon *Homebrew* et son ID de titre. Le lien avec Home Assistant ne publie que les jeux par leur nom ; le temps des homebrews y part en un seul total. La console n'ouvre aucun compte dans un forwarder : ce temps est donc dans *Tous les comptes*, mais dans les chiffres de personne. Sur une console à plusieurs comptes, *Activité › Qui joue aux homebrews* (ou *Joué par* sur l'écran du homebrew) attribue chaque homebrew au compte qui y joue : tout son temps, passé et à venir, compte alors dans l'Activité de ce compte. Deux forwarders du même nom (l'un refait, ou créé par une autre application) n'ont qu'une ligne. Cela ne change que ce que montre l'Activité : les limites, la limite de la semaine, les données de la console et le journal par jour restent tels quels. Home Assistant suit ce choix : il montre aussi le temps du homebrew sur ce compte, aujourd'hui et cette semaine. Un compte supprimé de la console n'a plus aucun homebrew. Ce choix se fait aussi en créant un forwarder dans *Protection › Homebrews protégés* (*Qui joue à … ?*, demandé après son nom) ou dans sa fiche ; un homebrew dont le nom est déjà attribué n'est plus demandé. *Choisir un utilisateur au lancement* évite tout choix ici : la console note alors qui a joué. L'activer retire l'attribution, pour qu'aucune partie ne compte deux fois.

### Comptes

- Le temps d'un jeu qu'aucun compte utilisateur ne porte (certains jeux n'en demandent pas, ou le compte a été supprimé depuis) apparaît en *Sans compte*, à partir d'une minute.
- Un compte utilisateur que PlayGuard n'avait jamais vu est signalé en orange dans l'onglet pendant 30 jours (*Nouveau compte depuis le …* : créer un compte est une astuce connue pour repartir de zéro) et noté dans l'historique des modifications ; les comptes présents quand PlayGuard les liste pour la première fois ne sont pas signalés.

### Les consoles liées

Avec des [consoles liées](#consoles-liées), une étiquette **Cette console** apparaît à côté des comptes. Elle propose *Cette console*, *Toutes les consoles liées*, une console, ou une personne (les comptes associés sous *Qui joue*). Une console seule ne voit rien de tout cela.

- Les chiffres, les barres de la semaine, *Par console*, *Qui a joué* et les jeux sont ceux de tout le groupe, sur la période choisie. Chaque chiffre dit la part de chaque console ; un jeu joué sur deux consoles fait une seule ligne.
- Rien n'est compté deux fois : la journée d'une console vient d'elle seule, et le temps importé d'un fichier n'entre pas dans les chiffres du groupe.
- Une console absente est signalée en ambre avec la date de ses dernières nouvelles : ce qu'elle a joué jusque-là est compté. Les jours qu'une console n'a jamais envoyés sont dits manquants, ils ne valent pas zéro.
- Ⓐ sur une console l'affiche seule ; de nouveau, toutes. Ⓐ sur un jeu joué sur plusieurs consoles dit combien sur chacune.
- Pour un jour lu sur le broker, les jeux ne sont pas détaillés par personne : les totaux sont complets, et l'écran le dit.

La part de l'historique des autres consoles que celle-ci garde se choisit dans [Consoles liées](#consoles-liées).

### Export

- **Export sur la carte SD** (*Exporter*) en CSV, JSON, XLSX (Excel) ou PDF, une colonne par jour, puis les 7 derniers jours, les 30 derniers jours et depuis toujours.
- **Le journal par jour** (*Exporter › Le journal par jour*) : chaque jour que PlayGuard a gardé, une ligne par jour, jeu et compte, dans les mêmes quatre formats. À chaque lecture des données de jeu, PlayGuard ajoute à son propre historique (sur la carte SD, un fichier par année et par système) les six jours complets avant aujourd'hui. Il lit aussi tout le journal de jeu de la console une première fois, puis une fois par semaine, et ajoute les jours plus anciens qui manquent à son historique, pour chaque compte aussi : un jour où l'application n'a pas été ouverte n'est pas perdu, tant que la console l'a encore (elle efface ses plus anciennes entrées avec le temps). Le CSV et le JSON sont le [format `activity-daily`](../config.md#activity-daily-the-play-time-history-to-exchange), lisible par un tableur ou un autre outil.
- **Importer** (*Importer*, à gauche de *Exporter*) : lit un fichier de jours, un JSON ou un CSV au [format `activity-daily`](../config.md#activity-daily-the-play-time-history-to-exchange), dans `sd:/config/playguard/import/` (un tableur d'une autre console, un export plus ancien, un script), ou l'historique de l'autre système (*Depuis l'autre système*, sur une console avec un sysMMC et un emuMMC). Un aperçu dit combien de lignes ont été lues, la période et les jeux couverts, combien sont nouvelles, combien de jours ont déjà des données et quelles lignes sont sautées et pourquoi ; rien n'est écrit avant votre confirmation. Les lectures de la console l'emportent toujours sur un fichier ; entre deux imports, le premier reste. Un import forme un lot : *Imports faits* les liste, et chacun se retire d'un geste. Les jours importés alimentent le fichier d'historique et son export ; ils ne changent jamais une limite.
- **Cette année** et **Tout l'historique** (dans la liste des périodes, avec *30 derniers jours*) : les mêmes cartes, le même résumé et *Tous les jeux* sur l'historique daté que PlayGuard garde sur la carte SD (les jours complets de la console, lus à chaque ouverture de l'app, et ce que vous avez importé), le jeu d'aujourd'hui en plus. Il remonte aussi loin que le journal de la console la première fois que PlayGuard l'a lu. L'écran d'un jeu liste ses douze derniers mois. *Depuis toujours* reste le total de la console plus ce que les imports ont ajouté, la part importée étant dite à part (*dont 3 h importées*) : un import qui couvre des jours que la console a déjà comptés dans son total compte deux fois, importez donc ce que la console n'a pas vu. Un import sans compte n'apparaît que sous *Tous les comptes*. Aucune de ces deux périodes n'est exportée ni envoyée à Home Assistant.
- S'ouvre aussitôt sur les derniers chiffres lus (gardés sur la carte SD d'un lancement à l'autre), actualisés en arrière-plan au-delà d'une minute ; Ⓧ les relit tout de suite, avec un indicateur de chargement.
- Durées approximatives si l'horloge de la console a été modifiée.

## Temps de jeu — la semaine sert d'éditeur

*[L'essayer dans le simulateur ›](https://guard.boreale.dev/simulator/?tab=play_timer&utm_source=github&utm_medium=docs)*

### Modifier la semaine

Ⓐ sur un jour le modifie :

| Bouton | Pendant la modification |
|---|---|
| ↑/↓ | Le changer de 15 min, par heure une fois maintenus |
| ←/→ | Passer au jour suivant |
| Ⓛ | Le copier du lundi au vendredi |
| Ⓡ | Le copier sur le week-end |
| Ⓨ | Pas de limite |
| Ⓧ | Une durée exacte (*Saisir une durée…* : ↑/↓ par 15 min, par heure une fois maintenus, Ⓛ/Ⓡ par 5 min, OK sélectionné) |
| Ⓐ ou Ⓑ | Terminer la modification (Ⓐ dit quel jour : *Fini pour lundi* ; rien n'est encore enregistré) |

- Au toucher, un jour touché passe en modification, puis toucher son haut ou son bas le change de 15 min.
- Les modifications s'enregistrent ensemble, avec **+** ou *Enregistrer*, comme dans l'éditeur par jour (la confirmation liste les jours modifiés, avant → après) ; *Annuler* les remet. Elles restent quand vous passez à un autre écran, l'éditeur par jour compris ; quitter PlayGuard alors qu'il en reste demande s'il faut les enregistrer.
- Dans la barre de chaque jour, le temps joué à sa dernière occurrence (aujourd'hui compris, tous comptes confondus). Au-delà de la limite, la barre est pleine et son haut en corail, autant de la barre que le dépassement l'est du temps joué ; une légende sous la semaine le dit (*limite dépassée*), et la limite aussi est en corail. Les jours après aujourd'hui montrent le jeu de la semaine dernière, plus pâle (au focus : *Vendredi dernier : 2 h 10 joué sur 2 h*).
- Un jour modifié et pas encore enregistré a sa limite en orange et sa barre cerclée d'orange ; sous la semaine, les chiffres du jour sélectionné (*jeudi : 1 h 20 joué sur 2 h*).
- Au-dessus de la semaine, en orange, une limite atteinte et ce que fait alors la console, ou la console qui ne décompte pas le temps de jeu.
- `0` minute signifie *pas de jeu ce jour-là* ; *Supprimer la limite de temps de jeu* désactive le minuteur.

### Les règles, une ligne chacune

Chaque ligne dit ce qui est réglé et ouvre son propre écran, court ; ce qui n'a pas d'effet en ce moment n'est pas affiché. Avec une barre latérale (*Boréale*, *Native*), la semaine vient en premier, au-dessus des lignes ; les autres apparences l'ont dans *Limites par jour*, et *Horizon* dans ses *Règles* aussi.

- **Limites par jour ›** la semaine, modifiée comme ci-dessus, avec ses remplissages rapides : *Même limite tous les jours*, *Lundi au vendredi…*, *Week-end…* (liste rapide ou durée exacte, *Saisir une durée…*), et les **profils**. Rien n'est écrit avant *Enregistrer*. Quand *Bloquer tous les jeux* est activé, la ligne le dit et ouvre *Protection*, où il se désactive.
- **Limite de la semaine ›** un budget pour toute la semaine ([plus bas](#limite-de-la-semaine)). C'est l'agent Boréale qui l'applique, comme les pauses pour les yeux : quand il n'est pas installé, la ligne dit *Installer l’agent* et ouvre *Connexions › Composants* ; une limite ou des pauses réglées avant sont gardées et disent *non appliqué* en orange.
- **Consoles liées ›** quand cette console est liée à d'autres ([Consoles liées](#consoles-liées)) : combien partagent ces réglages, la limite du jour et ce qui a été joué sur une autre console. Elle ouvre *Connexions › Consoles liées*.
- **Coucher ›** l'alarme, par jour de la semaine, et l'heure où le jeu est de nouveau permis ([plus bas](#alarme-du-coucher)).
- **Quand le temps est écoulé** : suspendre le logiciel ou seulement avertir ; affiché dès qu'une limite ou un coucher est réglé. Ce que fait chaque choix est dans son aide. Choisir *Suspendre le logiciel* alors que les pauses pour les yeux sont activées prévient qu'elles ne marcheront plus.
- **Pauses pour les yeux ›** ([plus bas](#pauses-pour-les-yeux)) : absentes quand le minuteur suspend le logiciel, sauf si elles sont activées (en orange : elles ne font alors rien).
- **Temps en plus ›** les montants proposés et le retour de la limite habituelle.
- **Horloge réseau ›** et si elle est précise, car les limites en dépendent ([plus bas](#horloge-réseau)).
- **Avancé ›** les actions de débogage, et *Supprimer la limite* (l'historique l'annule).

Chaque confirmation liste les jours qui changent, avant → après. Pendant un déverrouillage temporaire du contrôle parental, le temps de jeu n'est *peut-être* pas décompté : la question reste ouverte ([docs, en anglais](../parental-controls.md#still-open)).

### Pauses pour les yeux

*Temps de jeu › Pauses pour les yeux* demande une pause après un temps de jeu d'affilée (*Me rappeler après* : désactivées, 30, 45, 60 ou 90 min, ou une autre durée de 5 min à 4 h) et fixe la durée minimale d'une pause (*Une pause dure au moins* : 5, 10 ou 15 min, ou une autre de 1 min à 1 h, toujours plus courte que le temps de jeu). Exemple : deux heures de jeu en quatre blocs de 30 minutes, séparés de 5 minutes. En mode développeur, les listes ajoutent des valeurs courtes (2, 5 et 10 min pour le temps de jeu, 1 et 2 min pour la pause) et *Autre…* accepte un temps de jeu dès 2 min, pour essayer les pauses sans attendre ; la console tient ses limites en minutes entières, donc rien en dessous d'une minute.

- **Comment ça marche.** La console n'a qu'une limite par jour et rien ne peut s'afficher par-dessus un jeu : le rappel est donc le message de fin de temps de la console. L'agent Boréale règle la limite du jour sur la fin du bloc en cours, puis la remet après une pause, ou quand le jeu continue au-delà (un autre rappel revient un temps de jeu plus tard). Une pause, c'est le temps de jeu qui n'avance plus pendant au moins la durée de pause, quelle qu'en soit la raison : menu HOME, veille ou console éteinte. Le temps en veille ne compte pas comme du jeu : se reposer en veille ne coûte rien. La vraie limite du jour, quand elle arrive la première, reste la limite habituelle.
- **Demande *Quand le temps est écoulé › Avertir seulement*,** sinon la console arrêterait le jeu à chaque rappel (l'écran le dit), et l'alarme « temps écoulé » activée (*Temps de jeu › Avancé*), sinon la console n'affiche aucun message. L'agent doit être installé (*Connexions › Composants*) : PlayGuard ne tourne pas pendant qu'on joue.
- **L'appli Nintendo Switch Parental Controls voit la limite changer** à chaque bloc : environ une écriture par bloc, quatre pour deux heures en blocs de 30 minutes.
- **Où c'est gardé :** dans `rules.json` du dossier du système (`breaks`, [formats, en anglais](../contributing/formats.md)), relu à chaque fois : un changement fait depuis Home Assistant (*Intervalle de pause*, *Durée de pause*) est celui qu'on voit. La première fois, le fichier part de la semaine actuelle de la console, comme la semaine réglée par le parent.

### Profils

- **Profils** enregistrés sur la carte SD : appliquer (un profil déjà en vigueur le dit simplement), modifier, renommer ou supprimer un profil ; enregistrer les limites actuelles ou en créer un nouveau.
- N'importe quel nom, dans n'importe quelle écriture (*École*, *周末*, *Выходные* …) — un nom sans lettres latines reçoit son propre nom de fichier, et deux noms qui donneraient le même fichier sont repérés.
- **Profil programmé** (*Profils › Profil programmé*) : *Avec Home Assistant*. PlayGuard ne tourne que lorsqu'il est ouvert, il ne peut donc pas changer de profil le bon jour tout seul : Home Assistant le fait, depuis un agenda ou les vacances scolaires, une fois la console reliée par *Connexions › Home Assistant* (une automatisation qui règle son sélecteur *Profil* ; [le guide Home Assistant](../home-assistant.fr.md)). Un profil programmé avec une version précédente est toujours proposé quand sa période commence, et la ligne le modifie, le retire ou y met fin.

### Alarme du coucher

- L'heure de l'alarme (16:00 à 23:45, ou *Désactivé*) et l'heure où le jeu est de nouveau permis (05:00 à 09:00), la même tous les jours, réglées au stick : haut et bas d'un quart d'heure, L et R d'une heure.
- Ou, avec *Par jour* (Ⓨ dans la fenêtre de l'alarme aussi), du lundi au vendredi, le week-end ou un seul jour, les autres jours gardant la leur (chaque groupe de jours listé avec son heure). Quand les jours diffèrent, la ligne donne chaque groupe de jours, et la semaine de *Temps de jeu* montre l'alarme de chaque jour sous son nom.
- Sa place dans les réglages du minuteur, déduite des réglages de l'application mobile, est vérifiée sur une console (22.0.0) ; PlayGuard ne la modifie toujours que si la console indique ce qu'il y lit, vérifie la réponse de la console après la modification et remet les réglages précédents si elle diffère.

### Réglages du temps en plus et Avancé

- **Temps en plus :** les montants proposés (+15/+30/+1 h, +10/+20/+30 min…) et la remise d'office de la limite habituelle après *Arrêter le jeu pour aujourd'hui* (le temps en plus revient toujours sans rien demander). L'une comme l'autre se fait la prochaine fois que PlayGuard est ouvert, à partir du lendemain : tant qu'il n'est pas ouvert, la console garde la limite de ce jour-là.
- **Avancé ›**, un écran à part : *Supprimer la limite*, en dernier et à part, dès qu'un jour en a une ; l'interrupteur des actions de débogage et, tant qu'il est activé, l'alarme « temps écoulé » et la pause / reprise du décompte. Le même interrupteur permet à une sauvegarde ou à l'historique de remettre l'alarme. Avec *Quand le temps est écoulé › Avertir seulement*, cette alarme est la seule à signaler la fin du temps : elle n'a pas d'interrupteur et reste activée. PlayGuard l'active quand vous choisissez *Avertir seulement*, et de lui-même s'il la trouve désactivée (il le dit, et l'historique le garde).

### Limite de la semaine

*Limite de la semaine ›*, un écran à part, fixe un budget de temps de jeu pour toute la semaine, en plus de la limite de chaque jour : 1 h par jour au plus et 5 h sur la semaine, par exemple, les jours se choisissant librement. Aucune des deux limites n'est dépassée.

- Le budget est *Désactivée*, 3 h, 5 h, 7 h, 10 h ou une durée au choix ; le changer demande le code PIN comme toute hausse de limite. La semaine commence le jour que donne *Préférences › Langue et calendrier › La semaine commence le* au moment où la limite est choisie ; y choisir un autre jour déplace aussi la semaine du budget, après le code PIN.
- L'écran montre ce qui a été joué cette semaine (tous les comptes) contre le budget, ce qui reste, et les jours que le budget abaisse (*Jeudi : 40 min au lieu de 1 h*). Quand il ne reste rien, le jeu s'arrête jusqu'au premier jour de la semaine.
- La console ne garde qu'une limite par jour de la semaine : le budget agit donc en abaissant la limite d'un jour. Celle d'aujourd'hui est la plus petite de la limite du jour et de ce qui reste de la semaine, et les jours à venir sont abaissés d'avance pour couvrir minuit. C'est l'agent (le module en arrière-plan) qui le fait, une fois par jour et à chaque changement du budget ; sans lui, rien ne fait respecter le budget : l'écran le dit et propose de l'installer, de garder le budget pour plus tard ou de le désactiver, pas d'en choisir un autre.
- Tant qu'un budget s'applique, la semaine de *Temps de jeu* est celle que vous avez réglée, pas celle que le budget a abaissée ; l'enregistrer enregistre aussi la semaine que le budget tient pour elle (les limites ne dépassent jamais le budget). *Désactivée* remet votre semaine tout de suite. Une semaine donnée autrement (*Même limite tous les jours*, la limite d'aujourd'hui, un profil, une sauvegarde, une annulation depuis l'historique, *Supprimer la limite*) devient aussi celle que vous avez réglée, et la question dit ce que laisse la limite de la semaine. L'appli Nintendo Switch Contrôle parental voit la limite du jour changer.
- Les réglages sont dans `nand/<système>/rules.json` (`week_budget_min`, `week_first_day`), lu par l'agent ; l'Historique range les écritures sous *Limite de la semaine*.
- Home Assistant la règle avec le nombre *Limite de la semaine* (minutes, 0 = aucune) et voit *Joué cette semaine* et *Reste cette semaine*. L'ordre ne change que ce budget, que PlayGuard soit ouvert ou que l'agent le prenne ; les limites suivent à la lecture suivante de l'agent (dans la minute). Une limite d'un jour, une semaine ou un profil envoyés par Home Assistant deviennent la semaine que vous avez réglée, comme sur la console, et la limite de la semaine tient toujours les jours en dessous.

### Horloge réseau

*Horloge réseau ›*, un écran à part — l'horloge dont dépend le minuteur. Une console qui n'atteint jamais les serveurs de Nintendo garde cette horloge imprécise, ce qui fausse le minuteur.

- **Horloges console et réseau**, fuseau horaire, précision. Quand la redirection DNS d'Atmosphère (`atmosphere/hosts`) envoie ailleurs le serveur d'heure de Nintendo (`aauth-lp1.ndas.srv.nintendo.net`), la console ne peut plus régler son horloge réseau elle-même : cet écran, l'entrée de la cloche et la carte d'*Aujourd'hui* le disent et renvoient à la mesure ci-dessous.
- **Choix d'un serveur NTP public** (≈ 50 intégrés, par région, ou le vôtre).
- **Mesure** sur 3 serveurs (médiane ; alerte orange en cas de désaccord) : une fenêtre affiche le résultat — l'avance ou le retard de l'horloge réseau, en grand, l'heure des serveurs face à celle de l'horloge réseau, la réponse de chaque serveur — et règle l'horloge réseau depuis là. Une mesure reste utilisable 2 minutes, avec un décompte sous *Régler l'horloge réseau* (absent tant que la console ne suit pas l'heure d'Internet : elle le refuserait). La confirmation le dit : changer l'horloge remet à zéro le temps de jeu du jour, toute la limite redevient donc disponible.
- **Vérification de l'horloge réseau au lancement**, activée par défaut (*Horloge réseau › Vérifier l'horloge réseau au lancement*) : une alerte dans la cloche et une notification à partir d'une minute d'écart, une simple info à partir de 5 s ; elle ne règle jamais l'horloge. *Horloge réseau* montre cette même mesure à l'ouverture, sans relancer la mesure : sous l'horloge réseau, son écart avec le serveur de temps, nommé (*4 s d'avance par rapport à fr.pool.ntp.org*), en orange à partir de 5 s, et à droite l'heure de ce serveur, qui défile à côté (un tiret tant qu'elle n'est pas mesurée). L'horloge de la console suit l'horloge réseau quand *Synchroniser l'horloge via Internet* est activé : elles tiennent alors dans une seule carte, *Console*. Quand il est désactivé, ou si elles diffèrent, chacune a la sienne. *Non synchronisée* est autre chose : c'est la console qui dit que son horloge réseau n'a été réglée ni par le serveur de Nintendo ni par PlayGuard, même si elle est presque à l'heure. *Temps de jeu* montre aussi son état dans une pastille à côté de *Coucher*.

#### Aucun serveur ne répond

Sur une console sans Internet, *Utiliser l'horloge de la console* est proposé dans la fenêtre du résultat, *Régler l'horloge réseau sur l'horloge de la console* sous la mesure (et sur la carte de l'horloge réseau d'*Aujourd'hui*, quand sa mesure échoue), derrière la même confirmation.

- PlayGuard n'a rien d'autre pour comparer l'horloge de la console : la confirmation affiche son heure et demande de la vérifier d'abord avec un téléphone ou une montre, et une horloge de console antérieure à 2026 (jamais réglée) est refusée.
- Avec *Synchroniser l'horloge via Internet* désactivé, l'horloge de la console ne bouge pas, et activer le réglage ensuite ne la fait plus sauter ; s'il est activé, l'horloge de la console suit déjà l'horloge réseau, et la confirmation indique de le désactiver et de régler l'heure à la main si elle est fausse.
- Seule l'horloge est écrite, pas le contrôle parental : aucun déverrouillage n'est nécessaire (le code PIN de *Protéger PlayGuard par le code PIN* s'applique toujours) ; comme tout changement d'horloge, cela remet à zéro le temps de jeu du jour.
- Pas encore essayé sur une console.

## Protection — restrictions d'âge, code PIN, déverrouillage, homebrews

*[L'essayer dans le simulateur ›](https://guard.boreale.dev/simulator/?tab=protection&utm_source=github&utm_medium=docs)*

Une ligne par sujet, son état au bout ; chacune ouvre son propre écran, court, et ce qui n'a pas d'effet en ce moment n'est pas affiché.

- **Restrictions d'âge ›** le niveau en vigueur ([plus bas](#restrictions-dâge)).
- **Code PIN ›** défini ou non ; en orange quand il faut intervenir (aucun, un code facile à deviner, PlayGuard qui s'ouvre sans lui).
  - **Sur l'écran du code PIN :** le définir ou le changer (écran système), l'afficher, protéger PlayGuard par le code PIN, le redemander, mettre le contrôle parental en pause dans PlayGuard. Sans code PIN, seulement de quoi en définir un.
  - **Afficher le code PIN** : après un avertissement et le code PIN lui-même, demandé à chaque fois ; noté dans l'historique, puis un nouveau code PIN est proposé.
- **Bloquer tous les jeux**, un interrupteur ([plus bas](#bloquer-tous-les-jeux)).
- **Homebrews protégés ›** les homebrews du menu HOME, ceux qui demandent le code PIN, et le verrou du menu homebrew ([plus bas](#forwarders)). La ligne dit *Menu verrouillé* ou *Menu ouvert* ; rien sans code PIN.
- **App Contrôle parental ›** seulement tant qu'elle est liée ; en orange quand sa prochaine synchronisation écraserait les limites.
- **Déverrouiller temporairement :** lève toutes les restrictions jusqu'à ce que vous les réactiviez, ou jusqu'au redémarrage de la console. Pas affiché sans code PIN, ni pendant un déverrouillage.
- **Avancé ›** *Réactiver le contrôle parental après une modification* (si PlayGuard réactive de lui-même le contrôle parental juste après une modification qui a demandé le déverrouillage, activé par défaut ; désactivé, la ligne dit *Reste levé après une modification* en orange) et, en dernier et à part, [*Supprimer le contrôle parental de la console*](#supprimer-le-contrôle-parental-de-la-console).

### Restrictions d'âge

*Protection › Restrictions d'âge*, un écran à part : ce que les jeux peuvent être et faire, quelle que soit l'heure.

- **Le niveau de restriction :** Jeune enfant, Enfant, Adolescent et Personnalisé côte à côte en tuiles, chacun avec ce qu'il restreint (un cadenas corail pour restreint, une coche verte sinon, et les jeux installés qu'il bloque ; Ⓐ le choisit ; sur *Personnalisé* en vigueur, Ⓐ ouvre ses réglages) ; *Aucun* en dessous. Le niveau en vigueur indique *✓ Actuel* ; l'anneau sarcelle marque seulement le focus. Ce qu'impose un niveau (limite d'âge, publications, communication) est redit avant de l'appliquer ; *Aucun* demande confirmation en corail, puisqu'il lève toutes les restrictions.
- **Réglages personnalisés ›** classification par âge, publications sur les réseaux sociaux, communication avec d'autres joueurs, sur leur propre écran ; la ligne est là quand *Personnalisé* est le niveau en vigueur (ceux d'un niveau prédéfini sont dans sa tuile et ne changent qu'avec le niveau). *Personnalisé* revient avec les réglages qu'il avait : ils sont listés avant de l'appliquer, puis leur écran s'ouvre.
- **Organisme de classification** (PEGI, ESRB, USK, CERO…) : la liste dit pour quels pays chacun classe les jeux (PEGI : la plupart de l'Europe, ESRB : États-Unis, Canada et Amérique latine, USK : Allemagne, PEGI BBFC : Royaume-Uni…).
- **Jeux installés bloqués :** combien de jeux installés le niveau en vigueur bloque selon leur classification par âge (*3 sur 15*), Ⓐ les liste avec leur classification (*PEGI 16*) ; la tuile de chaque niveau l'indique aussi (*Jeux bloqués · 3*).
  - Les classifications sont celles de chaque jeu (ses données de contrôle, lues par la vérification des jeux installés au démarrage ou depuis *Console › Jeux installés*), selon l'organisme qu'utilise la console.
  - Un jeu que cet organisme ne classe pas n'est pas compté, ni les exceptions réglées dans l'application mobile.
  - L'écran d'un jeu dans Activité affiche sa classification, et *bloqué au niveau actuel* le cas échéant.
- **Mode VR.** Les jeux autorisés à communiquer figurent, bruts, dans le rapport de diagnostic tant que leur liste n'est pas comprise.

### Bloquer tous les jeux

*Protection › Bloquer tous les jeux* : un interrupteur qui met la limite de chaque jour à 0, donc un code PIN est nécessaire pour lancer un jeu — un blocage léger, sans classification par âge ni limite de communication.

- Il bloque le lancement des jeux, pas le menu HOME, et nécessite un code PIN : sans code, ou avant le firmware 21.0.0, il n'est pas affiché.
- Les limites précédentes reviennent quand on le désactive.
- Tant qu'il est activé, *temps en plus* et *arrêter le jeu pour aujourd'hui* sont refusés, et des limites réglées autrement (un profil, une sauvegarde, l'historique…) le remplacent.

### Protéger PlayGuard par le code PIN

Le code PIN dans PlayGuard lui-même :

| Réglage | Effet |
|---|---|
| *Jamais* | Pas de code PIN dans PlayGuard (la cloche le signale tant que la console en a un) |
| *Avant une modification* (par défaut) | Tout le monde peut regarder, seul le parent modifie |
| *Pour ouvrir PlayGuard* | Un écran verrouillé au lancement |

- Une fois saisi, le code vaut jusqu'à la fermeture de PlayGuard ; *Redemander le code PIN après 5 minutes* (activé par défaut) le redemande après ce délai, et ramène l'écran verrouillé de *Pour ouvrir PlayGuard* quand PlayGuard revient après 5 min ou plus hors de l'écran.
- Vérifié dans la couche service, donc aucune modification n'y échappe, y compris celles gardées sur la carte SD (la limite de la semaine, les pauses pour les yeux, les profils et le profil programmé), et demandé avant tout enregistrement : fermer PlayGuard sur l'écran du code PIN ne change rien ; reverrouiller ne le demande jamais. *Afficher le code PIN* le demande à chaque fois, dans tous les modes et même juste après sa saisie, et un `config.json` absent ou abîmé compte comme *Avant une modification*.
- La console montre la dernière image de l'app, floutée, au-dessus de son écran du code PIN : PlayGuard en dessine une exprès, unie, aux couleurs de son thème, avec la raison de la demande (*Pour ouvrir PlayGuard*, *Pour modifier un réglage*, *Pour afficher le code PIN*), et l'écran protégé ne se devine plus derrière.
#### Le code PIN met le contrôle parental en pause pendant votre visite

- Seulement avec *Protection › Code PIN › Contrôle parental en pause dans PlayGuard* activé (activé par défaut ; désactivé, saisir le code PIN laisse alors le contrôle parental tel quel, et le temps passé dans PlayGuard compte comme du temps de jeu). L'activer demande le code PIN.
- Une fois le code PIN saisi (l'écran verrouillé de *Pour ouvrir PlayGuard*, la première modification avec *Avant une modification*, le retour depuis l'écran enfant…), PlayGuard déverrouille temporairement le contrôle parental : le temps passé dedans ne compte pas dans le temps de jeu de l'enfant, et *Ouvert depuis un jeu* quitte Aujourd'hui.
- La pastille de l'en-tête dit *Contrôle parental en pause*, en sarcelle ; la toucher explique ce que c'est, avec *Réactiver maintenant* (plus de pause ensuite jusqu'à la prochaine saisie du code PIN). Aujourd'hui montre la journée telle qu'elle est pour l'enfant, et la tuile de Protection dit *Contrôle parental en pause*, sans alerte.
- Il se réactive de lui-même dès que PlayGuard est quitté (menu HOME, veille) ou fermé, depuis le menu HOME aussi (la fermeture l'attend), et tant que l'écran enfant ou l'écran verrouillé est affiché. De retour dans PlayGuard, le code PIN valant toujours, il se remet en pause.
- Pas depuis l'album (le temps n'y compte pas, et un jeu peut rester ouvert derrière), pas en lecture seule, et jamais par-dessus un déverrouillage fait avec *Déverrouiller temporairement*, qui reste tel quel.
- Noté comme tout déverrouillage : si PlayGuard s'arrête sans reverrouiller, son prochain lancement reverrouille, et un redémarrage de la console le fait de lui-même. Cela repose sur le fait que le temps ne compte pas pendant un déverrouillage, déduit mais pas encore mesuré ([plus bas](#ce-qui-compte-comme-temps-de-jeu)).
- **Le menu homebrew se verrouille** dans *Protection › Homebrews protégés › Menu homebrew*, après ses vérifications (voir [Forwarders](#forwarders)) ; proposé une fois un code PIN défini, puisque le verrou le demande.
- **Quitter** alors que le contrôle parental est encore déverrouillé propose de le reverrouiller (*Réactiver et quitter* ferme aussi le jeu par-dessus lequel PlayGuard a été ouvert, retour au menu HOME plutôt qu'à hbmenu) ; fermé depuis le menu HOME à la place, PlayGuard le reverrouille à son prochain lancement, et un redémarrage de la console le reverrouille de lui-même. La pause de PlayGuard lui-même ne demande rien : elle se termine à la fermeture.

### Application mobile

- Sur son écran (*Protection › App Contrôle parental*) : association de l'application Contrôle parental Nintendo Switch, dernière synchronisation, et **dissociation** (sinon sa prochaine synchronisation écrase les limites réglées ici : tant qu'elle est associée, chaque modification que PlayGuard fait confirmer le rappelle).
- Quand la redirection DNS d'Atmosphère (`atmosphere/hosts`) détourne le serveur du contrôle parental de Nintendo, l'application ne peut pas se synchroniser : PlayGuard indique alors *synchro bloquée (DNS)* ici et ne la mentionne nulle part ailleurs (pas de note dans les dialogues, pas d'entrée dans la cloche, pas d'étape dans les premiers pas, pas de pastille sur *Aujourd'hui*, pas d'aide au décodage, et la dissociation se confirme sans dire ce que l'application écraserait).
- Tant qu'elle est associée et peut se synchroniser, *Avant de dissocier : aidez à décoder…* ouvre la comparaison du bloc (voir [CONTRIBUTING.md](../../CONTRIBUTING.md#no-code-needed), en anglais).

### Supprimer le contrôle parental de la console

*Protection › Avancé*. Efface le contrôle parental de la console elle-même : le code PIN, toutes les restrictions et la limite de temps de jeu. Chacun peut ensuite jouer à tout, à toute heure, sans code, et les homebrews protégés s'ouvrent librement ; les jeux et les sauvegardes restent. Deux confirmations, irréversible ; une sauvegarde des réglages (jamais le code PIN) est d'abord enregistrée.

Ce n'est **pas** la dissociation de l'application Contrôle parental de Nintendo (*Protection › App Contrôle parental*). Tant que l'application est liée et peut se synchroniser, la confirmation le dit : sa prochaine synchronisation peut remettre des limites.

La ligne est grisée, *Rien à supprimer*, quand la console n'a ni code PIN, ni niveau de restriction, ni limite de temps de jeu. Quand l'un d'eux ne peut pas être lu et qu'aucun autre n'est réglé, elle dit *État illisible* et reste utilisable.

### Forwarders

*Protection › Homebrews protégés* : un homebrew sur le menu HOME, avec son icône et son nom, lancé de là comme un jeu (un forwarder de NRO, comme sphaira les crée), et ce qui demande le code PIN.

- **La liste par groupes :** celui de PlayGuard, les autres qu'il a créés (protégés ou non, dans une même carte), ceux d'une autre application, ceux qui ne sont plus sur le menu HOME. Un mot au bout de chaque ligne : *Code PIN*, *Code PIN, avec ses propres règles* (des horaires ou la limite du jour), *Sans code PIN*, ou ce qui est à regarder, en orange (en pause, `.nro` disparu, à refaire). Un forwarder protégé a un cadenas sur son icône (une coche pour un menu vu en marche à travers son portail), un forwarder créé ici sans code PIN un cadenas ouvert orange.
- **Deux lignes dessous, un écran chacune :** *Menu homebrew ›* (verrouillé ou ouvert, en orange quand il est verrouillé et que quelque chose ne va pas) et *Règles ›*, dès qu'un homebrew demande le code PIN. Sans code PIN sur la console, *Définir un code PIN* vient d'abord.
- **L'écran du menu homebrew** commence par une carte : verrouillé ou ouvert, ses chemins de retour (le forwarder de PlayGuard, les menus protégés, ceux jamais lancés depuis le menu HOME), ce qui l'ouvre encore sans le code PIN, et si le sysmodule de récupération est installé. Ⓐ dessus liste quoi faire, chaque action à portée d'un appui (l'étape suivante vers le verrou, protéger ou supprimer un forwarder qui l'ouvre sans code PIN, *Tout réinstaller*). Dessous : *Verrouiller le menu homebrew*, *Protéger tous les forwarders par le code PIN* tant qu'un forwarder créé ici démarre sans lui, *Vérifier le menu homebrew* et *Fiche de secours*.
- **Ⓨ** ouvre cette partie du guide (un QR code). Après avoir supprimé ou oublié un forwarder, ou changé ses heures sans code PIN, *Demander le code PIN* ou *Fermé une fois le temps de jeu du jour écoulé*, **ZR** le remet quelques secondes (réinstallé avec le même ID de programme, ou le réglage d'avant).
- **PlayGuard** en un appui, tant qu'il n'est pas sur le menu HOME : son icône et son nom, le forwarder lançant le `.nro` depuis lequel PlayGuard a été ouvert.
- **Un autre homebrew** (confirmé avec ce que le menu HOME affichera : son icône, son nom et son éditeur) : n'importe quel `.nro` du dossier `/switch` de la carte SD (et d'un dossier en dessous), listé de A à Z avec son éditeur, sa version et son dossier, ceux déjà sur le menu HOME marqués, son nom demandé d'abord (celui du `.nro`, à garder ou à changer). Son icône est celle du `.nro`, convertie dans le JPEG de 256 × 256 qu'affiche le menu HOME quand elle a une autre taille ou est un PNG (une manette à sa place quand le `.nro` n'en a pas), comme le fait sphaira. Un chemin qui contient un espace est passé au homebrew entre guillemets. Un `.nro` **32 bits** (qui commence par un branchement A32, rare : le chargeur du forwarder ne lance que des programmes 64 bits) est refusé aussitôt, avec sa raison, avant toute question : son forwarder resterait sur le menu HOME sans jamais s'ouvrir. Cela vaut aussi pour les trois dispositions 32 bits des homebrews Xenosphere (un enregistrement `XEN0` dans le MOD0 du `.nro` : Vita32, Ctr32, Big32), qui demandent un chargeur 32 bits que le forwarder de PlayGuard n'a pas. La quatrième, **Low39** (un programme 64 bits dans un espace d'adressage de 39 bits), est acceptée et son forwarder est fait pour elle : espace de 39 bits et quatre cœurs. Un homebrew réglé sur trois cœurs se lance directement depuis un forwarder à quatre cœurs, et l'inverse aussi : le chargeur lance le `.nro` dans son propre processus et ne relance rien.
- **Les forwarders du menu HOME**, chacun avec son icône : ceux que PlayGuard a créés (Ⓐ : détails, renommer, changer l'éditeur, changer la version, reprendre le nom, l'éditeur et la version du `.nro`, réinstaller, supprimer) et ceux d'une autre application (détails, supprimer). Ⓐ ouvre une fiche par sections (*Ce forwarder*, *Au lancement*, *Protection*, *Installer et supprimer*) sous son icône et son état, chaque ligne avec son icône et ce qui est réglé (ses horaires ; un interrupteur pour *Demander le code PIN*, *Fermé une fois le temps de jeu du jour écoulé* et chaque option de lancement), *Supprimer* en rouge ; B ou un toucher en dehors la ferme. *Détails* liste ses règles de la même façon, puis son éditeur, sa version, son `.nro` et son ID de programme ; Ⓐ sur une règle (ou l'éditeur) la change, comme dans la fiche. Celui dont le `.nro` a disparu le dit ; celui supprimé dans les paramètres de la console reste listé jusqu'à ce qu'il soit réinstallé ou oublié. Réinstaller garde son ID de programme : l'entrée du menu HOME est remplacée, pas doublée ; un forwarder créé par un autre outil pour le même `.nro` est remplacé aussi. *Changer la version* règle la version que le menu HOME affiche pour lui (caractères imprimables, 15 au plus ; vidée, celle du `.nro` revient), et *Reprendre le nom, l'éditeur et la version du `.nro`* rend ce que le `.nro` dit de lui-même après un renommage ; les deux gardent l'ID de programme, l'icône, la protection et ses règles, et chacun est tracé dans le journal.
- **Enregistrer en fichier NSP** (Ⓐ › *Enregistrer en fichier NSP*, pour un forwarder créé par PlayGuard) : le forwarder tel qu'il est maintenant (son icône, son nom, son éditeur, sa protection et ses règles) écrit en `.nsp` dans `config/playguard/nsp/`, nommé d'après lui et son ID de programme, pour le garder ou l'ouvrir dans un autre outil. Rien n'est installé ni mémorisé ; un NSP installé ailleurs ne démarre qu'avec les mêmes correctifs de signature. Écrit en entier puis renommé : un fichier coupé par une panne de courant ne reste jamais sous son nom.
- **Protégé par le code PIN** (Ⓐ › *Protéger par le code PIN*, pour un forwarder créé par PlayGuard autre que le sien) : lancé depuis le menu HOME, le forwarder ouvre d'abord une petite porte (`config/playguard/gate.nro`, quelques centaines de kilo-octets que PlayGuard écrit depuis ses propres fichiers), qui affiche aussitôt l'écran du code PIN de la console, puis le homebrew une fois le bon code PIN entré ; B y ramène au menu HOME. Autour de l'écran du code PIN, celui de la porte : l'icône et le nom du homebrew, *Protégé par PlayGuard*, et l'issue (lancement, horaires libres, code PIN non saisi), à la manière de l'écran de chargement de PlayGuard, dans sa langue et son thème (*Préférences*) (`make gate-preview` le dessine sur un ordinateur). Il garde son ID de programme et son icône, et l'historique des modifications le note. Sa ligne dit *Code PIN*, ou *Code PIN, avec ses propres règles* quand il en a ; *Détails* (Ⓐ) les liste. Il faut un code PIN sur la console. *Ne plus demander le code PIN* le demande d'abord, quel que soit le réglage *Protéger PlayGuard par le code PIN*, tout comme le supprimer ou le refaire sans code PIN (*Ajouter un forwarder* pour le même `.nro`). Seule l'icône du menu HOME est protégée : le `.nro` se lance toujours depuis le menu homebrew, sauf s'il est verrouillé (plus bas). Un forwarder protégé par un PlayGuard antérieur lance PlayGuard lui-même comme porte, ce qui fonctionne toujours ; *Tout réinstaller* le fait passer à la petite porte.
  - **Horaires sans code PIN** (Ⓐ sur un forwarder protégé) : tous les jours, du lundi au vendredi ou le week-end, d'une heure à une autre (y compris après minuit), ou *Du lundi au vendredi, et le week-end à part* (une plage pour chacun) ; *Détails* indique quand. Les régler demande le code PIN. Elles suivent l'horloge de la console, que les Paramètres de la console peuvent changer : dès qu'elle s'écarte de plus de 5 minutes de l'horloge réseau, la porte demande quand même le code PIN (*Pas d'horaires libres : l'horloge de la console diffère de l'horloge réseau*), et de même quand l'horloge réseau ne peut pas être lue pour la vérifier (*Pas d'horaires libres : horloge réseau illisible*) ; *Temps de jeu › Horloge réseau* remet les deux à l'heure, sur une console sans Internet aussi.
  - **Heures où il ne s'ouvre jamais** (Ⓐ sur un forwarder protégé), réglées de la même façon : la porte dit alors *Pas à cette heure-ci* et les heures, et revient au menu HOME, même avec le code PIN (le coucher pour les homebrews). Elles passent avant les heures sans code PIN. Quand l'horloge de la console s'écarte de plus de 5 minutes de l'horloge réseau, il reste fermé dès que l'une des deux est dans ces heures, et la pause après les refus se compte à l'horloge réseau et à l'horloge continue de la console (qu'aucun réglage ne déplace) : changer l'heure ne les contourne pas.
  - **Fermé une fois le temps de jeu du jour écoulé** (Ⓐ sur un forwarder protégé) : quand la minuterie de la console n'a plus de temps aujourd'hui, la porte dit *Le temps de jeu du jour est écoulé* et revient au menu HOME, code PIN ou non. Désactivé tant qu'on ne le règle pas.
  - **Les règles sont dans le forwarder, pas sur la carte SD :** les horaires, la limite du jour et la pause après les refus vont dans les données du forwarder lui-même (sur la mémoire de la console) : un ordinateur ne peut pas ajouter d'horaires libres en modifiant un fichier ; en changer une refait le forwarder, en quelques secondes. Le forwarder garde aussi le SHA-256 de la porte (`config/playguard/gate-<empreinte>.nro`) : une porte modifiée sur la carte SD n'est pas lancée (erreur 2347-0100, [dépannage](troubleshooting.md#un-forwarder-protégé-affiche-lerreur-2347-0100)). Un forwarder protégé par un PlayGuard plus ancien lit ses règles sur la carte : ses horaires sans code PIN ne sont alors pas respectés, et la cloche propose *Refaire*.
  - **Une pause après des codes PIN refusés** (*Règles › Pause après des codes PIN refusés*) : cinq refus de suite (B sur l'écran du code PIN) et le forwarder ne le redemande plus pendant 15 minutes, la porte disant jusqu'à quand ; 3, 5 ou 10 essais et 15 minutes ou une heure, ou jamais. La cloche dit quel forwarder est en pause, sa ligne aussi (jusqu'à quand) ; *Lever la pause* (Ⓐ dessus, code PIN demandé) le fait redemander aussitôt. Chaque pause et chaque levée figurent dans l'historique.
  - **Chaque tentative figure dans l'historique** : ouvert avec le code PIN, ouvert dans ses horaires, ou refusé (B sur l'écran du code PIN), à l'heure où c'est arrivé ; les tentatives d'un même type, un même jour, pour un même forwarder forment une seule entrée, avec leurs heures. La porte les note sur la carte SD ; PlayGuard les lit à son ouverture suivante. *Sauvegardes › Afficher › Homebrews et forwarders* ne montre que celles-ci, les forwarders et le verrou.
  - **Essais de la semaine** (dans *Sauvegardes › Historique des modifications* et sous *Règles*) : sur les sept derniers jours, les ouvertures de chaque forwarder, ses refus et quels jours, et les fois où il ne s'est pas ouvert ; gardés quatre semaines. Quand les refus de la semaine dépassent le double de ceux de la semaine d'avant (cinq au moins), la cloche le dit.
  - **L'écran de la porte en dit plus :** ses heures sans code PIN pendant qu'il le demande, et les refus du jour (en orange) pendant qu'il le demande et une fois refusé, sous *Demandez à un parent de saisir le code PIN*. Après *Protégé par PlayGuard*, une icône par règle qu'il porte : un cadenas ouvert (heures sans code PIN), un carré (heures où il ne s'ouvre jamais), un minuteur (le temps de jeu du jour). Une fois refusé, Ⓐ réessaie et Ⓑ ramène au menu HOME (attendre 15 secondes aussi), jusqu'à ce que la pause après les refus commence. Elle dit aussi jusqu'à quand il s'ouvre sans code PIN, quand une pause se termine (*dans 12 min*), le temps de jeu restant aujourd'hui (avec *Fermé une fois le temps de jeu du jour écoulé*) et le code d'erreur quand l'écran du code PIN ne peut pas s'ouvrir. Le contour de l'icône prend la couleur de l'issue. Si la porte venait à se bloquer en route vers le homebrew, elle se ferme au bout de 10 secondes, retour au menu HOME, plutôt que de laisser la console sur son écran.
  - **L'écran d'ouverture** (*Règles › Écran d'ouverture*) : lancée depuis le menu HOME, la porte ouvre d'abord le homebrew comme PlayGuard s'ouvre lui-même : centré sur le bleu nuit avec le cadran de Cadran à droite, l'icône du homebrew sur un léger halo turquoise, son nom, *Protégé par PlayGuard*, une barre qui se remplit et la marque de PlayGuard, son anneau tournant, en bas. Puis l'écran du code PIN de la console, et le homebrew aussitôt le bon code saisi (dans ses horaires libres, juste après la barre). Il dure 0,8 seconde, comme l'intro, ou 2, 3 ou 5 secondes, ou *Désactivé* (l'écran du code PIN aussitôt) ; Ⓐ ou Ⓑ passent le reste, et réessayer après un refus ne le remontre pas. Il est lu sur la carte SD à chaque lancement (`config/playguard/gate_wait.txt`) : le changer ne refait pas les forwarders.
- **Son icône depuis la bibliothèque PlayGuard ou l'album** (Ⓐ › *Changer l'icône*) : d'abord celle du `.nro` et les 35 icônes de PlayGuard, une par type de homebrew (émulateurs, jeux, sauvegardes, fichiers, installation, overlays, triches, mods, streaming, vidéo, musique…, aux couleurs de PlayGuard, chacune sur un petit paysage dessiné de la série Horizon), celle que son nom suggère en premier (*Sauvegardes* pour JKSV, *Émulateurs* pour RetroArch) ; puis les 30 captures les plus récentes de l'album en grille, chacune telle que l'icône qu'elle donnerait, celle en place cochée, X passant d'une partie à l'autre ; à côté, l'icône que montre le menu HOME maintenant et celle qu'il montrera, le jeu où la capture a été prise et quand (*Aujourd'hui*, *Hier*, à la seconde près quand deux ont été prises la même minute). L et R déplacent le carré de l'icône le long de la capture (cinq positions, de son bord gauche à son bord droit), Y reprend celle du `.nro`, A celle qui a le focus : elle devient le JPEG de 256 × 256 du menu HOME. La réinstallation la garde, son cadre aussi. Un forwarder protégé par le code PIN porte le bouclier de PlayGuard avec un trou de serrure dans le coin de son icône, quelle qu'elle soit : le menu HOME montre ainsi ceux que PlayGuard garde ; l'aperçu le montre aussi. Le badge est une colline qui monte dans le coin (par défaut) ou un fin cadre aux couleurs de l'aurore autour de l'icône : *Règles › Badge des icônes protégées*.
- **Le nom sur l'icône** (Ⓐ › *Nom sur l'icône*, pour un forwarder créé par PlayGuard autre que le sien) : le nom du forwarder écrit sous l'image, comme sur l'icône de PlayGuard, plus petit s'il est long et coupé par « … » s'il ne tient toujours pas, à côté du badge d'un forwarder protégé.
- **Les forwarders à refaire :** après une mise à jour qui redessine les icônes, le badge ou le chargeur, ou quand l'autre badge est choisi, la cloche et l'écran du menu homebrew proposent *Refaire*. L'écran montre d'abord l'icône de chacun telle qu'elle est et telle qu'elle sera. Chacun garde son nom, son identifiant et ses règles de code PIN ; une image que vous avez choisie reste, et celle qui n'est plus lisible est signalée.
- **Son icône depuis la jaquette d'un jeu** (Ⓐ › *Changer l'icône*, la partie *Jaquettes des jeux (Atlas)*, après les icônes de PlayGuard) : les jaquettes qu'[Atlas](https://atlas.boreale.dev/fr/?utm_source=github&utm_medium=docs) connaît parmi les jeux joués sur cette console, les plus joués d'abord (40 au plus, une par jeu). Rien n'est demandé avant *Voir les jaquettes*, qui dit d'abord ce qui est envoyé : PlayGuard lit la liste entière des jaquettes chez jsDelivr (gardée une semaine), sans nommer de jeu ; puis il demande ces jaquettes à [wsrv.nl](https://wsrv.nl/), un service d'images. wsrv.nl voit l'adresse IP de la console et les jaquettes demandées, donc de quels jeux il s'agit ; ni compte, ni temps de jeu, ni identifiant de console. Chaque jaquette est téléchargée une seule fois et gardée sur la carte SD (`config/playguard/cache/atlas_covers`, 32 Mo au plus, les plus anciennes partent d'abord) : celles qui y sont déjà s'affichent aussitôt les fois suivantes. Celle choisie est copiée dans `config/playguard/icons/atlas` : réinstaller la garde, même le cache vidé. Un homebrew n'a pas de jaquette à lui dans Atlas. Les jaquettes ne sont proposées qu'ici : l'Activité, les jeux installés et leurs vérifications gardent les icônes d'origine. Données d'[IGDB.com](https://www.igdb.com/).
- **Son icône depuis une image de la carte SD** (Ⓐ › *Changer l'icône*, la dernière partie, *Images de la carte SD*) : déposez des fichiers JPEG ou PNG dans `config/playguard/icons` sur la carte SD (depuis un PC, ou par FTP) ; ils arrivent en grille après l'album, par nom. Une image devient l'icône avec son carré découpé au milieu (L et R le déplacent le long d'une image qui n'est pas carrée), mis à 256 × 256 et écrit en JPEG du menu HOME ; l'aperçu montre le résultat avant que A le garde, Y reprend celle du `.nro`. Jusqu'à 40 images de 8 Mo et 4096 pixels de côté au plus sont lues ; tout autre fichier (WebP, GIF, un document) est écarté et compté sous la grille, et une image illisible le dit. Le dossier est créé à l'ouverture de la feuille, qui dit où déposer les fichiers tant qu'il est vide.
- **Icônes et langues :** une icône d'une autre taille, un PNG, ou un JPEG avec des données EXIF ou un codage progressif (le menu HOME les affiche en « ? ») devient un JPEG 256 × 256 simple. Les données de contrôle du forwarder ne déclarent que l'anglais américain, la langue de sa seule icône : l'icône s'affiche donc sur une console réglée dans n'importe quelle langue.
- **Au lancement** (Ⓐ sur un forwarder, comme les options de forwarder de sphaira) : *Choisir un utilisateur au lancement* (désactivé par défaut) demande quel utilisateur joue à son démarrage, comme le fait un jeu : son temps de jeu est alors celui de cet utilisateur dans *Activité* (le profil d'un parent laisse les statistiques de l'enfant telles quelles) ; la limite de temps de jeu de la console le compte toujours, quel que soit le joueur, comme pour tous les jeux. *Captures d'écran* et *Capture vidéo* (activées par défaut) laissent le bouton Capture les prendre. Chaque interrupteur demande le code PIN et refait le forwarder (le même ID de programme), et figure dans l'historique des changements ; *Détails* les liste.
- **Protéger tous les forwarders par le code PIN** et **Tout réinstaller** (l'icône et la version d'un nouveau `.nro`, la porte de ce PlayGuard, un forwarder supprimé du menu HOME remis) : en un appui chacun.
- **Verrouiller le menu homebrew** (*Menu homebrew ›*) : ni l'album ni un jeu lancé en maintenant R n'ouvrent plus le menu homebrew, donc un homebrew ne se lance plus que depuis son forwarder, qui peut demander le code PIN.
  - **Étape par étape :** tant qu'il ne peut pas être verrouillé, Ⓐ liste les étapes, numérotées, la suivante en orange et à un appui (*Étape suivante*) : un code PIN, les patchs de signature, le forwarder de PlayGuard, un menu homebrew protégé par le code PIN (sphaira trouvé dans `/switch`, sinon hbmenu, créé protégé d'un coup), lancé une fois depuis le menu HOME ; la liste revient après chaque étape qui crée un forwarder.
  - Il faut deux accès vers PlayGuard depuis le menu HOME : son propre forwarder, et un forwarder d'un menu homebrew (sphaira ou hbmenu, d'après le nom du `.nro`) protégé par le code PIN, qui garde tous les homebrews, boutique comprise, à un code PIN près. Il faut aussi un code PIN sur la console et les patchs de signature dont les forwarders ont besoin. D'ici là, Ⓐ dit ce qui manque.
  - L'accès par le menu ne compte qu'une fois vu en marche : lancé une fois depuis le menu HOME, le code PIN saisi à son portail (le journal du portail le dit, lu à l'ouverture de PlayGuard et au verrouillage). Un menu protégé jamais lancé ainsi est signalé comme tel.
  - Verrouiller affiche les vérifications sous forme de liste (une coche turquoise pour ce qui est prêt, un triangle orange ou corail pour ce qui ne l'est pas) et demande de maintenir Ⓐ 2 secondes sur *Verrouiller* (ou le doigt dessus), une barre se remplissant pendant ce temps ; relâché avant, rien ne change. Vient ensuite la **fiche de secours** (écrite aussi dans `config/playguard/rescue.html`, une page à ouvrir et imprimer sur un ordinateur, dans la langue de l'interface, avec le QR code) : comment l'annuler depuis un ordinateur, ou avec le sysmodule de récupération s'il est installé, et un QR code vers l'aide ([plus bas](troubleshooting.md#menu-homebrew-verrouillé)) ; *Vérifier le menu homebrew* la propose aussi.
  - Sur emuMMC (ou sur un sysMMC avec un emuMMC configuré), il prévient que le verrou est sur la carte SD, donc lu par les deux systèmes, alors que les forwarders sont propres à chacun : l'autre système n'a aucun de ces chemins de retour.
  - Tant que c'est verrouillé, supprimer le forwarder de PlayGuard, ou le dernier menu protégé (ou lui retirer son code PIN), est refusé : déverrouillez d'abord. Supprimer l'un de plusieurs menus protégés demande confirmation, en corail, en nommant ceux qui restent.
  - Avant de verrouiller, il propose de protéger d'un coup les forwarders créés par PlayGuard qui ne le sont pas encore, et indique ceux qui lanceraient encore des homebrews sans le code PIN (un menu non protégé, ou un forwarder créé par une autre application), ceux qui écrivent sur la carte SD (un explorateur de fichiers, un installeur comme Cyberfoil ou Goldleaf, un serveur FTP : ils pourraient modifier le fichier du verrou), et si uLaunch est installé (il lance les homebrews à sa façon, que le verrou n'atteint pas).
  - Le code PIN refusé trois fois ou plus le même jour au portail d'un forwarder est signalé dans la cloche (quel forwarder, quel jour, combien de fois).
  - Quand l'écriture d'un fichier échoue, l'erreur dit pourquoi quand c'est possible : la carte SD pleine, ou rien ne peut y être écrit (son verrou, ou le bit d'archive que corrige *Tools* de hekate). Un fichier du lien distant refusé par la carte SD, ou la version d'un module qu'on vient d'installer, est signalé aussi, et noté dans le journal avec sa raison.
  - *Vérifier le menu homebrew* montre ce qu'Atmosphère lira (si l'album et un jeu lancé avec R ouvrent le menu homebrew), les accès de secours, les patchs de signature, la version d'Atmosphère du verrouillage et le sysmodule de récupération ; le rapport de diagnostic contient la même chose. Non verrouillé, il le dit d'abord et propose *Verrouiller*, avec les étapes qui restent (la fiche de secours reste) ; un sysmodule de récupération pas à jour, le PlayGuard avec lequel il a été installé et comment le remplacer (*Mettre à jour le module* quand ce build l'embarque). Sur l'emuMMC, ou sur la sysMMC avec une emuMMC configurée, il précise que l'autre système lit aussi le verrou, sans les forwarders installés ici.
  - Ce sont quelques lignes à la fin de `atmosphere/config/override_config.ini`, entre deux commentaires de PlayGuard ; le reste du fichier n'est pas touché, et l'original est gardé dans `config/playguard/override_config.ini.backup`. Atmosphère relit le fichier à chaque lancement d'un programme : pas de redémarrage. Déverrouiller retire ces lignes et réécrit les valeurs d'Atmosphère pour les clés que le reste du fichier ne fixe pas (Atmosphère garde ce qu'il a lu jusqu'au redémarrage de la console).
  - Verrouiller et déverrouiller demandent le code PIN, quel que soit le réglage *Protéger PlayGuard par le code PIN*, et figurent dans l'historique. Tant que c'est verrouillé, PlayGuard vérifie à chaque ouverture que les deux accès sont toujours là ; la cloche signale celui qui manque. Un verrou retiré du fichier en dehors de PlayGuard (un ordinateur, un homebrew) est signalé dans la cloche et l'historique ; PlayGuard ne le remet jamais de lui-même, supprimer le fichier étant la sortie de secours depuis un ordinateur. Supprimer un forwarder (Paramètres › Gestion des données, sans code PIN) ne lève jamais le verrou : cela retire seulement un accès.
  - Depuis un ordinateur : supprimez `atmosphere/config/override_config.ini` (ou remettez la sauvegarde), puis redémarrez la console.
  - Avec le sysmodule de récupération installé (facultatif, [sysmodule/README.md](../../sysmodule/README.md)), une requête `RESCUE` le lève aussi au démarrage, tout comme une mise à jour d'Atmosphère depuis le verrouillage (les patchs de signature peuvent avoir du retard, et aucun forwarder ne démarre sans eux) : PlayGuard le signale à l'ouverture suivante et propose de reverrouiller.
- **Un forwarder supprimé en dehors de PlayGuard** (dans les Paramètres) : noté une fois dans l'historique, et dans la cloche tant que ça dure, avec *Réinstaller* ou *Oublier* sur sa ligne.
- **Dans les sauvegardes des réglages** (*Sauvegardes*) : ce que PlayGuard a créé et si le menu homebrew était verrouillé. Restaurer une sauvegarde propose, après le reste, de remettre les forwarders qui ne sont plus sur le menu HOME (protégés comme avant, avec leurs heures et leur icône) ; le verrou est seulement signalé, à refaire depuis cet écran.
- **Patchs de signature :** la console ne lance un forwarder qu'avec des patchs de signature de fs et du loader (sys-patch, ou des fichiers sigpatch), chaque motif que sys-patch prévoit pour ce firmware étant appliqué. Quand ils manquent, ou que sys-patch en a laissé un de côté (un sys-patch plus ancien que le firmware), l'écran le dit au-dessus de la liste en nommant ce qui n'est pas patché, et ajouter un forwarder, créer celui de PlayGuard ou tout réinstaller préviennent d'abord que le forwarder ne démarrerait pas encore : l'ajouter quand même (il démarrera une fois les patchs en place), ou annuler. Le verrouillage du menu homebrew les attend aussi (*Console › Informations › Patchs de jeux* donne le détail). Des fichiers sigpatches laissés à côté de sys-patch sont signalés, et *Console › Informations › Patchs de jeux* les met de côté (déplacés, jamais supprimés). Chaque forwarder garde le chargeur avec lequel il a été construit, et un forwarder protégé le badge qu'il porte : ceux faits par un PlayGuard plus ancien avec un autre chargeur ou un autre badge sont proposés à refaire (la cloche, *Protection › Homebrews protégés*). Le `.nro` reste où il est ; supprimer un forwarder n'y touche jamais.
- **Temps de jeu :** lancé depuis son icône, un homebrew tourne comme un jeu : le temps de jeu le compte et le suspend comme n'importe quel jeu une fois le temps écoulé, et Activité le liste. PlayGuard reste accessible depuis le menu des homebrews.
- Chaque modification demande le code PIN quand *Protéger PlayGuard par le code PIN* le prévoit, est refusée en lecture seule et figure dans l'historique. Ce que PlayGuard a créé est gardé par système (sysMMC / emuMMC), dans `forwarders.json`.

## Console — les jeux installés, ce que fait tourner la console

*[L'essayer dans le simulateur ›](https://guard.boreale.dev/simulator/?tab=console&utm_source=github&utm_medium=docs)*

Trois lignes, chacune avec son état au bout, en orange quand quelque chose est à voir :

- **Versions du système** : le firmware, ou ce qui a une version plus récente. Un écran à part : le firmware, Atmosphère, hekate quand il est sur la carte SD et sys-patch quand il est installé ; Ⓐ ouvre les notes de version de chacun.
- **Jeux installés** : combien de jeux la dernière vérification a examinés (*208 jeux, tous OK*), ou ce qui est à voir, avec le nombre.
- **Informations** : le stockage, ou ce qui est à voir. Un écran à part : la compatibilité, le stockage, le numéro de série et les patchs de jeux.

### Jeux installés

Une ligne en fin d'écran ouvre *Tous les jeux* (chaque jeu joué, tous les comptes, depuis toujours).

*Jeux installés* (une tuile de *Console*) trouve les jeux que le menu HOME ne peut pas lancer ou afficher — une icône qui charge sans fin, un « ! », un cadre en pointillés — avec ce qui ne va pas et quoi faire, sous l'icône du jeu, et le nombre de jeux installés qui ont un problème.

**Un jeu sur carte** dont la console ne voit pas la carte n'est pas un problème : il n'est pas listé, et une ligne au-dessus de la liste dit d'insérer la carte (si elle est déjà dans la console, retirez-la puis remettez-la). Quand la carte est en place et que la console refuse tout de même le jeu, ou qu'une mise à jour ou un contenu additionnel sur la carte SD ou dans la mémoire de la console est abîmé, il est listé comme les autres, mais PlayGuard ne propose jamais de supprimer le jeu entier : au plus sa mise à jour ou un contenu additionnel.

**Ce qu'il trouve :** nom et icône illisibles, jeu absent derrière sa mise à jour, plus rien d'installé, fichiers manquants, données corrompues repérées par la console, firmware plus récent requis par le jeu ou seulement par sa mise à jour, clés trop récentes pour le firmware, licence (ticket) manquante, console qui réclame une mise à jour retirée, carte SD illisible, lancement refusé par la console. Quand la console refuse l'une des questions de PlayGuard sur un jeu, il est présenté comme *Vérification incomplète* (un avertissement, avec pour seule proposition de vérifier de nouveau) : un appel qui échoue n'est jamais pris pour un manque, et ne mène jamais à une suppression.

**La liste a une section par solution**, chacune avec son nombre et quoi faire, les jeux au même problème regroupés (deux jeux au même nom se distinguent par leur version ou leur Title ID) :

| Section | Ce qu'elle contient |
|---|---|
| **Réparables ici** | Ce que PlayGuard répare |
| **À vérifier** | Des données dont la console doute : la vérification dit s'il faut réinstaller le jeu |
| **À réinstaller** | Fichiers manquants ou inutilisables, ou données trouvées corrompues : supprimer, puis réinstaller |
| **Firmware ou carte SD** | Le jeu va bien, la console non |

- **Vérifier les données :** le résultat de la vérification des données reste attaché au jeu tant que la même version est installée : corrompues, il passe dans *À réinstaller* en *Corrompu (vérifié)*, avec la date et le code de la console ; intactes, il quitte la liste. *Vérifier ces jeux* vérifie toute la section *À vérifier*, un jeu après l'autre dans un seul dialogue, leurs jaquettes au-dessus (*jeu 2 sur 5*), puis dit combien sont corrompus, intacts ou n'ont pas pu être vérifiés, avec la suppression des jeux corrompus à portée de main.
- **Plusieurs jeux à la fois :** Ⓨ sélectionne des jeux (une coche devant) ; dès le premier, une ligne au-dessus des sections dit combien, et A dessus sélectionne aussi une section entière, puis une seule action pour tous : vérifier leurs données, ou les supprimer (leur liste enregistrée d'abord, une seule question, un seul code PIN).
- **En supprimer plusieurs :** les jaquettes s'envolent à mesure que chaque jeu part (un « ! » corail sur celui qui reste), la barre un segment par jeu (jusqu'à 20) ; à la fin, combien ont été supprimés et ce que cela a libéré, et le dialogue se ferme tout seul. S'il en reste : leurs jaquettes cerclées de corail, et *Réessayer* pour eux.
- **Sous *À réinstaller*,** leur liste peut être enregistrée (JSON et texte, dans le dossier des exports : nom, Title ID, version, problème), et tous peuvent être supprimés d'un coup après une seule question et un seul code PIN : la liste est d'abord enregistrée, puis les jeux sont supprimés pour qu'un installeur ne les compte plus comme installés.
- **Les actions :** quand une action est la solution, c'est le premier bouton du dialogue ; les autres suivent : accepter à nouveau la version installée (quand la console réclame une mise à jour retirée), supprimer seulement la mise à jour ou un contenu additionnel, vérifier si les données sont corrompues (la vérification de la console, avec sa progression et un bouton Annuler), ou supprimer le jeu.
- Les versions sont affichées comme le jeu les affiche (*version 1.4.0*, *mise à jour n°4*) ; après une réparation, un message dit si le jeu fonctionne de nouveau. Les sauvegardes restent toujours ; chaque modification figure dans l'historique.
- **Quand il vérifie :** la dernière vérification s'affiche tout de suite ; seuls les jeux dont l'entrée a changé sont ensuite revérifiés (tous une fois par jour, après une mise à jour du firmware, ou avec Ⓧ *Vérifier à nouveau*), chacun affiché dès qu'il est vérifié. Ⓧ *Vérifier à nouveau* ouvre un dialogue : les jaquettes des jeux qui défilent, une barre et le compte ; *Annuler* s'arrête après le jeu en cours, ce qui a été vérifié reste. Sans jeu encore listé, les jaquettes défilent dans la carte pendant la vérification.
- **Tout va bien :** une carte dit combien de jeux semblent en bon état et quand ils ont été vérifiés, avec un seul *Vérifier à nouveau* (le pied d'écran ne le répète pas) et, dessous, *Tous les jeux* (ce que liste l'onglet Activité). La durée de la vérification va dans le rapport de diagnostic, pas à l'écran.
- Plusieurs jeux cassés à la fois orientent vers la carte SD ou vers un jeu installé depuis l'autre mémoire (sysMMC / emuMMC).
- Ⓡ présente les jeux en **liste** ou en **jaquettes** (icône, nom et problème ; le choix est gardé), comme *Tous les jeux*.

### Versions du système et informations

- **Firmware, Atmosphère, hekate** (quand son `bootloader/update.bin` est sur la carte SD) **et sys-patch** (quand il est installé ; sa version d'après son `config/sys-patch/log.ini`), chacun une ligne de *Versions du système* avec la version installée, qui passe à l'orange quand la dernière recherche de mises à jour en a trouvé une plus récente (gardée sur la carte SD dans `cache/sys_latest.json` : la ligne l'affiche dès l'ouverture de PlayGuard, avant toute nouvelle vérification), nommée après elle (*23.0.1 · 23.1.0 disponible*, avec le nombre de versions de retard quand il y en a plus d'une) ; quand le firmware le plus récent demande d'abord un Atmosphère ou un hekate plus récent, ou n'est pas encore pris en charge, les notes de version du firmware (Ⓐ) et la cloche de notifications disent pourquoi. Sur l'écran des notes de version, l'avertissement du firmware (pourquoi il demande un Atmosphère ou un hekate plus récent) ne s'affiche que sur l'onglet de la version concernée, et une version plus récente du firmware, d'Atmosphère ou de hekate a un bouton pour ouvrir **AIO Switch Updater** (télécharger ou mettre à jour) et, pour le firmware, **Daybreak** (installer), chacun seulement quand son `.nro` est sur la carte SD ; PlayGuard lui passe la main (comme pour *Autres homebrews Boréale*) quand il a été lancé depuis le menu homebrew, sinon il dit de l'ouvrir depuis là.
- **Notes de version :** Ⓐ sur chacun les ouvre : un onglet pour la version installée, un pour chaque version plus récente (cinq au plus) et des versions plus anciennes dans les onglets restants (six en tout ; Ⓛ / Ⓡ pour passer de l'un à l'autre), ouvert sur la suivante, avec des étiquettes (une coche pour la version installée, une étincelle pour une plus récente, le firmware le plus récent pris en charge, correctifs de sécurité, contrôle parental modifié), les notes telles que publiées (en anglais), *Voir en ligne* (un QR code) et leur date de récupération. Celles d'Atmosphère, de hekate et de sys-patch viennent de leurs releases GitHub (celles de sys-patch de `impeeza/sys-patch`), celles du firmware de switchbrew ; elles sont gardées sur la carte SD pour une lecture hors ligne et récupérées à nouveau une fois par jour (Ⓧ pour le faire tout de suite).
- **Compatibilité**, dans *Informations* : si PlayGuard a été vérifié sur ce firmware, en orange sinon (Ⓐ en dit plus). Puis **stockage** (emuMMC ou sysMMC : Ⓐ dit quand l'autre système a son propre contrôle parental).
- Le **vrai numéro de série** de la console, le milieu caché, sur une seule ligne (en orange en emuMMC quand Atmosphère ne le masque pas, ce que Ⓐ explique d'abord) : s'il est masqué, lu dans la sauvegarde du PRODINFO qu'Atmosphère garde dans `atmosphere/automatic_backups/` (celle de cette console, d'après son identifiant, quand la carte SD en contient plusieurs). Ⓐ l'affiche en entier et dit d'où il vient.
- **Patchs de jeux** (sys-patch ou fichiers sigpatches, avec une recommandation de sys-patch quand seuls des fichiers sont utilisés : en orange quand quelque chose est à vérifier, que Ⓐ explique).

## Connexions — Home Assistant, votre serveur, les composants, les autres homebrews

*[L'essayer dans le simulateur ›](https://guard.boreale.dev/simulator/?tab=connections&utm_source=github&utm_medium=docs)*

Ce qui relie cette console à autre chose, une ligne chacun avec son état au bout : *Home Assistant*, les *Consoles liées* qui partagent un temps de jeu, vos *Serveurs Lantern*, les *Composants* que PlayGuard installe et les *Autres homebrews Boréale*, s'il y en a.

### Home Assistant

*Home Assistant ›*, la première ligne de l'onglet *Connexions* : un lien facultatif avec un broker MQTT et Home Assistant sur votre réseau local, réglé depuis l'application et désactivé par défaut ([le guide Home Assistant](../home-assistant.fr.md)). Tant qu'il n'est pas réglé, l'écran ne propose que *Connecter cette console* et *Intégration Home Assistant* (des QR codes qui installent l'intégration PlayGuard depuis la Marketplace et ajoutent la console ; une fois installée, sa version et sa nouvelle version). Ensuite, une ligne chacun :

- **Connexion** : l'état du lien, en direct. Derrière, l'adresse du broker, l'utilisateur et le mot de passe, et le nom de la console : l'écran que partagent les autres homebrews Boréale.
- **Données publiées** : ce qui part vers le broker en plus du contrôle parental, un interrupteur chacun (temps de jeu, jeux et leurs icônes, console, réseau, matériel, numéro de série, rapports de diagnostic).
- **Ordres reçus** : demander sur la console, les exécuter ou les refuser ; et s'ils peuvent changer le temps de jeu (activé par défaut).
- **Synchroniser maintenant** : tout est republié.
- **Avancé** : l'état en entier, le journal (un écran à part : filtre, export), l'identifiant de la console, la version de MQTT, le préfixe des topics, la découverte Home Assistant (grisée dès que l'intégration Home Assistant est là : c'est son option qui décide, A dit laquelle) et, quand elle est active, son préfixe.

### Consoles liées

*Consoles liées ›*, dans l'onglet *Connexions*, lie cette console aux autres sur lesquelles joue le même enfant (une Switch et une Switch 2, par exemple) pour qu'elles gardent **les mêmes réglages de temps** et partagent la limite de chaque jour : avec 2 h aujourd'hui, 40 minutes jouées sur la Switch en laissent 1 h 20 sur la Switch 2. La ligne dit ce qui attend (*1 demande en attente de réponse*, en ambre), ou combien de consoles sont liées et la limite du jour.

Il faut l'agent Boréale et le lien avec le broker sur chaque console (un broker MQTT suffit ; Home Assistant est facultatif) : l'écran propose *Installer l’agent* ou *Configurer le lien* tant qu'il en manque un. Ensuite :

- **Consoles sur le réseau** : les autres consoles du même broker qui ont PlayGuard, chacune avec ce qu'elle est pour celle-ci. Ⓐ sur une console *Non liée* demande un lien ; sur l'autre console, la ligne dit alors *Demande un lien*, et Ⓐ propose *Accepter* (cette console rejoint le groupe de la première et prend ses réglages) ou *Refuser* ; refusée, la ligne de cette console dit ici *A refusé la demande*, et Ⓐ redemande. Un lien vaut quand les deux consoles l'ont confirmé, chacune derrière son code PIN : une console ne peut jamais se mettre seule dans un groupe. Une demande se retire, et Ⓐ sur une console liée la délie : les deux retrouvent leurs propres limites. À trois consoles, chaque paire se lie : accepter une demande demande aussi le lien aux autres consoles de ce groupe, où il s'accepte à son tour. Un groupe compte huit consoles au plus.
- **Qui joue** : dit quel compte d'une console est la même personne que quel compte d'une autre. PlayGuard propose les comptes de même nom, et rien n'est associé sans votre confirmation. Pour des noms différents, Ⓐ sur un compte propose *Même personne que…* ou *Laisser à part*, et Ⓐ sur une personne associée la sépare. Un compte sans correspondance garde son propre nom. Les comptes d'une autre console apparaissent une fois qu'elle a envoyé son temps de jeu. Toutes les consoles liées gardent la même table (`people.json`) ; elle est effacée quand les consoles sont déliées.
- **Temps de jeu des autres consoles**, une ligne par console liée, dit quelle part de son historique cette console garde et où cela en est (demandé, *12 jours sur 90*, jours gardés et taille). Ⓐ choisit : *Jours récents* (par défaut : ce qui passe par le broker, et ce qui a manqué pendant que cette console était absente), *Rien*, les 14, 30 ou 90 derniers jours, un an, ou *Tout*. Les jours plus anciens sont demandés à l'autre console et arrivent un par message, tant que les deux sont connectées ; choisir moins efface ici ce qui n'est plus voulu, après confirmation. Le choix est derrière le code parental et noté dans l'Historique. Il est gardé dans `nand/<system>/group_history.json`, les jours dans `nand/<system>/sync/peers/` ; délier efface les deux.
- **Les réglages du groupe** sont ceux de *Temps de jeu* : les limites par jour, l'heure du coucher, la limite de la semaine et son premier jour, et les pauses pour les yeux. Changez-les sur n'importe quelle console liée, ou depuis Home Assistant : le changement vaut pour toutes, et chaque écran de temps le dit. Il n'y a pas un second jeu de durées à remplir. Une console qui rejoint prend les réglages du groupe qu'elle accepte. Le coucher peut différer d’un jour à l’autre, et ce qui se passe quand le temps est écoulé (logiciel suspendu, ou simple avertissement) ainsi que l’*alarme « Temps écoulé »* sont partagés aussi ; *Réglages du groupe*, sur cet écran, montre les trois.
- **Le temps supplémentaire** donné aujourd'hui sur une console liée est donné au groupe et compté une seule fois. *Arrêter le jeu pour aujourd'hui* reste propre à la console où il est choisi ; le temps prévu pour un autre jour fait partie de la semaine, il vaut donc pour toutes. Il reste sur la console où il est donné quand elle est arrêtée pour aujourd’hui ou verrouillée, ou un jour sans limite.
- **Les ordres de Home Assistant pour tout le groupe** (temps supplémentaire, tampon hors ligne) sont exécutés aussitôt quand la console qui les reçoit exécute les ordres sans demander. Avec *demander sur la console*, PlayGuard dit ce que l’ordre change sur toutes les consoles liées et demande le code parental ; refusé, rien ne change nulle part. Le temps supplémentaire envoyé à une seule console liée et confirmé sur elle vaut aussi pour le groupe. L’ordre attend que PlayGuard soit ouvert sur cette console.
- **Tampon hors ligne** (15 min si vous n'y touchez pas) : ce qu'une console qui a perdu les autres (plus de réseau, broker arrêté) peut encore jouer du temps commun. Les autres lui mettent le même temps de côté pendant ce temps, si bien que le groupe ne joue jamais plus que le temps commun. Une console en veille ou éteinte coûte donc son tampon aux autres jusqu'à son retour ; à 0, rien n'est mis de côté, et une console seule ne joue plus.
- **Part gardée pour une console jamais en ligne** : pour une console qui ne peut pas être liée et garde sa propre limite fixe ; cette part est retirée du temps commun des autres.
- **Réglages changés sur deux consoles à la fois** n'apparaît que si deux consoles ont changé les réglages du groupe au même moment : la limite du jour la plus basse s'applique jusqu'à *Réenregistrer* sur l'une d'elles.

Le haut de l'écran dit où en est la journée : la limite du jour, ce qui a été joué sur une autre console, ce que cette console peut encore jouer, et en ambre une console liée absente, cette console restée seule, ou des réglages changés ailleurs qu'elle reprend quand PlayGuard est quitté. *Temps de jeu* le dit en une ligne, **Consoles liées ›**, qui ouvre cet écran. L'écran suit ce que jouent les autres consoles, à quelques secondes près.

- L'agent de chaque console règle la limite du jour de cette console sur ce que le groupe lui laisse. Aucune console n'écrit la limite d'une autre, et le code PIN n'est jamais partagé. Les consoles se préviennent par le broker en une minute environ : jouer sur deux consoles à la fois peut dépasser le temps commun de quelques minutes. Tant que PlayGuard est ouvert sur une console, l'agent n'y écrit rien : des réglages changés ailleurs sont repris quand on quitte PlayGuard.
- L'Historique de chaque console note les limites et le coucher reçus d'une autre, avec son nom.
- Une console dont le minuteur ne peut pas être lu ne peut pas être liée.
- La liste est dans `nand/<system>/group.json`, lu par l'agent ([le protocole](../sync-protocol.md#files-on-the-sd-card)) ; l'Historique note chaque changement sous *Consoles liées*. Une sauvegarde complète ne remet jamais le lien, pas même sur la console qui l'a faite : les autres retirent une console dès qu'elle ne les cite plus, et d'anciens réglages pourraient remplacer ceux du groupe. Quand la console de la sauvegarde était liée et que celle-ci ne l'est pas, la restauration le dit. Reliez-la en faisant la demande depuis une console restée dans le groupe, pour garder les réglages du groupe ; si cette console en remplace une autre, déliez-y l'ancienne.

### Sur votre propre serveur

- **Sur votre propre serveur** (*Serveurs Lantern ›*) : avec un serveur Lantern à vous qui garde les sauvegardes des applications (Lantern est encore un brouillon), PlayGuard lui envoie cette même sauvegarde complète, chiffrée d'abord sur la console : le serveur ne peut pas la lire. *Chercher sur ce réseau* ou *Saisir son adresse* (`https://` seulement) ; la connexion s'approuve depuis un téléphone, ou avec un code d'invitation. Chaque serveur a ensuite sa carte avec son état, et sa page : les *Sauvegardes chiffrées* s'y affichent quand le serveur les propose, avec ses messages, ce qui est partagé avec lui, son nom, ses adresses, sa place dans la liste et *Retirer ce serveur*.
- **Pendant l'envoi d'une sauvegarde** : où il en est, ses étapes, les octets et les limites du serveur, et ce qu'elle contient, partie par partie avec sa taille. Quitter l'écran ne l'arrête pas, et aucun second envoi ne commence ; PlayGuard doit rester ouvert, l'agent en arrière-plan n'envoie pas de sauvegarde. *Voir ce qu'elle contient*, sur une sauvegarde de la liste, montre la même chose. Un code à approuver sur un téléphone reste le même quand on quitte son écran puis qu'on y revient, tant qu'il est valable, et un accès suspendu par la personne qui gère le serveur est dit comme tel.
- **Une seule liste pour toutes les apps Boréale** : un serveur ajouté, reconnecté ou retiré ici l'est dans les autres (Pulka), avec un seul accès par serveur pour cette console. Le serveur voit la console une fois, sous un seul nom, et la connexion demande les droits de toutes les apps (bibliothèque et sauvegardes de jeux comprises). Ce que vous acceptez d'envoyer (sauvegardes, partage) reste réglé app par app. PlayGuard parle à un seul serveur à la fois, marqué *Utilisé ici* dans la liste : quand elle en compte plusieurs, *Utiliser ce serveur ici*, sur la page d'un serveur, permet de choisir. Se connecter à un autre ne change rien.
- La première fois, PlayGuard demande votre accord et montre une **phrase de récupération** à écrire sur papier ; trois de ses groupes sont redemandés. Sans elle, et sans une console qui la garde encore, personne ne peut ouvrir ces sauvegardes. Ensuite il en part une par jour au plus, au démarrage de PlayGuard quand quelque chose a changé, ou tout de suite avec *Sauvegarder maintenant*. La cloche signale celle que le serveur refuse. En restaurer une suit les mêmes étapes qu'un fichier, sur une autre console aussi une fois la phrase saisie.
- Une console connectée avant que son serveur garde les sauvegardes des applications se reconnecte une fois pour obtenir ce droit : PlayGuard le dit. *Arrêter les sauvegardes* garde ou efface celles du serveur ; *Retirer ce serveur* retire le serveur, dans toutes les apps Boréale de la console, ce qui retire l'accès de cette console et efface ce qu'elle partageait ; s'il ne répond pas, PlayGuard dit où retirer l'accès.
- **Messages** de ceux qui gèrent ce serveur, quand il en a : *Messages* s'affiche aussi à cet endroit, derrière le code PIN, pour les lire, répondre et écrire. PlayGuard cherche les nouveaux à son démarrage, puis toutes les quelques minutes, et les signale dans la cloche ; un message peut aussi s'afficher en notification brève ou en bandeau sur l'écran principal, ou en plein écran au démarrage de PlayGuard si vous l'autorisez pour ce serveur. Jamais par-dessus un jeu, l'écran de verrouillage, l'écran enfant ou les réglages du contrôle parental. *Réglages des messages* décide de tout cela, et le serveur n'apprend lesquels vous avez vus que si vous êtes d'accord. Une console connectée avant se reconnecte pour les avoir : son ancien accès est alors retiré du serveur. La réponse à une demande de jeu reste dans cette liste, sans alerte.
- **Partage avec le serveur**, quand le serveur le demande : un écran dit ce que la console enverrait, ce que le serveur en fait et pour combien de temps, puis *Tout activer*, *Choisir* ou *Non merci*. PlayGuard peut dire le système (sa version, le modèle de la console, Atmosphère et l'agent Boréale), les minutes jouées par semaine et par jeu, tous les joueurs ensemble, et quels messages vous avez vus. Jamais le jour ni l'heure, qui a joué, un homebrew ni le numéro de série. Rien ne part avant votre accord ; ensuite, une fois par jour au plus et après un changement. Le code PIN est demandé pour accepter, jamais pour arrêter, et ce que vous éteignez est effacé du serveur.
- **Ce qu'un serveur exige** : ceux qui le gèrent peuvent exiger une partie du partage, ou la proposer. PlayGuard montre alors la liste avant de demander un code : ce qui est exigé est verrouillé, ce qui est proposé part sur *Oui*, et rien n'est accepté avant votre réponse. En cas de refus, rien n'est envoyé et la console ne se connecte pas. Pendant que le code attend, l'écran dit où il en est et le temps qui reste. Un serveur qui se met à exiger davantage d'une console connectée le dit, avec la date à partir de laquelle cela compte ; ensuite, son écran indique qu'il attend votre accord. *Messages* et *Sauvegardes chiffrées* restent : ils disent ce qui attend et mènent à ce que le serveur demande, puis ce que vous faisiez est refait. *Voir ce qu'il demande*, sur la page du serveur, fait de même. Si vous refusez, ou arrêtez une chose qu'il exige, PlayGuard n'appelle plus ce serveur, sans signaler de panne ; la même ligne le rétablit.
- **Un autre serveur de la même personne** : ceux qui gèrent un serveur peuvent nommer leurs autres serveurs. PlayGuard pose la question une fois, avec le nom, l'adresse et le serveur qui le nomme, juste après une connexion ou depuis la cloche (*Plus tard* l'y laisse). Un oui l'ajoute sans rien saisir ; ce que vous partagez est redemandé pour lui. Un non est gardé et peut se changer dans la liste des serveurs.
- **En maintenance** : quand ceux qui gèrent le serveur en annoncent une, son écran le dit et jusqu'à quand, avec leurs mots. La cloche le dit aussi, et une notification brève s'affiche un quart d'heure avant. Rien n'est perdu entre-temps : l'accès, les messages et les sauvegardes sont gardés, PlayGuard redemande tout seul, et *Réessayer* redemande tout de suite.

### Composants

La ligne *Composants* de l'onglet *Connexions* nomme les petits modules que PlayGuard a installés, ou dit en orange lequel a quelque chose à faire. Ⓐ ouvre leur liste : l'**agent Boréale**, commun à tous les homebrews Boréale, qui garde la connexion au broker quand PlayGuard est fermé, reçoit les ordres et vérifie les mises à jour ; le **module de secours**, pour un code PIN oublié avec une limite de 0 minute ; et, en mode développeur, l'outil de mesure de Boréale. *Vérifier maintenant* cherche les nouvelles versions, *Vérifier chaque jour* le fait tout seul. Avec l'agent installé, *Agent Boréale : vérifications réseau* règle ce qu'il cherche quand PlayGuard est fermé : les nouvelles versions, et l'horloge comparée à un serveur de temps une fois par jour (les deux actives par défaut) ; le serveur de temps est le même que *Temps de jeu › Horloge réseau*, et le choisir à l'un des deux endroits change les deux.

Chaque composant a sa page :

- **ce qui est installé et ce qui est proposé** : la copie que contient PlayGuard (sans ordinateur ni connexion), ou une version plus récente publiée sur GitHub, vérifiée avec sa somme de contrôle avant de remplacer quoi que ce soit ;
- **si elle convient à ce PlayGuard** : *Compatible*, *Compatible, pas encore essayé*, ou la version de PlayGuard qu'elle demande. Quand la dernière version demande un PlayGuard plus récent, celle qui convient est proposée à la place, et *Mettre à jour PlayGuard* est sur la même page. *Versions et compatibilité* liste les versions connues ([la matrice complète](https://github.com/boreale-labs/boreale-link/blob/main/docs/compatibility.md)) ;
- **revenir à la version précédente**, gardée sur la carte SD après une mise à jour, démarrer ou arrêter l'agent, supprimer.

L'agent est remplacé sur place : si le nouveau ne répond pas en 10 secondes, l'ancien est remis. Le module de secours n'agit qu'au démarrage : *Redémarrage nécessaire* reste affiché jusqu'à ce que la console ait redémarré. Chaque changement demande le code PIN quand *Protéger PlayGuard par le code PIN* le fait. Un agent venu d'un build de développement s'affiche avec son commit (*main 2bef168*), jamais comme une version publiée.

### Autres homebrews Boréale

*Autres homebrews Boréale ›* liste ceux de la famille installés sur la console en plus de PlayGuard, tels que chacun s'ajoute à son démarrage (`config/boreale/apps/`), avec sa version. La ligne ne s'affiche que s'il y en a. Ⓐ sur l'un d'eux le lance une fois PlayGuard fermé ; quand PlayGuard n'a pas été lancé depuis le menu des homebrews, un message dit de l'ouvrir de là. Un homebrew supprimé de la carte SD quitte la liste.

## Sauvegardes — les copies des réglages, et ce que PlayGuard a changé

*[L'essayer dans le simulateur ›](https://guard.boreale.dev/simulator/?tab=backups&utm_source=github&utm_medium=docs)*

Cinq lignes : *Historique des modifications* (combien sont enregistrées), *Sauvegarder les réglages* (le jour de la dernière sauvegarde, en orange quand il n'y en a aucune, ou aucune depuis 30 jours), *Restaurer une sauvegarde…*, *Sauvegarde complète* et *Sauvegardes conservées*.

### Historique des modifications

- Les 500 dernières modifications faites par PlayGuard (limites, niveau de restriction, code PIN, déverrouillages, dissociation, horloge, restaurations, mise en pause ou reprise du décompte…) et ce qu'il a vu changer en dehors de lui, regroupées par jour (*Aujourd'hui*, *Hier*, puis le jour et la date), avec l'heure et depuis où ; une limite changée pour un seul jour nomme ce jour.
- Une modification **refusée** par la console apparaît aussi, en orange, avec l'erreur de la console et ce qui était demandé (jamais remise : rien n'a changé).
- *Afficher* ne garde qu'un type (temps de jeu, restrictions, sécurité et appli, vu en dehors de PlayGuard, refusé par la console) ; *Exporter ce qui est affiché* l'écrit dans `exports/` en CSV, JSON, XLSX ou PDF.
- Ⓐ sur une modification l'affiche et, pour une valeur, **remet la précédente** — avec le même déverrouillage et le même code PIN que toute modification, en signalant si elle a changé depuis.
- Chaque modification garde la version de PlayGuard qui l'a faite (une version de développement : dite telle, avec son commit et, pour la version d'une pull request, son numéro) ; une modification enregistrée par une version plus récente de PlayGuard apparaît comme *Autre modification*.

### Sauvegardes

- **Sauvegarder / restaurer les réglages** sur la carte SD : niveau de restriction, réglages personnalisés, mode VR, organisme de classification, limites quotidiennes, alarme « temps écoulé » (avec les actions avancées activées), et pour mémoire le bloc brut du minuteur — jamais le code PIN.
- La restauration liste ce que contient la sauvegarde, chaque réglage avec « maintenant → sauvegarde », et laisse cocher ce qui est réécrit (ce qui diffère est coché au départ ; ce qui est déjà identique est seulement listé). Une seule confirmation nomme ce qui sera écrit ; les limites quotidiennes passent toujours par le déverrouillage du temps de jeu. Les forwarders qui ne sont plus sur le menu HOME forment un élément de plus. Rien à changer : elle le dit simplement, sans déverrouillage ni écriture. Une alarme du coucher que la sauvegarde avait activée est listée comme non réécrite.
- **Sauvegardes conservées** : combien de sauvegardes des réglages restent sur la carte SD, les plus anciennes supprimées après chaque nouvelle. Les sauvegardes complètes ne comptent pas.
- **Tout dans un fichier** (*Sauvegarde complète › Tout sauvegarder dans un fichier*) : les réglages de PlayGuard, le contrôle parental, l'historique de jeu de chaque système et de chaque compte avec les totaux de la console, les homebrews et qui y joue, les noms et les images choisis, les profils, les pauses et la limite de la semaine. Un seul `.zip` dans `config/playguard/full_backups/`, vérifié une fois écrit, à copier sur un ordinateur. Jamais dedans : le code PIN et la façon dont PlayGuard le demande, les serveurs, les jetons de Home Assistant, Lantern et GitHub.
- **Restaurer depuis un fichier…** vérifie d'abord tout le fichier : abîmé, ou fait par un PlayGuard plus récent, il est refusé et rien ne change. PlayGuard dit ce qui changerait, laisse cocher les parties, demande le code PIN, et sauvegarde ce qu'il y a ici dans le même dossier avant d'écrire (les trois dernières sont gardées). Sur la console qui a fait le fichier (carte SD perdue), l'historique de jeu redevient le sien ; sur une autre console, ou après une réinitialisation, il revient comme un import, que *Activité › Importer* retire d'un geste. Vous dites quel compte d'ici est lequel ; un jour déjà présent reste, et le même fichier deux fois ne change rien.
- Le temps joué avant le début de l'historique par jour revient en un seul chiffre par jeu, compté seulement dans *Depuis toujours*.
- **Sur votre propre serveur :** la même sauvegarde complète, chiffrée d'abord sur la console, peut partir vers un serveur Lantern ([Connexions](#sur-votre-propre-serveur)).

## Préférences

*[L'essayer dans le simulateur ›](https://guard.boreale.dev/simulator/?tab=preferences&utm_source=github&utm_medium=docs)*

Ce qui règle PlayGuard lui-même : un menu de quelques lignes, qui disent chacune ce qui est réglé et ouvrent un écran court. Un réglage sans effet avec les autres tels qu'ils sont n'est pas montré, et garde sa valeur. **?** à côté d'un nom : son aide (**ZL**).

- **Apparence** :
  - **Apparence** : l'allure de PlayGuard, appliquée tout de suite. *Horizon* est celle d'une nouvelle installation ; une mise à jour garde l'apparence en place. Chaque apparence vient avec ses couleurs : *Horizon* a son propre paysage, *Boréale* et *Mosaïque* la palette *Paysage*, sauf si une autre palette avait été choisie avec cette apparence : elle revient avec elle. Les palettes qui ne vont pas avec une apparence ne sont pas proposées : celles qui ont une image, *Paysage* ou un thème à vous, avec *Horizon* et l'apparence du système. Réglages : `look_extra` et `theme_file` dans [config.md](../config.md).
    - *Boréale* a une barre latérale avec tous les onglets.
    - *Mosaïque* met la journée, la semaine et les règles en grandes tuiles sur un paysage.
    - *Horizon* montre toute l'app sur un paysage, à l'aube avec le thème clair et de nuit avec le sombre. **L** et **R** passent entre trois lieux. *Aujourd'hui* : la journée le long de la rive, ce qui a été joué et l'heure de fin, le temps en plus montré avant d'être donné. *Semaine* : les sept derniers jours en barres, leur limite en pointillés, les jeux du jour choisi à côté. *Règles* : la limite de chaque jour en arc sur la rive, modifiée sur place au stick et enregistrée avec ＋. **＋** ouvre les sept rubriques dans un panneau, et une rubrique fermée y revient. Sur l'écran de l'enfant, la lumière traverse le ciel à mesure que le temps passe ; à l'heure du coucher, la maison s'éteint sous la lune.
    - *Native* l'habille de celle du système (Switch, Windows, macOS, GNOME), là où Aurore a un profil pour lui.
  - **La palette** : les couleurs de PlayGuard (*Par défaut*), les palettes fournies avec lui (Paysage, la nuit ou l'aube des sites de Boréale derrière chaque écran, contraste élevé sombre et clair, Océan, Améthyste, Sable, une par saison et par fête, et *Au fil des saisons*, qui suit le calendrier) ou un thème à vous copié dans `config/playguard/themes/` sur la carte SD, appliquée tout de suite : un fichier, ou un dossier avec des images (un fond derrière chaque écran, un logo, l'image de l'écran de chargement, des décorations, des particules qui ne bougent que si les *Effets visuels* permettent le mouvement). Chaque ligne de la liste montre les couleurs de la palette et son motif. Comment en écrire un : [themes.md](themes.md).
  - **Thème** : sombre par défaut, clair, ou celui de la console ; **Effets visuels** : voir plus haut.
  - **Décor de saison** (activé par défaut) : avec *Horizon*, le paysage porte les fêtes de l'année, celles de votre langue : à Noël la neige, une ville éclairée au pied des montagnes, le grand sapin et un traîneau de temps en temps, puis le Nouvel An, l'Épiphanie et les autres, toujours derrière les textes. Les autres apparences ont, du 1er au 28 décembre, une guirlande de lumières en haut, des sapins en bas, de la neige et un traîneau. Toutes ont un message les 24, 25 et 26 décembre. Désactivé, les écrans restent sobres quel que soit le jour.
  - **Même apparence que les autres homebrews Boréale** (activé par défaut) : la langue, le thème, la taille du texte et les effets visuels sont partagés avec les autres homebrews Boréale de la console (`config/boreale/prefs.conf`). Au lancement, PlayGuard reprend ceux qu'un autre homebrew a choisis, et un changement fait ici gagne les autres à leur prochain lancement. Désactivé, PlayGuard garde les siens.
- **Langue et calendrier** :
  - **Langue** : toutes celles de la console, ou celle de la console.
  - **La semaine commence le** : le premier jour de la semaine, que suivent les jours du minuteur de jeu, les heures de jeu des 7 derniers jours et les alarmes de coucher par jour. Tant qu'on n'a pas choisi, c'est le jour que donne la langue (dimanche pour l'anglais, le français canadien, le japonais, le coréen, le portugais et le chinois ; lundi pour l'allemand, l'espagnol, le français, l'italien, le néerlandais et le russe) ; le changer déplace les jours, pas les limites.
- **Taille du texte** : automatique, normale, plus grande ou très grande.
- **Au démarrage** :
  - **Démarrer sur l'écran enfant** : PlayGuard s'ouvre sur l'écran enfant (*L'écran enfant*), désactivé par défaut ; le parent y entre avec Ⓐ et le code PIN, demandé aussi pour le désactiver.
  - **Ouvrir sur** : l'onglet sur lequel PlayGuard s'ouvre (*Aujourd'hui* par défaut ; une valeur que cette version ne connaît pas retombe sur *Aujourd'hui*). Absent tant que l'écran enfant vient d'abord.
  - **Ordre de Tous les jeux** : l'ordre dans lequel *Activité › Tous les jeux* s'ouvre : les plus joués (par défaut), dernière partie ou nom. Réglage : `games_order` dans [config.md](../config.md).
  - **L'intro** au lancement : l'écran de chargement (son icône à l'anneau tournant, la barre, le cadran de Cadran à droite) pendant 0,8 seconde (activée par défaut ; Ⓐ *Passer* la termine, Ⓑ *Quitter* ferme PlayGuard, les deux dans les aides ; désactivée, PlayGuard s'ouvre dès qu'il est prêt).
- **Manettes et veille** :
  - **Lumière des manettes (bouton HOME)** (activé par défaut) : pendant une tâche longue (une mise à jour, une restauration, un import d'activité), le voyant HOME d'un Joy-Con droit ou d'une manette Pro pulse ; il clignote deux fois quand la tâche s'est bien passée, trois fois quand elle a échoué, jusqu'à ce que vous ayez vu le message, et reste allumé quand la console doit redémarrer (le module de secours a été mis à jour, des fichiers sigpatch ont été mis de côté) jusqu'au redémarrage. Activer l'interrupteur montre un éclair. La manette de la console en portable n'a pas de voyant HOME. Une Switch 2 refuse ce voyant : le réglage n’y existe pas.
  - **Retour haptique (vibration de la manette)** (activé par défaut) : une courte vibration quand vous confirmez un choix important, et quand une tâche se termine ou échoue. Jamais pour naviguer.
  - **Garder la console éveillée (consomme plus de batterie)** (désactivé par défaut) : la console ne se met pas en veille toute seule tant que PlayGuard est ouvert. Les tâches longues (mise à jour, restauration, import) la gardent éveillée d'elles-mêmes, quoi que dise ce réglage, et la relâchent à leur fin.
- **Notifications** : les types de notifications (voir [plus haut](#comportement-des-entrées)), et :
  - Un **rappel mensuel pour soutenir PlayGuard** (activé par défaut, jamais le premier mois ni juste après une mise à jour ; *Ne plus afficher* sur le rappel ou cet interrupteur le désactive pour de bon, mises à jour comprises).
- **Barre latérale**, avec une apparence qui en a une (*Boréale*, *Native*) : comment elle se replie, et :
  - **Onglets de la barre latérale** : un interrupteur par onglet, sauf *Aujourd'hui* et *Préférences*, qui restent toujours. Désactivé, l'onglet quitte la barre latérale aussitôt (et le séparateur au-dessus quand c'était le dernier de son groupe) ; ses réglages et ses données sont gardés, et la cloche compte toujours ce qu'il contient. Un onglet masqué qu'ouvre une notification, un raccourci d'*Aujourd'hui* ou un autre homebrew Boréale s'affiche jusqu'au prochain démarrage ou au prochain changement de ces interrupteurs ; *Ouvrir sur* un onglet masqué ouvre *Aujourd'hui*. Réglage : `hidden_tabs` dans [config.md](../config.md).

Pendant qu'une restauration, une mise à jour de module, un nettoyage sigpatch ou un import écrit sur la carte SD, le bouton HOME est bloqué et une demande de fermeture attend la fin de l'écriture : la carte n'est jamais laissée à moitié écrite.

Un réglage qui ne concerne qu'une fonction est à côté d'elle : le temps en plus dans *Temps de jeu*, la réactivation dans *Protection*, la vérification de l'horloge dans *Temps de jeu › Horloge réseau*. L'historique des modifications et les sauvegardes ont leur onglet, [Sauvegardes](#sauvegardes--les-copies-des-réglages-et-ce-que-playguard-a-changé) ; sa mise à jour, *Premiers pas* et *Journaux et rapports* sont dans *Aide et à propos* ; le lien distant, les composants et les autres homebrews Boréale dans *Connexions*.

## Aide et à propos

*[L'essayer dans le simulateur ›](https://guard.boreale.dev/simulator/?tab=about&utm_source=github&utm_medium=docs)*

### Version et mises à jour

- En haut, sa carte : la marque, le nom, la version.
- PlayGuard installé, sur la carte en haut de *Aide et à propos* : version (en ambre quand une plus récente est sortie ; Ⓐ sur la carte ouvre ses **notes de version**).
- **Mises à jour** : quand la dernière recherche a eu lieu, ou la version plus récente, en orange. Son écran a *Rechercher une mise à jour* tout de suite, *Rechercher les mises à jour chaque jour* au lancement et, quand un store est sur la carte SD, les deux lignes ci-dessous.
- *Mettre à jour avec* : dans PlayGuard, qui télécharge la version, la vérifie, se remplace et redémarre, ou sphaira, le Homebrew App Store ou à la main (dans PlayGuard par défaut ; demandé à la première mise à jour seulement si le réglage est vide). Passer la main à un store demande le code PIN comme une modification (*Protéger PlayGuard par le code PIN › Avant une modification*), et toujours quand le menu homebrew est verrouillé : un store lance n'importe quel homebrew. Installé depuis le Homebrew App Store ou l'App Store de sphaira, c'est le store qui est recommandé, pour qu'il suive la version ; quand son catalogue n'a pas encore la nouvelle version (il la publie après une vérification, souvent quelques jours plus tard), PlayGuard le dit et propose de se mettre à jour lui-même. *Entrée dans le menu GitHub de sphaira* (activé par défaut) garde PlayGuard dans le menu *GitHub* de sphaira, qui a chaque version dès sa sortie : avec elle, *Mettre à jour avec › sphaira* y renvoie, sans passer par le store.
- *Rester en place quand un pack est installé* (activé par défaut ; affiché quand AIO-Switch-Updater ou OQB-updater est sur la carte SD) : installer un pack avec OQB-updater vide `/atmosphere/contents/` et effacerait les modules de PlayGuard (l'agent, le module de secours). PlayGuard inscrit ses modules, ses réglages et le dossier commun aux homebrews Boréale dans la liste de ce que ces installateurs gardent (`/config/aio-switch-updater/preserve.txt`), au démarrage et chaque fois qu'un module est installé ou retiré. Vos propres lignes de ce fichier ne sont jamais modifiées ; désactivé, seules les lignes ajoutées par PlayGuard sont retirées. Un module gardé reste tel quel quand un pack change Atmosphère : ouvrez ensuite PlayGuard pour vérifier que ses modules sont à jour.
- Tant qu'une version plus récente est connue, PlayGuard s'ouvre sur **PlayGuard X.Y.Z est disponible** (sa date et ses notes) : *Mettre à jour*, ou *Plus tard* pour 1 jour, 1 semaine ou 30 jours au plus.
- Les notes de version sont celles de PlayGuard, sur le même écran que celles d'Atmosphère et de hekate dans *Console* : depuis ses versions GitHub, un onglet par version (l'installée, les plus récentes, les plus anciennes), chacune avec ses points forts en cartes et tous ses changements triés par sujet, avec une marque pour ce qui est nouveau, amélioré ou corrigé (les pastilles au-dessus, ou ZL et ZR, vont d'un sujet à l'autre), gardées sur la carte SD pour une lecture hors ligne (celles de la version installée sont aussi dans l'application, quand rien n'a encore été récupéré).
- Après une mise à jour, PlayGuard s'ouvre une fois sur **Nouveautés de la X.Y.Z** (les mêmes points forts, puis les QR codes).

### Aide et diagnostic

*Aide et diagnostic ›*, un écran à part :

- **Envoyer un rapport…** (voir [Signaler un bug](troubleshooting.md#signaler-un-bug)) ; son aide (**ZL**) dit ce qui part.
- **Premiers pas** rouvre le guide (avec une étape *Dissocier l'application mobile* tant qu'elle est associée, une étape *Réactiver l'alarme « temps écoulé »* tant qu'elle est désactivée, une étape *Protéger PlayGuard* une fois le code PIN défini — le choix *Protéger PlayGuard par le code PIN* —, et un interrupteur pour qu'il ne s'ouvre plus au lancement).
- **Exporter un rapport de diagnostic** sur la carte SD.
- **Compte GitHub**, celui avec lequel un rapport part : affiché une fois connecté, ou en mode développeur. Une seule connexion sert à toutes les apps Boréale de la console, et se déconnecter dans l'une déconnecte partout.

*Journaux et rapports ›*, juste dessous : le journal, ce qui est enregistré et ce qui en est gardé.

### Développeur

*Développeur ›*, une fois le mode développeur activé (sept appuis sur Ⓨ sur *Aide et à propos › Version* ; l'interrupteur *Mode développeur* de l'écran le désactive). Le mode est commun à toutes les apps Boréale de la console : les autres suivent à leur prochain démarrage. Un écran à part, en sections :

- **Développeur** : *Mode développeur*, *Mode lecture seule* et l'installation d'un autre build.
- **Système** : les versions du firmware, d'Atmosphère et de PlayGuard, comment PlayGuard a été lancé (une application par-dessus un jeu ou par son icône HOME, ou une applet) et son dossier des données.
- **Rapports** : le rapport de diagnostic, vider le cache et supprimer les fichiers journaux.
- **Mesures** : l'enregistrement du minuteur, les statistiques d'image, le halo d'arrière-plan, le chiffrement et son test de vitesse.
- **Firmware** : l'auto-test de la console, la comparaison du bloc du temps de jeu, l'écran du firmware et les migrations rejouées. Voir [Mode développeur](troubleshooting.md#mode-développeur-examiner-un-nouveau-firmware).

### Crédits

*Crédits et licence ›* : qui l'a fait, sur quoi il s'appuie, sa licence et son code source en QR code, dans une seule fenêtre. Puis comment **soutenir PlayGuard** ([GitHub Sponsors](https://github.com/sponsors/JigSawFr), [Ko-fi](https://ko-fi.com/jigsawfr), affichés en QR codes à scanner avec un téléphone), et un petit *Made in France* 🇫🇷.

## Sûr par conception

**Écriture sûre de la limite.** Écraser la configuration du minuteur pendant son décompte déstabilise Atmosphère. PlayGuard vérifie donc l'état d'abord ; si le minuteur est actif, la confirmation indique que le contrôle parental sera déverrouillé temporairement — avec le code PIN enregistré, **inutile de vous en souvenir**. Un seul appui déverrouille, vérifie que le système confirme bien le déverrouillage, écrit, puis **reverrouille aussitôt** (ou le propose, si *Réactiver le contrôle parental après une modification* est désactivé). La couche service revérifie l'état juste avant d'écrire : aucun écran ne peut contourner cette protection.

> [!CAUTION]
> Une limite inférieure au temps déjà joué aujourd'hui suspend le jeu dès que le contrôle parental est reverrouillé. La confirmation le signale quand c'est le cas.

**Plus de plantage en 22.5.** `pctl:a`, le service privilégié du contrôle parental, n'accepte **qu'une seule session**. Les anciennes versions de l'application d'origine la gardaient ouverte : l'écran PIN du menu HOME (ou l'applet PIN) ne pouvait pas l'obtenir et Atmosphère pouvait planter. PlayGuard ouvre la session pour chaque action et la libère aussitôt ; les rafraîchissements périodiques s'arrêtent quand l'application est en arrière-plan. *(Diagnostic du [fork d'anbingxi](https://github.com/anbingxi/NX-Pctl-Manager/tree/diag/fw22-5-readonly).)*

**Rien ne tourne en arrière-plan.** La limite, le code PIN, les avertissements et la suspension sont ceux de la console ; PlayGuard ne change que leurs réglages. Le lien à distance facultatif fonctionne tant que PlayGuard est ouvert, ou en permanence une fois son agent facultatif installé, et exécute un ordre exactement comme un changement fait sur la console (même déverrouillage, reverrouillage, mode lecture seule et historique) ; il ne peut jamais supprimer le contrôle parental, délier l'appli mobile ni toucher au code PIN.

## Ce qui compte comme temps de jeu

Le minuteur est celui de la console : PlayGuard le lit, il ne décompte rien lui-même. Ce que l'on sait, et avec quelle certitude ([parental-controls.md](../parental-controls.md#time-spent-and-time-left), en anglais, donne les mesures) :

| Situation | Décompté ? | Certitude |
|---|---|---|
| Un jeu en cours | Oui | Mesuré (22.0.0) |
| **Un jeu laissé ouvert sur le menu HOME** (suspendu en arrière-plan) | **Oui** : fermez-le, ou mettez la console en veille | Rapporté par des parents ([Arqade](https://gaming.stackexchange.com/questions/398954/)) ; cohérent avec les mesures (la console décompte tant qu'une application est ouverte) |
| Mode veille | Non | Rapporté ([Arqade](https://gaming.stackexchange.com/questions/398954/)) ; pas mesuré par PlayGuard |
| **PlayGuard ouvert par-dessus un jeu** (en application) | **Oui**, comme ce jeu | Mesuré (22.0.0) : ouvrez-le avec un utilisateur parent, ou depuis l'album pour un coup d'œil |
| **PlayGuard lancé par un forwarder** (son icône du menu HOME, une application aussi) | **Oui**, sous le nom de l'icône | Déduit : une application comme une autre ; pas mesuré par PlayGuard |
| PlayGuard ouvert depuis l'album (mode applet) | Non | Déduit : ce n'est pas une application, et le temps hors des applications ne semblait pas décompté |
| Pendant un déverrouillage temporaire du contrôle parental (la pause de PlayGuard pendant votre visite aussi) | Peut-être pas | Pas mesuré : question ouverte |
| Après un changement d'horloge | La journée repart de zéro ; après un retour en arrière, le décompte s'arrête jusqu'à ce que l'horloge dépasse l'ancienne heure | Observé (22.0.0) ; *Aujourd'hui* indique quand la console ne décompte pas |
