# Ant Renamer Qt : guide des fonctions

*Toutes les fonctions d'Ant Renamer Qt 3.5.0, avec le mode d'emploi.*
English version : [USER_GUIDE.md](USER_GUIDE.md). Recettes (cas d'usage pas à pas) : [USER_RECIPES_fr.md](USER_RECIPES_fr.md). Détails complets, page par page, avec captures d'écran : l'aide intégrée (F1). Différences entre Windows et Linux : §13.

## 1. Principe général

Le travail se fait en trois étapes, une page chacune :

1. **Fichiers** : construire la liste des fichiers (et dossiers) à renommer.
2. **Opérations** : choisir une ou plusieurs opérations de renommage (le « job »).
3. **Journal** : lire ce qui s'est passé après avoir cliqué sur **Démarrer**.

L'aperçu en bas de la page Opérations montre en direct le nom actuel et le futur nom du fichier sélectionné. La colonne **Aperçu** de la liste des Fichiers (F5) le montre pour toute la liste.

Le programme ne modifie que les **noms** (ou copie les fichiers sous un nouveau nom) ; il ne touche jamais au contenu des fichiers, et la seule date qu'il change, quand vous le demandez, est la date de modification (*Mettre les dates d'après l'EXIF...*, §3). Il gère les noms Unicode (grec, japonais, cyrillique...), les fichiers et les dossiers.

## 2. Raccourcis clavier

| Touche | Fonction | Touche | Fonction |
|---|---|---|---|
| F1 | Aide | F9 | Démarrer |
| Maj+F1 | À propos | Échap | Arrêter |
| F2 | Ajouter des fichiers | F10 | Options |
| F3 | Ajouter des dossiers | F11 | Avant-plan |
| F4 | Filtrer les fichiers | Ctrl+F | Rechercher dans la liste |
| F5 | Actualiser l'aperçu | F12 | Annuler |
| Maj+F12 | Historique | | |
| F6 / F7 / F8 | Retirer sélectionnés / tous / manquants | Alt+F4 | Quitter |
| Ctrl+1 / 2 / 3 | Page Fichiers / Opérations / Journal | Ctrl+F2 | Ajouter au job |
| Maj+F6 / Maj+F7 | Retirer la sélection / vider le job | Ctrl+O / Ctrl+S | Ouvrir / sauver un job |
| Ctrl+↑ / Ctrl+↓ | Monter / descendre | Ctrl+Maj+↑ / ↓ | Déplacer au début / à la fin |

## 3. Page Fichiers

### Ajouter des fichiers
- **Fichiers** (F2) : sélecteur de fichiers standard (Ctrl et Maj sélectionnent plusieurs fichiers). L'ordre que renvoie le système n'est pas toujours l'ordre affiché : triez la liste ensuite si l'ordre compte.
- **Dossiers** (F3) : affiche les lecteurs et dossiers sous forme d'arbre ; en choisir un ou plusieurs, puis cocher ce qu'il faut ajouter : les fichiers qu'ils contiennent, les dossiers eux-mêmes, les sous-dossiers (tous niveaux). Un champ sous l'arbre accepte le chemin d'un dossier saisi ou collé (ajouté avec la sélection, s'il existe). Les choix sont mémorisés.
- **Glisser-déposer** depuis le gestionnaire de fichiers (Explorateur, Nautilus, Dolphin, Total Commander...) : une fenêtre propose les mêmes options. « Ne plus afficher cette fenêtre » les mémorise (modifiable dans Options > Fichiers & Dossiers) ; maintenir Ctrl ou Maj en déposant réaffiche la fenêtre une fois.
- **Menu de l'Explorateur** « Ajouter à Ant Renamer Qt » (Windows ; à activer dans Options > Fichiers & Dossiers). Plusieurs éléments sélectionnés arrivent ensemble dans la fenêtre déjà ouverte, qui demande quoi ajouter comme pour un dépôt (sauf si « Ne plus afficher cette fenêtre » a été coché). Windows 11 : *Afficher plus d'options* (ou Maj+F10).
- **Fichiers cachés et système** (`desktop.ini`, `.git`...) d'un dossier ajouté : ignorés, sauf si *Inclure les fichiers cachés et système à l'ajout d'un dossier* est coché (Options > Fichiers & Dossiers). Un fichier choisi ou déposé seul est toujours ajouté. Avant un renommage, un avertissement (Oui/Non) s'affiche si la liste contient des fichiers cachés ou système.
- **Ligne de commande** : voir §8.

### Gérer la liste
| Bouton | Effet |
|---|---|
| Retirer sélec. (F6) | retire de la liste les fichiers sélectionnés (pas du disque) |
| Retirer tout (F7) | vide la liste |
| Retirer manquants (F8) | retire les fichiers qui n'existent plus sur le disque |
| Filtrer les fichiers (F4) | garde ou retire les fichiers qui correspondent à un nom, une date, une heure de la journée et une taille |
| Rechercher dans la liste (Ctrl+F) | sélectionne les fichiers dont le nom, le dossier ou la date contient le texte tapé |
| Aperçu (F5) | remplit la colonne Aperçu (pas automatique, pour la performance). Il utilise le job, ou l'opération affichée si le job est vide |
| Seulement modifiés | masque les fichiers dont le nom ne change pas dans l'aperçu (simple filtre d'affichage : ils sont quand même renommés, et un fichier masqué n'est jamais touché par « Retirer sélec. » ni par les boutons de déplacement) ; actualisez l'aperçu d'abord |
| Fichiers cachés | affiche les fichiers cachés et système de la liste ; désactivé par défaut : ils sont masqués et ignorés par toutes les opérations (pas renommés). Un avertissement s'affiche avant un renommage quand il est activé et que la liste en contient |
| Haut / Bas / Début / Fin | change l'ordre de traitement (le glisser-déposer dans la liste fonctionne aussi) |

