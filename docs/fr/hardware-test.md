<!-- translated from docs/hardware-test.md, sha256 f8567e40b636 -->
# Tester sur une console : forwarders et menu homebrew

Ce que les simulateurs desktop et web ne peuvent pas montrer : le vrai menu HOME de la console, son écran du code PIN, Atmosphère qui lit `override_config.ini`, le sysmodule de récupération au démarrage. À dérouler sur une console après une modification de *Protection › Homebrews protégés* (les fichiers `source/action/forwarder*`, `hbmenu_lock*`, `source/core/gate*`, `hbl_lock*`, `gate/`, `sysmodule/`), en notant dans la pull request ce qui a été vérifié, et sur quels firmware et Atmosphère.

Avant de commencer : un code PIN sur la console, sys-patch (ou des fichiers sigpatch), sphaira dans `/switch/sphaira/`, un ordinateur avec un lecteur de carte SD à portée de main, et de préférence le sysmodule de récupération installé (`playguard-rescue.zip`). Utilisez une console que vous pouvez remettre dans son état d'origine.

D'abord, *Aide et à propos › Développeur › Auto-test de la console* (mode développeur, [dépannage](troubleshooting.md#mode-développeur-examiner-un-nouveau-firmware)) : il vérifie ce que PlayGuard peut vérifier seul et écrit `config/boreale/playguard/self-test.md` ; collez-le dans la pull request. Les étapes ci-dessous sont ce qu'il ne peut pas vérifier : elles demandent une main sur la console.

Chaque étape : ce qu'il faut faire, puis ce qui doit se passer. ☐ est à cocher.

## 1. Forwarders

