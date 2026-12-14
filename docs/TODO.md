# Roadmap

French version: [TODO_fr.md](TODO_fr.md). What is already done is in the [CHANGELOG](../CHANGELOG.md).

These are ideas, not promises: some may never be done, and nothing here is frozen. The rules:
- **Priority order**: first the functional problems (something that gives a wrong result, loses data or does not work as announced), then the requests made on the forums and by users (the oldest and most frequent first), then everything else.
- One theme per minor version, one version at a time. Each one is tried by users (beta, release candidate) before the next one starts. While a version is developed, a numbered pre-release (`3.3.0-beta.1`, `beta.2`...) is published from time to time when a handful of changes is worth trying, not one per change. Corrections only go in a patch version (`3.x.y`) when something urgent cannot wait for the next minor one.
- The roadmap moves with the feedback. An idea planned for one version can change version, or be merged into another, when a request or another idea makes them fit together (for example, filtering by date and setting a date share the same code, so they sit in the same version).
- The sources of the requests: the "Comments" forum of the original program, forum.antp.be (120 topics read on 2026-10-22), then the issues and discussions of this project.
- Nothing is written for an idea that nobody needs: an idea waits for a real request or a real problem.

## Where we are (2026-12-03)

- **3.4.0** published on 2026-12-02 (betas of 2026-11-28 and 2026-11-30): choosing the files (Filter files by name, "Only files named" when adding files, Find in the list, the `--filter-*` options, `--log-keep`), `--dry-run` to check a command line, help in English and French only, a privacy policy. Before it: **3.3.0** (2026-11-24: Filter files, Set dates from EXIF, undo of copies, shared history) and **3.3.1** (2026-11-25: the Flatpak without `--filesystem=home`, the folder asked with the FileChooser portal); **3.2.0** on 2026-11-20.
- **3.5.0-beta.1** published on 2026-12-03 from `dev/3.5.0`: nothing changes in the program, it validated the publication chain. The Linux ARM64 `.deb` is now built, tested and checked by the CI on an ARM64 runner (job `linux-arm64`, artifact `linux-arm64-deb`), and the release script takes it from the CI run of the tagged commit like the other packages (`--local-arm64` keeps the cross build). Tried on a Raspberry Pi 4 (update over 3.4.0) and on Windows 11 (update reported by the program itself). No feature of 3.5 is started yet.
- **Distribution**: Flathub (the 3.4.0 update was merged on 2026-12-02), AppImageHub and Portable Linux Apps. The Microsoft Store submission was sent on 2026-11-29 and the answer is awaited. A winget pull request was waiting for a moderator on 2026-11-25 (not checked again since).
- **CI and signing**: Linux x86-64, Linux ARM64, AppImage (Ubuntu 22.04) and Windows jobs run on every pull request, every push to `main`, `dev/**` and `fix/**`, and every tag. The sandbox repository is private and has no Actions: the CI runs in the production repository. The Linux files carry a detached GPG signature made on the developer's computer; a signature made by the CI was studied on 2026-12-03 and not done (see "Ideas to evaluate"). The Windows files are not signed.

## Next versions, in order

### 3.3: corrections and the dates of the files (published in 3.3.0 and 3.3.1)

No separate 3.2.1: the corrections wait for 3.3 so that one release carries them all instead of a series of small ones. The functional problems come first, then the oldest request of the forums.

