# Ant Renamer Qt : nouveautés, version par version

*Ce qui change d'une version d'Ant Renamer Qt à la suivante.* Version anglaise : [WHATS_NEW.md](WHATS_NEW.md).
Pour le détail technique : [CHANGELOG](../CHANGELOG.md). Pour le chemin parcouru depuis le programme d'origine (ce qui est
conservé, les différences voulues, ce qui a été ajouté) : [PRESENTATION_fr.md](PRESENTATION_fr.md).

Version courante : **3.5.0**.

## 3.5.0

| Nouveauté | Depuis |
|---|---|
| **Version finale** : tout ce qu'ont apporté les 3.5.0-beta.1 à beta.4 (préréglages pour toutes les opérations, balises de masque `%size%`, `%crc32%`, `%md5%`, `%sha1%`, réparation des noms mal encodés, énumération par lettres, noms aléatoires à partir de caractères choisis, police et taille des options appliquées au démarrage, paquet Linux ARM64 construit sur une machine ARM64). | 3.5.0 |

## 3.5.0-beta.4

| Nouveauté | Depuis |
|---|---|
| **Corrigé** : la police et la taille choisies dans les options (Options > Affichage) s'appliquent maintenant à toute la fenêtre au démarrage du programme (barres d'outils, onglets, listes), et plus seulement après un changement de thème. Signalé par @RobyOne77 (#90). | 3.5.0-beta.4 |

## 3.5.0-beta.3

| Nouveauté | Depuis |
|---|---|
| **Aide** : les pages des tags EPUB et MP3 préviennent qu'un nom de fichier est limité en octets, pas en caractères (255 octets sur la plupart des systèmes de fichiers Linux, 3 octets par caractère chinois, japonais ou coréen), et montrent comment vérifier les noms avant un gros lot. Rien d'autre ne change dans le programme. | 3.5.0-beta.3 |

## 3.5.0-beta.2

| Nouveauté | Depuis |
|---|---|
| **Préréglages pour toutes les opérations** : nommez les réglages d'une opération (« Photos : date + compteur »), retrouvez-les ensuite dans la liste sous les réglages. Une trentaine de préréglages tout faits sont fournis, tirés des recettes (espaces en soulignés, numérotation, date devant, noms EXIF, expressions régulières pour les nettoyages courants...). | 3.5.0-beta.2 |
| **Balises de masque** `%size%` (taille en octets) et `%crc32%`, `%md5%`, `%sha1%` (somme de contrôle du contenu). | 3.5.0-beta.2 |
| **Réparer les noms mal encodés** (`CafÃ©` devient `Café`) : option du remplacement de chaînes multiples. | 3.5.0-beta.2 |
| **Énumération par lettres** (`A`...`Z`, `AA`, `AB`...). | 3.5.0-beta.2 |
| **Noms aléatoires avec des caractères choisis** (chiffres, minuscules, majuscules, les vôtres, sans les caractères qui se ressemblent, longueur, préfixe, suffixe) ; un nom aléatoire n'est jamais donné deux fois dans un lot, même dans des dossiers différents. | 3.5.0-beta.2 |
| Mode portable : le fichier de verrou de l'instance unique reste dans le dossier du programme ; aucun menu contextuel de l'Explorateur ne peut être ajouté. | 3.5.0-beta.2 |

## 3.5.0-beta.1

| Nouveauté | Depuis |
|---|---|
| **Rien ne change dans le programme.** Le paquet Linux ARM64 est maintenant construit par l'intégration continue sur une machine ARM64 au lieu d'être compilé en croisé ; cette bêta vérifie surtout la chaîne de publication. | 3.5.0-beta.1 |

## 3.4.0

| Nouveauté | Depuis |
|---|---|
| **Version finale** : tout ce qu'ont apporté la 3.4.0-beta.1 et la beta.2 (filtre par nom, seulement les fichiers nommés à l'ajout, Rechercher dans la liste, les filtres et `--log-keep` en ligne de commande, `--dry-run`, le Flatpak qui ne redemande plus un dossier déjà donné, aide en anglais et en français seulement). | 3.4.0 |

## 3.4.0-beta.2

