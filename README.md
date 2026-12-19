# Ant Renamer Qt (Windows Portable 客製版)

[![Build](https://img.shields.io/github/actions/workflow/status/dorbeetle09/ant-renamer-qt/build.yml?branch=main&label=build)](https://github.com/dorbeetle09/ant-renamer-qt/actions/workflows/build.yml)
[![Release](https://img.shields.io/github/v/release/dorbeetle09/ant-renamer-qt?label=release)](https://github.com/dorbeetle09/ant-renamer-qt/releases)
[![License](https://img.shields.io/badge/license-GPL--2.0--or--later-blue)](https://github.com/dorbeetle09/ant-renamer-qt/blob/main/LICENSE)
![Platform](https://img.shields.io/badge/platform-Windows%2064--bit%20Portable-lightgrey)
![Qt 6](https://img.shields.io/badge/Qt-6-41cd52)

> **關於本分支 / About this fork**
>
> 本儲存庫是基於 Frédéric Biron 維護的 [morfredus/ant-renamer-qt](https://github.com/morfredus/ant-renamer-qt)（原版為 Antoine Potten 的 [Ant Renamer](https://www.antp.be/software/renamer/)）所建立的個人客製版本，同樣採用 **GNU GPLv2（或更新版本）** 開源授權。
>
> This repository is a personal Windows Portable customized fork of [morfredus/ant-renamer-qt](https://github.com/morfredus/ant-renamer-qt) (C++/Qt 6 port of Antoine Potten's [Ant Renamer](https://www.antp.be/software/renamer/)), distributed under the **GNU GPLv2 or later**. Please do not report issues specific to this fork to the upstream authors.
>
> ### 本版本客製項目 / Customizations
> - **純 Windows 64-bit 免安裝版（Portable）**：[Releases](https://github.com/dorbeetle09/ant-renamer-qt/releases) 僅提供免安裝 `.zip`，內層固定為 `AntRenamerQt/` 資料夾並使用 `antrenamer-qt.portable` 標記檔，解壓覆蓋升級不會覆寫你的 `antrenamer-qt.ini`。
> - **可自訂日期／EXIF 流水號後綴**：支援於「匯入日期」、「使用 EXIF 資訊」頁面及「設定 → 處理」自由調整是否啟用、一律加上或僅撞名補號、分隔符號、起始值與位數（預設 `_000`、`_001`...，即時預覽）。
> - **雙重防誤刪副檔名保護**：格式未寫 `e` / `%ext%` 時預設自動保留原副檔名，且更名前若偵測到檔案會遺失副檔名會跳出明確警告確認。
> - **檔名過長檢查與自動縮短**：預覽紅字標記過長檔名，並可於設定中開啟自動縮短主檔名（保留副檔名與流水號後綴）。
> - **完整繁體中文（UTF-8）介面**：補齊所有介面詞條與日期代碼說明。
> - **Windows 啟動速度最佳化**：精簡未使用的 Qt 插件與 DLL，減少啟動掃描與重複初始化開銷。

---

## 原專案說明 / Upstream README

C++/Qt 6 port of [Ant Renamer](https://www.antp.be/software/renamer/) 2.13 (originally Delphi 7,
GPL v2 or later). Batch file renaming: replace, insert, move, delete, enumerate, change case, regular
expressions, names from a list, file date, MP3 tags (ID3v1/v2), EXIF / IPTC / XMP, EPUB metadata. Also: filter the list by name (masks or regular expression), date,
time of the day and size, find a file in the list, and put the shooting date of photos back as their modification date (with safeguards).

**Ant Renamer Qt** is the official name of this port, agreed with the author of the original program. It is
developed in parallel with the original Ant Renamer and has its own executable, installation folder, settings and
package names, so both can be installed side by side without confusion.

![Ant Renamer Qt, modern interface, light theme](docs/screenshots/English/modern-ui-light-single-screen-bands.png)

More screenshots (classic and modern interface, light and dark theme, Filter files, Set dates from EXIF, options, help, About) are in [docs/screenshots/English](docs/screenshots/English).

## Download

Windows installer and portable zip, Linux `.deb` (x86_64, arm64) and AppImage: [Releases](https://github.com/morfredus/ant-renamer-qt/releases).
Windows, Microsoft Store (MSIX package, signed by Microsoft): [Ant Renamer Qt](https://apps.microsoft.com/detail/9n51489rvrtp).
Windows, winget (final versions; a new version reaches winget some time after its release): `winget install morfredus.AntRenamerQt`.
Linux, Flatpak: [Flathub](https://flathub.org/apps/fr.morfredus.AntRenamerQt) (`flatpak install flathub fr.morfredus.AntRenamerQt`); final versions only, a new version reaches Flathub some time after its release.
Linux, ALT Linux (package made by the distribution, not by this project; it follows the final versions): [Sisyphus](https://packages.altlinux.org/en/sisyphus/srpms/ant-renamer-qt/).

**Checking the Linux files.** The Linux files of the releases after 3.0.0 come with a detached GPG signature (`.asc`), also for `SHA256SUMS-linux.txt`. Public key: [`docs/antrenamer-qt-public.asc`](docs/antrenamer-qt-public.asc), fingerprint `D82C 3ED0 BE99 1611 C2C9 06FA 910B 46ED 3C84 B4A7` (Frederic Biron, Ant Renamer Qt releases). Compare the fingerprint before trusting the key.

```
gpg --import antrenamer-qt-public.asc
gpg --verify AntRenamerQt-X.Y.Z-linux-amd64.deb.asc AntRenamerQt-X.Y.Z-linux-amd64.deb
```

The Windows files are not digitally signed: Windows may show a warning (SmartScreen) the first time you run the installer. The checksums are in `SHA256SUMS.txt`.

Build requirements: Qt 6 and a C++20 compiler, nothing else.

## Build

```bash
cmake --preset mingw   && cmake --build --preset mingw     # Windows (MSYS2 / MinGW-w64)
cmake --preset linux   && cmake --build --preset linux     # Linux x86_64
cmake --preset linux-arm64 && cmake --build --preset linux-arm64   # ARM64 machine (e.g. Raspberry Pi)
ctest --preset linux                                       # tests
```

Output: `build-mingw/app/antrenamer-qt.exe` (Qt and MinGW DLLs are deployed next to it) or
`build/app/antrenamer-qt`. `linux-arm64-cross` cross-compiles from x86_64: set `ARM64_SYSROOT` to an
ARM64 sysroot containing Qt 6 (see `cmake/toolchains/linux-aarch64.cmake`).

Release (Windows): `powershell -ExecutionPolicy Bypass -File scripts\windows\package-win.ps1` writes
`dist/AntRenamerQt-<version>-win64-portable.zip` and, if Inno Setup 6 is installed, the `-setup.exe` installer.

Linux packages (on Linux or in WSL): `scripts/linux/package-deb.sh` builds `dist/AntRenamerQt-<version>-linux-<arch>.deb` and
`scripts/linux/package-appimage.sh` the x86_64 AppImage, after `cmake --preset linux && cmake --build --preset linux`.
On aarch64 use the `linux-arm64` preset; from x86_64, `linux-arm64-cross` builds the arm64 package with an arm64 sysroot
(`ARM64_SYSROOT`), then `package-deb.sh --build build-arm64-cross`.

Windows prerequisites: MSYS2 with `mingw-w64-ucrt-x86_64-{gcc,cmake,ninja,qt6-base,qt6-tools}`.

## Layout

| Folder | Content |
|---|---|
| `core/` | renaming engine, QtCore only |
| `app/` | Qt Widgets interface, `Languages/` and `help/` from the original program |
| `tests/` | engine checks, actions editor checks and Filter files dialog checks (`ctest`) |
| `cmake/toolchains/` | ARM64 cross toolchain |
| `scripts/windows/` | MinGW DLL deployment, VS Code helper, zip and installer, screenshots of the docs and of the help |
| `scripts/linux/` | `.deb`, AppImage, `.desktop` file |
| `installer/` | Inno Setup script (Windows installer) |
| `packaging/` | Flatpak manifests and AppStream file (Flathub) |
| `docs/` | guides, presentation, release notes |
| `.github/` | CI workflow, Dependabot, issue templates |

## About this port

What was kept, changed and added compared with Ant Renamer 2.13:
[docs/PRESENTATION.md](docs/PRESENTATION.md) ([fr](docs/PRESENTATION_fr.md)).

## User guide

Every function with instructions (actions, shortcuts, masks, tags, command line, options, icon sets, differences between Windows and Linux):
[docs/USER_GUIDE.md](docs/USER_GUIDE.md) ([fr](docs/USER_GUIDE_fr.md)).
Step-by-step recipes for common and complex cases (cleaning names, numbering, photos, music, moving files, command line):
[docs/USER_RECIPES.md](docs/USER_RECIPES.md) ([fr](docs/USER_RECIPES_fr.md)).
The complete help is also online: [morfredus.fr/ant-renamer-qt-en/help](https://morfredus.fr/ant-renamer-qt-en/help/). A PDF of the complete help can be downloaded from it.

## Development

Building, testing and packaging: [docs/BUILDING.md](docs/BUILDING.md) ([fr](docs/BUILDING_fr.md)).
Systems the program has been tested on: [docs/TESTED_PLATFORMS.md](docs/TESTED_PLATFORMS.md) ([fr](docs/TESTED_PLATFORMS_fr.md)).
How the code is organised and how a renaming runs: [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) ([fr](docs/ARCHITECTURE_fr.md)).
Contributing: [CONTRIBUTING.md](CONTRIBUTING.md) ([fr](CONTRIBUTING_fr.md)). Code of conduct: [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md) ([fr](CODE_OF_CONDUCT_fr.md)). Reporting a security problem: [SECURITY.md](SECURITY.md) ([fr](SECURITY_fr.md)).
Translating the interface (the `.lng` files): [docs/TRANSLATING.md](docs/TRANSLATING.md) ([fr](docs/TRANSLATING_fr.md)).

## Settings

Portable mode: create an empty `antrenamer-qt.ini` next to the program (or tick the box in
Options > Display). Otherwise settings live in `%APPDATA%\AntRenamerQt\Ant Renamer Qt\antrenamer-qt.ini` (Windows) or `~/.local/share/AntRenamerQt/Ant Renamer Qt/antrenamer-qt.ini` (Linux). The undo history (last 50 passes, kept between two runs) is saved in `antrenamer-qt-history.json`, in the same folder as the settings file.

Explorer context menu (Windows): Options > Files & Folders adds "Add to Ant Renamer Qt" to files and folders (Windows 11:
"Show more options"). Everything selected is sent to the window that is already open.

Command line: `-b file.arb` load a batch, `-g` start, `-x` exit when done, `-q` silent (no window, for scripts), `-a[fFr]` choose what the
following paths add (f files, F folders, r recursive; wildcards allowed), `--set-dates-from-exif` put the EXIF shooting date of the photos back as
their modification date instead of renaming (with `-g` or `-q` it runs at once), `--filter-name`, `--filter-regex`, `--filter-from`, `--filter-to`... keep
only some of the added files, `--log-keep` chooses what the log file keeps (see the [command-line parameters](docs/USER_GUIDE.md#8-command-line)).

## Privacy

The program does not use the network, except for the new-version check, which is **off by default** (Options > Display): when you turn it on, it asks `api.github.com` once a day for the list of releases of this project, and nothing else is sent. If GitHub cannot be reached, nothing happens and the program works as usual.

Full text: [docs/PRIVACY.md](docs/PRIVACY.md).

## Support

Support for Ant Renamer Qt is provided on GitHub: [Issues](https://github.com/morfredus/ant-renamer-qt/issues) (bugs, feature requests) and [Discussions](https://github.com/morfredus/ant-renamer-qt/discussions) (questions, ideas). Please do not report Ant Renamer Qt problems to the author of the original program. Without a GitHub account, write to [ant-renamer-qt@morfredus.fr](mailto:ant-renamer-qt@morfredus.fr).

## Support the port

Ant Renamer Qt is free software and stays so: nothing is reserved to those who give. If you want to support the work on the Qt port (not the original program, which is by Antoine Potten), use the "Sponsor" button of the repository ([GitHub Sponsors](https://github.com/sponsors/morfredus) or [PayPal](https://www.paypal.com/donate/?hosted_button_id=X4FPQCL7BL2FG)). To support the original program, its author has his own [donation page](https://www.paypal.com/donate/?cmd=_s-xclick&hosted_button_id=7LPTSBU87XB34).

## Use of AI

The author does not know Delphi. [Claude](https://claude.ai) (Anthropic) was used to understand the original Delphi source code. Every release is built and tested by the author on real machines (see [docs/TESTED_PLATFORMS.md](docs/TESTED_PLATFORMS.md)).

## Credits

- Original program: Antoine Potten, [Ant Renamer](https://www.antp.be/software/renamer/) (Delphi 7, GPL v2 or later).
- C++/Qt 6 port and Linux port: Frédéric Biron ([morfredus](https://github.com/morfredus)).

## License

GPL v2 or later, like the original program.