- ☐ *Forwarders › PlayGuard* : sur le menu HOME avec l'icône de PlayGuard ; il lance PlayGuard.
- ☐ *Un autre homebrew › sphaira* : l'aperçu montre l'icône et le nom de sphaira ; une fois ajouté, le menu HOME a la même icône et le même nom, et il lance sphaira.
- ☐ Un homebrew dont le `.nro` a une icône PNG, ou d'une autre taille : son icône sur le menu HOME (pas un « ? »).
- ☐ La console dans une autre langue (Paramètres de la console › Console › Langue) : les icônes restent.
- ☐ *Changer l'icône* sur l'un d'eux : la grille montre aussitôt les captures de l'album, leurs vignettes arrivant au fur et à mesure, chacune avec le jeu où elle a été prise (caps:a ; *Prise hors d'un jeu* pour celles du menu HOME). Une capture déplacée avec R, puis A : le menu HOME montre le carré qu'affichait *Après*.
- ☐ *Changer l'icône*, troisième partie (*Images de la carte SD*) : un JPEG et un PNG (un non carré, un avec transparence) déposés dans `config/boreale/playguard/icons` depuis un PC arrivent en grille après l'album ; le dossier vide dit où déposer les fichiers ; un WebP, un fichier texte et un fichier de plus de 8 Mo sont comptés sous la grille, pas listés. L'un choisi avec A : le menu HOME montre le carré qu'affichait *Après* (le centre de l'image, L et R le déplaçant le long d'une image qui n'est pas carrée). Un fichier caché (`._nom.png` laissé par un Mac) n'est ni listé ni compté.
- ☐ *Supprimer*, puis ZR dans les 8 secondes : de retour sur le menu HOME, avec la même icône.
- ☐ Ⓐ sur un forwarder : la fiche par-dessus la liste, son icône et son état en haut, ses sections ; un toucher sur l'écran en dehors la ferme, comme B. Une longue liste (*Pause après des codes PIN refusés*, la limite d'un jour dans *Temps de jeu*) défile au stick et au doigt, la valeur réglée cochée.
- ☐ *Détails* sur un forwarder protégé : une ligne par règle avec son icône ; Ⓐ sur *Horaires sans code PIN* ouvre ses horaires, sur *Éditeur* son clavier.

## 2. La porte du code PIN

- ☐ *Demander le code PIN* activé pour sphaira, puis le lancer depuis le menu HOME : l'écran de la porte (à la manière de l'écran de chargement de PlayGuard, *Protégé par PlayGuard*, l'icône et le nom de sphaira, dans la langue et le thème de PlayGuard), puis l'écran du code PIN de la console.
- ☐ Les *Préférences* de PlayGuard réglées sur une autre langue que celle de la console et sur le thème clair, puis sphaira relancé : la porte dans cette langue, sur le blanc du thème clair ; *Thème* sur *Console*, elle suit le thème de la console. B sur l'écran du code PIN : l'issue présentée comme l'écran de chargement, dans la même langue et le même thème.
- ☐ L'interrupteur désactivé, puis ZR dans les 8 secondes : de nouveau protégé (le code PIN demandé d'abord pour le désactiver).
- ☐ Le code PIN saisi : sphaira se lance. Dans PlayGuard : *Sauvegardes › Historique des modifications* a *Forwarder ouvert avec le code PIN*, et l'icône de sphaira porte une coche.
- ☐ B sur l'écran du code PIN : retour au menu HOME, la porte disant *Code PIN non saisi*, puis *Refus aujourd'hui : 1* ; encore une fois : *Refus aujourd'hui : 2* pendant qu'il le demande.
- ☐ Refusé cinq fois de suite (la pause par défaut) : la cinquième dit *Il redemandera à …* ; relancé avant, il dit qu'il est en pause et n'affiche jamais l'écran du code PIN. Dans PlayGuard : la cloche signale la pause ; *Lever la pause* (code PIN demandé) et il le redemande aussitôt.
- ☐ *Horaires sans code PIN* incluant l'heure actuelle : il se lance sans code PIN, la porte le disant ; l'écran de la porte nomme les heures et montre un cadenas ouvert après *Protégé par PlayGuard*, la ligne de sphaira dans PlayGuard dit *Code PIN, avec ses propres règles*, *Détails* les heures.
- ☐ *Heures où il ne s'ouvre jamais* incluant l'heure actuelle : la porte dit *Pas à cette heure-ci* et les heures, même avec un code PIN sur la console ; en dehors, le code PIN de nouveau.
- ☐ En pause, puis l'horloge de la console avancée d'un jour dans les Paramètres de la console (*Synchroniser l'horloge via Internet* désactivé) : toujours en pause, disant quand il redemande, comme avant.
- ☐ *Horaires sans code PIN* incluant l'heure actuelle, sur une console dont l'horloge réseau n'a jamais été réglée (jamais connectée) : le code PIN demandé quand même, la porte disant *Pas d'horaires libres : horloge réseau illisible* ; l'horloge réseau réglée (*Régler l'horloge réseau sur l'horloge de la console*), il se lance sans code PIN.
- ☐ *Pause après des codes PIN refusés › Jamais* : refusé dix fois, pas de pause.
- ☐ Un forwarder protégé depuis le menu HOME : l'écran d'ouverture d'abord (centré, le cadran à droite, sa barre se remplissant en 0,8 s, l'anneau de la marque tournant), puis l'écran du code PIN, puis le homebrew aussitôt ; Ⓐ passe l'ouverture. *Écran d'ouverture › 5 s* puis *Désactivé* : cinq secondes, puis l'écran du code PIN aussitôt.
- ☐ *Horaires sans code PIN › Du lundi au vendredi, et le week-end à part* : un jour de semaine dans sa plage, pas de code PIN ; le week-end, la plage du week-end.
- ☐ *Fermé une fois le temps de jeu du jour écoulé* activé, une minuterie sans temps restant aujourd'hui : la porte dit *Le temps de jeu du jour est écoulé*, même avec le code PIN saisi ; du temps ajouté (PlayGuard ou l'appli du parent), il redemande le code PIN.
- ☐ Depuis un ordinateur, `config/boreale/playguard/gate_rules.txt` écrit avec une ligne donnant toutes les heures à sphaira : la porte demande toujours le code PIN (ses règles sont dans le forwarder).
- ☐ Depuis un ordinateur, `config/boreale/playguard/gate-….nro` remplacé par un autre `.nro` (celui de hbmenu) : le forwarder de sphaira s'arrête sur l'erreur 2347-0100 et ne le lance pas ; l'ouverture suivante de PlayGuard réécrit la porte.
- ☐ Un forwarder protégé par le PlayGuard précédent : la cloche dit de le refaire ; *Refaire*, puis ses heures sans code PIN fonctionnent.