| Nouveauté | Depuis |
|---|---|
| **Ligne de commande** : `--dry-run` vérifie une ligne sans rien renommer : il écrit `ancien -> nouveau` pour chaque fichier, et sur la sortie d'erreur pourquoi le vrai traitement refuserait un fichier (nom déjà pris, nom vide, fichier disparu, fichier caché). Le code de sortie est celui que `-q` donnerait. Idée et première version de fbrcrsi. | 3.4.0-beta.2 |
| **Aide en anglais et en français seulement** : les interfaces croate et tamoule affichent l'aide en anglais, comme toutes les autres langues. | 3.4.0-beta.2 |

## 3.4.0-beta.1

| Nouveauté | Depuis |
|---|---|
| **Filtre par nom** : « Filtrer les fichiers » (F4) a un critère « Le nom correspond », une liste de masques (`*.jpg;IMG_??.png`) ou une expression régulière, insensible à la casse sauf si « Respecter la casse » est coché. | 3.4.0-beta.1 |
| **Seulement les fichiers nommés** : « Ajouter des dossiers » et la fenêtre du glisser-déposer n'ajoutent que les fichiers dont le nom correspond (masques ou expression régulière). La ligne n'est pas retenue pour l'ajout suivant. | 3.4.0-beta.1 |
| **Rechercher dans la liste** (Ctrl+F) : trouve les fichiers dont le nom, le dossier, la date de modification ou la date de création contient le texte, un par un (Suivant, Précédent) ou tous à la fois (Tout sélectionner). | 3.4.0-beta.1 |
| **Ligne de commande** : les filtres (`--filter-name`, `--filter-regex`, `--filter-from`, `--filter-to`, `--filter-time-from`, `--filter-time-to`, `--filter-min-size`, `--filter-max-size`, `--filter-remove`) et `--log-keep` pour choisir ce que le fichier journal garde ; code de sortie 4 pour une valeur non comprise. | 3.4.0-beta.1 |
| **Flatpak** : un dossier déjà donné au programme n'est plus redemandé (seulement dans le Flatpak, publié avec les versions finales). | 3.4.0-beta.1 |

## 3.3.1

| Nouveauté | Depuis |
|---|---|
| **Flatpak** : plus d'accès au dossier personnel (Flathub l'a refusé). Un fichier donné seul (glisser-déposer, sélecteur de fichiers) ou un dossier déposé depuis le gestionnaire de fichiers est redemandé avec le sélecteur de dossier du système, qui garde l'autorisation ; le programme renomme ensuite normalement. Un dépôt que le bac à sable ne voit pas affiche un message. Les messages Flatpak sont traduits en français. Rien ne change pour Windows, le `.deb` et l'AppImage. | 3.3.1 |

## 3.3.0

| Nouveauté | Depuis |
|---|---|
| **Version finale** : tout ce qu'apportent la 3.3.0-beta.1 et la beta.2 (Filtrer les fichiers, l'annulation qui supprime les copies, l'historique d'annulation partagé, Mettre les dates d'après l'EXIF). | 3.3.0 |
| **Flatpak** : les fichiers donnés un par un au bac à sable (glisser-déposer depuis le gestionnaire de fichiers, sélecteur de fichiers) ne pouvaient pas être renommés et disparaissaient de leur dossier (copies cachées `.xdp-*` laissées par le portail de documents). Corrigé : le paquet peut maintenant écrire dans le dossier personnel, et un fichier donné seul en dehors est refusé sans y toucher, avec un avertissement. | 3.3.0 |
| **Dossiers synchronisés** (pCloud, Dropbox, Nextcloud...) : le guide conseille de mettre la synchronisation en pause avant un renommage, ou de travailler sur une copie. | 3.3.0 |

## 3.3.0-beta.2

| Nouveauté | Depuis |
|---|---|
| **Mettre les dates d'après l'EXIF** : clic droit dans la liste, « Mettre les dates d'après l'EXIF... », donne aux fichiers leur date de prise de vue EXIF comme date de modification (photos copiées dont la date a été écrasée). Un tableau montre d'abord l'ancienne et la nouvelle date, rien ne change avant votre confirmation, le contenu des fichiers n'est jamais touché, et l'historique peut annuler. En ligne de commande : `--set-dates-from-exif`. | 3.3.0-beta.2 |
| **Paquet .deb** : sa page d'accueil est le dépôt GitHub (le centre de logiciels affichait le site du programme d'origine comme site du développeur). | 3.3.0-beta.2 |