- **Colonnes** : clic droit sur l'en-tête pour afficher Dossier, Nom de fichier, Chemin complet, Ext., Aperçu, Taille, Date de création, Date de modification. Elles se redimensionnent et se déplacent ; une colonne au moins reste visible.
- **Tri** : clic sur un en-tête (à nouveau pour inverser). Par défaut le tri est naturel : « fichier 2 » avant « fichier 10 » (Options > Fichiers & Dossiers redonne l'ordre alphabétique). **Trier réordonne vraiment la liste, donc fixe l'ordre de traitement**, et donc l'ordre de numérotation d'une énumération. Clic droit > *Non trié* retire l'indicateur de tri.
- Clic droit dans la liste : retirer la sélection / tout, tout sélectionner, ne rien sélectionner, inverser la sélection, actualiser l'aperçu, **Filtrer les fichiers...**, **Rechercher dans la liste...**, **Exporter l'aperçu...**, **Mettre les dates d'après l'EXIF...**.
- **Filtrer les fichiers...** (le bouton entonnoir de la barre d'outils, F4, et le menu du clic droit) garde (ou retire) les fichiers de la liste qui correspondent à un nom, une date, une heure de la journée et une taille, tous les critères cochés ensemble. Le nom est une liste de masques (`*.jpg;IMG_??.png` : `*` et `?`, le nom entier doit correspondre, plusieurs masques séparés par `;`) ou une expression régulière (trouvée n'importe où dans le nom ; `^` et `$` l'accrochent au début et à la fin) ; les majuscules ne comptent pas sauf si « Respecter la casse » est coché, et un dossier est jugé sur son nom aussi. La date est la date de modification, la date de création (que tous les systèmes de fichiers Linux ne gardent pas : un tel fichier ne correspond jamais) ou la date de prise de vue (EXIF, sinon la date de modification). « Du » et « Au » donnent une période ; « Heure de la journée » garde par exemple tout ce qui a été pris entre 14 h et 15 h quel que soit le jour (de 22 h à 2 h marche à cheval sur minuit) ; les limites de taille concernent les fichiers (un dossier est jugé sur ses dates). Les fichiers sont seulement retirés de la liste, rien n'est touché sur le disque. Appuyez de nouveau sur le bouton pour corriger le filtre : les derniers critères sont affichés et les fichiers qu'il avait retirés peuvent être remis d'abord (chacun après le fichier qui le précédait) ; tant qu'un filtre masque des fichiers, le nombre en bas passe en orange et le bouton reste enfoncé ; « Effacer le filtre » les rend tous.
- **Rechercher dans la liste...** (Ctrl+F, et le menu du clic droit) ouvre une petite fenêtre qui reste ouverte pendant que vous travaillez : tapez un texte, et *Suivant* / *Précédent* sélectionnent, un par un, les fichiers dont le nom, le dossier, la date de modification ou la date de création le contient (dates sous la forme `2024-05-01` ou `14:30`, ou comme le système les affiche ; les majuscules ne comptent pas ; la liste reboucle). *Tout sélectionner* sélectionne toutes les correspondances, pour les retirer ou les déplacer ensemble.
- **Ajouter des dossiers** et la fenêtre du glisser-déposer ont une ligne *Seulement les fichiers nommés* : seuls les fichiers dont le nom correspond (des masques, ou une expression régulière avec sa case cochée) sont ajoutés. Les dossiers ne sont pas concernés, et la ligne n'est pas retenue pour l'ajout suivant.
- **Exporter l'aperçu...** écrit les fichiers affichés (les filtres « Seulement modifiés » et « Fichiers cachés » s'appliquent) dans un fichier CSV (colonnes Dossier, Nom, Nouveau nom ; point-virgule, chaque champ entre guillemets, UTF-8 avec BOM pour qu'Excel et LibreOffice lisent les accents) ou dans un fichier texte avec les seuls nouveaux noms, un par ligne. Un fichier sans aperçu garde son nom actuel : actualisez d'abord l'aperçu. Utile pour relire un gros lot ou en garder une trace.
- **Mettre les dates d'après l'EXIF...** (menu du clic droit seulement : ni bouton ni raccourci) donne aux fichiers, comme date de modification, la date de prise de vue écrite dans leurs données EXIF (ou dans le fichier XMP associé). Cas typique : des photos qui ont été copiées et dont la date a été écrasée. Ce n'est jamais automatique : un tableau montre l'ancienne et la nouvelle date de chaque fichier et rien ne change avant que vous appuyiez sur **Mettre les dates**. Seule la date de modification gardée par le système de fichiers change : le contenu du fichier, ses données EXIF et ses étiquettes ne sont pas touchés, et aucune date n'est saisie à la main ni inventée (un fichier sans date de prise de vue EXIF, un dossier et un fichier caché sont laissés tels quels, et le journal dit pourquoi). Les fichiers associés (`.xmp`, `.dop`, le RAW d'un JPEG...) suivent leur photo comme dans un renommage : ils reçoivent la même date. Le journal garde l'ancienne et la nouvelle date, et l'historique (Annuler) remet l'ancienne. **La date de modification n'est pas une preuve d'authenticité** : pour des originaux qui doivent rester des preuves, travaillez sur des copies (option *Copier au lieu de renommer*). En ligne de commande, `--set-dates-from-exif` remplace le renommage (voir le tableau des paramètres).
- Double-clic sur un fichier : l'ouvre avec son programme associé, si « Exécuter le fichier lors d'un double clic » est coché (Options > Fichiers & Dossiers).
- Des dossiers peuvent aussi être dans la liste : ils sont renommés comme les fichiers (dans l'ordre de la liste) ; les fichiers de la liste qui se trouvent dans un dossier renommé le suivent.

### Fichiers associés d'une photo
Quand une photo est renommée, ses fichiers associés sont renommés avec elle, sans rien faire de plus :
- **Reconnus** : `.xmp` (Lightroom, Capture One : `IMG.xmp` ; digiKam, darktable : `IMG.CR2.xmp`) `.dop` de DxO PhotoLab (`IMG.dop`, `IMG.CR2.dop`), `.pp3` de RawTherapee, `.cos` de Capture One, `.acr` de Camera Raw, `.on1` d'ON1, `.thm` des appareils et `.aae` d'Apple, extensions en majuscules comprises.
- **Fichiers RAW** : renommer un JPEG renomme aussi le fichier RAW de même nom (`IMG.jpg` et `IMG.ORF`, `.CR2`, `.CR3`, `.NEF`, `.ARW`, `.RAF`, `.DNG`, `.RW2`, `.PEF`, `.SRW`... 27 formats), avec ses propres fichiers associés. Renommer un RAW emporte ses fichiers associés mais pas le JPEG : mettez le JPEG dans la liste pour renommer le couple.
- **Méthode** : dans Options > Traitement, cocher « Renommer aussi les fichiers associés (.xmp, .dop) d'une image renommée » (activé par défaut). Puis renommer la photo comme d'habitude (par exemple `IMG_0001.CR2` → `Paris 001.CR2`) : `IMG_0001.xmp` ou `IMG_0001.CR2.xmp` devient `Paris 001.xmp` ou `Paris 001.CR2.xmp`.
- **Annuler** (F12) : les fichiers associés retrouvent leur ancien nom avec la photo.
- **Journal** : la ligne de la photo mentionne le fichier associé renommé.
- **Cas particuliers** : si un fichier portant le nouveau nom existe déjà, le fichier associé n'est pas touché et le journal le dit (la photo est renommée quand même) ; un fichier associé qui est aussi dans la liste suit sans être renommé deux fois ; sans effet en mode « Copier plutôt que renommer » et pour les dossiers.
- Le fichier `.xmp` voisin est aussi lu par l'opération EXIF / IPTC / XMP (§7).

## 4. Page Opérations : les 15 opérations

Choisir l'opération dans la liste, régler ses paramètres (la zone *Notes* sous les paramètres rappelle les tags disponibles ; les noms d'autres opérations dans les notes sont des liens, et « voir Aide » ouvre l'aide), puis **Ajouter au job** (Ctrl+F2). Plusieurs opérations peuvent être empilées : elles s'appliquent dans l'ordre, chacune sur le nom déjà modifié par les précédentes (sauf les opérations de métadonnées, qui lisent le vrai fichier). Si le job est vide, **Démarrer** et l'aperçu utilisent l'opération actuellement affichée, une fois.

**Préréglages.** Sous les réglages de chaque opération (sauf le remplacement de chaînes multiples, qui a ses propres *Sets prédéfinis*), le champ *Préréglages* nomme les réglages en cours : tapez un nom (« Photos : date + compteur »), cliquez *Sauver* ; choisissez un nom dans la liste pour retrouver les réglages (la première ligne, vide, lâche le préréglage choisi), *Supprimer* l'enlève. Un préréglage appartient à une opération et garde tous ses réglages. Le programme en apporte quelques-uns tout faits, tirés des [recettes](USER_RECIPES_fr.md) (espaces en soulignés, numérotation, date devant, noms EXIF, expressions régulières pour les nettoyages courants...) : ils sont dans la même liste, marqués d'une étoile, et un préréglage à vous du même nom les remplace. Ils sont conservés avec les réglages du programme.

**Dossiers et extensions.** Par défaut un nom de dossier est traité comme un nom de fichier sans extension : les opérations qui travaillent sur l'extension ne font rien sur un dossier, et `%ext%` est vide. Options > Traitement (« Le dernier "." d'un nom de dossier délimite l'extension ») change cela.

| # | Opération | Usage | Mode d'emploi |
|---|---|---|---|
| 1 | **Changer l'extension** | Remplacer ou ajouter une extension | Saisir la nouvelle extension (sans le point). Champ vide = supprime l'extension. Option : l'ajouter après l'existante au lieu de la remplacer. |
| 2 | **Remplacement de chaîne** | Remplacer un texte par un autre | Champs « Rechercher » / « Remplacer par ». Vide = supprime le texte. Options : remplacer toutes les occurrences (cochée par défaut, sinon seulement la première), *Respecter la casse (A ≠ a)* (cochée par défaut), inclure l'extension dans la recherche, appliquer à l'extension plutôt qu'au nom, **jokers** (voir plus bas), et **où remplacer** : seulement au début (par défaut), seulement à la fin ou n'importe où dans le nom (cela fonctionne aussi avec les jokers). |
| 3 | **Remplacement de chaînes multiples** | Plusieurs remplacements d'un coup (accents, etc.) | Grille à 2 colonnes (cherché / remplacé), appliquée ligne après ligne. Ctrl++ ajoute une ligne, Ctrl+- supprime la ligne courante. Options : inclure l'extension, *Respecter la casse (A ≠ a)*, *Réparer les noms écrits en UTF-8 mais lus en ISO-8859-1* (`CafÃ©` devient `Café`, appliqué avant la grille ; un nom qui n'est pas victime de cette erreur reste intact). Une grille peut être nommée et sauvée (liste « Sets prédéfinis » + *Sauver* ; *Supprimer* enlève un set, *Effacer* vide la grille). Copier/Exporter et Coller/Importer échangent la grille avec Excel ou un éditeur de texte (tabulation entre les colonnes). Un set « Remove west-european accents » est fourni. |
| 4 | **Insertion de chaîne** | Insérer un texte à une position | Texte, position (0 = avant le premier caractère ou après le dernier), depuis le début ou depuis la fin. Option : appliquer à l'extension au lieu du nom. Tags `%name%`, `%ext%`, `%folderN%`, `%%`. |
| 5 | **Déplacement d'une chaîne** | Déplacer N caractères | Nombre de caractères, position « de » et position « vers » (la seconde compte après le retrait des caractères), chacune depuis le début ou la fin. Ex. `abcdef`, 1 caractère de 2 vers 4 → `abdecf`. |
| 6 | **Suppression de caractères** | Effacer N caractères | Trois modes : à partir d'une position (depuis le début ou la fin), après une chaîne donnée, ou avant une chaîne donnée. Rien n'est supprimé si la chaîne n'est pas trouvée. Option : appliquer à l'extension. |
| 7 | **Énumération** | Numéroter les fichiers | Masque contenant `%num%` (ex. `Fichier %num%%ext%` ; tags `%name%`, `%ext%`, `%folderN%`). Réglages : *Démarrer à*, *Nombre de chiffres* (zéros devant), *Incrémenter de* (départ et incrément peuvent être négatifs), *Numéro en* chiffres ou en lettres (`A`...`Z`, `AA`, `AB`... ; 1 = `A`, 27 = `AA` ; le nombre de chiffres ne s'applique pas). Options : *Retour à la valeur de démarrage* à chaque nouveau dossier (liste triée par dossier), *Même numéro pour les fichiers de même nom* (IMG_1234.JPG + IMG_1234.CR2 : ils doivent se suivre, triez par nom). |
| 8 | **Infos des tags mp3** | Nommer d'après les tags ID3 (v1, v1.1, v2.2, v2.3, v2.4) | Masque avec `%author%`, `%title%`, `%album%`, `%year%`, `%genre%`, `%comm%`, `%track%`, `%name%`, `%ext%`, `%folderN%`. Ex. `%author% - %title%%ext%`. Les valeurs v2 l'emportent, la v1 comble les trous. Les caractères interdits dans un nom de fichier sont toujours remplacés dans les valeurs (`"` → `'`, `?` → `.`, `\ / : * < > \|` → `-`). Option : numéro de piste sur deux chiffres. `$if` disponible (§6). Un fichier sans tag ID3 n'est pas renommé (ligne bleue dans le journal). |
| 9 | **Date et heure** | Nommer d'après la date du fichier | Masque en lettres : `yyyy` `yy`, `mm` `mmm` `mmmm` (mois), `dd` `ddd` `dddd`, `hh` `nn` (minutes) `ss`, `zzz` (millisecondes), `am/pm` `a/p` `ampm` (horloge de 12 h), `f` (nom d'origine), `e` (extension). Tout texte fixe va entre guillemets. Ex. `yyyy'-'mm'-'dd hh'-'nn'-'sse`. Les noms des jours et des mois sont dans la langue du système. Choix de la date de création ou de modification (la date de création manque sur beaucoup de systèmes de fichiers Linux : la date de modification est alors utilisée). **Décalage** en secondes. Les fichiers qui reçoivent le même nom (rafales) sont numérotés `_01`, `_02`... automatiquement, dans l'ordre de prise de vue. Les tags `c`, `ddddd` et `dddddd` du programme d'origine n'existent pas. |
| 10 | **Noms aléatoires** | Générer un nom avec une partie aléatoire | Masque avec `%random%` (+ `%name%`, `%ext%`, `%folderN%`). Type : nombre aléatoire (8 chiffres), « Compteur Windows » (un compteur de millisecondes, donc séquentiel) ou GUID (`{...}`, unique), ou **caractères tirés dans un jeu** : chiffres, minuscules, majuscules, vos propres caractères, avec ou sans les caractères qui se ressemblent (`0 O o 1 l I`), une longueur (1 à 64), un texte avant et après. Dans un lot, un nom aléatoire n'est jamais donné deux fois, quel que soit le dossier (si le jeu est trop petit, le nom s'allonge). |
| 11 | **Changement de casse** | Majuscules / minuscules | Quatre choix : majuscule à la première lettre suivant des caractères donnés (espace, tiret, point... à saisir ; le reste passe en minuscules), majuscule à la première lettre du nom, tout en majuscules, tout en minuscules. Garder « utiliser les options régionales » pour convertir les accents (é → É). Options : appliquer aussi à l'extension, ou seulement à l'extension (par défaut l'extension est laissée telle quelle). Sous Linux « a.txt » et « A.txt » sont deux noms différents. |
| 12 | **Noms à partir d'une liste** | Appliquer une liste de noms | Une ligne par fichier, dans l'ordre de la liste (saisie, ou chargée/sauvée avec *Ouvrir...* / *Sauver...* ; *Vider* l'efface). Options : ajouter l'extension d'origine ; utiliser la liste comme extensions. Un fichier sans ligne correspondante, ou avec une ligne vide, n'est pas renommé. |
| 13 | **Expressions rationnelles** | Découpage / réarrangement avancé | *Expression* (PCRE2, insensible à la casse par défaut ; `(?-i)` la rend sensible) et *Nouveau nom* avec `$1`, `$2`..., `$&` (tout ce qui a été trouvé), `${10}`, `\$` pour un dollar littéral. Elle s'applique au nom entier, extension comprise, et à chaque correspondance. Ex. `(.*) - (.*)\.mp3` → `$2 - $1.mp3` échange artiste et titre. Une expression invalide affiche `<RegExp Error>` dans l'aperçu et ne renomme rien ; une expression vide ne change rien. |
| 14 | **EXIF / IPTC / XMP** | Nommer les photos d'après leurs métadonnées | Masque avec les tags du §7, plus `%num%` (mêmes réglages que l'Énumération) et `$if`. Le **Décalage** en secondes décale les tags de date. Un fichier sans aucune métadonnée n'est pas renommé (« No EXIF info found »). |
| 15 | **EPUB** | Nommer les livres numériques d'après leurs métadonnées | Masque avec `%author%` (plusieurs auteurs reliés par ` & `), `%title%`, `%year%`, `%publisher%`, `%lang%`, `%isbn%`, `%series%`, `%seriesnum%`, `%name%`, `%ext%`, `%folderN%`. Par ex. `%author% - %title%%ext%`. Option : numéro de série sur deux chiffres. `$if` disponible (§6). Un fichier qui n'est pas un EPUB valide n'est pas renommé (ligne bleue dans le journal). Séparé de l'EXIF volontairement. |

#### Jokers dans le remplacement de chaîne
- **Activation** : cocher « Utiliser les jokers (* = n'importe quel texte, ? = n'importe quel caractère) », décoché par défaut. Cela ne concerne que l'opération *Remplacement de chaîne*.
- **Dans le champ « Rechercher »** : `*` représente n'importe quel texte (même vide), `?` exactement un caractère. Tous les autres caractères sont cherchés tels quels (`.`, `(`, `[`... n'ont aucun sens spécial).
- **Le champ « Remplacer par » reste littéral** : `*` et `?` sont écrits tels quels.
- **Le texte trouvé est le plus court possible** : `a*b` dans `a1b2b` trouve `a1b`, pas `a1b2b`. Avec « toutes les occurrences », la recherche continue ensuite dans le reste du nom.
- **Exemple** : chercher `IMG_*_copie`, remplacer par `Photo` : `IMG_001_copie (1).jpg` devient `Photo (1).jpg`.
- Le choix est enregistré dans les fichiers de job (`.arb`) ; un ancien job se charge avec les jokers désactivés. Les autres opérations n'ont pas de jokers : placez avant elles un *Remplacement de chaîne* avec jokers dans le même job. Pour des motifs plus complexes, utilisez l'opération *Expressions rationnelles*.
- À ne pas confondre avec les jokers `*` et `?` de la **ligne de commande** (§8), qui sélectionnent les fichiers à ajouter.

### Gérer le job
Le panneau **Contenu du job** liste les opérations planifiées (case à cocher pour l'afficher/masquer).
- **Ajouter au job** (Ctrl+F2), **Retirer la sélection** (Maj+F6), **Vider** (Maj+F7).
- **Ouvrir** (Ctrl+O) / **Sauver** (Ctrl+S) : fichiers `.arb` (XML), compatibles avec Ant Renamer 2 dans les deux sens. La flèche à côté de *Ouvrir* liste les 9 derniers fichiers de job utilisés.
- Réordonner par glisser-déposer ou avec les 4 boutons de déplacement.
- Dans la disposition classique, une opération ajoutée ne peut pas être modifiée (la retirer et la refaire). Dans la disposition moderne : double-clic pour la recharger dans l'éditeur, puis *Valider la modification* (ou le bouton *Modifier*).

## 5. Démarrer, arrêter, annuler

- **Démarrer** (F9) : renomme dans un fil séparé ; la fenêtre reste utilisable, mais ce qui modifierait la liste, le job ou les options est désactivé jusqu'à la fin.
- **Arrêter** (Échap) : interrompt le traitement ; les fichiers déjà traités restent renommés.
- **Annuler** (F12) : restaure les anciens noms de la **dernière passe**, fichiers associés compris. Chaque opération du job lancé par Démarrer est une passe (un job de trois opérations laisse trois passes) : vous pouvez donc annuler encore et encore, toujours à partir de la dernière.
- **Historique** (Maj+F12, horloge) : liste les passes, la plus récente en premier, regroupées par **session** (une session = un lancement du programme : le titre donne sa date et son heure), avec la date et l'heure, le nombre de déplacements et l'opération de chaque passe. *Annuler jusqu'à cette passe* annule la passe choisie et toutes celles faites après **dans la même session** ; une passe au milieu d'une session ne peut pas être annulée seule. Les autres sessions ne sont pas touchées : vous pouvez annuler la session d'hier en gardant celle d'aujourd'hui. Si la session d'aujourd'hui a renommé encore les mêmes fichiers, l'annulation de l'ancienne s'arrête (fichier introuvable ou modifié). Si un fichier a été déplacé, supprimé ou modifié en dehors du programme (taille ou date différentes de celles de juste après le renommage), l'annulation s'arrête là et la passe reste dans la liste ; *Effacer l'historique* oublie toutes les passes si l'une d'elles bloque les autres. Les 50 dernières passes sont gardées, **même après la fermeture du programme** : vous pouvez annuler le lendemain. L'historique est enregistré à côté du fichier de réglages (le dossier du programme en mode portable, le profil de l'utilisateur sinon : `antrenamer-qt-history.json`). Dans *Options > Fichiers & Dossiers*, le bouton Annuler peut ouvrir l'historique au lieu d'annuler la dernière passe.
- **Avant-plan** (F11) : garde la fenêtre au-dessus des autres.
- **Clair / sombre** (cercle à moitié plein) : change aussitôt de thème ; *Options > Affichage > Thème* propose aussi « Suivre le système » (par défaut).
- **Copier plutôt que renommer** (Options > Traitement) : les originaux restent, les copies portent les nouveaux noms ; l'annulation supprime une copie si elle n'a pas été modifiée depuis (sinon elle est gardée et le journal le dit).
- **Dossiers synchronisés** (pCloud, Dropbox, Nextcloud, OneDrive, Syncthing, disque réseau...) : mettez la synchronisation en pause avant un renommage, ou travaillez sur une copie du dossier (ou avec *Copier plutôt que renommer*). Une synchronisation qui tourne en même temps peut entrer en conflit avec le renommage (doublons, copies « en conflit », un fichier vu comme supprimé puis recréé). Le programme ne peut pas le détecter ; le journal et l'annulation (F12) sont votre filet de sécurité.

## 6. Masques de formatage (opérations 4, 7, 8, 10, 14, 15)

| Syntaxe | Signification |
|---|---|
| `%name%` / `%ext%` | nom sans extension / extension avec le point (vide pour un dossier) |
| `%folderN%` | N-ième dossier parent (`%folder1%` = le plus proche). Négatif : depuis la racine (`%folder-1%` = le lecteur sous Windows, le premier dossier sous Linux). |
| `%count%`, `%countr%`, `%countfiles%`, `%countfilesr%`, `%countfolders%`, `%countfoldersr%` | **pour les dossiers de la liste** : nombre d'éléments contenus (`r` = récursif, `files` / `folders` = seulement ceux-là). Sur un fichier le résultat est 0. |
| `%size%` | taille du fichier en octets (vide pour un dossier) |
| `%crc32%`, `%md5%`, `%sha1%` | somme de contrôle du contenu du fichier, en hexadécimal minuscule (vide pour un dossier). Le fichier n'est lu que si la balise est utilisée : sur de gros fichiers, l'aperçu est plus long. |
| `%num%` | le compteur (Énumération, EXIF) |
| `%%` | un `%` littéral |
| `$if(cond,alors,sinon)` | (MP3, EXIF) si `cond` n'est pas vide : `alors`, sinon `sinon`. Mettre entre guillemets les valeurs contenant une virgule ou une parenthèse (un guillemet lui-même : `""`) ; les tags ne sont pas développés entre guillemets. `$$` = un `$` littéral. |

Un tag inconnu (faute de frappe) reste tel quel dans le nom, « % » compris : on le remarque dans l'aperçu. Les noms de tags ne tiennent pas compte de la casse.

Exemple `$if` (MP3) : `%author%$if(%title%, - %title%,)%ext%` n'ajoute « - titre » que si le titre existe.
Un délimiteur de dossier dans le résultat déplace le fichier dans ce dossier (l'option *Forcer les dossiers* le crée) : `\` sous Windows, **`/` sous Linux** (il fonctionne aussi sous Windows). `%name%/` met chaque fichier dans un dossier portant son nom ; `../%folder1% ` remonte d'un niveau.

## 7. Tags EXIF, IPTC, XMP (opération 14)

- **EXIF** (fichiers JPEG et TIFF/RAW) : `DateTimeOriginal`, `DateTimeDigitized`, `DateTime`, `Make`, `Model`, `BodySerialNumber`, `LensMake`, `LensModel`, `ExposureTime`, `FNumber`, `ISOSpeedRatings`, `FocalLength`, `FocalLengthIn35mmFilm`, `ExposureBiasValue`, `ShutterSpeedValue`, `ApertureValue`, `ExposureProgram`, `ExposureMode`, `MeteringMode`, `Flash`, `WhiteBalance`, `SceneCaptureType`, `Orientation`, `ExifImageWidth`, `ExifImageLength`, `XResolution`, `YResolution`, `ResolutionUnit`, `ColorSpace`, `Software`, `Artist`, `Copyright`, `ImageDescription`, `UserComment`, `ExifVersion`, `MakerNote`.
- **IPTC** (JPEG) : `IptcKeywords`, `IptcCaption`, `IptcHeadline`, `IptcObjectName`, `IptcByline`, `IptcBylineTitle`, `IptcCopyright`, `IptcCredit`, `IptcSource`, `IptcCity`, `IptcSublocation`, `IptcState`, `IptcCountry`, `IptcCountryCode`, `IptcDateCreated`, `IptcTimeCreated`, `IptcCategory`, `IptcSupplementalCategories`, `IptcSpecialInstructions`, `IptcUrgency`, `IptcWriter`, `IptcTransmissionReference`.
- **XMP** (JPEG, PNG, WebP, TIFF, DNG, fichiers `.xmp`) : `XmpTitle`, `XmpDescription`, `XmpKeywords`, `XmpHierarchicalKeywords`, `XmpCreator`, `XmpRights`, `XmpRating`, `XmpLabel`, `XmpCreateDate`, `XmpModifyDate`, `XmpDateCreated`, `XmpCreatorTool`, `XmpHeadline`, `XmpCredit`, `XmpSource`, `XmpCity`, `XmpState`, `XmpCountry`, `XmpCountryCode`, `XmpLocation`, `XmpCategory`, `XmpInstructions`, `XmpAuthorsPosition`, `XmpCaptionWriter`, `XmpTransmissionReference`, `XmpLens`.

Bon à savoir : un tag absent donne un texte vide ; les valeurs multiples sont jointes par « , » ; les dates (`yyyy:MM:dd HH:mm:ss`) deviennent `yyyy-MM-dd HH-mm-ss` ; seuls les 512 premiers Ko du fichier sont lus ; le `.xmp` voisin (IMG.xmp, IMG.CR2.xmp) l'emporte sur le XMP intégré. Pour prendre le premier tag disponible : `$if(%XmpTitle%,%XmpTitle%,%IptcObjectName%)%ext%`.

## 8. Ligne de commande

| Paramètre | Effet |
|---|---|
| `-b fichier.arb` | charge un job |
| `-g` | démarre le traitement une fois fichiers et job chargés |
| `-x` | quitte à la fin du traitement |
| `-q` | mode silencieux pour les scripts : ni fenêtre ni boîte de dialogue, comme `-g -x`. Code de sortie : 0 tout est fait, 1 au moins un fichier a échoué, 2 rien n'a été fait (aucun fichier, aucun batch, fichier batch illisible, fichiers cachés dans la liste), 4 une option de la ligne n'est pas comprise (rien n'a été renommé). Sans `-q`, un lancement avec `-g` ou `-x` alors qu'une autre fenêtre est ouverte rend 3 (une seule fenêtre à la fois) |
| `--dry-run` | aperçu silencieux pour les scripts : ni fenêtre ni boîte de dialogue, rien n'est renommé. Écrit `ancien chemin -> nouveau nom` (UTF-8) sur la sortie standard pour chaque fichier qui changerait. Sur la sortie d'erreur : une ligne `Refused: chemin: raison` pour chaque fichier que le vrai traitement ne renommerait pas (nom déjà pris sur le disque ou donné deux fois dans la liste, nouveau nom vide, fichier disparu, action qui laisse le fichier de côté), `Skipped:` pour un fichier caché, puis les totaux. Sous Windows le programme n'a pas de console à lui : redirigez la sortie (`> plan.txt`) ou envoyez-la dans un tube (`\| more`) pour la lire. Code de sortie comme le vrai `-q` : 0 tout serait fait, 1 un fichier échouerait (nom déjà pris, donné deux fois, vide ou fichier disparu ; une action qui laisse un fichier de côté n'est pas un échec), 2 rien à faire (aucun fichier, aucun batch, fichiers cachés dans la liste), 4 une option n'est pas comprise (aussi `--set-dates-from-exif`). Les textes sont en anglais quelle que soit la langue du programme |
| `--set-dates-from-exif` | au lieu de renommer, donne aux fichiers leur date de prise de vue EXIF comme date de modification. Avec `-g` ou `-q` elle s'exécute tout de suite (l'option vaut consentement), seule elle ouvre la fenêtre avec le tableau des dates et demande d'abord |
| `-af` / `-aF` / `-afr` | ajoute les fichiers / dossiers / contenu récursif des dossiers qui suivent (jokers `*` `?` acceptés) |
| `--filter-name MASQUES`, `--filter-regex EXPR` | une fois tous les chemins ajoutés, ne garde que les fichiers dont le nom correspond (masques séparés par `;`, ou une expression régulière trouvée n'importe où dans le nom). `--filter-case` respecte la casse |
| `--filter-date modified\|created\|shot`, `--filter-from DATE`, `--filter-to DATE` | la date à regarder (modification par défaut ; shot = EXIF, sinon modification) et une période, `aaaa-MM-jj` ou `aaaa-MM-jjTHH:mm[:ss]` (`--filter-to` avec une date seule garde ce jour entier) |
| `--filter-time-from HH:mm[:ss]`, `--filter-time-to HH:mm[:ss]` | une heure de la journée, quel que soit le jour (de après à marche à cheval sur minuit) |
| `--filter-min-size N`, `--filter-max-size N` | limites de taille en octets, ou avec `K`, `M`, `G` (1K = 1024 octets) |
| `--filter-remove` | retire les fichiers qui correspondent aux critères `--filter-*` et garde les autres (tous les critères donnés doivent être vrais) |
| `--log-keep ok,error,unchanged` | ce que le fichier journal (Options > Événements, *Stocker le journal*) garde pour cette exécution ; tout par défaut |
| `--shell chemin` | ajoute le chemin à la fenêtre déjà ouverte (utilisé par le menu de l'Explorateur) |
| `--install-shell` / `--remove-shell` | ajoute / retire l'entrée du menu de l'Explorateur (Windows), puis quitte |

Une seule fenêtre peut être ouverte à la fois : un deuxième lancement affiche un message et quitte, sauf s'il ne reçoit que des chemins (un fichier déposé sur le programme ou son raccourci, « Ouvrir avec »), qui sont alors ajoutés à la fenêtre ouverte, comme avec `--shell`.

Exemples : `antrenamer-qt.exe -b d:\test.arb -af c:\data\*.* --filter-name "*.jpg;*.png" --filter-from 2024-05-01 -g -x` (Windows : seulement les images datées à partir du 1er mai 2024), `antrenamer-qt.exe -b d:\test.arb -af c:\data\*.* -g -x` (Windows), `antrenamer-qt -b ~/test.arb -af "/data/*" -g -x` (Linux, mettre les jokers entre guillemets pour que le shell ne les développe pas).
Sans `-a`, comportement de la 2.07 : un nom finissant par `.arb` est un job, un dossier est ajouté récursivement.

## 9. Page Journal

Chaque fichier traité donne une ligne : **verte** (renommé, ancien → nouveau nom ; le chemin complet quand le dossier change ; fichiers associés mentionnés), **bleue** (non renommé : nom identique, tag absent, ligne vide ou fin de liste, fichier manquant), **rouge** (erreur : nom déjà pris, caractère invalide, fichier verrouillé).
Boutons : **Filtrer** (Succès / Erreurs / Non renommés), **Vider**, **Sauver** (fichier texte), **Copier** (presse-papiers) ; clic droit dans le journal : Vider, Copier.
L'option *Stocker le journal* (Options > Événements) l'enregistre automatiquement après chaque exécution en UTF-8, avec une option pour ajouter à un fichier existant (en ligne de commande, `--log-keep` choisit les lignes gardées : réussites, erreurs, fichiers inchangés). Avec un nom de fichier `.csv` (le choix par défaut de la fenêtre de fichier), c'est un CSV qu'Excel ou LibreOffice ouvrent avec les accents corrects, une ligne par fichier et quatre colonnes : Folder, Original name, New name, Reason (raison du non-renommage), prêtes à filtrer ; avec `.log` ou `.txt`, ce sont deux colonnes séparées par une tabulation (`v` succès, `x` erreur). Le bouton *Sauver* de la page Journal propose les mêmes deux formats.

## 10. Options (F10)

Les changements s'appliquent en cliquant sur OK ; la langue et la disposition moderne aussi, sans redémarrer (la fenêtre est reconstruite, vos fichiers et votre job restent).

| Page | Réglages |
|---|---|
| **Affichage** | mise à jour en temps réel, redimensionnement automatique des colonnes, icônes selon l'extension, disposition moderne et son arrangement des pages (Onglets, Écran unique en bandes, Écran unique en colonnes), police et taille forcées, taille de l'historique des listes déroulantes (1 à 200), **thème** (système, clair, sombre), **rechercher une nouvelle version au démarrage** (désactivé par défaut : une fois par jour il interroge GitHub pour la liste des versions, rien d'autre n'est envoyé ; aussi le bouton « Rechercher une mise à jour » de la fenêtre À propos), **me signaler aussi les versions bêta et release candidates** (désactivé par défaut : seules les versions finales sont signalées), complétion automatique, **set d'icônes** (§12), **mode portable** (réglages gardés dans le dossier du programme) |
| **Fichiers & Dossiers** | ne pas demander lors d'un glisser-déposer et options à utiliser, tri naturel, ouvrir le fichier au double-clic, inclure les fichiers cachés et système des dossiers ajoutés, ce que fait le bouton Annuler (annuler la dernière passe, ou ouvrir l'historique), entrée du menu de l'Explorateur (Windows) |
| **Traitement** | copier plutôt que renommer, générer un journal, heure d'été selon la date du fichier, renommer aussi les fichiers associés (`.xmp`, `.dop`, `.pp3`... et les fichiers RAW d'un JPEG renommé ; ils retrouvent leur ancien nom à l'annulation), forcer les dossiers (les crée), détecter `x:\` et `\\` (Linux : `/`) comme chemins absolus, dernier point d'un nom de dossier = extension |
| **Événements** | au début d'une exécution : basculer vers une page, vider le journal ; à la fin : basculer vers une page, vider la liste de fichiers, vider le job, stocker le journal dans un fichier (avec « ajouter ») |
| **Langue** | langue de l'interface (27 fichiers `.lng` ; traducteur et version affichés) |

Les réglages sont stockés dans votre profil (`%APPDATA%\AntRenamerQt` sous Windows, `~/.local/share/AntRenamerQt` sous Linux). Mode portable : un fichier `antrenamer-qt.ini` à côté du programme garde tous les réglages dans ce dossier (la case d'Options > Affichage le crée ou le supprime ; un fichier vide suffit).

## 11. Disposition moderne

Même moteur, autre présentation, choisie dans Options > Affichage. C'est celle d'une **nouvelle installation** depuis la 3.1 (écran unique, en bandes : pas encore de fichier de réglages, ou un fichier vide) ; si vous avez déjà des réglages, votre disposition est conservée, et vous pouvez passer à la moderne dans les options. Décochez *Disposition moderne de l'interface* pour revenir à la classique à tout moment. Compteurs « Fichiers (100) », « Opérations (2) » sur les boutons de pages ; une fine barre d'outils par page ; en écran unique, Ctrl+1/2/3 affiche ou masque un volet ; les séparateurs se déplacent et sont mémorisés ; la disposition en colonnes retombe en bandes sous ~900 pixels de large ; les opérations du job se modifient par double-clic.

## 12. Icônes, aide et langues

- **Set d'icônes** (Options > Affichage) : quatre sets, **Modern** (par défaut depuis la 3.0 : icônes au trait dessinées par le programme, nettes sur tout écran, thèmes clair et sombre), Scrows, Windows XP et Windows XP Large. L'aide montre les quatre sets côte à côte (page des Options). Le choix s'applique tout de suite.
- **Aide** (F1) : 18 pages avec captures d'écran, en anglais et en français (toutes les autres langues voient l'anglais).
- **Langues de l'interface** : 28 fichiers de langue (l'anglais et 27 traductions). Pour en ajouter ou en corriger une, voir [TRANSLATING_fr.md](TRANSLATING_fr.md).

## 13. Windows et Linux

| Sujet | Windows | Linux |
|---|---|---|
| Délimiteur de dossier dans un nouveau nom | `\` (et `/`) | `/` seulement ; `\` et `:` sont des caractères ordinaires d'un nom |
| Option de chemin absolu | `x:\...` ou `\\serveur\...` | un nom commençant par `/` |
| Renommage de la seule casse (`a.txt` → `A.txt`) | fonctionne (les noms ne tiennent pas compte de la casse) | les deux noms sont des fichiers différents |
| Date de création | conservée par le système de fichiers | souvent absente : la date de modification est utilisée |
| Menu contextuel de l'Explorateur | oui (Windows 11 : *Afficher plus d'options*) | non (utiliser le glisser-déposer ou la ligne de commande) |
| Réglages | `%APPDATA%\AntRenamerQt` | `~/.local/share/AntRenamerQt` |
| Nom du programme | `antrenamer-qt.exe` | `antrenamer-qt` |
| Paquets | installeur et zip portable | `.deb` (amd64, arm64), AppImage, Flatpak (Flathub) |

## 14. Limites connues

- EXIF : 36 tags seulement, MakerNote non décodée ; IPTC lu seulement dans les JPEG.
- Tags audio : ID3 seulement (MP3) ; FLAC, OGG, M4A ne sont pas lus.
- Annuler : passe après passe (les 50 dernières, gardées à la fermeture du programme), dans une session uniquement à partir de sa dernière passe ; les copies faites avec « Copier au lieu de renommer » sont supprimées par l'annulation si elles n'ont pas été modifiées depuis (les originaux ne sont jamais touchés).
- Le menu contextuel court de Windows 11 n'est pas pris en charge (utiliser « Afficher plus d'options »).
- Mettre les dates d'après l'EXIF : seule la date de modification est changée (la date de création ne peut pas être changée de la même façon sous Linux), d'après la balise EXIF `DateTimeOriginal` ou le fichier XMP associé ; un fichier qui n'en a pas est laissé tel quel.
- Flatpak : le programme ne voit que ce qu'on lui donne, avec les sélecteurs du système, et le système garde l'autorisation. Ajoutez un dossier avec « Ajouter des dossiers ». Un fichier donné seul (sélecteur de fichiers, glisser-déposer) ne peut pas être renommé seul, puisqu'un renommeur crée des fichiers à côté de ceux qu'on lui donne : le programme demande le dossier qui le contient. Un dossier déposé depuis le gestionnaire de fichiers est redemandé de la même façon (le gestionnaire le donne en lecture seule, pour la session). Si vous refusez, le fichier est refusé, sans y toucher, et un avertissement s'affiche. Les partages réseau montés par le gestionnaire de fichiers (SMB, NFS) ne sont pas visibles. Le programme n'a pas d'accès au réseau, donc la recherche de nouvelle version n'est pas proposée ; la mise à jour vient de Flathub.