## 3. Verrouiller le menu homebrew

- ☐ *Verrouiller le menu homebrew* avant d'avoir lancé sphaira à travers sa porte : les étapes, la dernière demandant de le lancer depuis le menu HOME.
- ☐ Les étapes faites, *Verrouiller* : un appui bref sur A ne fait rien ; A maintenu 2 secondes remplit le bouton et verrouille ; le doigt maintenu dessus fait de même.
- ☐ La fiche de secours ; sur un ordinateur, `config/boreale/playguard/rescue.html` s'ouvre et s'imprime, son QR code lisible par un téléphone.
- ☐ L'album : il n'ouvre plus le menu homebrew (l'album lui-même s'ouvre). Un jeu lancé en maintenant R : le jeu, pas le menu homebrew. **Pas de redémarrage nécessaire.**
- ☐ sphaira depuis le menu HOME, le code PIN saisi : sphaira s'ouvre, et lance n'importe quel homebrew (PlayGuard compris).
- ☐ Verrouillé, *Supprimer* sur sphaira (le seul menu protégé) ou sur le forwarder de PlayGuard : refusé, *Déverrouillez d'abord*.
- ☐ *Déverrouiller* : l'album rouvre le menu homebrew aussitôt, R sur un jeu aussi.

## 4. Chemins de retour

- ☐ Verrouillé, le forwarder de sphaira supprimé dans Paramètres › Gestion des données : à l'ouverture suivante, la cloche dit qu'un chemin de retour manque ; le verrou reste.
- ☐ Depuis un ordinateur : `atmosphere/config/override_config.ini` supprimé, la console redémarrée : l'album ouvre le menu homebrew ; l'ouverture suivante de PlayGuard signale que le verrou a été retiré (cloche, historique).
- ☐ Avec le sysmodule de récupération : reverrouillé, un fichier vide `config/boreale/playguard/RESCUE`, un redémarrage : déverrouillé au démarrage, PlayGuard le signalant à son ouverture suivante.
- ☐ Atmosphère mis à jour pendant le verrou (sysmodule de récupération installé) : déverrouillé au démarrage, PlayGuard le signalant.
- ☐ Le sysmodule de récupération de ce PlayGuard, un fichier vide `config/boreale/playguard/RESCUE`, un redémarrage : l'écran de récupération propose ses actions (la preuve vérifiée). De même avec le module d'un PlayGuard précédent (dont la preuve ne dépendait que du code PIN) : aucune action, l'écran de récupération disant de mettre à jour le module.
- ☐ Avec un emuMMC : verrouiller depuis un système prévient que le verrou est sur la carte SD ; démarré sur l'autre, l'album n'y ouvre plus non plus le menu homebrew, et ce système n'a aucun des forwarders.

## 5. Sauvegardes