## 3.3.0-beta.1

| Nouveauté | Depuis |
|---|---|
| **Filtrer les fichiers** : le bouton entonnoir de la barre d'outils (F4) ou clic droit dans la liste, « Filtrer les fichiers... », garde (ou retire) les fichiers qui correspondent à une période, une heure de la journée (« tout ce qui a été pris entre 14 h et 15 h ») et une taille, sur la date de modification, la date de création ou la date de prise de vue EXIF. Rien n'est touché sur le disque, et le filtre peut être corrigé : les derniers critères sont affichés de nouveau et les fichiers qu'il avait retirés peuvent être remis d'abord, ou tous rendus avec « Effacer le filtre », chacun à sa place. Tant qu'un filtre masque des fichiers, le nombre de fichiers passe en orange (« 12 fichiers, 340 masqués par le filtre ») et le bouton reste enfoncé. | 3.3.0-beta.1 |
| **L'annulation supprime les copies** faites avec « Copier au lieu de renommer », si elles n'ont pas été modifiées depuis. | 3.3.0-beta.1 |
| **Ligne de commande silencieuse et fenêtre ouverte** : un lancement `-q` et une fenêtre laissée ouverte ne s'effacent plus l'historique d'annulation l'un de l'autre. | 3.3.0-beta.1 |

## 3.2.0

| Nouveauté | Depuis |
|---|---|
| **Version finale** : le code de la 3.2.0-beta.3, avec tout ce que les bêtas de la 3.2.0 ont apporté (opération « Infos EPUB », plus de noms qui ont l'air vides, menu de l'Explorateur qui demande quoi ajouter, fichiers laissés tels quels en orange, aide et crédits nettoyés). | 3.2.0 |
| **Sur Flathub** : Ant Renamer Qt s'installe depuis Flathub sous Linux (x86-64 et arm64) : `flatpak install flathub fr.morfredus.AntRenamerQt`. Le paquet est construit à partir des sources de la 3.2.0 ; le programme n'y a pas d'accès réseau, la recherche de nouvelle version y est donc masquée. | 3.2.0 |

## 3.2.0-beta.3

| Nouveauté | Depuis |
|---|---|
| **Plus de noms qui ont l'air vides** : avec les opérations EPUB, MP3 et EXIF, un fichier dont les tags ne donnent rien à mettre dans le nom (un livre sans titre ni auteur, un MP3 aux tags vides) n'est plus renommé en « - .epub » ou équivalent. Il est laissé tel quel et le journal indique « Aucune info utilisable : le nouveau nom serait vide ». | 3.2.0-beta.3 |
| **Le menu de l'Explorateur demande quoi ajouter** : « Ajouter à Ant Renamer Qt » affiche maintenant la même fenêtre qu'un glisser-déposer (fichiers, dossiers, sous-dossiers, fichiers cachés) au lieu de tout ajouter sans rien demander. Cochez « Ne plus afficher cette fenêtre » pour garder l'ancien comportement. | 3.2.0-beta.3 |
| **Les fichiers laissés tels quels sont en couleur** : dans l'aperçu, un fichier qui ne sera pas renommé (rien d'utilisable dans ses tags, caché...) est affiché en orange au lieu d'un « nouveau nom » vide. | 3.2.0-beta.3 |
| **Aide et crédits** : les comparaisons avec le programme d'origine et la première personne de son auteur disparaissent ; les remerciements sont réduits à Antoine Potten et à la mise à jour de la traduction chinoise ; liens vers l'aide en ligne dans la fenêtre À propos. | 3.2.0-beta.3 |

## 3.2.0-beta.2

| Nouveauté | Depuis |
|---|---|
| **Correction de compilation dans le lecteur EPUB** : l'analyse statique du build Linux refusait une ligne de la 3.2.0-beta.1. Le fonctionnement du programme ne change pas. | 3.2.0-beta.2 |

## 3.2.0-beta.1

| Nouveauté | Depuis |
|---|---|
| **Nouvelle opération « Use EPUB info »** : nommer les livres numériques d'après leurs métadonnées (`%author%`, `%title%`, `%year%`, `%publisher%`, `%lang%`, `%isbn%`, `%series%`, `%seriesnum%`). Elle a sa propre page, à part des tags EXIF. | 3.2.0-beta.1 |

