# Ant Renamer Qt: what is new, version by version

*What changes from one version of Ant Renamer Qt to the next.* French version: [WHATS_NEW_fr.md](WHATS_NEW_fr.md).
For the technical detail: [CHANGELOG](../CHANGELOG.md). For the road travelled since the original program (what is kept,
the deliberate differences, what was added): [PRESENTATION.md](PRESENTATION.md).

Current version: **3.5.0**.

## 3.5.0

| What is new | Since |
|---|---|
| **Final version**: everything of 3.5.0-beta.1 to beta.4 (presets for every action, the mask tags `%size%`, `%crc32%`, `%md5%`, `%sha1%`, the repair of badly encoded names, enumeration by letters, random names from chosen characters, the font and size of the options applied at start-up, the Linux ARM64 package built on an ARM64 machine). | 3.5.0 |

## 3.5.0-beta.4

| What is new | Since |
|---|---|
| **Fixed**: the font and size chosen in the options (Options > Display) now apply to the whole window when the program starts (toolbars, tabs, lists), not only after switching the theme. Reported by @RobyOne77 (#90). | 3.5.0-beta.4 |

## 3.5.0-beta.3

| What is new | Since |
|---|---|
| **Help**: the EPUB and MP3 tags pages warn that a file name is limited in bytes, not in characters (255 bytes on most Linux file systems, 3 bytes per Chinese, Japanese or Korean character), and show how to check the names before a big batch. Nothing else changes in the program. | 3.5.0-beta.3 |

## 3.5.0-beta.2

| What is new | Since |
|---|---|
| **Presets for every action**: name the settings of an action ("Photos: date + counter"), pick them later from the list under the settings. About thirty ready-made presets come with the program, taken from the recipes (spaces to underscores, numbering, date in front, EXIF names, regular expressions for common cleanups...). | 3.5.0-beta.2 |
| **Mask tags** `%size%` (size in bytes) and `%crc32%`, `%md5%`, `%sha1%` (checksum of the content). | 3.5.0-beta.2 |
| **Repair badly encoded names** (`CafÃ©` becomes `Café`): option of the multiple string replacement. | 3.5.0-beta.2 |
| **Enumeration by letters** (`A`...`Z`, `AA`, `AB`...). | 3.5.0-beta.2 |
| **Random names from chosen characters** (digits, lower case, capitals, your own, without look-alikes, length, prefix, suffix); a random name is never given twice in a run, even in different folders. | 3.5.0-beta.2 |
| Portable mode: the single-instance lock file stays in the program folder; no Explorer context menu can be added. | 3.5.0-beta.2 |

## 3.5.0-beta.1

| What is new | Since |
|---|---|
| **Nothing changes in the program.** The Linux ARM64 package is now built by the continuous integration on an ARM64 machine instead of being cross-compiled; this beta mainly checks the publication chain. | 3.5.0-beta.1 |

## 3.4.0

| What is new | Since |
|---|---|
| **Final version**: everything of 3.4.0-beta.1 and beta.2 (filter by name, only files named when adding, Find in the list, the filters and `--log-keep` on the command line, `--dry-run`, the Flatpak that no longer asks again for a given folder, help in English and French only). | 3.4.0 |

## 3.4.0-beta.2

| What is new | Since |
|---|---|
| **Command line**: `--dry-run` checks a line without renaming anything: it prints `old -> new` for each file, and on the error output why the real run would refuse a file (name already used, empty name, missing file, hidden file). The exit code is the one `-q` would give. Idea and first version by fbrcrsi. | 3.4.0-beta.2 |
| **Help in English and French only**: the Croatian and Tamil interfaces show the English help, like every other language. | 3.4.0-beta.2 |

## 3.4.0-beta.1

| What is new | Since |
|---|---|
| **Filter by name**: "Filter files" (F4) has a "Name matches" criterion, a list of masks (`*.jpg;IMG_??.png`) or a regular expression, not case sensitive unless ticked. | 3.4.0-beta.1 |
| **Only files named**: "Add folders" and the drag and drop window add only the files whose name fits (masks or a regular expression). The line is not remembered for the next addition. | 3.4.0-beta.1 |
| **Find in the list** (Ctrl+F): finds the files whose name, folder, modification date or creation date contains the text, one by one (Next, Previous) or all at once (Select all). | 3.4.0-beta.1 |
| **Command line**: the filters (`--filter-name`, `--filter-regex`, `--filter-from`, `--filter-to`, `--filter-time-from`, `--filter-time-to`, `--filter-min-size`, `--filter-max-size`, `--filter-remove`) and `--log-keep` to choose what the log file keeps; exit code 4 for a value not understood. | 3.4.0-beta.1 |
| **Flatpak**: a folder already given to the program is no longer asked again (only in the Flatpak, published with final versions). | 3.4.0-beta.1 |

## 3.3.1

| What is new | Since |
|---|---|
| **Flatpak**: no more access to the home folder (Flathub refused it). A file given alone (drag and drop, file picker) or a folder dropped from the file manager is asked again with the system folder picker, which keeps the permission; the program then renames normally. A drop the sandbox cannot see gets a message. The Flatpak messages are translated into French. Nothing changes for Windows, the `.deb` and the AppImage. | 3.3.1 |

## 3.3.0

| What is new | Since |
|---|---|
| **Final version**: everything of 3.3.0-beta.1 and beta.2 (Filter files, the undo that deletes the copies, the shared undo history, Set dates from EXIF). | 3.3.0 |
| **Flatpak**: files given one by one to the sandbox (drag and drop from the file manager, file picker) could not be renamed and vanished from their folder (hidden `.xdp-*` copies left by the document portal). Fixed: the package can now write in the home folder, and a file given alone outside it is refused without being touched, with a warning. | 3.3.0 |
| **Synchronized folders** (pCloud, Dropbox, Nextcloud...): the guide advises to pause the synchronization before a renaming, or to work on a copy. | 3.3.0 |

## 3.3.0-beta.2

| What is new | Since |
|---|---|
| **Set dates from EXIF**: right-click in the list, "Set dates from EXIF...", gives the files their EXIF shooting date as modification date (photos that were copied and whose date was overwritten). A table shows the old and the new date first, nothing changes before you confirm, the content of the files is never touched, and the history can undo it. Command line: `--set-dates-from-exif`. | 3.3.0-beta.2 |
| **.deb package**: its home page is the GitHub repository (the software center showed the site of the original program as the developer's website). | 3.3.0-beta.2 |

## 3.3.0-beta.1

| What is new | Since |
|---|---|
| **Filter files**: the funnel button of the toolbar (F4) or right-click in the list, "Filter files...", keeps (or removes) the files that match a period, a time of the day ("everything shot between 14:00 and 15:00") and a size, on the modification date, the creation date or the EXIF shooting date. Nothing is touched on the disk, and the filter can be corrected: the last criteria are shown again and the files it took out can be put back first, or all given back with "Clear the filter", each one at its place. While a filter hides files, the file count turns orange ("12 files, 340 hidden by the filter") and the button stays pressed. | 3.3.0-beta.1 |
| **Undo deletes the copies** made with "Copy instead of rename", if they have not been changed since. | 3.3.0-beta.1 |
| **Silent command line and open window**: a `-q` run and a window left open no longer erase each other's undo history. | 3.3.0-beta.1 |

## 3.2.0

| What is new | Since |
|---|---|
| **Final version**: the code of 3.2.0-beta.3, with everything of the 3.2.0 betas ("Use EPUB info" action, no more empty-looking names, Explorer menu asking what to add, files left alone in orange, help and credits cleaned up). | 3.2.0 |
| **On Flathub**: Ant Renamer Qt can be installed from Flathub on Linux (x86-64 and arm64): `flatpak install flathub fr.morfredus.AntRenamerQt`. The package is built from the 3.2.0 sources; the program has no network access in it, so the new-version check is hidden. | 3.2.0 |

## 3.2.0-beta.3

| What is new | Since |
|---|---|
| **No more empty-looking names**: with the EPUB, MP3 and EXIF actions, a file whose tags give nothing to put in the name (an e-book without title and author, an MP3 with empty tags) is no longer renamed to "- .epub" or the like. It is left alone and the log says "No usable tag: the new name would be empty". | 3.2.0-beta.3 |
| **Explorer menu asks what to add**: "Add to Ant Renamer Qt" now shows the same window as a drop (files, folders, subfolders, hidden files) instead of adding everything silently. Tick "Do not show this window again" to keep the old behaviour. | 3.2.0-beta.3 |
| **Files left alone are in colour**: in the preview, a file that will not be renamed (nothing usable in its tags, hidden...) is shown in orange instead of an empty "new name". | 3.2.0-beta.3 |
| **Help and credits**: the comparisons with the original program and its author's first-person wording are removed; the thanks are reduced to Antoine Potten and the Chinese translation update; links to the online help in the About window. | 3.2.0-beta.3 |

## 3.2.0-beta.2

| What is new | Since |
|---|---|
| **Build fix in the EPUB reader**: the static analysis of the Linux build rejected one line of 3.2.0-beta.1. No change in how the program works. | 3.2.0-beta.2 |

## 3.2.0-beta.1

| What is new | Since |
|---|---|
| **New action "Use EPUB info"**: name e-books from their metadata (`%author%`, `%title%`, `%year%`, `%publisher%`, `%lang%`, `%isbn%`, `%series%`, `%seriesnum%`). It has its own page, apart from the EXIF tags. | 3.2.0-beta.1 |

## 3.1.2-beta.5

| What is new | Since |
|---|---|
| **The new-version window shows what changes** (the release notes) before you decide to open the download page. | 3.1.2-beta.5 |
| **Windows files built with MSYS2 UCRT64** (the deprecated MINGW64 is left): the program uses the Windows UCRT runtime, present on Windows 10 and 11. | 3.1.2-beta.5 |

## 3.1.2-beta.4

| What is new | Since |
|---|---|
| **Flatpak: files dropped from the file manager are added** even though the Flatpak has no access to the whole disk (document portal). | 3.1.2-beta.4 |
| **First start after a Windows installation** shows the modern layout even when the installer wrote its update-check choices. | 3.1.2-beta.4 |
| **Flatpak: Add folders** opens the system folder picker and lists the chosen folders (*Add folder...*, *Remove selected* buttons). The tree stays on Windows and on Linux outside Flatpak. | 3.1.2-beta.4 |

## 3.1.1

| What is new | Since |
|---|---|
| **Final version of 3.1.1**: the code of 3.1.1-beta.1 with the two changes below. | 3.1.1 |
| **Windows version information**: the program and the installer carry the product name and the version (file Properties, Details tab). | 3.1.1 |
| **A file dropped on the program or its shortcut** (or "Open with") while a window is open is added to that window, instead of the "already running" message. | 3.1.1 |

## 3.1.1-beta.1

| What is new | Since |
|---|---|
| **Date and time and EXIF actions number files given the same name** (`_01`, `_02`... in the order of the shooting, a burst shot in the same second no longer fails); option *Number files given the same name* (Processing). The old *Add suffix* box of Date and time is gone. | 3.1.1-beta.1 |
| **One window at a time**: a second launch shows an information box and quits; with `-g` or `-x` it prints a message and returns the exit code 3. | 3.1.1-beta.1 |
| **Adding a folder with no file** says so in a message box, the status bar and the log. | 3.1.1-beta.1 |
| **A pre-release shows its build**: the commit it was built from, next to the version (window title, About box), so that a tester knows which build runs. | 3.1.1-beta.1 |
| **Linux AppImage**: update information embedded, so AppImageUpdate can update it. | 3.1.1-beta.1 |

## 3.1.0

| What is new | Since |
|---|---|
| **Final version of 3.1**: same program as the release candidates, with one fix. | 3.1.0 |
| **Fix**: Undo (button / F12) after a restart of the program no longer undoes the last pass of a previous session blindly: it opens the history first. | 3.1.0 |
| **Linux AppImage**: built on Ubuntu 22.04 (glibc 2.35) so that it starts on older distributions; the file is now named `AntRenamerQt-<version>-x86_64.AppImage`. | 3.1.0 |

## 3.1.0-rc.3

| What is new | Since |
|---|---|
| **Fix**: a file that cannot be read when added (gone, no access) is no longer taken for a system file and skipped without a word. | 3.1.0-rc.3 |
| **Fix**: the CSV files (exported preview, log) no longer let a spreadsheet run a file name that starts with `=`, `+`, `-` or `@` as a formula. | 3.1.0-rc.3 |
| **Fix**: a source file that is gone counts as an error (summary, and exit code 1 with `-q`). | 3.1.0-rc.3 |
| **Fix**: a huge number in `%folderN%` no longer freezes the program. | 3.1.0-rc.3 |
| **Fix**: the notes of the Date and time action no longer list the tags `c`, `ddddd` and `dddddd`, which do not exist. | 3.1.0-rc.3 |

## 3.1.0-rc.2

| What is new | Since |
|---|---|
| **Fix**: the first click in a field of the actions selects the whole text (it did not on some fields). | 3.1.0-rc.2 |

## 3.1.0-rc.1

| What is new | Since |
|---|---|
| **First release candidate of 3.1**: the code is frozen, it is the program of the beta 4. From now on only fixes, until the final 3.1.0. | 3.1.0-rc.1 |

## 3.1.0-beta.4

| What is new | Since |
|---|---|
| **End of the renaming**: the log and the status bar say how many files were renamed and how many failed. | 3.1.0-beta.4 |
| **String replacement**: *Only at the beginning* is now the default choice, and *Anywhere in the name* comes last. | 3.1.0-beta.4 |
| **Fields of the actions**: the first click in a field selects the whole text. | 3.1.0-beta.4 |
| **Add folders**: a *Paste from clipboard* button for the path of a folder. | 3.1.0-beta.4 |
| **The undo history is kept when the program is closed.** Start the program again and **Undo** (F12) or **History** (Shift+F12) still go back through the last 50 passes, even the next day; the history window groups the passes by session (one session = one run of the program) and shows the date: a session can be undone without touching the later ones. Before undoing, the program checks that each file still has the size and date it had right after the renaming; a file that was replaced or edited outside the program is left alone (the undo stops there). A new *Clear the history* button forgets the passes. The history is saved in `antrenamer-qt-history.json`, next to the settings file. | 3.1.0-beta.4 |
| **More complete translations**: eight messages that were only in English (unreadable or unwritable batch file, invalid regular expression, help not found...) are now translated in French, and a help page that a language does not have yet is shown in English instead of failing. | 3.1.0-beta.4 |
| **The modern layout is the default of a new installation** (single screen, in bands). Nothing changes for anyone who already has settings: they keep their layout, and the classic layout stays one click away (Options > Display, *Modern interface layout*). | 3.1.0-beta.4 |
| **Silent command line**: `-q` runs a batch with no window and no dialog (like `-g -x`, without the window), for scripts and context menus. The exit code says how it went (0 done, 1 a file failed, 2 nothing done). | 3.1.0-beta.4 |

## 3.1.0-beta.3

| What is new | Since |
|---|---|
| **String replacement can match only at the beginning or only at the end of a name**: a new choice *Anywhere in the name / Only at the beginning / Only at the end* (wildcards work with it too). Before, the text was replaced wherever it was found. | 3.1.0-beta.3 |
| **The window keeps its size after a language change.** | 3.1.0-beta.3 |
| **French wording**: the Add files button is called *Ajouter...*, and *Sensible à la casse* is now *Respecter la casse (A ≠ a)*. | 3.1.0-beta.3 |

## 3.1.0-beta.2

| What is new | Since |
|---|---|
| **More sidecar files, and RAW files, follow their picture**: renaming `IMG.jpg` also renames `IMG.ORF` (or CR2, NEF, ARW, RAF, DNG... 27 RAW formats) and its sidecars (`.xmp`, `.dop`, and now `.pp3`, `.cos`, `.acr`, `.on1`, `.thm`, `.aae`). A RAW or a sidecar that is in the list shows the new name of its picture in the preview and keeps the case of its extension. | 3.1.0-beta.2 |
| **The log is saved as a CSV by default**: the Save button of the Log page and the *Save log to file* option write a `.csv` that Excel and LibreOffice open with the accents right, one line per file (Folder, Original name, New name, Reason) to filter on. `.log` and `.txt` stay available. | 3.1.0-beta.2 |

## 3.1.0-beta.1

| What is new | Since |
|---|---|
| **Language and interface applied at once**: changing the language, or switching between the classic and the modern interface (or its pages layout), no longer needs a restart. The window is rebuilt when you click OK in the options; your files, batch and log stay. | 3.1.0-beta.1 |
| **Export of the preview**: *Export preview...* in the context menu of the files list writes the current and new names to a CSV file, or the new names only to a text file. | 3.1.0-beta.1 |
| **Add folders**: a field to type the path of a folder. | 3.1.0-beta.1 |
| **Portable mode**: its box moves from the Language tab to the Display tab of the options, in a "Settings storage" section. | 3.1.0-beta.1 |
| **About window**: the web site of the port (morfredus.fr/ant-renamer-qt) is shown next to the one of the original program, which is kept and labelled as such. | 3.1.0-beta.1 |
| **Command line: a folder given with a trailing slash or backslash** (`-afr d:\Data\`) is now added like one without it (it added nothing before). | 3.1.0-beta.1 |
| **New-version check: beta and release candidates are now your choice.** A box in Options > Display ("Also tell me about beta and release candidates"), off by default: only final versions are announced unless it is ticked (a user of a beta or rc is still told about the next one). The Windows installer offers the same choice, with the start-up check itself, among its tasks. | 3.1.0-beta.1 |
| **New program icon**: window, executable, installer, Linux packages and About box. | 3.1.0-beta.1 |

## 3.0.0

The first version of the port. Everything below is new compared with Ant Renamer 2.13 (the original). The *Since* column
gives the release candidate in which each item appeared.

### Additions

#### Renaming

| What is new | Since |
|---|---|
| **Wildcards in string replacement**: "Use wildcards" option. `*` = any text, `?` = any single character (`IMG_*_copy` replaced by `Photo`: `IMG_001_copy (1).jpg` becomes `Photo (1).jpg`). | 3.0.0-rc.9 |
| **IPTC and XMP data in the EXIF action**: keywords, title, caption, author, place, rating, color label... usable in the mask like the EXIF tags (`%IptcKeywords%`, `%XmpTitle%`, `%XmpRating%`...), read from JPEG (IPTC) and from any file embedding XMP (JPEG, PNG, WebP, TIFF, DNG, `.xmp`). The help lists every available tag. | 3.0.0-rc.9 |
| **Sidecar files follow their picture**: renaming `IMG.CR2` also renames its `.xmp` (`IMG.xmp` or `IMG.CR2.xmp`: Lightroom, Capture One, digiKam, darktable) and its DxO PhotoLab `.dop`, and the revert puts them back. On by default, Options > Processing. The XMP sidecar is also read for the EXIF action (keywords, rating of a RAW file). | 3.0.0-rc.9 |
| **Same number for JPG + RAW pairs** (and XMP): optional box in Enumeration and EXIF, so `IMG_1234.JPG` and `IMG_1234.CR2` get the same number. | 3.0.0-rc.9 |
| **`%num%` counter in the EXIF action** (start, digits, increment, restart per folder), same settings as the Enumeration action. | 3.0.0-rc.1 |
| **ID3v2.2, 2.3 and 2.4 tags** for the MP3 action (the original only read ID3v1). | 3.0.0-rc.1 |

#### Working in the list

| What is new | Since |
|---|---|
| **History of the renamings**: every action of the batch run by Go is a *pass*; **Undo** (F12) goes back pass after pass (the original had one level), and the **History** button (Shift+F12) lists the passes of the session and goes back to a chosen one, undoing it and all the passes after it. Always linear, the last 50 passes are kept for the session. An option makes the Undo button open the history instead. | 3.0.0-rc.16 |
| **Hidden and system files** (`desktop.ini`, `.git`...) of an added folder are skipped by default (*Options > Files & Folders* to include them); a **Hidden files** button shows or hides those in the list, and while they are hidden no operation touches them. A warning is shown before a renaming if they are shown and the list holds some. | 3.0.0-rc.16 |
| **"Changed only" button**: hides the files whose name does not change in the preview (ideal to check the 2,000 names concerned in a list of 50,000). It is only a view filter: hidden files stay in the list, are renamed as usual, and cannot be hit by "Remove sel." or the move buttons. | 3.0.0-rc.9 |
| **Natural sort** in the files list (`file 2` before `file 10`), on by default; untick it to get the original alphabetical order. | 3.0.0-rc.7 |

#### Interface

| What is new | Since |
|---|---|
| **New-version check** (off by default): once a day, or on demand from the About window, the program asks GitHub whether a newer release exists and offers to open its page. Nothing else is sent. | 3.0.0-rc.16 |
| **Light / dark theme**: a toolbar button switches at once, and *Options > Display > Theme* can follow the system, force light or force dark (the log is readable in both). | 3.0.0-rc.14 |
| **"Modern" icon set** (default): 30 line icons drawn by the program, sharp on any screen and screen scaling, light and dark theme, greyed when disabled. Options > Display > Icon set offers it with the three classic sets (Scrows, Windows XP, Windows XP Large); the help compares the four. | 3.0.0-rc.12 |
| **Help rewritten and checked against the program**: Markdown pages (UTF-8, one table of contents per language), every option and action described, tables of tags and keyboard shortcuts, new screenshots of the real program in English and French, links between pages and sections verified. Croatian and Tamil show the English text for the rewritten pages. | 3.0.0-rc.12 |
| **Modern layout**, as an option (Options > Display): one main bar with tabs showing the number of files and actions, a prominent Go button, a bar per page, the new-name column visible by default, the system light or dark theme. The classic layout stays the default. | 3.0.0-rc.8 |
| **Single screen**: Files, Actions and Log all visible, in bands or in columns, movable splitters, remembered sizes. Idea: Antoine Potten. | 3.0.0-rc.8 |
| **Edit an action of the batch in place**: double-click the action to load its settings in the editor, then "Modify" (or "Validate / Cancel the modification"). | 3.0.0-rc.8 |
| **Portable mode**: an `antrenamer-qt.ini` file next to the program keeps all settings in that folder. | 3.0.0-rc.1 |
| **Ready for Windows 10/11**: paths over 260 characters, UTF-8, high-resolution screens, dark theme. | 3.0.0-rc.1 |
| **Explorer context menu** "Add to Ant Renamer Qt" on files and folders, sent to the window that is already open. | 3.0.0-rc.1 |

#### Platforms and distribution

| What is new | Since |
|---|---|
| **Linux**: `.deb` packages (amd64, arm64) and x86_64 AppImage. | 3.0.0-rc.2 |
| **Built-in help** in a program window (no external browser), with the table of contents of the original help. | 3.0.0-rc.3 |
| **Windows**: installer and portable zip. | 3.0.0-rc.1 |
| Official name **Ant Renamer Qt**, living next to the original (separate executable, settings and Explorer entry); `.arb` batches stay readable by both programs. | 3.0.0-rc.2 |

### Improvements

| Improvement | Since |
|---|---|
| **Robustness**: invalid regular expressions rename nothing, damaged MP3 tags (blank year, corrupt header) no longer cut names or crash, buttons are disabled during a renaming, `*.*` also matches files without extension, a language file with an error is reported instead of silently ignored (German is now fully translated). | 3.0.0-rc.13 |
| **Linux file names**: a name containing a colon or a backslash (`a:b.txt`) was cut at that character. On Linux only `/` delimits a path now; files inside a renamed folder follow it, `%folder-N%` and the `%count%` tags work, and "Detect absolute path" recognises a name that begins with `/`. | 3.0.0-rc.12 |
| **Guide for translators** (`docs/TRANSLATING.md`): the whole process of a `.lng` file, from the copy of `English.lng` to the pull request. | 3.0.0-rc.12 |
| **User guide and recipes brought up to date**: Windows / Linux differences, the options of every action, the new icon set. | 3.0.0-rc.12 |
| Actions editor: the long texts of the check boxes wrap to the next line when the panel is narrow (instead of being cut off with a scroll bar). | 3.0.0-rc.9 |
| Translations: a text appearing twice in the language files with two different translations got one or the other at random; the choice is now fixed. | 3.0.0-rc.8 |
| Files list: sorting by clicking a column header stopped working after the first click. | 3.0.0-rc.7 |
| Regular expressions with PCRE2, preview that reads the real file for the date / MP3 / EXIF actions, case-only renames done properly on case-insensitive volumes (see "Deliberate differences" in the presentation). | 3.0.0-rc.1 |
| Help: "Modern interface layout" chapter with screenshots; Files and Actions pages completed (English, French; Croatian and Tamil for the recent additions). | 3.0.0-rc.8 and later |

## Keeping this file up to date

This file only lists what changes in each version; it does not repeat the presentation of the project.

Every change visible to the user adds a line under a `## Upcoming` section at the top of the list (above the latest version).
When a version is published, that section takes its number. Keep [WHATS_NEW_fr.md](WHATS_NEW_fr.md) in step.