- ☐ *Sauvegardes › Historique des modifications › Essais de la semaine* : les refus de la section 2, par jour.
- ☐ *Sauvegardes › Sauvegarder les réglages* avec des forwarders créés : le fichier (`config/boreale/playguard/backups/`) a une partie `forwarders`.
- ☐ Un forwarder supprimé dans les Paramètres, la sauvegarde restaurée : PlayGuard propose de le remettre ; une fois remis, il est sur le menu HOME, protégé comme avant.
- ☐ *Sauvegardes › Sauvegarde complète › Tout sauvegarder dans un fichier* : un `.zip` dans `config/boreale/playguard/full_backups/`, qui s'ouvre sur un ordinateur et ne contient ni le code PIN ni un jeton.
- ☐ Ce fichier restauré sur la même console : rien à changer. Avec `config/boreale/playguard/nand/` renommé avant (comme après une carte SD perdue), les comptes des homebrews, les noms, les images et l'historique de jeu reviennent, et *Depuis toujours* correspond aux chiffres de la console.
- ☐ Ce fichier restauré sur une autre console : PlayGuard demande quel compte est lequel, demande le code PIN, et *Activité › Importer* retire l'historique de jeu d'un geste.
- ☐ *Connexions › Serveurs Lantern*, avec un serveur qui garde les sauvegardes des applications : trouvé sur le réseau (ou son adresse saisie), la connexion approuvée depuis un téléphone, *Sauvegardes chiffrées* apparaît sur sa page ; la phrase de récupération écrite et vérifiée, la sauvegarde envoyée, et visible sur la page du serveur sans rien de lisible dedans.
- ☐ Services (lantern-bridge avec la page *Services*) : la page d'un serveur montre *Services* ; sauvegardes réglées sur *Exigé*, l'écran avant le code le dit et *Refuser* ne demande aucun code ; acceptées, elles sont activées. Les désactiver prévient, puis le serveur n'est plus utilisé tant qu'elles ne sont pas réactivées. Console déjà connectée, les passer à *Exigé* ne bloque rien.
- ☐ Pendant l'envoi : la progression avance et le contenu est listé ; quitter l'écran puis y revenir, il continue ; à la fin, le résultat reste jusqu'à *Retour*. *Voir ce qu'elle contient* sur une sauvegarde de la liste. Sur l'écran de connexion, sortir puis revenir : le même code.
- ☐ Cette sauvegarde chiffrée restaurée sur la même console, puis sur une autre avec la phrase saisie. Le lendemain, PlayGuard démarré après avoir joué en envoie une de plus tout seul ; si rien n'a changé, aucune.
- ☐ Une console connectée avant que son serveur garde les sauvegardes des applications est invitée à se reconnecter ; serveur éteint, PlayGuard démarre et se ferme aussi vite qu'avant.
- ☐ Avec un serveur qui a des messages : *Messages* apparaît sur sa page sous *Services* et ouvre la conversation (＋ pour ses réglages) (une console connectée avant est invitée à se reconnecter, et la liste du serveur la montre alors une seule fois, avec PlayGuard et sa version). Un message envoyé depuis la page du serveur s'affiche en bandeau sur *Aujourd'hui* en moins de cinq minutes, dans la cloche, et se lit, se répond et se retire depuis son écran.
- ☐ *Réglages des messages › Affichage, au plus › Plein écran* : un message demandé en plein écran s'ouvre une seule fois au démarrage de PlayGuard, avec son image et ses boutons ; avec le code PIN demandé à l'ouverture ou un démarrage sur l'écran enfant, jamais avant que le parent soit entré ; PlayGuard ouvert par-dessus un jeu, jamais.
- ☐ Avec un serveur qui demande ce qu'une console peut partager : la question vient une seule fois après la connexion, ou au démarrage de PlayGuard ; *Non merci* et la quitter ne demandent pas le code PIN, *Tout activer* oui. La page du serveur montre alors la version et le modèle de la console, Atmosphère et les minutes par semaine, les mêmes que l'*Activité* pour une semaine entière, et rien des homebrews.
- ☐ *Partage avec le serveur* sur sa page : une chose éteinte disparaît de la page du serveur, puis tout, sans code PIN. Rien ne part avec PlayGuard ouvert par-dessus un jeu. *Retirer ce serveur* retire la console de la liste du serveur ; serveur éteint, PlayGuard le retire quand même et dit que l'accès y est encore.
- ☐ Avec un serveur qui exige des choix (lantern-bridge, *Exigé* réglé) : la liste s'affiche avant le code, les lignes exigées verrouillées ; *Refuser* ne demande aucun code ; après accord, l'écran d'appairage dit en attente, puis code saisi, avec le temps restant. Une exigence ajoutée ensuite : l'écran du serveur dit qu'il attend votre accord, et accepter ramène messages et sauvegardes. Après un refus : *Plus utilisé par PlayGuard*, sans erreur dans la cloche. Sur Switch 1 et Switch 2.
- ☐ Serveurs communs aux apps (avec un Pulka qui les partage aussi) : appairé dans PlayGuard, Pulka l'a sans se connecter, et le serveur voit la console une fois ; retiré dans l'une, il disparaît des deux ; une console qui avait une liste dans chaque app garde une entrée par serveur après avoir ouvert les deux.

## Ensuite

Déverrouillez le menu homebrew, supprimez les forwarders créés pour le test (ou gardez-les), et dites dans la pull request quelles étapes ont été vérifiées et lesquelles ne l'ont pas été.