## 3.1.2-beta.5

| Nouveauté | Depuis |
|---|---|
| **La fenêtre de nouvelle version montre ce qui change** (les notes de version) avant de décider d'ouvrir la page de téléchargement. | 3.1.2-beta.5 |
| **Fichiers Windows construits avec MSYS2 UCRT64** (MINGW64, obsolète, est abandonné) : le programme utilise le runtime UCRT de Windows, présent sur Windows 10 et 11. | 3.1.2-beta.5 |

## 3.1.2-beta.4

| Nouveauté | Depuis |
|---|---|
| **Flatpak : les fichiers déposés depuis le gestionnaire de fichiers sont ajoutés**, bien que le Flatpak n'ait pas accès à tout le disque (portail de documents). | 3.1.2-beta.4 |
| **Premier démarrage après une installation Windows** : la disposition moderne s'affiche même quand l'installeur a écrit ses choix de recherche de mise à jour. | 3.1.2-beta.4 |
| **Flatpak : Ajouter des dossiers** ouvre le sélecteur de dossier du système et liste les dossiers choisis (boutons *Ajouter un dossier...*, *Retirer la sélection*). L'arbre reste sous Windows et sous Linux hors Flatpak. | 3.1.2-beta.4 |

## 3.1.1

| Nouveauté | Depuis |
|---|---|
| **Version finale de la 3.1.1** : le code de la 3.1.1-beta.1 avec les deux changements ci-dessous. | 3.1.1 |
| **Informations de version sous Windows** : le programme et l'installeur portent le nom du produit et la version (Propriétés du fichier, onglet Détails). | 3.1.1 |
| **Un fichier déposé sur le programme ou son raccourci** (ou « Ouvrir avec ») alors qu'une fenêtre est ouverte est ajouté à cette fenêtre, au lieu du message « déjà lancé ». | 3.1.1 |

## 3.1.1-beta.1