**Done** (see the CHANGELOG): the corrections carried over from the planned 3.2.1 (a `-q` run and an open window no longer overwrite each other's history; the undo deletes the files copied with "Copy instead of rename" if they are unchanged, and keeps them with a message otherwise), the first real update of the Flathub repository, the checks of the AppImage and of its metainfo, and the screenshots of the new dialogs (Filter files, Set dates from EXIF).

**The dates of the files**

- **Bring the modification date of a file back in line with its EXIF shooting date** (published in 3.3.0, right-click "Set dates from EXIF...", `--set-dates-from-exif`; asked many times, "on the to-do list" of the original since 2005). Typical case: photos that were copied and whose file system date was overwritten. Only the modification date is concerned: it is changed the same way on Windows and on Linux. The creation date is excluded: it cannot be changed on Linux with the standard tools (to check), and a plain copy resets it. Dates read from a file name would come later, only on request.
  **Deliberate choice, with safeguards** (the originals of photos must not be falsified by accident, nor easily):
  - The date comes from the file itself (EXIF). No date typed by hand and no invented date: a file without an EXIF date is left alone and the log says so.
  - The program changes only the date of the file system, never the content of the file: the EXIF shooting date and the tags are not touched.
  - A separate operation, never on by default, with a confirmation that says what is about to be done. The preview shows the old and the new date of each file.
  - The log keeps the old and the new date, and the history can undo it.
  - On the command line, the function needs its own explicit option.
  - The documentation (guide, help, README) says that the modification date is not a proof of authenticity and that, for originals that are evidence, one should work on copies (the "Copy instead of rename" option).
- **Filter by date and/or time** (published in 3.3.0, right-click "Filter files..."; the same filters on the command line are published in 3.4.0): keep the files whose modification date, creation date or EXIF shooting date falls in a period or in a time of day ("everything shot between 14:00 and 15:00"), also by size.

### 3.4: choosing the files (published in 3.4.0)

Published on 2026-12-02 (betas of 2026-11-28 and 2026-11-30), tried on Windows 11 and on Fedora (Flatpak):
- **Filter by mask or regular expression**: a "Name matches" criterion in Filter files, and an "Only files named" line in Add folders and the drag and drop window (before adding).
- **Find a file** in the list (Ctrl+F): by name, folder, date or time, with Next, Previous and Select all.
- Command line: the same filters (`--filter-*`), and the choice of what the log file keeps (`--log-keep`); a value not understood gives exit code 4.
- Command line: `--dry-run` checks a line without renaming anything (idea and first version by fbrcrsi).
Left for later: the "Only files named" line is for files only (folders are not masked), and a mask or an expression is not saved with the other options.

### 3.5: reusing and fixing names

In progress on `dev/3.5.0`: 3.5.0-beta.1 (2026-12-03) changes nothing in the program, it validated the publication chain. Done since, on `dev/3.5.0` (not released yet): presets, tags, encoding repair, letters, random names. Not started: the case change.

- **Presets for every action** (done): name and save the settings of any action ("Photos: date + counter"), as the grid of action 3 can already be.
- **New tags** (done): `%size%` and other file attributes; checksums (`%crc32%`, `%md5%`, `%sha1%`).
- **Fix names with a wrong encoding** (done, option of the multiple string replacement) (UTF-8 read as ISO-8859-1 after a Linux/Windows trip), as an option instead of a replacement grid.
- **Enumeration by letters** (done; `A`...`Z`, `AA`, `AB`...).
- **Case change**: capital letter at a given position.
- **Random names, more options** (done, names are also unique in a whole run): before, a mask and three randomisation methods only. Add the exact character sets to draw from (digits, lower/upper case, custom list, excluded look-alike characters such as `0/O`, `1/l`) and prefix/suffix rules. A fair remark received from a reader.

### 3.6: photo metadata, more of it

- **"Copy instead of rename" per action** of the batch (today one global option).
  (moved from 3.5 on 2026-12-05: it touches the rename engine and the undo journal, not only the interface)
- **Names too long for the destination (#88), in two lots.** Received from a reader on 2026-12-06 (CJK titles, 3 bytes per character, a name over 255 bytes fails at the destination on Linux); the help only has a note for now (#87). Estimate 2 days with tests and docs.
  - *Lot 1, warning and clear message* (about half a day, 3.6.0-beta.1): one check after the new name is computed, in `core`, so the preview and the rename share it. The limit comes from the destination folder (`pathconf(_PC_NAME_MAX)` on Linux, cached per folder; 255 UTF-16 units on Windows). The preview flags the row (colour, tooltip with the length in bytes and the limit); `File::rename` says "name too long (N bytes, limit M)" instead of the system text (check the text Qt gives for `ENAMETOOLONG`). Tests: names of 254 and 257 bytes, limit per folder. Not covered: the whole-path limit of Windows (`MAX_PATH`).
  - *Lot 2, shortening chosen by the user* (about one day, after lot 1): keep the extension, cut on a UTF-8 character boundary, off by default (option and/or "shorten the flagged names" button in the preview, also for the command line). Shortened names can become identical: `numberDuplicates` then adds `_01`, which lengthens the name, so shorten and number again until stable, in both passes (preview and rename) or the preview would lie. Touches the Options dialog, `AppOptions`, the `.lng` files (EN, FR), the help (EPUB and MP3 tags pages, options, preview).
- **Portable zip must not overwrite the user's settings**: the portable zip ships an empty `antrenamer-qt.ini` (its presence next to the exe turns portable mode on), so copying a new archive over the old folder erases the user's options. Wanted: no `.ini` in the zip, another portable signal (marker file such as `portable.txt`, or the `.ini` created at first launch when the folder is writable), and a backup of an existing `.ini` (`.ini.bak`) before the program rewrites it for a new version. Touches `scripts/windows/package-win.ps1`, `app/appsettings.cpp`, BUILDING and the help (EN+FR). Reported by @RobyOne77 on 2026-12-07 (#91). Until then: extract the zip without `antrenamer-qt.ini`, or save it before copying.
- **Tray icon (PortableApps.com tester, 2026-12-08)**: a notification area icon with three options, all off by default: start minimized, minimize to the tray, and the close button (X) hiding the window into the tray. Needs `QSystemTrayIcon`, a menu (show, quit), a guard so a running rename is not interrupted, the options in the dialog and in `AppOptions`, the `.lng` files (EN, FR) and the help. The portable package cannot add this: it is program code.
- **More languages and right-to-left (PortableApps.com tester, 2026-12-08)**: the tester points to translators in the PortableApps.com Localizations sub-forum who can supply more `.lng` files (same format as Ant Renamer's), including right-to-left ones. The files can be added without code. Right-to-left (Arabic, Hebrew) needs code: `Qt::RightToLeft` layout direction chosen from the language, and a check of every dialog and the preview table. Review each file before adding it (encoding, the `LocalName` header, no missing keys) and credit the translators in `Authors`.
- **IPTC**: read more fields, and IPTC from TIFF files (the IPTC block is read from JPEG today).
- **EXIF**: the GPS tags (latitude, longitude), more than 36 tags, the MakerNote (lens, serial number).
- **Newer formats**: HEIC/HEIF, AVIF, JPEG XL; RAW of recent cameras (check each new body: date, sub-seconds, orientation).
- **XMP**: the `exif:` attributes of a sidecar (date, GPS) and the `crs:` (Camera Raw) settings, not mapped yet.
- **Sidecars of new photo software**: see the maintenance track.

### 3.7: audio

Tags FLAC, OGG, M4A (the first limit of the user guide; Vorbis comments first, M4A last), the duration and the bit rate of MP3 files, folders named from the tags they contain ("artist - album").

### 3.8: video and documents

Video (MP4, MKV): shooting date, duration, to name videos like photos. Properties of PDF files and Office documents (title, author, year).

## Maintenance track

Not a version: a set of checks, made on a schedule and on events, that keeps the program working. Each check ends with a line in the CHANGELOG (or "nothing to do") and, if needed, an update of `docs/TESTED_PLATFORMS.md`.

| What | When | What is checked |
|---|---|---|
| **New Qt version** (6.x minor, new LTS) | at each release of Qt, and before raising or dropping the minimum Qt | Build and tests on Windows (MSYS2), Ubuntu, the Raspberry Pi; look at the deprecation warnings; high-DPI, dark theme and the Windows 11 style; the minimum Qt of the AppImage (built on Ubuntu 22.04, Qt 6.5) and the Flathub runtime. |
| **Toolchain and CI** | every quarter | MSYS2: the CI and the scripts use UCRT64 (MINGW64 is deprecated), on trial in the branch `test/ucrt64`; GitHub runner images (an old Ubuntu image is removed one day); clang-tidy version; the compiler warnings of a new GCC/Clang. The ARM64 job runs on `ubuntu-24.04-arm`, free for public repositories only. |
| **Linux distributions** | each new Ubuntu LTS or Debian stable | `.deb` install and start, AppImage start (glibc), Flatpak; the packages the `.deb` depends on. |
| **Sidecars** | each major version of the photo software, and on a user report | See below. The rule: a sidecar must follow its photo when it is renamed, and a sidecar the program does not know is left alone, never corrupted. |
| **EXIF and metadata** | every six months, and for each new camera a user reports | New or changed tags (Exif 3.0, UTF-8 strings), new RAW formats and maker notes, sub-second fields, time zones (`OffsetTime`). One test file per format in the tests. |
| **Photo software** | on a user report | What a photographer uses beside the program: Lightroom, Capture One, DxO, darktable, RawTherapee, ON1, digiKam, the camera makers' own software. For each: its sidecars (`.xmp`, `.dop`, `.cos`, `.pp3`...), the catalog that breaks when a file is renamed (and what to tell the user about it). |
| **Translations** | at each new text | `.lng` files in step with `English.lng`, `ANTREN_MISSING=1` on every dialog, help pages in EN and FR only (the Croatian and Tamil pages were removed in 3.4). |
| **PortableApps.com package** | at each release, and on tester feedback | Built outside the repository (the folder `90-distribution`): the PortableApps launcher ini is not in the code. Keep its language sections (`[Language]`, `[LanguageStrings]`, `[LanguageFile]`, `[FileWrite1]`, which write the Platform language into the settings file) and rebuild with the PortableApps.com Launcher Generator and Installer. Thread in the PortableApps.com forum (Beta Testing, then a release topic once accepted), and a Localizations thread opened 2026-12-08: review any `.lng` file posted there (encoding, header, placeholders). About 170 texts of the Qt port (`<QtPort>` section) are translated only in French and Chinese (Simplified); the 25 other languages show them in English. |
| **Documents** | at each release | CHANGELOG, WHATS_NEW, USER_GUIDE and the French versions, BUILDING / ARCHITECTURE / CONTRIBUTING when the structure changes, screenshots when the interface changes, the release line in the MetaInfo. |
| **Packaging and distribution** | at each release | Windows installer and portable, `.deb` amd64 and arm64, AppImage with its `.zsync`, Flathub (pull request on `flathub/fr.morfredus.AntRenamerQt`, `master` is protected). The winget pull request, the listings (AppImageHub, Softpedia and others: see the visibility log). To evaluate: Scoop, Chocolatey, an AUR package (only if someone asks and maintains it). The Linux files (`.deb` amd64 and arm64, AppImage) come from the CI run of the tagged commit; only the checksums and the GPG signature are made on the developer's computer. The Microsoft Store submission (3.3.1, sent on 2026-11-29): note whether an unsigned installer is accepted; if so, each version needs a new submission. |
| **Licences** | when a dependency or a contribution comes in | The port is GPL v2 or later. Moving to GPL v3 is allowed, but only with a real reason (a dependency or a contribution under a licence that is not compatible with v2). It touches `LICENSE`, the About box, `README`, `CONTRIBUTING`, `docs/PRESENTATION`, the `.deb` copyright, the Flatpak MetaInfo and the installer licence file. |
| **Security** | on each report, and at each Qt update | `SECURITY.md`; the CSV export (formula injection, done in 3.1.0-rc.3), paths and file names from outside. |

## Ideas to evaluate

No version yet; each waits for a real need.

- **Preview of the pictures** in the files list (today only the option to open the file on double-click). Heavy for big RAW files; thumbnails read from the embedded JPEG would be enough.
- **A second instance hands its command line to the running window** (paths, job, `-g -x`), brings it to the front and quits, instead of the information box. Needs a window busy with a run to refuse or queue the command line, and a lock tied to the settings folder. The simple way (box and quit) is in place and enough so far.
- **A batch file** (`.cmd`/`.sh`) written for a later renaming (undoing after the program is closed is done: the history is kept).
- **Code signing of the Windows files** (wanted by some download sites such as Softonic, and it avoids the SmartScreen warning). The signing foundation declined the application on 2026-11-13: not enough public visibility yet (stars, forks, contributors, external articles and discussions). Reapply when the project is better known. The paid options (a subscription, about 500 USD a year; a certificate such as Certum's open source one, from about 50 EUR a year) are not worth it for a free project for now. The program and the installer already carry version information, which any signing needs.
- **Creation date of the files**: only if a user asks, and only where the system allows it (Windows).
- **Windows 11 modern context menu**, on demand.
- **Optional code quality** (low value): `std::span` for `exportPreview`, `qScopeGuard` for `LocalFree` in `lastSysError()`, naming rule (`readability-identifier-naming`) now that clang-tidy is in place.
- **GPG signature of the Linux packages by the CI** (studied on 2026-12-03, not done: the signature stays local). It would need a signing subkey `[S]` on the project key (today the primary key signs and has only an encryption subkey), exported alone, kept as a secret in a protected GitHub environment (tags and manual runs only, with an approval), a republished public key (`docs/antrenamer-qt-public.asc`), and the local signature kept for the `--local-*` options. A signature would then mean "made by the workflow" instead of "made on the developer's computer".
- **Build provenance attestations** (Sigstore, `actions/attest-build-provenance`): no key to keep, checked with `gh attestation verify`. Only a complement to the GPG signature, which is the check promised in the README.

## Set aside

- **A 32-bit Windows build** (PortableApps.com tester, conditional: "if useful"): checked 2026-12-08, the MSYS2 `mingw32` repository has no Qt 6 (313 packages, none of them Qt; Qt 6 itself no longer supports 32-bit Windows 7 or 8). Building Qt 6 ourselves or changing the toolchain is out of proportion. The PortableApps package stays `Requires64bitOS=yes`.
- **A tag in the mask to place the number of duplicate names** (Date and time and EXIF actions), instead of `_01` before the extension: a deliberate choice, not useful. The suffix at the end of the name is what everyday software does; the tag would be empty without a collision and would leave its separator in the name; the Enumeration action and its `%num%` already place a counter anywhere. Only if someone really asks for it (then start with the format of the suffix: `_01`, `-1`, ` (1)`).
- **Automatic numbering of duplicate names in every action** (`_1`, `_2`...): done for Date and time and EXIF, where bursts of photos need it. In the other actions a name already taken is a mistake of the settings that the user should see, so it is refused and logged; the Enumeration action and its `%num%` tag already put a counter where the user wants it. To reconsider if a real case comes up.
- **Reading `.dop` data**: a DxO-only format.
- **Duplicate detection**, editing images, watching a folder, converting formats, writing the MP3 tags from the file names: outside what the program is for, as the author of the original answered.
- **A richer command line**: the current one is enough for automation.
- **Renaming from the clipboard**: too specific.
- **CMake `install()` rules**: done, a single `cmake --install` serves the Linux packages.
- **`File*` pointers in `FileList`**: addresses are stable (the vector holds `unique_ptr`); the only risk is a pointer kept after `remove()`.
- **`moveFile(..., QString& err)` signature**: three callers, all test the result.
- **A hash to check a file before an undo after a restart**: the size and the modification date are enough; a hash would only add the very rare case of a replacement with the same size and date, for more code and more reading of the files.
