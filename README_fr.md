# Ant Renamer Qt

[![Build](https://img.shields.io/github/actions/workflow/status/morfredus/ant-renamer-qt/build.yml?branch=main&label=build)](https://github.com/morfredus/ant-renamer-qt/actions/workflows/build.yml)
[![Release](https://img.shields.io/github/v/release/morfredus/ant-renamer-qt?label=release)](https://github.com/morfredus/ant-renamer-qt/releases)
[![License](https://img.shields.io/badge/license-GPL--2.0--or--later-blue)](https://github.com/morfredus/ant-renamer-qt/blob/main/LICENSE)
![Platforms](https://img.shields.io/badge/platforms-Windows%20%7C%20Linux-lightgrey)
![Qt 6](https://img.shields.io/badge/Qt-6-41cd52)

Portage C++/Qt 6 d'[Ant Renamer](https://www.antp.be/software/renamer/) 2.13 (Delphi 7 à l'origine,
GPL v2 ou ultérieure). Renommage de fichiers par lots : remplacer, insérer, déplacer, supprimer, énumérer, changer
la casse, expressions régulières, noms depuis une liste, date du fichier, tags MP3 (ID3v1/v2), EXIF / IPTC / XMP, métadonnées EPUB. Aussi :
filtrer la liste par nom (masques ou expression régulière), date, heure de la journée et taille, retrouver un fichier dans la liste, et remettre la date de prise de vue des photos comme date de modification (avec des garde-fous).

**Ant Renamer Qt** est le nom officiel de ce portage, convenu avec l'auteur du programme d'origine. Il est
développé en parallèle de l'Ant Renamer d'origine et a son propre exécutable, son propre dossier d'installation,
ses propres réglages et ses propres noms de paquets : les deux peuvent être installés côte à côte sans confusion.

![Ant Renamer Qt, interface moderne, thème clair](docs/screenshots/French/modern-ui-light-single-screen-bands.png)

D'autres captures (interface classique et moderne, thème clair et sombre, Filtrer les fichiers, Mettre les dates d'après l'EXIF, options, aide, À propos) sont dans [docs/screenshots/French](docs/screenshots/French).

## Téléchargement

Installeur et zip portable Windows, `.deb` Linux (x86_64, arm64) et AppImage : [Releases](https://github.com/morfredus/ant-renamer-qt/releases).
Windows, Microsoft Store (paquet MSIX, signé par Microsoft) : [Ant Renamer Qt](https://apps.microsoft.com/detail/9n51489rvrtp).
Windows, winget (versions finales ; une nouvelle version arrive sur winget un certain temps après sa publication) : `winget install morfredus.AntRenamerQt`.
Linux, Flatpak : [Flathub](https://flathub.org/apps/fr.morfredus.AntRenamerQt) (`flatpak install flathub fr.morfredus.AntRenamerQt`) ; versions finales seulement, une nouvelle version arrive sur Flathub un certain temps après sa publication.
Linux, ALT Linux (paquet fait par la distribution, pas par ce projet ; il suit les versions finales) : [Sisyphus](https://packages.altlinux.org/en/sisyphus/srpms/ant-renamer-qt/).

**Vérifier les fichiers Linux.** Les fichiers Linux des versions postérieures à la 3.0.0 sont accompagnés d'une signature GPG détachée (`.asc`), y compris `SHA256SUMS-linux.txt`. Clé publique : [`docs/antrenamer-qt-public.asc`](docs/antrenamer-qt-public.asc), empreinte `D82C 3ED0 BE99 1611 C2C9 06FA 910B 46ED 3C84 B4A7` (Frederic Biron, Ant Renamer Qt releases). Comparez l'empreinte avant de faire confiance à la clé.

```
gpg --import antrenamer-qt-public.asc
gpg --verify AntRenamerQt-X.Y.Z-linux-amd64.deb.asc AntRenamerQt-X.Y.Z-linux-amd64.deb
```

Les fichiers Windows ne sont pas signés numériquement : Windows peut afficher un avertissement (SmartScreen) au premier lancement de l'installeur. Les sommes de contrôle sont dans `SHA256SUMS.txt`.

Pour compiler : Qt 6 et un compilateur C++20, rien d'autre.

## Compilation

```bash
cmake --preset mingw   && cmake --build --preset mingw     # Windows (MSYS2 / MinGW-w64)
cmake --preset linux   && cmake --build --preset linux     # Linux x86_64
cmake --preset linux-arm64 && cmake --build --preset linux-arm64   # machine ARM64 (ex. Raspberry Pi)
ctest --preset linux                                       # tests du cœur
```

Résultat : `build-mingw/app/antrenamer-qt.exe` (les DLL Qt et MinGW sont déployées à côté) ou
`build/app/antrenamer-qt`. `linux-arm64-cross` compile en croisé depuis x86_64 : définir `ARM64_SYSROOT`
vers un sysroot ARM64 contenant Qt 6 (voir `cmake/toolchains/linux-aarch64.cmake`).

Livrables (Windows) : `powershell -ExecutionPolicy Bypass -File scripts\windows\package-win.ps1` produit
`dist/AntRenamerQt-<version>-win64-portable.zip` et, si Inno Setup 6 est installé, l'installeur `-setup.exe`.

Paquets Linux (sous Linux ou dans WSL) : `scripts/linux/package-deb.sh` produit `dist/AntRenamerQt-<version>-linux-<arch>.deb` et
`scripts/linux/package-appimage.sh` l'AppImage x86_64, après `cmake --preset linux && cmake --build --preset linux`.
Sur aarch64 utilisez le preset `linux-arm64` ; depuis x86_64, `linux-arm64-cross` construit le paquet arm64 avec un sysroot
arm64 (`ARM64_SYSROOT`), puis `package-deb.sh --build build-arm64-cross`.

Prérequis Windows : MSYS2 avec `mingw-w64-ucrt-x86_64-{gcc,cmake,ninja,qt6-base,qt6-tools}`.

## Organisation

| Dossier | Contenu |
|---|---|
| `core/` | moteur de renommage, QtCore seulement |
| `app/` | interface Qt Widgets, `Languages/` et `help/` de l'original |
| `tests/` | vérifications du moteur, de l'éditeur d'opérations et de la boîte Filtrer les fichiers (`ctest`) |
| `cmake/toolchains/` | toolchain de cross-compilation ARM64 |
| `scripts/windows/` | déploiement des DLL MinGW, aide VS Code, zip et installeur, captures d'écran des docs et de l'aide |
| `scripts/linux/` | `.deb`, AppImage, fichier `.desktop` |
| `installer/` | script Inno Setup (installeur Windows) |
| `packaging/` | manifestes Flatpak et fichier AppStream (Flathub) |
| `docs/` | guides, présentation, notes de version |
| `.github/` | workflow CI, Dependabot, modèles de tickets |

## À propos de ce portage

Ce qui a été conservé, modifié et ajouté par rapport à Ant Renamer 2.13 :
[docs/PRESENTATION_fr.md](docs/PRESENTATION_fr.md) ([en](docs/PRESENTATION.md)).

## Guide d'utilisation

Toutes les fonctions avec leur mode d'emploi (opérations, raccourcis, masques, tags, ligne de commande, options, jeux d'icônes, différences entre Windows et Linux) :
[docs/USER_GUIDE_fr.md](docs/USER_GUIDE_fr.md) ([en](docs/USER_GUIDE.md)).
Recettes pas à pas pour les cas courants et complexes (nettoyer des noms, numéroter, photos, musique, déplacer des fichiers, ligne de commande) :
[docs/USER_RECIPES_fr.md](docs/USER_RECIPES_fr.md) ([en](docs/USER_RECIPES.md)).
L'aide complète est aussi en ligne : [morfredus.fr/ant-renamer-qt/aide](https://morfredus.fr/ant-renamer-qt/aide/). Un PDF de l'aide complète peut y être téléchargé.

## Développement

Compilation, tests et paquets : [docs/BUILDING_fr.md](docs/BUILDING_fr.md) ([en](docs/BUILDING.md)).
Systèmes sur lesquels le programme a été testé : [docs/TESTED_PLATFORMS_fr.md](docs/TESTED_PLATFORMS_fr.md) ([en](docs/TESTED_PLATFORMS.md)).
Organisation du code et déroulé d'un renommage : [docs/ARCHITECTURE_fr.md](docs/ARCHITECTURE_fr.md) ([en](docs/ARCHITECTURE.md)).
Contribuer : [CONTRIBUTING_fr.md](CONTRIBUTING_fr.md) ([en](CONTRIBUTING.md)). Code de conduite : [CODE_OF_CONDUCT_fr.md](CODE_OF_CONDUCT_fr.md) ([en](CODE_OF_CONDUCT.md)). Signaler un problème de sécurité : [SECURITY_fr.md](SECURITY_fr.md) ([en](SECURITY.md)).
Traduire l'interface (les fichiers `.lng`) : [docs/TRANSLATING_fr.md](docs/TRANSLATING_fr.md) ([en](docs/TRANSLATING.md)).

## Réglages

Mode portable : créer un fichier `antrenamer-qt.ini` vide à côté du programme (ou cocher la case dans
Options > Affichage). Sinon les réglages sont dans `%APPDATA%\AntRenamerQt\Ant Renamer Qt\antrenamer-qt.ini` (Windows) ou `~/.local/share/AntRenamerQt/Ant Renamer Qt/antrenamer-qt.ini` (Linux). L'historique d'annulation (50 dernières passes, conservé d'un lancement à l'autre) est enregistré dans `antrenamer-qt-history.json`, dans le même dossier que le fichier de réglages.

Menu contextuel de l'Explorateur (Windows) : Options > Fichiers & Dossiers ajoute « Ajouter à Ant Renamer Qt » aux fichiers et
dossiers (Windows 11 : « Afficher plus d'options »). Tout ce qui est sélectionné arrive dans la fenêtre déjà ouverte.

Ligne de commande : `-b fichier.arb` charge un job, `-g` démarre, `-x` quitte à la fin, `-q` silencieux (sans fenêtre, pour les scripts), `-a[fFr]`
choisit ce qu'ajoutent les chemins suivants (f fichiers, F dossiers, r récursif ; jokers acceptés), `--set-dates-from-exif` remet la date de prise de vue
EXIF des photos comme date de modification au lieu de renommer (avec `-g` ou `-q` elle s'exécute tout de suite), `--filter-name`, `--filter-regex`,
`--filter-from`, `--filter-to`... ne gardent que certains des fichiers ajoutés, `--log-keep` choisit ce que le fichier journal garde (voir les
[paramètres de la ligne de commande](docs/USER_GUIDE_fr.md#8-ligne-de-commande)).

## Confidentialité

Le programme n'utilise pas le réseau, sauf pour la recherche de nouvelle version, **désactivée par défaut** (Options > Affichage) : si vous l'activez, il interroge `api.github.com` une fois par jour pour obtenir la liste des versions de ce projet, et rien d'autre n'est envoyé. Si GitHub est inaccessible, il ne se passe rien et le programme fonctionne comme d'habitude.

Texte complet : [docs/PRIVACY_fr.md](docs/PRIVACY_fr.md).

## Assistance

L'assistance pour Ant Renamer Qt se fait sur GitHub : [Issues](https://github.com/morfredus/ant-renamer-qt/issues) (bugs, demandes de fonctions) et [Discussions](https://github.com/morfredus/ant-renamer-qt/discussions) (questions, idées). Merci de ne pas signaler les problèmes d'Ant Renamer Qt à l'auteur du programme d'origine. Sans compte GitHub, écrivez à [ant-renamer-qt@morfredus.fr](mailto:ant-renamer-qt@morfredus.fr).

## Soutenir le portage

Ant Renamer Qt est un logiciel libre et le reste : rien n'est réservé à ceux qui donnent. Si vous souhaitez soutenir le travail sur le portage Qt (et non le programme d'origine, qui est d'Antoine Potten), utilisez le bouton « Sponsor » du dépôt ([GitHub Sponsors](https://github.com/sponsors/morfredus) ou [PayPal](https://www.paypal.com/donate/?hosted_button_id=X4FPQCL7BL2FG)). Pour soutenir le programme d'origine, son auteur a sa propre [page de dons](https://www.paypal.com/donate/?cmd=_s-xclick&hosted_button_id=7LPTSBU87XB34).

## Utilisation de l'IA

L'auteur du portage ne connaît pas Delphi. [Claude](https://claude.ai) (Anthropic) a servi à comprendre le code source Delphi d'origine. Chaque version est compilée et testée par l'auteur sur de vraies machines (voir [docs/TESTED_PLATFORMS_fr.md](docs/TESTED_PLATFORMS_fr.md)).

## Crédits

- Programme d'origine : Antoine Potten, [Ant Renamer](https://www.antp.be/software/renamer/) (Delphi 7, GPL v2 ou ultérieure).
- Portage C++/Qt 6 et portage Linux : Frédéric Biron ([morfredus](https://github.com/morfredus)).

## Licence

GPL v2 ou ultérieure, comme le programme d'origine.