| Nouveauté | Depuis |
|---|---|
| **Les actions Date et heure et EXIF numérotent les fichiers qui reçoivent le même nom** (`_01`, `_02`... dans l'ordre de prise de vue, une rafale prise dans la même seconde ne pose plus de problème) ; option *Numéroter les fichiers qui reçoivent le même nom* (Traitement). L'ancienne case *Ajouter un suffixe* de Date et heure disparaît. | 3.1.1-beta.1 |
| **Une seule fenêtre à la fois** : un deuxième lancement affiche une boîte d'information et quitte ; avec `-g` ou `-x` il écrit un message et rend le code de sortie 3. | 3.1.1-beta.1 |
| **Ajouter un dossier sans fichier** le signale dans une boîte de message, la barre d'état et le journal. | 3.1.1-beta.1 |
| **Une préversion affiche son build** : le commit dont elle est issue, à côté de la version (titre de la fenêtre, boîte À propos), pour qu'un testeur sache quel build tourne. | 3.1.1-beta.1 |
| **AppImage Linux** : informations de mise à jour intégrées, AppImageUpdate peut donc le mettre à jour. | 3.1.1-beta.1 |

## 3.1.0

| Nouveauté | Depuis |
|---|---|
| **Version finale de la 3.1** : même programme que les release candidates, avec une correction. | 3.1.0 |
| **Correction** : l'annulation (bouton / F12) après un redémarrage du programme n'annule plus à l'aveugle la dernière passe d'une session précédente : elle ouvre d'abord l'historique. | 3.1.0 |
| **AppImage Linux** : construit sous Ubuntu 22.04 (glibc 2.35) pour démarrer sur les distributions plus anciennes ; le fichier s'appelle maintenant `AntRenamerQt-<version>-x86_64.AppImage`. | 3.1.0 |

## 3.1.0-rc.3

| Nouveauté | Depuis |
|---|---|
| **Correction** : un fichier illisible à l'ajout (disparu, sans accès) n'est plus pris pour un fichier système et ignoré sans rien dire. | 3.1.0-rc.3 |
| **Correction** : les fichiers CSV (aperçu exporté, journal) ne laissent plus un tableur exécuter comme une formule un nom de fichier qui commence par `=`, `+`, `-` ou `@`. | 3.1.0-rc.3 |
| **Correction** : un fichier source disparu compte comme une erreur (résumé, et code de sortie 1 avec `-q`). | 3.1.0-rc.3 |
| **Correction** : un très grand nombre dans `%folderN%` ne bloque plus le programme. | 3.1.0-rc.3 |
| **Correction** : les notes de l'action Date et heure ne listent plus les tags `c`, `ddddd` et `dddddd`, qui n'existent pas. | 3.1.0-rc.3 |

## 3.1.0-rc.2

| Nouveauté | Depuis |
|---|---|
| **Correction** : le premier clic dans un champ des actions sélectionne tout le texte (ce n'était pas le cas sur certains champs). | 3.1.0-rc.2 |

## 3.1.0-rc.1

| Nouveauté | Depuis |
|---|---|
| **Première release candidate de la 3.1** : le code est figé, c'est le programme de la bêta 4. Désormais seulement des correctifs, jusqu'à la 3.1.0 finale. | 3.1.0-rc.1 |

## 3.1.0-beta.4

| Nouveauté | Depuis |
|---|---|
| **Fin du renommage** : le journal et la barre d'état disent combien de fichiers ont été renommés et combien ont échoué. | 3.1.0-beta.4 |
| **Remplacement de chaîne** : *Seulement au début* est maintenant le choix par défaut, et *N'importe où dans le nom* vient en dernier. | 3.1.0-beta.4 |
| **Champs des opérations** : le premier clic dans un champ sélectionne tout le texte. | 3.1.0-beta.4 |
| **Ajouter des dossiers** : un bouton *Coller depuis le presse-papiers* pour le chemin d'un dossier. | 3.1.0-beta.4 |
| **L'historique d'annulation est conservé à la fermeture du programme.** Relancez le programme : **Annuler** (F12) ou **Historique** (Maj+F12) remontent encore les 50 dernières passes, même le lendemain ; la fenêtre d'historique regroupe les passes par session (une session = un lancement du programme) et affiche la date : on peut annuler une session sans toucher aux suivantes. Avant d'annuler, le programme vérifie que chaque fichier a toujours la taille et la date qu'il avait juste après le renommage ; un fichier remplacé ou modifié en dehors du programme n'est pas touché (l'annulation s'arrête là). Un nouveau bouton *Effacer l'historique* oublie les passes. L'historique est enregistré dans `antrenamer-qt-history.json`, à côté du fichier de réglages. | 3.1.0-beta.4 |
| **Traductions plus complètes** : huit messages qui n'existaient qu'en anglais (fichier de job illisible ou impossible à écrire, expression régulière non valide, aide introuvable...) sont maintenant traduits en français, et une page d'aide qu'une langue n'a pas encore s'affiche en anglais au lieu d'échouer. | 3.1.0-beta.4 |
| **La disposition moderne est celle d'une nouvelle installation** (écran unique, en bandes). Rien ne change pour qui a déjà des réglages : la disposition choisie est conservée, et la classique reste à un clic (Options > Affichage, *Disposition moderne de l'interface*). | 3.1.0-beta.4 |
| **Ligne de commande silencieuse** : `-q` exécute un job sans fenêtre ni boîte de dialogue (comme `-g -x`, sans la fenêtre), pour les scripts et les menus contextuels. Le code de sortie dit comment ça s'est passé (0 fait, 1 un fichier a échoué, 2 rien n'a été fait). | 3.1.0-beta.4 |

## 3.1.0-beta.3

| Nouveauté | Depuis |
|---|---|
| **Le remplacement de chaîne peut cibler seulement le début ou la fin d'un nom** : nouveau choix *N'importe où dans le nom / Seulement au début / Seulement à la fin* (les jokers fonctionnent aussi). Avant, le texte était remplacé où qu'il se trouve. | 3.1.0-beta.3 |
| **La fenêtre garde sa taille après un changement de langue.** | 3.1.0-beta.3 |
| **Vocabulaire français** : le bouton d'ajout de fichiers s'appelle *Ajouter...*, et *Sensible à la casse* devient *Respecter la casse (A ≠ a)*. | 3.1.0-beta.3 |

## 3.1.0-beta.2

