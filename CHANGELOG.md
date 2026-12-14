# Changelog

All notable changes to the project are recorded in this file.
The project follows [Semantic Versioning](https://semver.org/) (the `VERSION` file at the repository root).

Original program: Antoine Potten ([Ant Renamer](https://www.antp.be/software/renamer/)).
C++/Qt 6 port and Linux port: Frédéric Biron ([morfredus](https://github.com/morfredus)).

## [Unreleased]

## [3.5.0] - 2026-12-14

Final version of 3.5.0. Everything the four betas brought (3.5.0-beta.1 to beta.4, below): presets for every action, the mask tags `%size%`, `%crc32%`, `%md5%`, `%sha1%`, the repair of badly encoded names, enumeration by letters, random names from chosen characters, portable mode fixes, the Linux ARM64 package built by the continuous integration, and the font and size of the options applied to the whole window at start-up.

### Changed

- `README` (EN, FR): the Download section lists the official channels (GitHub Releases, Flathub, and now the Microsoft Store, MSIX package signed by Microsoft) and the ALT Linux package, made by the distribution, which follows the final versions; the link to the personal openSUSE Build Service project (Fedora) is removed.
- Flatpak MetaInfo: release 3.5.0 dated 2026-12-14, with its description, and the screenshot links pinned to the tag `v3.5.0`.
- `README` (EN, FR): winget added to the Download section (`winget install morfredus.AntRenamerQt`, package merged on 2026-12-13, 3.4.0 tried by hand).

### Documentation

- About screenshots (English and French, light and dark) remade with version 3.5.0.
- `TESTED_PLATFORMS` (EN, FR): 3.5.0-beta.4 tried by hand on Windows 11 Home (setup downloaded from the release: font at start-up and on the fly, renaming, undo, history) and on Linux Mint (`.deb` and AppImage).

## [3.5.0-beta.4] - 2026-12-07

Fourth beta of 3.5.0: one fix, the font and size chosen in the options now apply to the whole window at start-up.

### Fixed

- The font and size chosen in the options are applied at start-up to the whole window (toolbars, tabs, lists), not only after a theme switch. The window was made with the default font and handed it to its children; the options are now loaded and the font applied before the window exists (`main.cpp`). Reported by @RobyOne77 (#90).
- Changing the font size in the options now updates the open window at once (toolbars, tabs, lists): the style sheet is set again when the font changes, as for the theme. Before, the new size only showed after a restart.

### Documentation

- About screenshots (English and French, light and dark) remade with version 3.5.0.
- `docs/TODO` (EN, FR): names too long for the destination (#88) split in two lots for 3.6.0 (warning and clear message first, shortening chosen by the user after), with the estimate.
- `docs/TODO` (EN, FR): portable zip that does not overwrite the user's settings (no `.ini` in the zip, another portable signal, backup of the `.ini` before it is rewritten) planned for 3.6 (#91, reported by @RobyOne77).
- `TESTED_PLATFORMS` (EN, FR): Fedora KDE 45, 3.4.0 Flatpak updated from Flathub and tried by hand.
- `TESTED_PLATFORMS` (EN, FR): 3.5.0-beta.3 has the same program code as 3.5.0-beta.2, so the tests of 3.5.0-beta.2 apply to it.

## [3.5.0-beta.3] - 2026-12-06

Third beta of 3.5.0: nothing changes in what the program does, the help warns about the length of file names in bytes. Same code as 3.5.0-beta.2.

### Documentation

- About screenshots (English and French, light and dark) remade with version 3.5.0.
- Help, pages "EPUB tags" and "MP3 tags" (EN, FR): note on the length of a name in bytes (255 bytes on most Linux file systems, 3 bytes per CJK character), with the check through Export preview → Text file. Suggested by @chcbz (#87, closed by this beta). Preview warning and fallback for names too long added to `docs/TODO` for 3.6 (#88).

## [3.5.0-beta.2] - 2026-12-05

Second beta of 3.5.0: the first one with changes in the program. Names can be reused and fixed more easily: presets for every action, new mask tags, repair of badly encoded names, enumeration by letters, and random names with chosen character sets (never the same name twice in a run).

### Added

- Translations: the new texts of 3.5 (presets and their names, number style, random character sets, encoding repair) are in the `<QtPort>` section of `English.lng` and in French (46 items); the Random names notes say that a name is never given twice. Other languages show them in English until a translator adds the keys.
- Presets shipped with the program, taken from the recipes of the user guide: spaces to underscores, suffix or prefix, remove the first characters, numbering (`File 001`, restart per folder, countdown, letters), dates in front, year/month folders, EXIF names, `Artist - Title`, anonymising, capital letters, lower case extension, and seven regular expressions (numeric prefix, multiple spaces, dots, swap Artist - Title, year first, camera number, text in brackets), those that name a file type working with any extension. A test applies every shipped preset to realistic names. They appear in the *Presets* list of each action, marked with a star, after your own; a preset of yours with the same name takes the place of the shipped one.
- Actions page: **Presets** under the settings of every action (except the multiple string replacement, which keeps its own sets): name the current settings, *Save*, pick the name later to get them back (the first, empty line of the list lets go of the chosen preset), *Delete*. Kept in the program settings, one list per action.
- Random names: new type *Characters drawn from a set*: digits, lower case, capital letters and your own characters, an option to leave out look-alike characters (`0 O o 1 l I`), a length (1 to 64) and a text before and after. Whatever the type, a random name is now never given twice in a run, even to files of different folders (a set that is too small makes the name longer). Saved in the batch file as `Digits`, `Lower`, `Upper`, `NoLookalike`, `Custom`, `Length`, `Prefix`, `Suffix`.
- Enumeration: the number can be written as letters (`A`, `B`... `Z`, `AA`, `AB`..., capital or lower case) instead of digits. *Start at* gives the first letter (27 = `AA`); *Number of digits* does not apply. Saved in the batch file as `Style`.
- Multiple string replacement: option *Repair names written in UTF-8 but read as ISO-8859-1* (`CafÃ©` becomes `Café`), done before the grid; a name that is not such a mistake is left alone. Saved in the batch file as `RepairEncoding`.
- New mask tags `%size%` (size in bytes) and `%crc32%`, `%md5%`, `%sha1%` (checksum of the content, lower case hexadecimal), available in every action that uses a mask. The file is read only when the tag is used.

### Fixed

- Modern layout, single screen (bands and columns): the three bands can always be resized. In a window that was not very high, the Actions band sat at its minimum height, so the Files and Log bands had nobody to take room from and their separators looked stuck; the minimum heights of the three bands are smaller (Files 90, Actions 175, Log 70 pixels). The sizes you choose were already kept in the settings, for both arrangements.
- Presets: the empty *Presets* field no longer shows a star before anything is chosen.
- Portable mode: the single-instance lock file is kept in the program folder (not the system temp folder), and the Explorer context menu can no longer be added (it writes in the registry); an existing entry can still be removed.

### Changed

- `docs/TESTED_PLATFORMS.md` and `_fr`: 3.5.0-beta.2 tried by hand on Windows 11 Home, Linux Mint 22.3 (`.deb`) and Fedora KDE 45 (AppImage).
- `.github/pull_request_template.md`: pull requests are pre-filled with a short checklist taken from `CONTRIBUTING.md`.
- `docs/TESTED_PLATFORMS.md` and `_fr`: 3.5.0-beta.1 tried on the Raspberry Pi 4 (Debian 13): the `.deb` of the release installed as an update over 3.4.0, program tried by hand.
- `docs/TESTED_PLATFORMS.md` and `_fr`: 3.5.0-beta.1 tried on Windows 11 Home: the update was reported by the program and installed over 3.4.0 with the setup.
- `docs/TODO.md` and `_fr`: brought in line with what is published (3.3.0, 3.3.1, 3.4.0, 3.5.0-beta.1), the 3.3 and 3.4 sections marked as published, the ARM64 CI job, the Microsoft Store submission, and two ideas studied on 2026-12-03 (GPG signature by the CI, build attestations).
- `README.md` and `_fr`: the release badge no longer counts pre-releases (`include_prereleases` removed), so it shows the last final release.
- `.gitignore`: the `build-store/` folder (Microsoft Store build) is ignored, so it cannot be committed by mistake.

## [3.5.0-beta.1] - 2026-12-03

First beta of 3.5.0. It changes nothing in the program: it checks the publication chain. The Linux ARM64 package is now built by the continuous integration on a real ARM64 machine, and the release script takes it from there instead of cross-compiling it on the developer's computer.

### Added

- CI: job `Linux ARM64 (build + tests)` on the `ubuntu-24.04-arm` runner: native build with `-Werror`, tests, arm64 `.deb` built, installed with `apt` and checked, artifact `linux-arm64-deb`. The arm64 package of a release no longer needs the cross build on the developer machine.

### Changed

- Screenshots: the four "About" pictures of `docs/screenshots` (English and French, light and dark) show version 3.4.0.
- Flatpak MetaInfo: the screenshots have a default image (English, no `xml:lang`) and a French one (`xml:lang="fr"`, from `docs/screenshots/French`), so a French user does not see none. The screenshot links point to the tag `v3.4.0` instead of `main`, so the pictures of the Flathub page no longer change by themselves.

## [3.4.0] - 2026-12-02

Final version of 3.4.0. Everything the two betas brought (3.4.0-beta.1 and beta.2, below): "choosing the files" (filter by name, the same choice when adding files, Find in the list, the filters on the command line), `--dry-run`, the Flatpak that no longer asks again for a folder already given, the help in English and French only. Since beta.2: only the release files (`TESTED_PLATFORMS`, MetaInfo, release notes, version).

### Changed

- `docs/TESTED_PLATFORMS` (EN, FR): Windows 11, `--dry-run` of 3.4.0-beta.2 tried on the test folders (a name already used, 7 files renamed with `-q` and put back with Undo).
- Flatpak MetaInfo: release 3.4.0 dated 2026-12-02, with the `--dry-run` line in its description.

## [3.4.0-beta.2] - 2026-11-30

Second beta of 3.4.0: `--dry-run` on the command line (idea and first version by fbrcrsi), the help in English and French only, and documentation (privacy policy, links to the community packages). The Flatpak MetaInfo has no release line for a beta.

### Removed

- Help pages in Croatian and Tamil (`app/help/*_hr.md`, `*_ta.md`, 42 files): they had become copies of the English pages. The help is now in English and French; users of the Croatian and Tamil interfaces see the English help, like every other language (`helpLanguageCode()` in `app/lngtranslator.cpp`). The interface texts (`Croatian.lng`, `Tamil.lng`) stay.

### Added

- AppStream metadata (`packaging/flatpak/fr.morfredus.AntRenamerQt.metainfo.xml.in`): donation link (GitHub Sponsors), shown by the AppImage catalog, GNOME Software, KDE Discover and Flathub.
- README (EN, FR), Download section: link to the community Fedora package on the openSUSE Build Service (not maintained by this project); same for the ALT Linux package (Sisyphus). `docs/TESTED_PLATFORMS` (EN, FR): that RPM (3.3.1) installed and tried on Fedora KDE 45 (renaming, sidecar files, Filter files, history and undo).
- Command line: `--dry-run` shows what a batch would rename (`old path -> new name` on stdout) without renaming anything, no window. Idea and first version by fbrcrsi (pull request #76).
- `--dry-run` also reports, on stderr and with the reason, what the real run would refuse: a name already used on the disk or given twice in the list (the first file takes it, in list order, as in a real run), an empty new name, a missing file (these are errors: exit code 1, as `-q` would give), an action that leaves a file alone (kept in the new `File::previewNote`) and hidden files. New `ren::dryRunPlan()` and `File::targetPath()` (shared with `File::rename()`), tested in `tests/test_core.cpp` and `tests/test_cli.cpp`.
- Privacy policy (`docs/PRIVACY.md`, `PRIVACY_fr.md`): what the program keeps on the computer (settings, undo history, optional log), the only network use (the optional update check, off by default) and the Microsoft Store. Needed as a public URL if the program is ever published in the Microsoft Store; linked from the README (EN, FR).

### Changed

- Help (EN, FR): `params_*` has an example of `--dry-run` with the output redirected, and `qt_*` lists `--dry-run` among the command-line parameters.
- `CONTRIBUTING` (EN, FR): the help is English and French only (the Croatian and Tamil pages are gone), and the branch convention is written down (`fix/`, `dev/`, `test/`; a feature goes to the current `dev/X.Y.0` branch, a correction to `main`).
- Flatpak MetaInfo: the 3.4.0 release line now has a `<description>` (the notes shown by Flathub, which said "No changelog provided" for 3.3.1) and a link to the release page; `BUILDING` (EN, FR) asks for it at each release. The date is a placeholder to set when the tag is made.
- Documentation: the 3.4 features are now in every place that describes the program: `params_*` (EN, FR: a section "Choosing the files" for `--filter-*` and `--log-keep`, exit code 4), `log_*` (`--log-keep`), `qt_*` (news: only some files when adding, Find in the list, command-line filters), `files_*` (Find in the list, with its picture) and `addfiles_*` (the "Only files named" line, with its picture), `README` and `PRESENTATION` (EN, FR), `USER_RECIPES` (EN, FR: recipe 6.7), `ARCHITECTURE` (EN, FR) and `BUILDING` (EN, FR).
- Screenshots: the Filter files dialog of the help (`filter_dialog_en|fr.png`) and of `docs/screenshots` (light and dark, English and French) shows the new Name criterion; new help pictures `find_dialog_en|fr.png` and `adddialog_en|fr.png`. `ANTREN_DIALOG=find` and `ANTREN_DIALOG=adddialog` (`app/devaids.cpp`) open the two new windows for `make-help-screenshots.sh`.

## [3.4.0-beta.1] - 2026-11-28

First beta of 3.4.0, "choosing the files": a filter by name (masks or a regular expression), the same choice when adding files, a Find window for the list, and the filters on the command line. The Flatpak package also stops asking again for the folders it was already given (the Flatpak is only published with final versions).

### Added

- Filter files: a **name** criterion, a list of masks (`*.jpg;IMG_??.png`) or a regular expression, not case sensitive unless ticked. It joins the date, the time of the day and the size (`NameFilter` in `core/ren_files.h`, shared with the next item). A folder is judged on its name too. A regular expression that does not compile is refused with the reason.
- Add folders and the drag and drop window: an "Only files named" line adds only the files whose name fits (masks, or a regular expression with its box ticked). Not remembered for the next addition, so that no file is left out by a forgotten mask.
- Find in the list (Ctrl+F, and the right-click menu): a small window that stays open, finds the files whose name, folder, modification date or creation date contains the text (dates as `2024-05-01` or `14:30`, or as the system shows them). Next / Previous select the matches one by one, Select all selects them together.
- Command line: the filters, applied once all the paths are added: `--filter-name`, `--filter-regex`, `--filter-case`, `--filter-date`, `--filter-from`, `--filter-to`, `--filter-time-from`, `--filter-time-to`, `--filter-min-size`, `--filter-max-size`, and `--filter-remove` to take out what matches instead of keeping it. A value that is not understood stops the run with exit code 4, before anything is renamed.
- Command line: `--log-keep ok,error,unchanged` chooses what the log file saved by the options keeps (successes, errors, unchanged files); the window's own log filter stays separate.

### Changed

- Flatpak: a folder already given to the program (the system keeps it between sessions) is no longer asked again. A file or a folder dropped, or a file chosen with the file picker, that lies inside such a folder is reached through it, writable, with no question (`grantedPortalPath` in `app/mainwindow_files.cpp`: it looks at the folders the sandbox sees under `$XDG_RUNTIME_DIR/doc/` and matches their real path, read from the xattr `user.document-portal.host-path`; only the folders the sandbox can write to count, so a dropped folder, given read only, is not taken for a granted one; the deepest folder wins). The question and the folder picker only appear for a folder not given yet. Nothing changes for Windows, the `.deb` and the AppImage.
- `AR_DEBUG_DROP=1` now also logs every path received by a drop (exists, folder, given alone through the portal), whichever way it arrives (list, window, Explorer menu).

## [3.3.1] - 2026-11-25

Corrective version of the Flatpak package. 3.3.0 asked for `--filesystem=home` to rename files given one by one; Flathub refused that permission. The package now has no access to your files except what you give it: a file or a folder given by drag and drop or by the file picker is asked for again with the system folder picker, which keeps the permission. Nothing changes for Windows, the `.deb` and the AppImage.

### Fixed

- Flatpak: `--filesystem=home` removed from the manifests (`packaging/flatpak/*.yaml`, refused by the Flathub reviewer), so the sandbox has no view of the home folder. Files given one by one (drop, file picker) are still renamed: the program asks for the folder that contains them with the FileChooser portal (the system keeps the permission), and the files are then reached through that folder. A dropped folder is asked again the same way (the file manager gives it read-only and for the session only). If the question is declined, nothing is changed and the rename of a file given alone stays refused. This keeps what 3.3.0 fixed (3.2.0 lost the files given alone: see 3.3.0).
- Flatpak: the picker is asked of the FileChooser portal directly (D-Bus, option `current_folder`) and opens on the real folder, read from the xattr `user.document-portal.host-path` of the entry (Qt drops a start folder that does not exist in the sandbox). Falls back to the Qt dialog.
- Flatpak: a drop whose paths the sandbox cannot see (a file manager that sends host paths) now gets a message instead of nothing. `AR_DEBUG_DROP=1` logs what a file manager sends and the folder the picker starts on.

### Changed

- French translation of every message of the Flatpak handling (`QtPort` of `English.lng` and `French.lng`: 6 new texts, among them the warning of 3.3.0, which was shown in English).
- Documentation: `USER_GUIDE` (EN, FR: the Flatpak limit rewritten), help `addfiles` (EN, FR, HR, TA), `ARCHITECTURE` (EN, FR), `WHATS_NEW` (EN, FR), `TESTED_PLATFORMS` (EN, FR), history pages (EN, FR, HR, TA), `TODO` (EN, FR), MetaInfo (release 3.3.1), `VERSION`, release notes `docs/release-notes/3.3.1.md` (EN, FR). Before submitting to Flathub: set `tag` and `commit` of the main manifest to the tag of this version.
- AppStream developer name (`packaging/flatpak/fr.morfredus.AntRenamerQt.metainfo.xml.in`): "morfredus" instead of "Frederic Biron" (shown by the software centers; the licence texts and copyright lines are unchanged).
- CI (`.github/workflows/build.yml`): every push to `main` builds again, the `gate` job is removed. With the gate, the squash merge of the 3.3.0 branch built nothing, and the release script found that run (same commit as the tag, no `windows-dist` artifact) instead of the run of the tag.

## [3.3.0] - 2026-11-24

Final version of 3.3.0. Everything the betas brought (3.3.0-beta.1 and beta.2, below): Filter files, the undo of copies, the undo history shared with a silent run, Set dates from EXIF with the sidecar files following their picture. Since beta.2: a serious Flatpak problem found on Fedora KDE and fixed (files given one by one to the sandbox could not be renamed and disappeared), the manifests ask for `--filesystem=home`, advice for synchronized folders, and the documentation and screenshots brought up to date.

### Fixed

- Flatpak: files given one by one (dragged from the file manager, or chosen with the file picker) could not be renamed (reported on Fedora KDE with 3.2.0), and worse, they vanished: the document portal wrote a hidden `.xdp-...` copy, deleted the original, then failed on the last step, while the program said "0 renamed". The sandbox sees such a file alone in `/run/user/<uid>/doc/<id>/`. The rename of such a file is now refused before anything is touched, and a warning is shown when they are added; a folder given to the program (Add folders, or dragged) works. `USER_GUIDE` (EN, FR) says so too. The manifests now ask for `--filesystem=home` (a renamer creates files next to the ones it is given): with it, files given one by one in the home folder are renamed like the others (tried on Fedora KDE: drop and file picker, files and folders, sidecars, undo); the refusal and the warning remain for the places the program cannot write (another disk, `/media`). To recover files already hit: show the hidden files (Alt+.) in the folder and copy the `.xdp-<new name>.<ext>.<random>` files to their name.

### Changed

- Documentation brought up to date for 3.3.0 (the code is frozen for the final version): `README` (EN, FR: EPUB, filter and dates in the description, Flathub in the download section, `packaging/` in the layout, the new parameter), `USER_GUIDE` (the program no longer "never modifies the dates": the modification date can be set on request; the undo of copies; Flatpak; limits of the dates function), `USER_RECIPES` (new recipes 3.8 "Put the shooting date back on copied photos" and 3.9 "Keep only the photos shot between two times"; the history is no longer said to be lost when the program is closed), `PRESENTATION` (what was added: EPUB action, Filter files, Set dates from EXIF, undo of copies, Flatpak; the requests it answers; tests and known limits; the sizes of the code), `TRANSLATING` (about 170 added texts), `BUILDING` (the two screenshot scripts, `ANTREN_DIALOG` values).
- Help (EN, FR, HR, TA; HR and TA carry the English text of the pages written for Ant Renamer Qt): `files` (the Filter files button in the list of commands, anchors `#filter` and `#setdates`, a picture and a description of the table for each of the two dialogs, "Set dates from EXIF" in the right-click menu sentence; the Set dates section also in HR and TA), `params` (`--set-dates-from-exif`), `qt` (news: Filter files, Set dates from EXIF), `what` ("It will not modify files' date & time" was no longer true, and the history was said to be lost when the program is closed and not to remove the copies: both corrected).
- Screenshots remade with the current program: `docs/screenshots` (English and French, light and dark: 26 each, with the new `filter-dialog-*` and `set-dates-*`) and the pictures of the help (`app/help/img`: the pages, the options, the toolbar strips, which now show the Filter, History and theme buttons; new `filter_dialog_*` and `setdates_dialog_*`). `icons_sets.png` is unchanged (no new icon). The four About screenshots (EN, FR, light and dark) were remade on Linux for 3.3.0 with the program itself (`ANTREN_SHOT`, `ANTREN_DIALOG=about`, offscreen): same size and content as the Windows ones, only the font differs (Noto Sans instead of Segoe UI).
- Scripts: `scripts/windows/make-screenshots.sh` (`--only dialogs`, the preview hint of the classic layout is switched off in the temporary settings, so the Preview column is filled), new `scripts/windows/make-help-screenshots.sh`, `make-help-crops.py` and `make-sample-dates.py`. Developer aid: `ANTREN_DIALOG=filter` and `setdates` (`app/devaids.cpp`).
- "Set dates from EXIF" dialog: wider (1000 x 480 pixels, first column 330) so that the longest result ("sera modifiée, avec 2 fichier(s) associé(s)") is not cut in French. The only change visible to a user since 3.3.0-beta.2.
- `VERSION`, history pages (EN, FR, HR, TA), `WHATS_NEW` (EN, FR), `USER_GUIDE` (EN, FR), MetaInfo (release 3.3.0): 3.3.0. Release notes `docs/release-notes/3.3.0.md` (EN, FR).
- Flatpak manifests (`packaging/flatpak/*.yaml`): `--filesystem=home`, with the reason written next to it. Before submitting to Flathub: set `tag` and `commit` of the main manifest to the tag of this version.
- `USER_GUIDE` (EN, FR): advice for synchronized folders (pCloud, Dropbox, Nextcloud, OneDrive, Syncthing, network disk): pause the synchronization before a renaming, or work on a copy. Flatpak limit rewritten (home folder, other disks, network shares).
- Help `addfiles` (EN, FR, HR, TA): the Flatpak paragraph says that the program sees the home folder only.
- Tests: `isPortalSingleFile` (only a file given alone through the document portal is refused; ordinary paths of every system are left alone).

## [3.3.0-beta.2] - 2026-11-23

Second pre-release of 3.3.0. The new function of the cycle: set the modification date of photos from their EXIF shooting date, with the sidecar files following their picture and safeguards against falsifying originals. Everything of the first beta is still there (Filter files, the undo of copies, the history shared with a silent run).

### Added

- Set dates from EXIF (right-click menu of the list): the modification date of the files becomes their EXIF shooting date (the oldest request of the forums: photos that were copied and whose date was overwritten). A deliberate choice, with safeguards, because the originals of photos must not be falsified by accident:
  - Never automatic and never on by default: a table shows the old and the new date of every file, the safeguards are written out, and nothing happens before the "Set the dates" button is pressed (Cancel is the default button).
  - The date comes from the file itself (EXIF `DateTimeOriginal`, or the XMP sidecar): no date typed by hand, none invented. A file without an EXIF shooting date, a date of 0000:00:00, a folder and a hidden file are left alone, and the log says why. Only the date of the file system changes: the content of the file, its EXIF data and its tags are not touched. Only the modification date (the creation date cannot be changed the same way on Linux). On Windows the date is set through a handle that only asks for the right to write attributes (not the content), so a read-only file or one another program keeps open gets its date too (a first try opened the file for writing and was refused: "Accès refusé" on every photo of a real folder).
  - The sidecar files follow their picture, as for a renaming (option "Rename sidecar files"): the `.xmp`, `.dop`... and the RAW of a picture get the same date (and the sidecars of that RAW, `IMG.DNG.xmp`), a sidecar that is in the list too is left to its picture ("follows its picture"), and a picture that already has the right date still gets its sidecars aligned. A sidecar that cannot be changed is only mentioned, it never fails the picture. The undo puts the old dates of the sidecars back (`Move::sidecarDates`, key `sidecarDates` of the history file).
  - The log keeps the old and the new date of each file, and the history can undo it (one pass; the undo puts the old date back and refuses a file whose date or size changed since).
  - Command line: `--set-dates-from-exif` replaces the renaming. With `-g` or `-q` it runs at once (the option is the explicit consent), alone it opens the window with the table. The documentation says that the modification date is not a proof of authenticity and that, for originals that are evidence, one should work on copies.
  - Code: `ren::shootingDate()`, `ren::planDate()` (what would be done, without touching anything), `File::setModifiedDate()` / `undoDate()`, `FileList::setDatesFromExif()` and `Op::SetDates` in `core/`; `Move::date` and `Move::oldMtime` (keys `date` and `oldmtime` of the history file; older files load as before); `MainWindow::setDatesFromExif()`. New language keys `date*` (English and French). Test: `tests/date_check.h`.

### Fixed

- `.deb` package (`scripts/linux/package-deb.sh`): the `Homepage` field of the control file pointed to the site of Antoine Potten, so the software center of Ubuntu showed it as the developer's website. It now points to the repository, `https://github.com/morfredus/ant-renamer-qt`. The credit to the original program stays in the copyright file (`Source`) and in the description.

### Changed

- CI (`.github/workflows/build.yml`) triggers: a push to a `dev/**` or `fix/**` branch now builds (before, the only feedback was at the tag, too late to correct without making the tag again); a push to `main` builds only when it is a merge, i.e. a commit with two parents (a `git merge --no-ff` of a dev branch, or the "Create a merge commit" button), tested by a small `gate` job that the three build jobs wait for; a commit pushed straight to `main` (one parent), a fast-forward and a squash build nothing. Pull requests, tags `v*` and the manual run are as before.
- CI (`.github/workflows/build.yml`, Linux job): `appstreamcli validate --no-net` on the AppStream file generated by the build (`build/app/fr.morfredus.AntRenamerQt.metainfo.xml`, the one the `.deb`, the AppImage and Flathub ship), so an invalid MetaInfo stops the build instead of showing up at Flathub. The metainfo of the 3.3.0-beta.1 AppImage was checked by hand and passes (`--pedantic` only notes the capital letters of the component ID, which is the Flathub ID).
- `VERSION`, history pages (EN, FR, HR, TA), `WHATS_NEW` (EN, FR), `USER_GUIDE` (EN, FR): 3.3.0-beta.2. Release notes `docs/release-notes/3.3.0-beta.2.md` (EN, FR). The TODO (EN, FR) says that the dates of the files are done and that the metainfo of the AppImage was checked (`appstreamcli validate` passes). The MetaInfo file does not list pre-releases: the line of 3.3.0 goes in before its tag.

## [3.3.0-beta.1] - 2026-11-22

Pre-release of 3.3.0, first of the cycle (there is no 3.2.1: its corrections are in 3.3.0). A way to filter the files of the list by date, time of the day and size, an undo that deletes the copies it made, and an undo history that survives a silent run beside an open window.

### Added

- Filter files (a funnel button in the files toolbar, shortcut F4, and the right-click menu of the list): keeps, or removes, the files that match a period (from / to), a time of the day (from / to, across midnight too) and a size (at least / at most), all the ticked criteria together, on the modification date, the creation date or the EXIF shooting date (else the modification date). A size limit does not concern folders, a file without a creation date never matches. The files are only taken out of the list.
  - Correcting and clearing: the dialog shows the last criteria again and, when the last filter took files out, offers (ticked) to put them back first, each one right after the kept file that was before it (at the end if that file is gone); a "Clear the filter" button, or no criterion ticked with the put-back choice ticked, gives every file back. "Remove all" forgets the files a filter took out. With no file and nothing to put back, a message asks to add files.
  - While a filter hides files it is shown: the file count at the bottom turns orange and says how many are hidden ("12 files, 340 hidden by the filter"), and the Filter button stays pressed with a tooltip that says how to correct or clear the filter.
  - Code: `ren::FileFilter` in `core/ren_files.*`, `FilterDialog` in `app/dialogs.*`, `MainWindow::filterFiles()`, `insertFileAt()`, `showFilterState()`; icon `TbFilter` drawn in code. Twenty-one new language keys (`filter*`, English and French; the other languages show English). Tests: `tests/filter_check.h` (the engine) and `test_filter_dialog` (the dialog: it segfaulted while the first version kept an `std::initializer_list` whose array was gone in a lambda; fixed before this release). Help (files page and shortcuts, EN, FR, HR, TA), USER_GUIDE and WHATS_NEW (EN, FR). The same filters on the command line are planned for 3.4.

### Fixed

- History and `-q`: a silent run (`-q`) while the window is open no longer erases the passes of the other, and the window no longer erases the passes of the `-q` run. Before writing the history file (under a lock file, `<history>.lock`), before undoing and when the window is activated again, the window takes in the passes it has never seen (`Journal::mergeFromJson`, placed by date); a pass undone or forgotten in the window is not brought back. Test in `test_core`.
- Undo and "Copy instead of rename": the copy is now recorded in the history (`Move::copy`, key `copy` in the history file; older files load as before). Undoing the pass deletes the copy if it is unchanged (same size and date as right after the copy), and puts the list entry back on the original; a copy changed since is kept, with the message "The file was changed after the renaming", and the pass stays. The original is never touched. New keys `undoCopyDeleted` and `undoCopyNotDeleted` (English, French; the other languages show English), test in `test_core`, USER_GUIDE (EN, FR).

### Changed

- `VERSION`, history pages (EN, FR, HR, TA), `WHATS_NEW` (EN, FR), `USER_GUIDE` (EN, FR), the shortcut tables (F4): 3.3.0-beta.1. Release notes `docs/release-notes/3.3.0-beta.1.md` (EN, FR). `BUILDING` and `ARCHITECTURE` (EN, FR): the new test and the new parts of the engine and the application. `docs/TESTED_PLATFORMS.md` (EN, FR): what was tried by hand.
- TODO (EN, FR): updated to 2026-11-22 and reorganised by priority (functional problems, then forum requests, then the rest), the roadmap said to be not frozen, numbered pre-releases between the first and the final version. The 3.2.1 plan is folded into 3.3 (corrections, file dates, filters); the dates of the files are limited to bringing the modification date back in line with the EXIF shooting date, written as a deliberate choice with safeguards against the falsification of photo originals; the tag to place the number of duplicate names, and the numbering of duplicates in every action, are set aside; choosing the files moves to 3.4 and the later versions shift by one.
- `WHATS_NEW` (EN, FR): a line in the 3.2.0 section says that the application is on Flathub (the package is built from the 3.2.0 sources).
- Flatpak manifests (`packaging/flatpak/fr.morfredus.AntRenamerQt.yaml` and `.local.yaml`): build with `buildsystem: cmake-ninja` (`RelWithDebInfo`) instead of hand-written CMake commands, as asked by the Flathub reviewers; the local manifest builds like Flathub does.
- AppStream file (`packaging/flatpak/fr.morfredus.AntRenamerQt.metainfo.xml.in`): release 3.2.0 (2026-11-20) listed; it was missing, so Flathub would have shown 3.1.1 as the latest version. Pre-releases are not listed there: the line of 3.3.0 goes in before its tag.
- CI (`.github/workflows/build.yml`): no build on a push to `main` any more. A release made three runs for the same commit (pull request, push to `main`, tag); it now makes two (pull request, tag). `workflow_dispatch` is kept to build by hand. `docs/BUILDING.md` and `BUILDING_fr.md` say so.
- Developer aid `ANTREN_MISSING=1` also builds the Filter files dialog.

## [3.2.0] - 2026-11-20

Final version of 3.2.0: the code of 3.2.0-beta.3, unchanged. Everything the betas brought (3.2.0-beta.1 to beta.3, below): the "Use EPUB info" action, the Flatpak and documentation changes, no empty-looking names (EPUB, MP3, EXIF), the Explorer menu asking what to add, files left alone shown in orange in the preview, the help and credits cleaned up, links to the online help.

### Changed

- `VERSION`, history pages (EN, FR, HR, TA), `WHATS_NEW` (EN, FR), `USER_GUIDE` (EN, FR): 3.2.0. Release notes `docs/release-notes/3.2.0.md` (EN, FR).

## [3.2.0-beta.3] - 2026-11-18

Pre-release of 3.2.0: no file is renamed to an empty-looking name any more (EPUB, MP3, EXIF) and a file left alone is shown in colour in the preview, the Explorer menu asks what to add like a drop, and the help and credits of 3.2.0-beta.2 are cleaned up.

### Added

- Links to the online help (`https://morfredus.fr/ant-renamer-qt/aide/`, English: `https://morfredus.fr/ant-renamer-qt-en/help/`): in the About window (General tab, line "Online help:", `app/dialogs.cpp`; key `onlineHelp` in `English.lng` and `French.lng`, the other languages show it in English), in `README.md` and `README_fr.md` (with the note that a PDF of the complete help can be downloaded from the online help) and in `docs/PRESENTATION.md` and `PRESENTATION_fr.md`.

### Fixed

- `core/ren_actions.cpp`: `r` in `ActionMP3`, `ActionExif` and `ActionEpub::makeNewName` is no longer `const` (clang-tidy `performance-no-automatic-move`, which failed the Linux CI job of the first 3.2.0-beta.3 commits: a const local prevents the automatic move of `return r;`).
- EPUB, MP3 and EXIF actions: a file whose tags give no letter or digit in the new name (blank title and author, an empty ID3 tag, no EXIF value asked by the mask) was renamed to something like `- .epub` or ` - .mp3`, the same useless name for every such file. It is now left alone, with the line "No usable tag: the new name would be empty" in the log (`hasContent` in `core/ren_actions.cpp`; key `straeNoUsableTag` in `English.lng` and `French.lng`, the other languages show it in English). A name with a tag that is there (`%lang%`, a year...) is still made. Test in `tests/epub_check.h`. Found with the new test folders 10, 15 and 16 (broken and absurd e-books, MP3 and pictures).
- Help (EN, FR, HR, TA): the comparisons with the original program are removed: the sections "Corrections compared with 2.13" and "Small differences to know" of the `qt` page, and the "like in Ant Renamer 2.07" wording of the command-line page (the way a name given without `-a` is handled is unchanged and stays described).
- Help (EN, FR, HR, TA), review of what is obsolete: the first-person voice of the original author is made neutral (`what`: "As I said"; `actions`: "I recommend"; `format`: "I'll give you some examples"), the main window page says Ant Renamer Qt, and the "Send to" paragraph of the command-line page now says to press Windows+R and type `shell:sendto` (instead of Start > Run > `sendto`) and to place a shortcut to `antrenamer-qt.exe`.
- Help, About page (EN, FR, HR, TA) and Credits tab of the About window: the thanks of the original program (Sebastien Buysse, Gregory Zicot, Michel Potten, "all the people that sent me suggestions") are removed; "Thanks to" now names Antoine Potten (author of the original program) and 大眼仔~旭 (update of the Chinese (Simplified) translation). The Scrows and Windows XP icon sets, still shipped, are credited as text, without link ("Icons").
- Translations: keys `icons`, `thanksAuthorOriginal` and `thanksChineseUpdate` in `English.lng` and `French.lng` (the other languages show them in English); the key `andAllThePeople` is no longer used.
- Help, command-line page (EN, FR, HR, TA): the examples used `Renamer.exe`, the name of the original program; they now use `antrenamer-qt.exe` (Linux: `antrenamer-qt`).
- Help, About page (EN, FR, HR, TA): the links of the default toolbar icons (Scrows) and of the Windows XP toolbars, which no longer exist, and the list of the components of the original program (JVCL, CorelButton, Toolbar2000, VirtualTreeview, Tnt Unicode Controls, dEXIF, TRegExpr) are removed; the section is now "Components and tools", with what the port really uses: Qt 6, GCC and MSYS2, CMake and Ninja, Inno Setup, linuxdeploy, Flatpak and the KDE runtime, clang-tidy, GitHub Actions, GnuPG. The Credits tab of the About window lists the same tools (`app/dialogs.cpp`).
- Help, page "About the author, credits & links" (EN, FR, HR, TA): the sentence "At first, I made this program because the only file renamers that I found were shareware" was the original author's, not the reason of this port; it is replaced by the real origin of the port (diamond characters in the interface of the original program on Windows 11 with the option "Beta: Use Unicode UTF-8 for worldwide language support" turned on). The first lines now say that the original program Ant Renamer was created by Antoine Potten with Borland Delphi 7 and that its code is free, and that Ant Renamer Qt is a port based on this free code, instead of "This program has been made by Antoine Potten".
- Help not found: the "Open the program's web site instead?" box opened the web site of the original program (`antp.be`); it now opens the online help of Ant Renamer Qt, `morfredus.fr/ant-renamer-qt/aide/` for the French help and `morfredus.fr/ant-renamer-qt-en/help/` otherwise (`app/helpwindow.cpp`); the question of the box is now "Open the online help instead?" (`English.lng`, `French.lng`; the other languages keep their older wording, "web site of the program", until updated).

### Changed

- Explorer menu "Add to Ant Renamer Qt" (and a launch given only paths: "Open with", Linux `%F`): the window of the drop (files, folders, subfolders, hidden files, "Do not show this window again") is now shown, instead of adding everything silently with the saved options. Explorer starts one process per selected item, so the paths are collected for 400 ms and the question is asked once (`addShellPaths` and `importShellPaths` in `app/mainwindow_files.cpp`). With "Do not ask" ticked in the Options, nothing is asked and selected files are always added, as before. It was not a bug: the menu never asked since 3.0.0-rc.1.
- Preview: a file that is left alone (no usable tag, hidden, refused by the action) is shown in orange (lighter on a dark theme) instead of an empty "new name" cell that looked like a bug (`markRefusedRow` in `app/mainwindow_internal.h`; a refused preview now marks its file with the state Info, without a log text, in `core/ren_actions.cpp`). Looked at in a screenshot of the built program on the e-book test folder.
- Help (EN, FR, HR, TA): the "Add files" page and the option "Do not ask what to do" say that the Explorer menu asks like a drop; `USER_GUIDE` (EN, FR) too.
- Help: two new pages, "MP3 tags" (`mp3_tags_*.md`) and "EPUB tags" (`epub_tags_*.md`), next to the page of the EXIF, IPTC and XMP tags: the tags, where each value comes from, good to know, examples of masks. Linked from the table of contents, the `actions` and `format` pages, and the "Help" link under the parameters of the MP3 and EPUB actions (`app/actionpanel.cpp`). EN and FR written, HR and TA carry the English text until translated.
- `docs/TESTED_PLATFORMS.md` (EN, FR): 3.2.0-beta.2 tried on Windows 11 (Lenovo Legion), Windows 10, Fedora (Flatpak), Linux Mint (MacBook Pro, `.deb` and AppImage) and Raspberry Pi 4 (arm64 `.deb`).

## [3.2.0-beta.2] - 2026-11-15

Pre-release of 3.2.0: fixes the build error of 3.2.0-beta.1 reported by the Linux CI job (static analysis).

### Fixed

- `core/ren_epub.cpp`: `kMaxEntry` is computed in `qsizetype` (clang-tidy `bugprone-implicit-widening-of-multiplication-result`, which failed the Linux CI job of 3.2.0-beta.1).

## [3.2.0-beta.1] - 2026-11-15

Pre-release of 3.2.0: the EPUB action, and the Flatpak and documentation changes since 3.1.2-beta.5.

### Added

- New action 14 `Epub` ("Use EPUB info"), with its own page in the Operations list (separate from EXIF): masks `%author%` (several authors joined with ` & `), `%title%`, `%year%`, `%publisher%`, `%lang%`, `%isbn%`, `%series%`, `%seriesnum%` plus `%name%`, `%ext%`, `%folderN%` and `$if`; option for a two-digit series number. Saved in jobs as `<Epub Mask=... TwoDigit=...>`. `core/ren_epub.h/.cpp`: ZIP central directory reader and a small inflate (no new dependency), `META-INF/container.xml` then the OPF file (Dublin Core, Calibre series and EPUB 3 collection). `tests/epub_check.h` builds real ZIP files (deflated and stored) and checks the reader, the action and hostile input. `docs/ARCHITECTURE`, `USER_GUIDE`, `WHATS_NEW` (EN, FR) updated; the number of actions is now 15.
- EPUB action, notes under the parameters: example of a mask with `$if` that avoids a dangling hyphen when the e-book has no series number (`%author% - %title%$if(%seriesnum%, - %seriesnum%,)%ext%`).
- Help (`actions`, `format`, `what`, in EN, FR, HR, TA; HR and TA carry the English text until translated): new section "Use EPUB info", EPUB tags in the tags table. `English.lng` and `French.lng`: keys for the EPUB page (list entry 14, mask, two-digit option, notes, description); the other languages stay in English until a translator adds them. `docs/TRANSLATING` (EN, FR): 15 actions.
- Help: the EPUB action is also mentioned in `qt` (what is new compared with the original) and in `what` (what the program reads, known limits), in EN, FR, HR, TA.

### Removed

- Unused CMake option `ANTREN_INSTALL_DESKTOP_ID` (`CMakeLists.txt`): nothing read it; `ANTRENAMER_DESKTOP_ID` is the variable in use.

### Changed

- Flatpak manifests (`fr.morfredus.AntRenamerQt.yaml`, `.local.yaml`): `-DANTRENAMER_DESKTOP_ID=fr.morfredus.AntRenamerQt` is no longer passed to CMake, so the desktop file and the icons are installed under their plain names (`antrenamer-qt`), and `rename-icon: antrenamer-qt` and `rename-desktop-file: antrenamer-qt.desktop` make `flatpak-builder` rename them to the app id (Flathub review). To check on a build: the `Icon=` line and the `launchable` of the installed MetaInfo.
- `docs/TESTED_PLATFORMS.md` (EN, FR): 3.1.2-beta.5 installed from the published installer on Windows 11.

## [3.1.2-beta.5] - 2026-11-14

Pre-release of 3.1.2: the new-version window, the UCRT64 toolchain and the clean-up since 3.1.2-beta.4.

### Changed

- Windows toolchain: MSYS2 `UCRT64` instead of the deprecated `MINGW64` (CI `msystem`, packages `mingw-w64-ucrt-x86_64-*`, `deploy-mingw.sh`, `vscode-mingw.ps1`, BUILDING and README). On trial in the branch `test/ucrt64`: the CI warning is gone and the installer built by the CI was installed and tried on Windows 10 22H2; the portable zip and a pre-release remain to be tried before a final version. `vscode-mingw.ps1` now resets a `build-mingw` folder configured with another MSYS2 environment (an old MINGW64 build folder is not reused with UCRT64).
- Comments cleaned up in the code, scripts, CI and Flatpak files (history of the Delphi port, restated code and long narration removed, the rest shortened, all in English); local Flatpak manifest aligned with the main one; a few wordy phrases removed from the docs (README, PRESENTATION, TESTED_PLATFORMS); unused `#include` lines removed from the `.cpp` files.

### Added

- New-version window: it shows the release text ("What changes", the half in the interface language, without the list of downloads) before asking whether to open the download page, so that the user sees what changes first. `ren::Release` carries the `body` of the GitHub release (`core/ren_update.*`); `reportUpdate()` (`app/updatecheck.cpp`) draws the window. Text added to `English.lng` and `French.lng`. The release text must therefore keep its English half, then `---`, then its French half (as `docs/release-notes/*.md` already do).

## [3.1.2-beta.4] - 2026-11-14

Pre-release of 3.1.2: the fixes and the Flatpak work made since 3.1.1.

### Removed

- Code signing policy pages (`docs/CODE_SIGNING_POLICY.md`, `_fr`) and the SignPath paragraph of the READMEs: the SignPath Foundation declined the application on 2026-11-13 (not enough public visibility yet), so the attribution line and the policy no longer apply. The READMEs and the 3.1.1 release notes now say that the Windows files are not digitally signed. The version information added to the program and the installer stays.

### Fixed

- Flatpak without `--filesystem=host` (requested by the Flathub reviewer): files dropped from the file manager were not added any more, the host paths of the drop being invisible in the sandbox. The drop now also reads the portal formats (`application/vnd.portal.filetransfer`, `application/vnd.portal.files`) and exchanges the key for readable paths through the document portal (D-Bus `FileTransfer.RetrieveFiles`, `droppedPaths()` in `app/mainwindow_internal.h`). Linked with Qt6::DBus on Linux only; elsewhere the URLs are used as before. Tried on Fedora with the Flatpak built from the 3.1.2-beta.4 sources: drag and drop, renaming and history.
- "Select folders to add": in a Flatpak (`/.flatpak-info` present) the file system tree shows nothing of the host, so the dialog opens the portal folder picker at once and lists the chosen folders. On Windows and on Linux outside Flatpak the tree is back, as before 3.1.2-beta.2 (`app/dialogs.cpp`).
- Linux (GNOME, Wayland): the dock showed a generic icon. The program now declares its desktop file id (`antrenamer-qt`, or the Flatpak app id from `FLATPAK_ID`), which the desktop uses to find the icon (`app/main.cpp`). Not shown to be needed yet: the Flatpak built from the sources on Fedora (GNOME) displayed the right icon, but its build without this change was not compared. An AppImage that is not integrated into the system (no `.desktop` file installed) keeps the generic icon, as for any AppImage.
- First start after a Windows installation showed the classic layout instead of the modern one when a box of the "New-version check" group had been ticked in the installer: it writes `checkUpdates` / `checkPrereleases` in `antrenamer-qt.ini`, and the program took the file for existing settings. These two keys no longer count (`AppOptions::load()` in `app/appsettings.cpp`).

### Changed

- Texts of the new Add folders buttons ("Add folder...", "Remove selected") added to `English.lng` and `French.lng` (`<QtPort>`; the other languages show them in English until translated). Help page "Adding files & folders" (EN, FR; HR and TA as English copies) explains the Flatpak window; WHATS_NEW (EN, FR) and TESTED_PLATFORMS (EN, FR) updated.
- `docs/TESTED_PLATFORMS.md` (EN, FR): Fedora Workstation 45 added (3.1.1 AppImage, Flatpak built from the 3.1.2 sources) and Windows 10 22H2 (3.1.1, installer: installation, start, renaming); the Flatpak of the Flathub test build (3.1.1) installed and run on Fedora (x86_64) and on the Raspberry Pi 4 (arm64).
- `docs/TRANSLATING.md` (EN, FR): the note for translators of the original Ant Renamer says where to send the file and that the `<QtPort>` texts (about a hundred) are the ones missing; example file version `3.1`.
- Flatpak manifest (`packaging/flatpak/fr.morfredus.AntRenamerQt.yaml`): source on the tag `v3.1.1` of the production repository and its commit (it still pointed to `v3.0.1` with a placeholder hash), ready for the first Flathub submission.

## [3.1.1] - 2026-11-13

Final version of 3.1.1: the code of 3.1.1-beta.1 with the changes below.

### Added

- One window at a time, second part: a launch given only paths (a file dropped on the program or its shortcut, "Open with", the Linux `Exec=antrenamer-qt %F`) adds them to the window that is already open, like `--shell`, instead of showing the "already running" message and losing the files (`app/main.cpp`). Any other second launch is unchanged: message, then exit (code 3 with `-g` or `-x`).

### Changed

- Release files for 3.1.1: VERSION, history pages (EN, FR, HR, TA), WHATS_NEW, USER_GUIDE and ARCHITECTURE, release notes (`docs/release-notes/3.1.1.md`), the release in the Flatpak AppStream file, and `docs/TESTED_PLATFORMS.md` (EN, FR: all the changes tried by hand on Windows 11, Linux Mint and a Raspberry Pi 4).
- Windows: version information in the program (`antrenamer-qt.exe` Properties, Details tab) and in the installer: product name "Ant Renamer Qt", product and file version taken from the `VERSION` file (for example `3.1.1`, number 3.1.1.0, "pre-release" flag when there is a suffix), file description, copyright. Needed by code signing (the SignPath Foundation requires a fixed product name and the same version in every file of a release). `app/app.rc` becomes `app/app.rc.in`, which CMake fills in. Icon and manifest unchanged.
- READMEs (EN, FR): a "Code signing policy" paragraph with the SignPath attribution line, required on the project home page by the SignPath Foundation application.
- Code signing policy (`docs/CODE_SIGNING_POLICY.md`, `_fr`): who signs, how a file gets signed, roles, privacy. Prepared for an application to SignPath Foundation (free certificate for open source); nothing is signed yet.
- Documents (EN, FR): the command-line help page (`app/help/params_*.md`), USER_GUIDE and PRESENTATION describe the one-window rule; WHATS_NEW and the history pages list the build commit shown for pre-releases, which the 3.1.1-beta.1 notes had left out.

- TODO (EN, FR) rewritten as a roadmap: no more P0/P1/P2, the versions to come in order of importance (3.1.1 final, 3.2 to 3.7), a maintenance track (new Qt versions, sidecars, EXIF and RAW formats, photo software, packaging, translations), ideas to evaluate and ideas set aside, with the reason.

## [3.1.1-beta.1] - 2026-11-12

Pre-release of 3.1.1: the fixes and additions made since 3.1.0.

### Removed

- Date and time action: the box "Add suffix if more than one file with the same date/time" is gone. It added a long number taken from the clock to a name already on the disk, and did nothing for the files of a burst. The automatic numbering below replaces it; the old setting of a saved batch is ignored.

### Added

- One window at a time: a second launch (no `--shell`, no `-q`) shows an information box and quits, so two windows no longer overwrite each other's undo history and settings. Started with `-g` or `-x` (unattended), it prints the message on stderr and returns the exit code 3 instead of waiting for a click. Same lock for the installed and the portable version.

- Adding a folder that brings no file now says "No file found in <folder>": a message box (Add folders button, drag and drop), the status bar and the log (also from the command line and the Explorer menu, without the box so that a script is never blocked). Nothing was shown before, which looked like a failure.

- A pre-release shows the commit it was built from next to its version, in the window title and the About box (`3.1.1-beta.1 (9ec048d)`, a `+` when the files were modified), so that a tester knows which build runs. A final version shows the number only. The real version (update check) is unchanged. Read by CMake from git when it configures; no git, no commit shown.

- clang-tidy: a `.clang-tidy` file (bugprone, performance and a few other checks; the noisy ones are left out and explained in the file) and a CI step that fails on any finding. About thirty findings fixed: values taken by copy instead of by reference, `const` that prevented a move, a repeated branch in `validateFileName`, `switch` without `default`, `int` products widened to 64 bits (`1024LL * 1024`).

- Build: option `ANTREN_WERROR` (`-DANTREN_WERROR=ON`) makes a compiler warning fail the build; the Linux job of the CI uses it.

- Date and time action and EXIF action: files that get exactly the same new name (a burst shot in the same second) are now numbered `_01`, `_02`... before the extension, the first one included; a lone photo keeps its name. The numbering follows the order of the shooting (EXIF date and sub-seconds, else the file date, then the original name in natural order), not the order of the list. A name already used on the disk, or by another file of the batch, is skipped; a picture and its RAW get the same numbers; the number has more digits above 99 files. Same result in the preview and in the real renaming. New option "Number files given the same name by Date and time or EXIF" (Processing, on by default); off, a file whose name is taken is refused as before. The EXIF tag `SubSecTimeOriginal` can also be used in a mask.

- AppImage: update information embedded (`gh-releases-zsync`) so AppImageUpdate and similar tools can update it, as the AppImage catalog test recommends. The build also produces `AntRenamerQt-<version>-x86_64.AppImage.zsync`, which must be published in the release next to the AppImage (the `appimage` job of `build.yml` uploads both and installs `zsync`).

### Changed

- `docs/TESTED_PLATFORMS.md` (EN, FR): what was tested on 3.1.1-beta.1 (Windows 11, Ubuntu 24.04 under WSL2, Raspberry Pi 4 arm64).

- TODO (EN, FR): brought up to date after the 3.1.0 release (P0 unblocked, undo after a restart marked released, 3.1 state replaces the old beta plan, broken bullet fixed).
- Translations: three new keys in `English.lng` and `French.lng` (`numberFilesGivenThe`, `noFileFoundIn`, `alreadyRunning`); the other languages (Croatian, Tamil, Chinese...) show the English text until they are translated. Help pages (`actions`, `history`, `options`, in EN, FR, HR, TA) describe the numbering of files given the same name and the single window.
- Documents (EN, FR): USER_GUIDE (Date and time and EXIF actions, `-q` exit code 3, "Name already used" table), USER_RECIPES, WHATS_NEW and a release note for 3.1.1-beta.1 (`docs/release-notes/3.1.1-beta.1.md`); BUILDING, CONTRIBUTING and ARCHITECTURE (CI with `-Werror` and clang-tidy, how to run clang-tidy, the AppImage `.zsync` file, the single-instance lock).
- Checks before the release (see `docs/TESTED_PLATFORMS.md`): build with `-Werror` and clang-tidy 18 (as the CI) on Ubuntu 24.04 under WSL2, with the analyzer false alarm `NewDelete` on Qt code switched off in `.clang-tidy`; build, unit tests and panel tests on Windows 11 (MinGW) and on the Raspberry Pi 4 (arm64, Debian 13). Tried by hand: second launch, empty folder, numbering of a burst.
- Screenshots (`docs/screenshots`, English and French, 22 each) remade with the 3.1.0 interface (string replacement position choice, history buttons, new About text and version), and a script that remakes them: `scripts/windows/make-screenshots.sh` (`--only about` for the version screenshots).

### Fixed

- Adding a folder with no file: the message "No file found in <folder>" was wiped from the status bar by the status refresh that follows an addition; the text is now put back after the refresh (`app/mainwindow_run.cpp`). The log keeps it anyway.
- Tests: the numbering test (`tests/duplicates_check.h`) failed on Linux because the file date it set was overwritten when the file was closed; the data is now flushed before the date is set. No change to the program.
- Flatpak: the AppStream file (`packaging/flatpak/*.metainfo.xml`) lists the release 3.1.0, which the Flathub publication script requires in the tag.

## [3.1.0] - 2026-11-09

Final version of 3.1: the code of 3.1.0-rc.3 with the changes below.

### Fixed

- AppImage (AppImage catalog, pull request 11253, test failed): the file is now named `AntRenamerQt-<version>-x86_64.AppImage` (no `linux`, which the catalog refuses), and a new `appimage` job of `build.yml` builds it on Ubuntu 22.04 (glibc 2.35, Qt 6.5), because the AppImage published up to now was built on a system with glibc 2.38 and did not start on older distributions. The next release must use the AppImage built by this job, not one built on Ubuntu 24.04.
- Undo (button / F12) after a restart of the program no longer undoes the last pass of a previous session blindly: it opens the history instead, whatever the "undo button" option. Once a pass is made in the current session, the button follows the option again.

### Changed

- READMEs (EN, FR): badges for the build state, the latest release (dynamic, pre-releases included, so the version no longer has to be edited by hand), the licence, the platforms and Qt 6.
- TODO (EN, FR): idea of a message when an added folder holds no file (nothing is shown today, which looks like a failure).

## [3.1.0-rc.3] - 2026-11-07

### Fixed

- Review of the whole code (2026-11-07), five fixes for 3.1.0-rc.3:
  - A file that cannot be read (gone, access denied, network share down) was taken for a system file on Windows: `GetFileAttributesW` returns all bits set on failure. It was then skipped silently when adding a folder and never renamed (`isHiddenOrSystem`, `app/mainwindow_internal.h`).
  - The CSV of the exported preview and of the log: a name starting with `=`, `+`, `-` or `@` was run as a formula by Excel or LibreOffice, quotes or not. A quote now comes first (`ren::csvField`, `core/ren_files.cpp`).
  - A source file that is gone was logged as "not renamed" and not counted as an error: the summary said 0 errors and `-q` returned 0. It is now an error, like in the undo (`Action::perform`, `core/ren_actions.cpp`).
  - `%folderN%` with a huge N (for example `%folder999999999%`) looped that many times and froze the program, the sample preview included. The walk up (or down) the path now stops when the path runs out of folders, whatever N is, so every level of a deep path is still reachable (a first version capped N at 260, which changed the result for deeper Linux paths: reported by a code review).
  - The notes of the Date and time action listed the tags `c`, `ddddd` and `dddddd`, which do not exist (the help says so): their lines are cut from the notes, in every language. The English text is untouched, it is the key of the `.lng` translations.
  - Tests added in `tests/test_core.cpp` (CSV field, huge level, deep path of 300 folders, missing source).

### Changed

- Chinese (Simplified) translation refined, re-translated and proofread from the English file by 大眼仔~旭, the author of the translation of the original program. 285 keys, same as `English.lng`, no placeholder changed (`app/Languages/Chinese (Simplified).lng`).
- TODO (EN, FR): idea of moving the licence from GPL v2 or later to GPL v3, not before the final 3.1.0 and only with a real reason. Checked: the licence is stated as GPL v2 or later everywhere (`LICENSE`, About box, help, `README`, `CONTRIBUTING`, `.deb`, Flatpak), nothing says GPL v3.
- TODO (EN, FR): 3.2 gets the news of the new version shown under its number in the update notice (release notes or WHATS_NEW lines).
- TODO (EN, FR): new P0, right after the final 3.1.0 (code frozen for it): CI badge in the README, clang-tidy / `-Werror` enforced by the CI. Other points of a technical review checked against the code and left aside (`FileList` pointers, `moveFile` signature).

## [3.1.0-rc.2] - 2026-11-04

### Fixed

- The first click in a field of the actions did not select the whole text (tester feedback on 3.1.0-rc.1): Qt gives the focus before the mouse press reaches the line edit, so the test "the field has no focus yet" was never true; and `QComboBox` hands the focus-in to its line edit directly, so an event filter on the line edit never sees it. `HistoryCombo::focusInEvent` now remembers the focus-in by mouse and the release selects everything, unless the user dragged a selection (`app/actionpanel.cpp`; checked with a small program that clicks with `QTest`).

### Changed

- TODO (EN, FR): 3.2 gets an automatic suffix (`_1`, `_2`...) for duplicate names in every action, not only in the EXIF action (forum request: bursts give the same date and time; today a name already taken is refused and logged, nothing is overwritten).

## [3.1.0-rc.1] - 2026-11-03

### Changed

- Code freeze: 3.1.0-rc.1 is the code of 3.1.0-beta.4 (no change in the program). From now on only fixes until the final 3.1.0; the ideas go to 3.2 (`docs/TODO.md`).

## [3.1.0-beta.4] - 2026-11-02

### Added

- End of a renaming: a log line and the status bar tell *Files renamed: N, errors: M* (counted in `MainWindow::onProgress`, shown in `onFinished`). English and French texts.
- *Add folders* window: *Paste from clipboard* button next to the path field (Explorer's quotes are removed).
- First click in a field of the actions selects the whole text (`HistoryCombo`): the "old" and "new" samples are replaced by typing.
- Modern layout by default on a first start (3.1 plan): when there is no settings file, or an empty one (a hand-made `antrenamer-qt.ini` for the portable mode), the program starts with the modern layout, single screen in bands, and writes `options/newUi` and `options/pageLayout` at once so that the choice stays. Anyone who already has settings keeps their layout, the classic one when they never chose (the member defaults of `AppOptions` are unchanged). No invitation message. Documented in the user guide, the help (Qt specifics, Modern interface, EN and FR), PRESENTATION and WHATS_NEW. Tried on Windows with an empty and a non-empty settings file (portable mode, build-mingw).
- Silent command line `-q` (3.1 plan): no window and no dialog, implies `-g -x`; the exit code tells how it went (0 done, 1 at least one file failed, 2 nothing done: no file, no batch, unreadable batch file, hidden files to confirm). `-q` takes neither the instance lock nor the Explorer menu server, never shows the window and never saves the window settings. A modal dialog would block a script forever, so each one has a silent branch (`MainWindow::quitSilently`, `silent_`). Help (EN, FR), user guide, README (EN, FR). Tried by hand on Windows with 4 cases (done, no file, missing batch, target name taken); not tried on Linux.
- Undo history kept between two runs of the program: the passes are written to `antrenamer-qt-history.json` (JSON, next to the settings file: program folder in portable mode, user profile otherwise; it follows the file when portable mode is switched) after every run, and read at start. Undo (F12) and History (Shift+F12) work on the passes of the previous runs, the last 50 passes. The passes are grouped by session (one run of the program; `Pass::session`): inside a session the undo is linear, from its last pass; a session can be undone without touching the later ones (a file renamed again since is not found and the undo stops). The history window shows a heading per session. `FileList::undoPasses(count, progress, session)`. `Journal::toJson` / `fromJson` in `core/ren_files.cpp`.
- Safeguard: each move records the size and modification time of the file; the undo refuses a file that differs (another file under the same name, or an edit made outside the program) with the message "The file was changed after the renaming", and stops there, the pass stays. Not for folders (their date follows their content). No hash, see `docs/TODO.md`.
- History window: *Clear the history* button (a pass that cannot be undone blocks the ones before it), date and time of each pass. English and French texts; the other languages show the three new texts in English.
- Tests in `test_core`: round trip of the journal, undo in a new run, undo of an older session under a newer one, refusal of a replaced file.

### Fixed

- Language (or layout) change: the window keeps its size and position afterwards. `rebuildUi()` now applies the remembered normal geometry itself, instead of relying only on `restoreGeometry()` (a tester on Windows 10 22H2 saw the small default window come back). Not reproduced here: to confirm with that tester.

### Changed

- TODO (EN, FR): new P2 idea, one instance at a time (two windows overwrite each other's undo history and settings); the simple way (information box, same lock for the portable version) is preferred.
- String replacement: *Only at the beginning* is the default and *Anywhere in the name* is the last choice (the action still saves 0 anywhere, 1 beginning, 2 end, so the batch files are unchanged; the saved choice of the panel uses a new key, `StrRepl/WhereAt`, so the previous one is ignored once). Help, guide and What's new (EN, FR) updated.
- Documentation pass (EN, FR), to make it match the program: the files list right-click menu and *Export preview...*, the recent batches list of the Open button, the right-click menu of the log, the *Where* choice of the String replacement, the path field and the hidden-files option of the Add folders window, the option *Also tell me about beta and release candidates*, the Undo button option, the undo history by session and its file, `-q` (recipes, help, guide), the modern layout by default; in French the label *Respecter la casse (A ≠ a)*; the missing *Utiliser les jokers* line of the French Actions help. ARCHITECTURE (EN, FR) has a new *Undo and history* paragraph, PRESENTATION lists the 3.1 additions, README says where the history file is, CONTRIBUTING and TRANSLATING say how the help pages of the other languages are kept in step.
- Help in Croatian and Tamil: the pages written for Ant Renamer Qt (plain English copies of the English pages) are copies of the current English pages again, and the translated pages (Batch, Command line) got the new English text where they lacked it.
- Eight messages were missing from `English.lng` and so could not be translated: *Could not read %1*, *Could not write %1*, *Invalid regular expression: %1*, *Reverted*, *Ant Renamer batch files (...)* (two filters), the help-not-found message and *the new name contains an invalid character*. Added to `English.lng` and `French.lng` (section QtPort); the other languages show them in English. Three checks in `test_panel`. `Ant Renamer Qt %1` (window title) is not translated on purpose.
- Help window: a page that the language of the help does not have is shown in English (`MdBrowser::loadResource` and `showHelp` in `app/helpwindow.cpp`), tried on Windows with the Croatian help and a missing page.
- Code cleanup, no change of behaviour: unused `Journal::setMaxPasses`, `Release::prerelease` and `LngTranslator::language_` removed (set or declared, never read); the remembering of the "what to add" choice (Add folders and Drag & drop) is `rememberAddChoice()` in `app/dialogs.cpp`, the creation of a row of the files list is `MainWindow::addFileRow()` (the window rebuild and `addFile` had the same lines); the `tr()` of the core is defined once (`core/ren_files.cpp`); a useless cast removed. Checked with a build with `-Wunused -Wunused-macros -Wredundant-decls -Wduplicated-branches -Wduplicated-cond -Wuseless-cast -Woverloaded-virtual`: no other warning; no other unused function, option, setting or help image found (script of reference counts), no repeated block of 7 lines. The includes of `mainwindow_internal.h` and the few unused `#include <Q...>` are left as they are on purpose: removing them could break the Linux and ARM builds, which were not rebuilt here.
- The texts "Passes of this session", "Nothing to undo: no renaming pass was made in this session" and the History hint no longer say "session" (English, French; the other languages fall back to English for these three texts).
- TODO (EN, FR): plan of 3.1.0-beta.4 (undo history, silent command line, modern layout by default); the EXIF suffix for duplicate names moves to 3.2.
- TODO (EN, FR): new P1 idea, undo after a restart of the program (journal saved to disk, safeguards for files changed outside the program: size and date, no hash).
- Actions help (EN, FR): examples for the position choice of the String replacement (beginning, end, anywhere, and a name that does not match), with a reminder to look at the preview with a short search text. To remove them if the *Anywhere in the name* choice is dropped.

## [3.1.0-beta.3] - 2026-11-02

### Added

- String replacement: choice *Anywhere in the name / Only at the beginning / Only at the end* (user feedback: it was not possible to replace a text only at the start or the end of a name). It works with wildcards too (anchored with `\A` / `\z`). Saved in job files as `Where` (0, 1, 2; older files read as 0). New texts `rbtStrReplAnywhere`, `rbtStrReplBegin`, `rbtStrReplEnd`, `stradStringReplBegin`, `stradStringReplEnd` in `English.lng` and `French.lng` (other languages show the English text). Tests added in `test_core.cpp`; Actions help (EN, FR) updated.

### Fixed

- After a language change in the Options the window came back small even when it had been large or maximized: `MainWindow::rebuildUi()` now puts the window geometry back after rebuilding the interface.
- French: *Sensible à la casse* (String replacement and Multiple string replacement) is now *Respecter la casse (A ≠ a)*, clearer for people who do not know the printers' word (`cbxStrReplCase`, `cbxMultstrCase` in `French.lng`; the ≠ is written `&#8800;`, the file is not UTF-8).
- French: the *Add files* button was called *Fichiers*, like the *Files* page; it is now *Ajouter...* (`ActionAddFiles` in `French.lng`).

### Changed

- Code cleanup (no visible change): the Add folders and Drag & drop dialogs shared the same four check boxes and the same `choice()`; they now use one `AddChoiceBoxes` (`app/dialogs.h`). The `%num%` counter logic (restart in each folder, same number for a JPG + RAW pair) was written twice, in the Enumeration and the EXIF actions; it now lives in one `Counter` (`core/ren_actions.h`). The Actions panel described each setting three times (when the control is built, in `makeAction()` and in `setFromAction()`, plus a struct of 80 widget pointers); each control is now tied once to its action member with `bind()` / `bindFn()` in `ActionPanel::buildPages`, and both functions just run that list (`app/actionpanel.cpp`, about 150 lines less; `test_panel` still round-trips every type). CONTRIBUTING and ARCHITECTURE (EN, FR) updated. Audit for dead code, duplicated logic and tangled includes found nothing else.

## [3.1.0-beta.2] - 2026-10-29

### Added

- The log is saved as a CSV by default (Save button of the Log page, and the file of the *Save log to file* option when its name ends with `.csv`): semicolon-separated, quoted, UTF-8 with a BOM so Excel and LibreOffice read the accents, one line per file with the columns Folder, Original name, New name and Reason (why it was not renamed). Lines end with CRLF (RFC 4180), also in the preview export; the file is no longer opened in text mode, which doubled the CR and showed a blank line between rows. `.log` and `.txt` stay plain text. The file dialogs add `.csv` or `.log` (according to the chosen file type) when the typed name has no `.csv`, `.log` or `.txt` extension (`withLogExtension()` in `app/appsettings.h`). New text `saveLogCsv` in `English.lng` and `French.lng`.
- More sidecar files follow a renamed picture: `.pp3` (RawTherapee), `.cos` (Capture One), `.acr` (Camera Raw), `.on1` (ON1), `.thm` (camera), `.aae` (Apple), in addition to `.xmp` and `.dop`, and the RAW files (CR2, CR3, NEF, ARW, ORF, RAF, DNG, RW2, PEF, SRW... see `rawExtensions()` in `core/ren_exif.cpp`): renaming `IMG.jpg` renames `IMG.ORF` and `IMG.xmp` with it. A RAW takes its sidecars along, not the JPEG.
- Documentation and help pages (EN, FR) updated for the new sidecar types and the RAW files that follow their JPEG: User guide, recipes, presentation, architecture, contributing, TODO, Options, Actions, Metadata tags, What, Qt pages. The Croatian and Tamil help pages are not translated yet.
- Support by e-mail for people without a GitHub account: [ant-renamer-qt@morfredus.fr](mailto:ant-renamer-qt@morfredus.fr) in the About box (new text `supportByEmail` in `English.lng` and `French.lng`, other languages show the English text), in the About help pages (en, fr, hr, ta), and in README, SECURITY, CONTRIBUTING and PRESENTATION (EN, FR).

### Fixed

- A RAW or a sidecar that is in the files list (JPEG + ORF...) had no new name in the preview (its metadata cannot be read) and the preview numbering differed from the real renaming; it now shows the new name of its picture, with the case of its own extension (`listedPicture()` in `core/ren_actions.cpp`). On Windows, `IMG.ORF` is no longer renamed with a lower-case `.orf` (`moveSidecars`).

## [3.1.0-beta.1] - 2026-10-28

### Added

- Screenshots of the program in `docs/screenshots/English` and `docs/screenshots/French` (22 each): classic and modern interface page by page (Files, Actions, Log), the two single-screen arrangements, About, help and Options, in light and dark theme, with sample files. One of them is in the README (EN, FR). Made with the developer aid `ANTREN_SHOT`.

- Export of the preview: *Export preview...* in the context menu of the files list writes the files shown (the "Changed only" and hidden-files filters apply) to a CSV file (`Folder;Name;New name`, semicolon, every field quoted, UTF-8 with BOM so that Excel reads the accents) or to a text file with the new names only, one per line. A file with no preview keeps its current name. `ren::exportPreview` in the engine, tested in `tests/test_core.cpp`; texts in `English.lng` and `French.lng`.

- "Add folders" window: a field to type the path of a folder (added with the folders selected in the tree, if it exists).

- Flatpak (Flathub) packaging files in `packaging/flatpak/`: manifest (KDE runtime, built from the Git tag, access to the user's files, no network), AppStream file (the icon is installed as SVG and as a 256 px PNG), and a `.local.yaml` manifest that builds from the working copy to try it before a tag exists. Under Flatpak the new-version check (start-up option, button of the About box) is hidden, since the store updates the program. BUILDING and ARCHITECTURE (EN, FR) describe it.

- New-version check: option "Also tell me about beta and release candidates" (Options > Display, off by default; `checkPrereleases` in the settings). Before, only a user of a beta or rc was told about the next one; a user of a final version is now told about candidates only if the box is ticked. `ren::newerRelease(json, current, includePrereleases)`, tests added in `tests/update_check.h`; the check at start and the "Check for updates" button of the About window both follow the option. Text in `English.lng` and `French.lng` (`updatesIncludePre`); hidden under Flatpak with the other update options. The Windows installer offers both choices as unticked tasks ("New-version check": look for a new version at start; also beta and release candidates): `installer/antrenamer-qt.iss` writes `checkUpdates` / `checkPrereleases` in the `[options]` section of `%APPDATA%\AntRenamerQt\Ant Renamer Qt\antrenamer-qt.ini` only for a ticked task, so a choice already made in the program is kept (compiled with Inno Setup; the INI keys checked by reading such a file in the program, the install itself not run on this machine).

### Added (signatures)

- Linux files of the releases are signed with GPG (detached `.asc`, also for `SHA256SUMS-linux.txt`) by the release script, which lives outside the repository. Public key `docs/antrenamer-qt-public.asc` (fingerprint in the README, EN and FR, with the verification commands). Windows files are not signed.

### Fixed

- Linux `.deb`: the icon of the menu entry. The package installed a single 256 px PNG; it now installs the icon as the freedesktop icon theme expects it: the SVG in `hicolor/scalable/apps` and PNG files of 16, 24, 32, 48, 64, 128 and 256 px (`app/icons/hicolor/`, made from `antrenamer-qt.svg`), so every menu, panel and dock finds the size it asks for instead of scaling one big picture. `scripts/linux/package-deb.sh` copies that folder. The AppImage and the Flatpak are unchanged.

- EXIF date offset ("Use EXIF info" action): the code used `QTimeZone::UTC`, which only exists from Qt 6.5, so the program did not compile with Qt 6.4 (Ubuntu 24.04, Linux Mint 22). It now builds a `QDateTime` in the "UTC" zone from the date and the time read separately, which works from Qt 6.4 and, unlike a local parse, has no invalid hour at a daylight saving change. Checked by building and testing on Ubuntu 24.04 (Qt 6.4.2) with the warnings on.

- Options > Language: for French and English, the version and the author shown were still those of the original files ("2.13", "Antoine Potten"). The headers of `French.lng` and `English.lng` now say version 3.1 and credit Frédéric Biron (Ant Renamer Qt) next to Antoine Potten, with a comment on the origin of the texts. The other language files keep their own translators and versions. Help pictures of the Language tab (EN, FR) made again.

- Options window: the object holding its controls was freed only when the window was accepted, so it leaked on Cancel; it is now owned by a `std::unique_ptr`.

- Portable mode: switching it on or off reported success even when the old settings file could not be removed, so the mode did not change; it now reports the failure.

- Windows build: the executable kept the old icon after `renamer.ico` changed (CMake did not rebuild `app.rc`, which does not `#include` the icon). `app/CMakeLists.txt` now declares `renamer.ico` and `app.manifest` as dependencies of `app.rc`. A build folder made before this change needs one more build to pick the new icon; the Explorer and the taskbar may also show a cached icon until it is refreshed.

- Command line: a folder given with a trailing slash or backslash (`-afr d:\Data\`) is added like one without it. The name after the last separator was used as the mask and was empty, so nothing was added (0 files instead of 13 on a test folder); the path is now cleaned (`QDir::cleanPath`) before the mask is read. Wildcards (`-af d:\Data\*.jpg`) are unchanged.

### Changed

- The language and the interface (classic or modern, and the pages layout) are applied as soon as the Options window is closed with OK, without restarting the program. `MainWindow::buildUi()` makes the whole interface from the options and `rebuildUi()` throws it away and makes it again; the files, the batch, the journal (Undo) and the log belong to the window and are put back in the new views. Not done while a run is in progress (the Options button is disabled then). `switchLanguage()` loads the new language in the installed translator (one is installed even when the program started in English). The two "used the next time the program starts" texts and the message box of the Options are gone; the help pages (EN, FR, HR, TA) follow.

- Options: the "Portable mode" box moves from the Language tab to the end of the Display tab, in its own "Settings storage" section (it has nothing to do with the language). Help pages (`options_*.md`, `qt_*.md`, EN, FR, HR, TA), USER_GUIDE and README (EN, FR) updated; the help pictures of the Display and Language tabs (EN, FR) are made again (they also show the Updates and Theme options added since the old pictures).

- Code review pass: the developer aids (`ANTREN_*` variables: screenshots, untranslated texts) moved out of `main()` into `app/devaids.cpp`; `MainWindow::run` split (`confirmHiddenFiles`, `showPreviewHint`); the shift of the EXIF date by an offset now uses `QDateTime` in UTC instead of hand-written Julian day arithmetic (same result in every time zone, covered by the existing test).

- Code style made uniform: `.clang-format` and `.editorconfig` added, all the C++ files formatted with `clang-format` (braces on every `if`/`else`/loop, 4 spaces, 130 columns; formatting only, no change in behaviour; the commit is listed in `.git-blame-ignore-revs`). The comments of the CMake files, of the toolchain, of the GitHub workflow, of the Windows and Linux scripts and of the Inno Setup script, and the messages of those scripts, are now in English like those of the C++ code. CONTRIBUTING (EN, FR) describes the rules; BUILDING and ARCHITECTURE (EN, FR) updated.

- Main window code: the rows of the files list and of the batch now store the `id()` of their `File` or `Action` instead of a raw pointer (`FileList::byId`, `ActionList::byId`; an id whose object was removed finds `nullptr`, where a pointer was undefined behaviour), and the worker's `Snapshot` carries the id too. `mainwindow.cpp` (1,700 lines) is split by topic into `mainwindow.cpp`, `mainwindow_files.cpp`, `mainwindow_batch.cpp`, `mainwindow_run.cpp` and `mainwindow_internal.h` (same class, same behaviour). Test added in `tests/test_core.cpp`; ARCHITECTURE (EN, FR) updated.

- Compiler warnings: the project now builds with `-Wall -Wextra -Wshadow` (GCC and Clang) and compiles with no warning. Fixed the three that showed up: names shadowing a member or a parameter in `ren_actions.cpp` and `ren_files.cpp`, and a missing initializer in `mainwindow.cpp`. No change in behaviour.

- About window (General tab): the web site of the port, `https://morfredus.fr/ant-renamer-qt/`, is shown next to the address of the original program (`www.antp.be/software/renamer/`), which stays and is now labelled as the original program's site (Antoine Potten). Texts in `English.lng` and `French.lng`.
- New program icon (`app/antrenamer-qt.svg`, on a light blue rounded square): `renamer.ico` (16 to 256 px, window and executable), `antrenamer-qt.png` (now 256 px; the .deb installs it in `hicolor/256x256`) and the picture of the About box (replaces `ant.bmp`, removed) are made from it; it is also the Flatpak icon. PRESENTATION (EN, FR) no longer lists `renamer.ico` and `ant.bmp` among the graphics reused from the original program; ARCHITECTURE (EN, FR) describes the files.
- TESTED_PLATFORMS (EN, FR): 3.0.0 tried on the four machines (published packages, AppImage included on Mint; offered by the new-version check); the rc.16 entries are no longer marked as drafts.

## [3.0.0] - 2026-10-23

First stable version: the code is the code of 3.0.0-rc.16 (five days of use of the candidate, no feedback and no open bug); only the version number, a few texts of the language files and the documentation change.

### Added

- `docs/release-notes/3.0.0.md` (EN, FR): presentation of the 3.0.0 release.
- `SECURITY.md` and `CODE_OF_CONDUCT.md` (EN, FR) at the repository root, linked from the README (EN, FR). Security problems are reported through the private reporting of GitHub; only the latest version receives fixes. The code of conduct is a short form of the Contributor Covenant 2.1.

### Changed

- TODO (EN, FR): 3.1 update check also lists a choice offered by the installer (final versions only, or also beta and rc); 3.1 also lists the modern layout (single screen in bands) as the default of a new installation, with an optional banner at the first start. The modern layout as the default of a new installation, with a one-time offer to switch at the first start of that version, is noted for a later version (not 3.0.0, whose code stays the code of rc.16).
- WHATS_NEW (EN, FR): now a version-by-version list (the current content is the "3.0.0" section; changes to come go under an "Upcoming" section, so the presentation of the project is not repeated at each release); CONTRIBUTING (EN, FR) follows. PRESENTATION (EN, FR): new section "Requests from users of the original program" (not presented as answers from the original author).
- TODO (EN, FR): ideas after 3.0.0, not promises, sorted by urgency (from the 120 topics of the original program's forum) and spread over possible versions 3.1 to 3.6, one theme each so that each can be tried before the next: 3.1 pre-releases checkbox for the update check, silent command line, EXIF duplicate suffix, exportable preview; 3.2 file dates, enumeration by letters, copy per action; 3.3 presets, size and checksum tags, encoding fix; 3.4 FLAC/OGG/M4A and MP3 duration; 3.5 video; 3.6 GPS, more EXIF, PDF and Office.
- Presentation (EN, FR): the "What was added" section now lists the modern layout (with the single screen) and the renaming history; the table of sizes is updated, the layout and help bullets mention the modern layout and the Markdown help, the language note says English and French carry the `<QtPort>` texts.
- Documentation pass against the code: ARCHITECTURE (EN, FR) lists `ren_update`, `theme`, `updatecheck` and `update_check.h` and says why Qt Network is linked; CONTRIBUTING (EN, FR) no longer says the undo goes back one level only; README (EN, FR) describes the `tests/` folder; WHATS_NEW (EN, FR) gets the new-version check; PRESENTATION gives the right page for the Undo button option.
- User guide (EN, FR): the 14 actions checked setting by setting against `core/ren_actions.cpp`; the only gap was the String insertion option, which applies to the extension instead of the name (it was described as "count within the extension").
- `English.lng` and `French.lng`, section `<QtPort>`: two more texts, "Back" and "Forward" (tool tips of the help window), found by running the program in French in the three modern page layouts.
- Quality pass (no code change): build with `-Wall -Wextra -Wpedantic -Wshadow -Wconversion` (only `qsizetype` to `int` narrowing and a few shadowed names, none that can matter for file names), `ctest` and the program (three modern layouts, Options, About and Help windows, French) under AddressSanitizer and UndefinedBehaviorSanitizer on Ubuntu 24.04 (WSL): no error.
: five texts that were still English in the French interface are added ("Open", "Save log", the two text-file filters of the file dialogs, "Version %1" of the About window).

## [3.0.0-rc.16] - 2026-10-18

### Added

- Renaming history for the session: every action of the batch run by "Go" is a pass kept in a journal (a job of three actions leaves three passes, shown as 1/3, 2/3, 3/3) (the moves, with their sidecars). Undo (F12) now goes back pass after pass, and a new *History* button (Shift+F12) lists the passes and undoes the chosen one and all those made after it. The undo is strictly linear (no undoing a pass in the middle). A file moved outside the program stops the undo and the pass stays in the journal. The last 50 passes are kept.

- Documentation of the renaming history (EN, FR): help (main window, options, news, limitations, modern layout), USER_GUIDE, USER_RECIPES, WHATS_NEW, ARCHITECTURE, TESTED_PLATFORMS (rc.16: tried on the four machines), draft release notes rc.16. The Croatian and Tamil help pages are not updated.

- Options > List behaviour: the Undo button either undoes the last pass or opens the history window. Both texts are translated into French.

- "Changed only" and "Hidden files" are icon buttons (a sheet with a pencil, a dashed sheet with an eye) instead of text, which took too much room in the toolbar; the name stays in the tool tip. Drawn in code, so they are the same in every icon set.

- Drag and drop: the import options window is opened once the drop is over (not inside the drop handler, which kept it behind the file manager) and forces the focus on Windows.

- The "Add folders" window and the drag and drop window have an *Include hidden and system files* checkbox (same setting as in the Options, remembered).

- On Windows too, a name starting with a dot (`.git`, `.config`, `.ScreamingFrogSEOSpider`) counts as hidden, like on Linux, besides the hidden and system attributes; a hidden folder is not entered when adding a folder.

- **Hidden files** button in the files list: shows or hides the hidden and system files of the list (off by default). While hidden they are skipped by every operation (`File::hidden` and `ren::options().skipHidden` in the engine, so an enumeration does not count them either); the choice is remembered. The warning before a renaming only counts them when they are shown.

- Before a rename, a warning (Yes/No, default No) appears when the list contains hidden or system files, with their count.

- *Options > Files & Folders > Include hidden and system files when adding a folder* (off by default): adding a folder no longer lists `desktop.ini`, `.git` and the like unless this is ticked; files picked or dropped one by one are always added.

- New-version check: *Options > Display > Look for a new version at start* (off by default) asks GitHub once a day for the list of releases of `morfredus/ant-renamer-qt` and offers to open the download page of a newer one; the "Check for updates" button of the About window does it on demand. Nothing but an ordinary request (program name and version as user agent) is sent. A release candidate is told about newer candidates and about the final version; a final version is not told about candidates. Version order and the choice of the release are in the engine (`ren_update`) and tested; the network part was checked against the real repository, and with a GitHub that cannot be reached (refused connection, lost packets): the answer is a silent failure after 10 seconds at most while the interface keeps running, so the program never depends on it.

## [3.0.0-rc.15] - 2026-10-18

### Fixed

- Theme: on a desktop that is dark (Linux Mint with the `.deb` and the system Qt), "Follow the system" is dark and the button asked for light but the window stayed dark: the light palette came from the desktop theme through Fusion. It is written out now. Found by reproducing it on the Mint with the environment of its session; the links in the notes under the actions also keep their colour (dark blue on dark) when the theme changes while the program runs: fixed.
- Theme: the tool tips kept the palette of the desktop theme (white text on a pale yellow background on a Raspberry Pi when the program was set to light); they follow the program's light or dark theme now.

### Changed

- AppImage: `linuxdeploy` (1-alpha-20251107-1) and its Qt plugin (1-alpha-20250213-1) are pinned to a release and checked by SHA-256 instead of downloading the moving "continuous" build; a cached or downloaded file with another hash is refused and downloaded again. Built and checked in WSL (licence file inside, a corrupted cache is replaced); the window itself was not started there (no display): test the new AppImage on a desktop.
- Windows build script: a failed build is tried a second time (the CI sometimes failed with "ld: Permission denied" while linking an executable, a file lock on the runner; the second pass links only what is missing).
- Languages: the 49 texts that only French had (a table in the code) are now in the language files, section `<QtPort>` of `English.lng` and `French.lng`, so every translator can translate them; the French interface is unchanged (checked text by text). `TRANSLATING` (EN, FR) explains the section; a `test_panel` check loads the real `French.lng`.
- `TESTED_PLATFORMS` (EN, FR): rc.13 and rc.14 tested from the packages on the four machines, the AppImage and the light / dark switch included.

## [3.0.0-rc.14] - 2026-10-18

### Added

- Theme: a "Light / dark" button in the toolbar (half-filled circle) switches at once between the light and the dark theme, and *Options > Display > Theme* offers "Follow the system" (default), "Light" and "Dark". Light and dark use the Fusion style with their own palette, so they work on every system, including an AppImage that cannot detect the desktop theme.

### Fixed

- Theme: switching with the button left part of the window in the old colours (the widgets under the window's style sheet kept their palette); the style sheet is applied again after each change. New developer aid `ANTREN_THEME_TOGGLE=n`.
- Dark theme: the highlight of a toolbar button under the mouse was light grey with light text (unreadable): the dark palette now defines the shades the toolbar style sheet uses for hover, pressed and borders.
- Log: in a dark theme (Linux, or the new dark theme) the navy and dark red lines were hard to read; lighter shades are used on a dark background, and the log is redrawn when the theme changes.
- User guide: the history size is 1 to 200 (it said "0 = none").
- CI (Windows): the interface test blocked the job for more than 20 minutes (no Qt platform plugin to run it without a screen); only the engine tests run on Windows now, the interface test stays on Linux, and every job has a time limit.

## [3.0.0-rc.13] - 2026-10-18

### Changed

- Licence: "GPL v2 or later", like the original program, everywhere (`README`, `CONTRIBUTING`, About box, help, `.deb`); the AppImage now carries the licence text (`usr/share/doc/antrenamer-qt/copyright`).
- CI (Linux): the `.deb` package is built, installed with apt and checked (binary, libraries, language files) at each run, and kept as an artifact. Not tested on GitHub yet.
- Documentation: `ARCHITECTURE`, `CONTRIBUTING`, `PRESENTATION`, `README` (EN, FR) corrected against the code (Linux path rules, ID3v2.2/2.4, line counts, tested ARM64, Linux packages, number of language files, 36 EXIF tags, "Add to Ant Renamer Qt", natural sort option in Files & Folders), a Download section and the missing folders in the README; the English guide, recipes and README say "actions" and "batch" like the English interface; `ANTREN_SIZE` documented; CHANGELOG sections of rc.10 and rc.11 in the usual order; `docs/TODO_fr.md` added.
- Issue templates: ASCII file names, English and French in the same template, the bug report asks for version, installation and system.
- Linux packaging text (`.desktop`, `.deb`): mentions IPTC and XMP.
- Tests: the NUL-character test no longer uses a file named `nul.txt` (a reserved device name on Windows Server, the cause of the Windows CI failure).
- Tests: no more fixed file names in the shared temp folder (the two test programs could clash when `ctest` runs them in parallel); the date action's `f` / `e` letters are tested.
- Windows package: the `*_autogen` folders of the test programs (with paths of the build machine) are no longer copied into the portable zip and the installer. CI: the tests also run on Windows; the workflow comment no longer names the private release scripts.

### Fixed

- Help (English and French, copied to Croatian and Tamil), corrected against the code: the log has blue lines for every file not renamed (identical name, missing ID3/EXIF information, empty line, source not found), red for the errors of the system, grey for the messages of the program (always shown, never saved); the auto-saved log has a space for the files not renamed, CR+LF and a byte order mark; names `%name%`, `%ext%`, `%folderN%`... are case-sensitive (only EXIF/IPTC/XMP tags are not); EXIF `%DateTime%` is the date written by the editing software; the history keeps 1 to 200 values; the button is "Add to batch"; dropping files does not look at Ctrl/Shift; a case change is applied on Windows too; in the date mask `f` and `e` are replaced even between single quotes; the French EXIF message is translated.
- Help: "associés" and "Opérations" everywhere in French (the table of contents said "Actions"), a few English spelling mistakes, wrong language codes in the Tamil links, a mojibake `.arb` in the Croatian batch page, the Tamil and Croatian index pages say Ant Renamer Qt.
- `German.lng` was not valid XML (an entity without its semicolon on line 199): the loader dropped silently every text after it, so about 57 % of the German interface was in English (86 % of the keys are translated now). It was the only invalid file of the 28.
- The language loader no longer fails silently: an XML error is reported on the error output with the file, the line and the number of texts read before it; a UTF-8 byte order mark is accepted (such a file used to be ignored altogether); a file declared UTF-8 that holds windows-1252 text is read as windows-1252; the English text decides about the spaces at the start and the end of a translation (the log lines built from several pieces were glued together in a dozen languages). Tested in `test_panel`.
- Notes under the actions: the `<LINK>` that names another action must equal the translated name in the actions list, or the click does nothing. Fixed in Italian, Polish, Portuguese (Brazil), Hungarian, Japanese, Slovak, Czech, Tamil (both files) and the two Spanish (Argentina, Colombia) files. Greek and Polish had translated the tags themselves (`%autor%`, `$jeżeli(`, `%τιτλος%`, `<λινκ>`): the program only knows the English ones, they are restored; the Greek "Generate an enumeration" text lost its fourth placeholder.
- Log descriptions that no language could translate: "Generate namees with MP3 tags" (typo in the code, none in English.lng) and "Generate names with EXIF info" (the reverse), "with %1 min offset" (the offset is in seconds, as the editor says: "s offset" now) and "Could not get file date" (absent from the language files: added to English and French).
- Credits: the About window now lists every translator named in the language files or in the help credits (13 names were missing); the help gives the Czech translator as GVG (was "CVG"), the French page translates the language names and the licence text.
- Interface, during a renaming: adding files or folders, sorting, the header menu and saving the batch could modify the lists the worker thread was reading (undefined behaviour). Now the buttons and shortcuts that modify the list, the batch or the options (add, remove, move, batch commands, Options, Undo, Preview, "Changed only") are disabled until the run ends, and the handlers refuse to act. The rows of the list are refreshed from a copy made by the worker, not from the files it is still editing. The progress bar of an Undo now counts one pass instead of one pass per action of the batch.
- Command line: `-af folder\*.*` skipped the files without extension and `-aF folder\*.*` the folders without a dot, because Qt's `*.*` only matches names that contain a dot. `*.*` now means everything.
- Multiple string replacement: "Delete" with an empty set name removed every saved set (and the predefined accents set never came back). A "/" in a set name made the set invisible: "/" and "\" are now replaced by a dash.
- The auto-saved log (Options > Events) contained the entries of the previous runs again when "Clear log" was off, and a write failure was silent. It now holds only the run that just ended and a red line says when the file cannot be written.
- Settings: the one-time switch to the "Modern" icon set only replaces the stale value 0; a deliberate choice of "Windows XP" or "XP Large" is kept. Values read from the INI file (icon set, history size, font size, page switches, layout) are clamped to their valid range.
- The label next to a check box toggled it on any mouse button, even on a release outside the label; only the left button released over the label does now.
- A file whose ID3v1 year is blank (NUL padded) lost its extension when `%year%` was in the mask: the system cut the new name at the NUL. The year is read like the other ID3v1 fields, NUL characters are dropped from tag values and the other control characters become a dash; a new name that still contains a NUL is refused ("Could not rename") instead of being truncated.
- An ID3v2.3 file with a corrupt extended header (huge size field) could crash the MP3 action (read before the buffer). The skipped size is now computed in 64 bits and bounded. ID3v1.0 tags (comment text up to the last byte) no longer give a bogus track number: only ID3v1.1 (byte 125 = 0) has one.
- EXIF / IPTC readers: every offset and size read from the file is 64-bit and bounds-checked (signed overflow was undefined behaviour and could crash on a corrupt picture); a file that merely starts with "MM" is no longer taken for a TIFF; an APP13 segment shorter than 16 bytes is ignored.
- Regular expressions: an invalid expression used to become the new file name (on Linux the files were really renamed to `<RegExp Error> ...`). The preview still shows the error, but a real run renames nothing and the log says why. An empty expression no longer inserts the replacement between every character.
- EXIF date offset is applied to the calendar fields, not through the local time zone: no more wrong result around the daylight-saving changes (2024:10:27 02:30 + 1 h gave 02:30, now 03:30).
- "Apply to extension" (String replacement, String insertion, Characters deletion) no longer leaves a dot at the end of the name when the extension ends up empty (`Makefile` became `Makefile.`).
- Date and time mask: a repeated `a` (`aab`) kept only one letter.
- Batch files: loading an XML file that is not a batch is refused instead of emptying the current batch; saving writes a temporary file and replaces the old one only on success; numbers read from a batch file are clamped to the ranges of the editor (a corrupt `Digits="2000000000"` froze the program).

## [3.0.0-rc.12] - 2026-10-17

### Added

- New toolbar icon set "Modern" (Options, Display, Icon set): 30 line icons drawn in code with `QPainter` on a 24 x 24 grid (`QIconEngine` in `app/icons.cpp`), so they are sharp at any size and screen scaling, follow the light or dark colours of the system and are greyed when disabled; green and red badges for add / remove, green Go, red Stop, black Help and About (the bubble "i"). No new dependency and no image file. It is the default set for everyone who has not chosen one yet (settings saved by an older version are switched once, because every option is saved, so "Scrows" was stored without anybody having chosen it; after that, the choice made in Options is kept); "Scrows" and the Windows XP sets stay available.

### Changed

- User guide (`docs/USER_GUIDE.md`) and recipes (`docs/USER_RECIPES.md`), English and French, brought up to date: every option of every operation, tags table, Windows / Linux differences, icon sets, help and languages; `/` as the folder separator in the examples, with the Linux notes; `WHATS_NEW` and the READMEs updated.
- Help: the pictures of the buttons now show the "Modern" icons (all the small icons, the toolbar strips and every screenshot were remade from the program, in English and French, including the modern layout), and a picture of the options page shows the correspondence between the classic and the modern icons (new section "The toolbar icons" of the options help, linked from the main window page). A pass of checks on the help: same structure in English and French on every page, all links and images resolve, option names match the program.
- New guide for translators, `docs/TRANSLATING.md` and `docs/TRANSLATING_fr.md`: the whole process of a `.lng` file (create, encoding, header, rules for the texts, test with `ANTREN_MISSING=1`, credits, submission, help pages), linked from CONTRIBUTING.
- Help pages converted from HTML to Markdown (UTF-8, 76 files in 4 languages, same text): the table of contents is now `toc_<lang>.md` (a nested list of links) instead of the CHM `.hhc` file, and `main.css` is gone. This also ends the mix of encodings (iso-8859-1, windows-1250, UTF-8) of the old pages. The help window shows headings, lists, tables and screenshots as before; links to a heading (`page.md#id`) still work. The About window's history tab reads `history_<lang>.md`.
- Help images: the six screenshots of the modern layout are recompressed (palette PNG, about 385 KB down to 120 KB) and the 11 unused `*xp.png` icons are removed. The `help/` folder goes from 0.94 MB to 0.55 MB (files, not disk blocks).
- Help reviewed against the program (English and French, every page): wrong or outdated statements removed or corrected (regular expressions are PCRE2 and not TRegExpr, ID3v2 is read, "Windows tick count" and GUID details, forbidden characters always replaced in mp3 tags, "c/ddddd/dddddd" date tags do not exist, the font option changes the whole program, settings location, Linux notes such as "/" as folder delimiter), and missing items added (options of each action, Multiple string replacement buttons, Case options, offset in seconds, `z`/`zzz`/`ampm` date tags, numbering and offset of the EXIF action, Events and Language pages of the options, portable mode, Explorer menu, keyboard shortcuts table, tags table and `$if` anchors in "Formatting").
- Help: new screenshots of the real program (Files, Actions and Log pages, the five pages of the Options), in English and French. The help window opens wider (1040 x 650) for them.
- Help in Croatian and Tamil: the pages that were rewritten (Actions, Files, Adding files, Log, Options, Fonts, Formatting, Regular expressions, Main window, What the program does, About, news) show the English text until translated, so that they no longer say what is not true any more.
- Developer helpers: `ANTREN_ACTION=n`, `ANTREN_PREVIEW=1` and `ANTREN_SIZE=WxH` (see `docs/BUILDING.md`) to take reproducible screenshots.

### Fixed

- Build: changing only a help page or a language file was not copied next to the executable (the copy ran only after a link). It is now a target of its own (`antrenamer-data`), run at every build, which also removes deleted help files.
- Linux: a file name containing a colon (`a:b.txt`) or a backslash was cut at that character, as if it were a folder delimiter (Windows rules applied everywhere). On Linux only `/` delimits now. Also fixed on Linux: the files of the list that are inside a renamed folder did not follow it, `%folder-N%` (count from the root) gave nothing, and the `%count%` tags counted nothing. With "Detect absolute path" a new name that begins with `/` is now an absolute path. The unit tests use paths of the running system. Tested and working on Linux Mint 22.3 Xfce (x86-64) and on Debian 13 (Raspberry Pi 4, arm64) from the rc.12 packages.
- Help: external links (dEXIF, regular expression reference) were broken by the conversion to Markdown; links to a section of another page (`page.md#folder`...) now all land on their section (a link checker found and fixed the missing anchors).
- Help, Actions page (all four languages): the list of tags of "String insertion" (`%name%`, `%ext%`, `%folderN%`) had a broken list structure in the source.

## [3.0.0-rc.11] - 2026-10-16

### Added

- `docs/TESTED_PLATFORMS.md` / `TESTED_PLATFORMS_fr.md`: systems and versions the program has really been tested on, linked from both READMEs.
- Developer documentation (English and French, linked from both READMEs): `docs/BUILDING.md` (requirements, presets, what a build does, packaging, command line), `docs/ARCHITECTURE.md` (layout, engine, interface, one renaming end to end) and `CONTRIBUTING.md` (workflow, recipes to add an operation, option, tag, sidecar type, language, pitfalls).

### Changed

- Line endings: every text file is now LF (`.gitattributes` with `* text=auto eol=lf`; binary files are marked `binary`). Before, the repository mixed CRLF (help pages, language files, some sources) and LF. Only the line endings changed, not the content or the encodings; no effect on the program.

### Fixed

- `.deb` package refused on Debian 13 (`libqt6gui6t64 is only referenced by name`): dependencies detected on Ubuntu carried the `t64` suffix. Each `xxxt64` dependency is now written `xxxt64 | xxx`, so the package installs on both Ubuntu 24.04 and Debian 13. Checked: arm64 package installed from the `.deb` and working on Debian 13 (Raspberry Pi 4, two machines); build and dependency list on Ubuntu 24.04. Not yet confirmed on Debian 13 x86-64.
- `.deb` package: `Recommends: qt6-wayland`, so apt installs the native Wayland platform plugin by default (the program otherwise falls back to XWayland).

## [3.0.0-rc.10] - 2026-10-15

### Added

- `.github/dependabot.yml`: Dependabot checks the GitHub Actions used by the workflows once a month (pull requests when a newer version exists).
- `docs/USER_GUIDE_fr.md`: user guide (English `USER_GUIDE.md` and French `USER_GUIDE_fr.md`, linked from both READMEs and the presentation) listing every function (the 14 operations, shortcuts, files list, jobs, masks, EXIF/IPTC/XMP tags, command line, log, options) with instructions.
- `docs/USER_RECIPES.md` / `USER_RECIPES_fr.md`: recipes guide (how to reach a result: cleaning names, numbering, photos, music and videos, moving and filing, command line, common problems), linked from both READMEs, the presentation and the user guides. Samples checked against the core engine.

### Changed

- CI workflow: `actions/checkout` and `actions/upload-artifact` updated from v4 to v7 (the two first Dependabot pull requests, whose checks passed). No effect on the program.

### Fixed

- Sidecar files in the list are no longer renamed a second time by the mask when their picture is in the list too, whatever the order (they were renamed a second time: ".xmp", errors "already exists"; or before their picture).
- Sidecar files (`IMG.DNG.xmp`, `IMG.DNG.dop`) that are also in the files list now follow their picture: on Windows the list entry kept its old path (backslashes vs slashes in the comparison), so after the picture was renamed (sidecar renamed on disk) the entry failed with "Source file not found". Test with Windows paths in `test_core`.
- Date and time mask: `am/pm`, `AM/PM` and `a/p` now switch the hours to the 12-hour clock and print am / pm (a / p), as the help says and as Delphi's `FormatDateTime` does; before, the hours stayed on 24 hours and the marker was printed wrongly (`a10/p10`). `ampm` still prints AM / PM (12-hour hours now too). A marker inside quotes stays plain text. Test in `test_core`.

## [3.0.0-rc.9] - 2026-10-14

### Added

- Sidecar files follow their picture: when a file is renamed, its `.xmp` (`IMG.xmp`, `IMG.CR2.xmp`) and DxO PhotoLab `.dop` (`IMG.dop`, `IMG.CR2.dop`) sidecars (also upper-case extensions) are renamed with it, put back on revert, and reported in the log line (a sidecar that cannot be renamed, for example because the target exists, never fails the picture). A sidecar that is itself in the files list follows too. New option "Also rename the sidecar files (.xmp, .dop) of a renamed picture" (Options > Processing, on by default, `renameSidecar`); not used in copy mode. The list of extensions is `sidecarExtensions()` in `core/ren_exif.cpp`. Tested on real DNG + JPG pairs with darktable sidecars and a DxO `.dop`.
- EXIF action: the XMP sidecar of a file is read with it and wins over the embedded XMP, so the keywords, title and rating of a RAW file (that cannot embed them) are usable in the mask. `sidecarCandidates()` in `core/ren_exif.*`, tests in `test_core`.
- `docs/WHATS_NEW.md` and `WHATS_NEW_fr.md`: list of what Ant Renamer Qt adds or improves compared with Ant Renamer 2.13, with the version of each item ("a venir" for unreleased ones); to be completed with every user-visible change.
- Files list: "Changed only" button next to Preview. It hides the files whose name does not change in the preview (view filter only: hidden files stay in the list and are renamed as usual, but are never selected, so "Remove sel." and the move buttons cannot touch them). Useful to review the few files concerned in a big list (for example only the names with umlauts). Saved between sessions. English and French texts, help (Files page; also Croatian and Tamil, with the wildcards and shared-number paragraphs).
- EXIF action: IPTC and XMP data can be used in the mask, with new tags `%IptcKeywords%`, `%IptcCaption%`, `%IptcByline%`, `%IptcCity%`... (22 IPTC tags, read from the APP13 segment of JPEG files, UTF-8 or Latin-1) and `%XmpTitle%`, `%XmpKeywords%`, `%XmpRating%`, `%XmpCreateDate%`... (26 XMP tags, read from the XMP packet found in any file: JPEG, PNG, WebP, TIFF, DNG, `.xmp`). Repeated values (keywords) are joined with a comma; IPTC/XMP dates use the same layout as the EXIF ones. A file with only IPTC or XMP is no longer reported as "No EXIF info found". Covered by a test (`core`) that builds a JPEG with IPTC and XMP.
- Help: news page ("Ant Renamer Qt: news and support") lists the IPTC/XMP tags, the sidecar files, the wildcards, the shared number and the "Changed only" button, and no longer says the EXIF reader knows about forty tags; the EXIF section of the Actions page describes the sidecar files; README (EN, FR) mention IPTC and XMP.
- Help: new page "EXIF, IPTC and XMP tags" (English, French; English text in the Croatian and Tamil help) listing every usable tag with its meaning, plus tips ($if fallback between IPTC and XMP, dates, several values, limits). It replaces `exif_tags.txt`, a list of 250 dEXIF names of which the program only knew about forty.
- Enumeration and EXIF actions: "Same number for files with the same name and different extensions" option (off by default), so a JPG and its RAW (or XMP) get the same number. A file continues the previous group only if it is in the same folder, has the same base name and an extension not yet in the group (case-insensitive); otherwise it gets a new number. Saved in the batch files (`SharePairs`); older batches load with it off. English and French texts, help (Actions page, Enumeration and EXIF sections), test in `test_core`.
- String replacement: "Use wildcards" option (off by default). `*` in the search field stands for any text and `?` for any single character; every other character is searched as it is, and the replacement text stays literal (for example "IMG_*_copy" replaced by "Photo" turns `IMG_001_copy (1).jpg` into `Photo (1).jpg`). Saved in the batch files (`Wildcards`); older batches load with it off. English and French texts, help (Actions page), test in `test_core`.

### Changed

- `docs/proposals/` removed (UI modernisation draft and two HTML mockups): the modern layout and the single screen are implemented and described in the help; the files stay in the git history.
- Presentation documents (EN, FR): "Quality and testing" now says that the Explorer menu was tested in Explorer (one or several files, one or several folders with their contents) and that the Linux packages install and run; only ARM64, very large lists, network drives and an administrator install remain untested.
- Actions editor: the notes under the parameters (and the check box texts) now always wrap to the panel width instead of being cut by a horizontal scroll bar. The EXIF notes mention the IPTC/XMP tags (one short line) and their "Help" link opens the new tags page. Clicking the text of a check box still ticks it.

## [3.0.0-rc.8] - 2026-10-14

### Added

- Modern interface layout, selectable in Options > Display ("Modern interface layout", used at the next start; the classic layout stays the default): one main bar with page tabs showing the number of files and planned actions, a prominent Go button, and the Undo, Options, Help, On top, About and Exit buttons; each page has its own slim toolbar; the Files list shows the new name (Preview) column by default; on the Actions page the plan is always visible next to the editor with a fixed preview strip under both. Uses the Fusion style and the system palette (light or dark). The modern layout keeps its own window size, columns and splitter settings. English and French texts.
- Modern layout: edit an action of the plan in place. Double-click an action of the plan to load its settings into the editor (all 14 action types), change them, then click Modify to replace the action (same position in the batch). The "On top", "About" and "Exit" buttons are visible in the main bar again instead of a menu.
- Modern layout: while an action is being edited, a bar under the editor offers "Validate the modification" and "Cancel the modification" (in addition to the Modify button of the toolbar).
- Modern layout: "Pages layout" option (Options > Display, used at the next start): tabs (default), or a single screen with Files, Actions and Log all visible, either in bands (stacked) or in columns (Files on the left, Actions over Log on the right). The splitters are movable, each pane has a minimum size, the sizes and the hidden panes are remembered per arrangement, and the columns give way to bands when the window gets narrow (below about 900 px). In a single screen the page buttons of the main bar show or hide a pane. English and French texts. Idea: Antoine Potten.
- Test `panel` (CTest, no window): loads every action type into the editor and reads it back (`ActionPanel::setFromAction` / `makeAction`); it fails when an action gets a new setting or a new type that the editor does not handle.
- Help: new chapter "Modern interface layout" (English, French; English text in the Croatian and Tamil help) with screenshots of the three page layouts and the editing of an action of the batch; the news page, the Options, Files, Batch and Main window pages and the table of contents mention the modern layout and the natural sort.

### Changed

- Internal: the toolbars of the classic and the modern layouts are now built from one description (`MainWindow::createToolbars`), so a button is added once for both layouts. No visible change.

### Fixed

- Translations: a text that appears twice in the language files with two different translations (for example the caption "Ajouter" and the hint "Ajouter au job" of the batch button) got one or the other at random, depending on the run (the captions and tooltips of the classic layout too). The choice is now fixed (the caption wins).
- Modern layout: the title of the "Batch contents" and "Preview" boxes was glued to the left edge of the box.

## [3.0.0-rc.7] - 2026-10-14

### Added

- Option "Natural sort in files list (2 before 10) instead of alphabetical" (Options > Files & Folders), enabled by default: sorting the Files list by text columns now puts `fichier 2` before `fichier 10`. Untick it to get the alphabetical order of the original program. English and French texts.

### Fixed

- Files list: after the first click on a column header, clicking any header no longer sorted the list (the sort direction was read from the header, which Qt had already changed).

## [3.0.0-rc.6] - 2026-10-14

### Changed

- Copyright now reads 2000-2026 Antoine Potten - Frédéric Biron (About window, installer, Debian package, presentation documents).

## [3.0.0-rc.5] - 2026-10-13

### Changed

- The e-mail address of the original author is removed from the About window and the help, so that requests about Ant Renamer Qt do not reach him (his web site link stays, as the source of the original program).

## [3.0.0-rc.4] - 2026-10-13

### Fixed

- Build error with the Qt 6.4 of Ubuntu 24.04 in the About window (missing `_s` on a string literal added in rc.3).

## [3.0.0-rc.3] - 2026-10-13

### Added

- Help page "Ant Renamer Qt: news and support" (novelties compared with 2.13, fixes, support on GitHub Issues and Discussions), new command-line switches in the help, support link in the About window and the help contact section.

### Fixed

- Help (button, F1 and the "Help" links of the action notes) opened the pages in an external browser through a file path,
  which failed depending on the installation (packaged browsers cannot read the program folder, Linux packages keep
  the pages in `/usr/share/antrenamer-qt`). The help now opens in a window of the program, with the table of contents of
  the original help on the left, and reads the pages from the `help` folder found next to the program or in
  `<prefix>/share/antrenamer-qt/help`. If the folder is missing, the message tells where the program looked.

## [3.0.0-rc.2] - 2026-10-13

Second release candidate: Linux packages.

### Changed

- Official name: **Ant Renamer Qt** (agreed with the author of the original program), developed in parallel with the
  original Ant Renamer so that the two never get mixed up: executable `antrenamer-qt`, installation folder, start menu
  group, settings (`antrenamer-qt.ini`, `%APPDATA%\AntRenamerQt`), Explorer menu key and label, Linux package
  and desktop entry (`antrenamer-qt`), asset names (`AntRenamerQt-<version>-...`). Batch files (`.arb`) keep the format
  of the original program, so both programs read each other's batches.

### Added

- Linux packages: `scripts/linux/package-deb.sh` builds the `.deb` (amd64, arm64) and `scripts/linux/package-appimage.sh`
  the x86_64 AppImage. The arm64 package can be cross-compiled from x86_64 (set `ARM64_SYSROOT`) or built natively.
- The program finds `Languages` and `help` in `<prefix>/share/antrenamer-qt` as well as next to the executable, which is
  where the Linux packages install them.
- Desktop entry and icon for Linux (`scripts/linux/antrenamer-qt.desktop`, `app/antrenamer-qt.png`).

## [3.0.0-rc.1] - 2026-10-13

First release candidate of the C++/Qt 6 port of Ant Renamer 2.13 (Delphi). The project is self-contained: it
depends only on Qt 6 and a C++20 compiler.

### Added

- Help: the pages of the original help (English, French, Croatian, Tamil) ship in `help/` and open in the
  browser (F1, and the "Help" links of the action notes open the mask / regular expression pages).
- Windows Explorer context menu "Add to Ant Renamer" on files and folders (Options > Files && Folders, or the
  installer task). Selected items are sent to the window that is already open (`--shell <path>`); `--install-shell`
  and `--remove-shell` register / remove the entry from a script.
- `docs/PRESENTATION.md` (and `_fr`): presentation of the port for the author of the original program.
- Windows packaging: `scripts/windows/package-win.ps1` builds a portable zip and, when Inno Setup 6 is
  installed, an installer (`installer/antrenamer.iss`).
- Portable core library (`core/`, QtCore only): the 14 renaming actions, batch files (`.arb`) read and
  written in the original XML format, preview, rename and undo.
- Qt Widgets interface mirroring the original (Files / Actions / Log pages, toolbars, sample preview,
  batch list, options, drag and drop, command line switches `-b -g -x -a`).
- The 27 language files of the original program are used as is (`Languages/`).
- ID3v1 and ID3v2.2/2.3/2.4 tags for the MP3 action; EXIF reader and a `%num%` counter for the EXIF action.
- Settings in an INI file; portable mode when `antrenamer.ini` sits next to the program.
- CMake presets `linux`, `linux-arm64`, `linux-arm64-cross` and `mingw`; on Windows the Qt and MinGW
  DLLs are deployed next to the executable after each build.

### Credits

- Frédéric Biron ([morfredus](https://github.com/morfredus)) is credited for the C++/Qt port and the Linux port: About box (General and Credits tabs),
  help pages (`about_*`), installer, and a 3.0.0-rc.1 entry in the version history of the help (`history_*`).

### Fixed

- Compiler warnings on Linux (GCC 13, `-Wall -Wextra`): a discarded `QString::trimmed()` result in the notes of the
  EXIF page (the trailing whitespace was never trimmed) and a bounds-check false positive in the EXIF reader.
- `-x` (exit) on the command line could leave the program running: the window is now closed from the event loop.