| Nouveauté | Depuis |
|---|---|
| **Plus de fichiers associés, et les fichiers RAW, suivent leur image** : renommer `IMG.jpg` renomme aussi `IMG.ORF` (ou CR2, NEF, ARW, RAF, DNG... 27 formats RAW) et ses fichiers associés (`.xmp`, `.dop`, et maintenant `.pp3`, `.cos`, `.acr`, `.on1`, `.thm`, `.aae`). Un RAW ou un fichier associé présent dans la liste affiche dans l'aperçu le nouveau nom de son image et garde la casse de son extension. | 3.1.0-beta.2 |
| **Le journal s'enregistre en CSV par défaut** : le bouton Sauver de la page Journal et l'option *Stocker le journal* écrivent un `.csv` qu'Excel et LibreOffice ouvrent avec les accents corrects, une ligne par fichier (Folder, Original name, New name, Reason) pour filtrer. `.log` et `.txt` restent possibles. | 3.1.0-beta.2 |

## 3.1.0-beta.1

| Nouveauté | Depuis |
|---|---|
| **Langue et interface appliquées tout de suite** : changer la langue, ou passer de l'interface classique à la moderne (ou changer la disposition des pages), ne demande plus de redémarrer. La fenêtre est reconstruite quand vous cliquez sur OK dans les options ; vos fichiers, votre batch et votre journal restent. | 3.1.0-beta.1 |
| **Export de l'aperçu** : *Exporter l'aperçu...* dans le menu contextuel de la liste des fichiers écrit les noms actuels et nouveaux dans un fichier CSV, ou seulement les nouveaux noms dans un fichier texte. | 3.1.0-beta.1 |
| **Ajouter des dossiers** : un champ pour saisir le chemin d'un dossier. | 3.1.0-beta.1 |
| **Mode portable** : sa case passe de l'onglet Langue à l'onglet Affichage des options, dans une section « Settings storage ». | 3.1.0-beta.1 |
| **Fenêtre À propos** : le site web du portage (morfredus.fr/ant-renamer-qt) est affiché à côté de celui du programme d'origine, qui est conservé et présenté comme tel. | 3.1.0-beta.1 |
| **Ligne de commande : un dossier donné avec une barre oblique ou inverse finale** (`-afr d:\Data\`) est maintenant ajouté comme sans elle (il n'ajoutait rien avant). | 3.1.0-beta.1 |
| **Recherche de nouvelle version : les versions bêta et release candidates sont maintenant un choix.** Une case dans Options > Affichage (« Me signaler aussi les versions bêta et release candidates »), décochée par défaut : seules les versions finales sont signalées tant qu'elle n'est pas cochée (un utilisateur d'une bêta ou d'une rc est toujours prévenu de la suivante). L'installeur Windows propose le même choix, avec la recherche au démarrage elle-même, parmi ses tâches. | 3.1.0-beta.1 |
| **Nouvelle icône du programme** : fenêtre, exécutable, installeur, paquets Linux et boîte À propos. | 3.1.0-beta.1 |

## 3.0.0

La première version du portage. Tout ce qui suit est nouveau par rapport à Ant Renamer 2.13 (l'original). La colonne
« Depuis » donne la release candidate dans laquelle chaque point est apparu.

### Ajouts

#### Pour renommer

| Nouveauté | Depuis |
|---|---|
| **Jokers dans le remplacement de chaîne** : case « Utiliser les jokers ». `*` = n'importe quel texte, `?` = un caractère (`IMG_*_copie` remplacé par `Photo` : `IMG_001_copie (1).jpg` devient `Photo (1).jpg`). | 3.0.0-rc.9 |
| **Données IPTC et XMP dans l'action EXIF** : mots-clés, titre, légende, auteur, lieu, note, label de couleur... utilisables dans le masque comme les tags EXIF (`%IptcKeywords%`, `%XmpTitle%`, `%XmpRating%`...), lues dans les JPEG (IPTC) et dans tout fichier contenant du XMP (JPEG, PNG, WebP, TIFF, DNG, `.xmp`). L'aide liste tous les tags disponibles. | 3.0.0-rc.9 |
| **Les fichiers associés suivent leur image** : renommer `IMG.CR2` renomme aussi son `.xmp` (`IMG.xmp` ou `IMG.CR2.xmp` : Lightroom, Capture One, digiKam, darktable) et son `.dop` de DxO PhotoLab, et l'annulation les remet. Activé par défaut, Options > Traitement. Le fichier XMP associé est aussi lu par l'action EXIF (mots-clés, note d'un fichier RAW). | 3.0.0-rc.9 |
| **Même numéro pour les paires JPG + RAW** (et XMP) : case optionnelle dans Énumération et EXIF, pour que `IMG_1234.JPG` et `IMG_1234.CR2` reçoivent le même numéro. | 3.0.0-rc.9 |
| **Compteur `%num%` dans l'action EXIF** (départ, chiffres, incrément, retour au départ par dossier), mêmes réglages que l'action Énumération. | 3.0.0-rc.1 |
| **Tags ID3v2.2, 2.3 et 2.4** pour l'action MP3 (l'original ne lisait que l'ID3v1). | 3.0.0-rc.1 |

#### Pour travailler dans la liste

| Nouveauté | Depuis |
|---|---|
| **Historique des renommages** : chaque opération du job lancé par Démarrer est une *passe* ; **Annuler** (F12) remonte passe après passe (l'original n'avait qu'un niveau), et le bouton **Historique** (Maj+F12) liste les passes de la session et revient à une passe choisie, en l'annulant avec toutes les suivantes. Toujours linéaire, les 50 dernières passes sont gardées pour la session. Une option fait ouvrir l'historique par le bouton Annuler. | 3.0.0-rc.16 |
| **Fichiers cachés et système** (`desktop.ini`, `.git`...) d'un dossier ajouté : ignorés par défaut (*Options > Fichiers & Dossiers* pour les inclure) ; un bouton **Fichiers cachés** les affiche ou les masque dans la liste, et tant qu'ils sont masqués aucune opération ne les touche. Un avertissement s'affiche avant un renommage s'ils sont affichés et que la liste en contient. | 3.0.0-rc.16 |
| **Bouton « Seulement modifiés »** : masque les fichiers dont le nom ne change pas dans l'aperçu (idéal pour contrôler les 2 000 noms concernés dans une liste de 50 000). Simple filtre d'affichage : les fichiers masqués restent dans la liste, sont renommés normalement et ne peuvent pas être touchés par « Retirer la sélection » ou les boutons de déplacement. | 3.0.0-rc.9 |
| **Tri naturel** dans la liste des fichiers (`fichier 2` avant `fichier 10`), activé par défaut ; décochable pour retrouver l'ordre alphabétique d'origine. | 3.0.0-rc.7 |

#### Interface

| Nouveauté | Depuis |
|---|---|
| **Recherche de nouvelle version** (désactivée par défaut) : une fois par jour, ou à la demande depuis la fenêtre À propos, le programme demande à GitHub s'il existe une version plus récente et propose d'ouvrir sa page. Rien d'autre n'est envoyé. | 3.0.0-rc.16 |
| **Thème clair / sombre** : un bouton de la barre d'outils change aussitôt, et *Options > Affichage > Thème* peut suivre le système, forcer le clair ou forcer le sombre (le journal reste lisible dans les deux). | 3.0.0-rc.14 |
| **Jeu d'icônes « Modern »** (par défaut) : 30 icônes au trait dessinées par le programme, nettes sur tout écran et toute mise à l'échelle, thèmes clair et sombre, grisées quand elles sont désactivées. Options > Affichage > Set d'icônes le propose avec les trois sets classiques (Scrows, Windows XP, Windows XP Large) ; l'aide compare les quatre. | 3.0.0-rc.12 |
| **Aide réécrite et vérifiée contre le programme** : pages Markdown (UTF-8, une table des matières par langue), chaque option et opération décrite, tableaux des tags et des raccourcis clavier, nouvelles captures du vrai programme en anglais et en français, liens entre pages et sections vérifiés. Le croate et le tamoul affichent le texte anglais pour les pages réécrites. | 3.0.0-rc.12 |
| **Disposition moderne**, en option (Options > Affichage) : barre principale avec onglets indiquant le nombre de fichiers et d'actions, bouton Go bien visible, barre propre à chaque page, colonne du nouveau nom visible par défaut, thème clair ou sombre du système. La disposition classique reste celle par défaut. | 3.0.0-rc.8 |
| **Écran unique** : Fichiers, Actions et Journal visibles en même temps, en bandes ou en colonnes, séparateurs mobiles, tailles mémorisées. Idée d'Antoine Potten. | 3.0.0-rc.8 |
| **Modifier une action du job en place** : double-clic sur l'action pour recharger ses réglages dans l'éditeur, puis « Modifier » (ou « Valider / Annuler la modification »). | 3.0.0-rc.8 |
| **Mode portable** : un fichier `antrenamer-qt.ini` à côté du programme garde tous les réglages dans ce dossier. | 3.0.0-rc.1 |
| **Prêt pour Windows 10/11** : chemins de plus de 260 caractères, UTF-8, écrans haute résolution, thème sombre. | 3.0.0-rc.1 |
| **Menu contextuel de l'Explorateur** « Ajouter à Ant Renamer Qt » sur les fichiers et dossiers, envoyé à la fenêtre déjà ouverte. | 3.0.0-rc.1 |

#### Plateformes et distribution

| Nouveauté | Depuis |
|---|---|
| **Linux** : paquets `.deb` (amd64, arm64) et AppImage x86_64. | 3.0.0-rc.2 |
| **Aide intégrée** dans une fenêtre du programme (plus de navigateur externe), avec la table des matières de l'aide d'origine. | 3.0.0-rc.3 |
| **Windows** : installeur et zip portable. | 3.0.0-rc.1 |
| Nom officiel **Ant Renamer Qt**, vit en parallèle de l'original (exécutable, réglages, menu Explorateur distincts) ; les jobs `.arb` restent lisibles par les deux programmes. | 3.0.0-rc.2 |

### Améliorations

| Amélioration | Depuis |
|---|---|
| **Robustesse** : une expression régulière invalide ne renomme rien, des tags MP3 abîmés (année vide, en-tête corrompu) ne coupent plus les noms et ne font plus planter, les boutons sont désactivés pendant un renommage, `*.*` accepte aussi les fichiers sans extension, un fichier de langue en erreur est signalé au lieu d'être ignoré en silence (l'allemand est maintenant entièrement traduit). | 3.0.0-rc.13 |
| **Noms de fichiers sous Linux** : un nom contenant deux-points ou antislash (`a:b.txt`) était coupé à ce caractère. Sous Linux seul `/` délimite un chemin maintenant ; les fichiers d'un dossier renommé le suivent, `%folder-N%` et les tags `%count%` fonctionnent, et « Détecter un chemin absolu » reconnaît un nom qui commence par `/`. | 3.0.0-rc.12 |
| **Guide du traducteur** (`docs/TRANSLATING_fr.md`) : tout le processus d'un fichier `.lng`, de la copie de `English.lng` à la pull request. | 3.0.0-rc.12 |
| **Guide d'utilisation et recettes mis à jour** : différences Windows / Linux, options de chaque opération, nouveau jeu d'icônes. | 3.0.0-rc.12 |
| Éditeur d'actions : les longs textes des cases à cocher passent à la ligne quand le panneau est étroit (au lieu d'être coupés avec une barre de défilement). | 3.0.0-rc.9 |
| Traductions : un texte présent deux fois dans les fichiers de langue avec deux traductions différentes recevait l'une ou l'autre au hasard ; le choix est maintenant fixe. | 3.0.0-rc.8 |
| Liste des fichiers : le tri par clic sur un en-tête ne marchait plus après le premier clic. | 3.0.0-rc.7 |
| Expressions régulières en PCRE2, aperçu qui lit le vrai fichier pour les actions date / MP3 / EXIF, changements de casse seule faits correctement sur les volumes insensibles à la casse (voir « Différences voulues » dans la présentation). | 3.0.0-rc.1 |
| Aide : chapitre « Disposition moderne » avec captures d'écran ; pages Fichiers et Actions complétées (anglais, français ; croate et tamoul pour les ajouts récents). | 3.0.0-rc.8 et suivantes |

## Comment tenir ce fichier à jour

Ce fichier ne liste que ce qui change à chaque version ; il ne répète pas la présentation du projet.

Chaque changement visible pour l'utilisateur ajoute une ligne sous une section `## À venir`, en tête de la liste (au-dessus de la
dernière version). À la publication d'une version, cette section prend son numéro. Tenir aussi [WHATS_NEW.md](WHATS_NEW.md)
(anglais) en phase.
