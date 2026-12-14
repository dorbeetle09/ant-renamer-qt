# Ant Renamer Qt: function guide

*Every function of Ant Renamer Qt 3.5.0 with instructions.*
French version: [USER_GUIDE_fr.md](USER_GUIDE_fr.md). Recipes (step-by-step use cases): [USER_RECIPES.md](USER_RECIPES.md). Full details, page by page, with screenshots: the built-in help (F1). Differences between Windows and Linux: §13.

## 1. General principle

The work is done in three steps, one page each:

1. **Files**: build the list of files (and folders) to rename.
2. **Actions**: choose one or more renaming actions (the "batch").
3. **Log**: read what happened after clicking **Go**.

The preview at the bottom of the Actions page shows the current and future name of the selected file, live. The **Preview** column of the Files list (F5) shows it for the whole list.

The program only changes **names** (or copies the files under a new name); it never modifies the contents of the files, and the only date it changes, when you ask for it, is the modification date (*Set dates from EXIF...*, §3). It handles Unicode names (Greek, Japanese, Cyrillic...), files and folders.

## 2. Keyboard shortcuts

| Key | Function | Key | Function |
|---|---|---|---|
| F1 | Help | F9 | Go |
| Shift+F1 | About | Esc | Stop |
| F2 | Add files | F10 | Options |
| F3 | Add folders | F11 | Always on top |
| F4 | Filter files | Ctrl+F | Find in the list |
| F5 | Refresh preview | F12 | Undo |
| Shift+F12 | History | | |
| F6 / F7 / F8 | Remove selected / all / dead | Alt+F4 | Exit |
| Ctrl+1 / 2 / 3 | Files / Actions / Log page | Ctrl+F2 | Add to batch |
| Shift+F6 / Shift+F7 | Remove selected / clear the batch | Ctrl+O / Ctrl+S | Open / save a batch |
| Ctrl+↑ / Ctrl+↓ | Move up / down | Ctrl+Shift+↑ / ↓ | Move to top / bottom |

## 3. Files page

### Adding files
- **Files** (F2): standard file picker (Ctrl and Shift select several files). The order the system returns is not always the order displayed: sort the list afterwards if the order matters.
- **Folders** (F3): shows the drives and folders as a tree; select one or more, then tick what to add: the files they contain, the folders themselves, the subfolders (all levels). A field under the tree takes the path of a folder typed or pasted (added with the selection, if it exists). The choices are remembered.
- **Drag and drop** from the file manager (Explorer, Nautilus, Dolphin, Total Commander...): a window offers the same options. "Do not show this window again" remembers them (changeable in Options > Files & Folders); holding Ctrl or Shift when dropping shows the window once more.
- **Explorer menu** "Add to Ant Renamer Qt" (Windows; enable it in Options > Files & Folders). Several selected items arrive together in the window that is already open, which asks what to add like a drop does (unless "Do not show this window again" was ticked). Windows 11: *Show more options* (or Shift+F10).
- **Hidden and system files** (`desktop.ini`, `.git`...) of an added folder are skipped, unless *Include hidden and system files when adding a folder* is ticked (Options > Files & Folders). A file picked or dropped on its own is always added. Before a renaming, a warning (Yes/No) is shown if the list holds hidden or system files.
- **Command line**: see §8.

### Managing the list
| Button | Effect |
|---|---|
| Remove selected (F6) | removes the selected files from the list (not from disk) |
| Remove all (F7) | empties the list |
| Remove dead (F8) | removes files that no longer exist on disk |
| Filter files (F4) | keeps or removes the files that match a name, a date, a time of the day and a size |
| Find in the list (Ctrl+F) | selects the files whose name, folder or date contains the text typed |
| Refresh preview (F5) | fills the Preview column (not automatic, for performance). It uses the batch, or the action displayed if the batch is empty |
| Changed only | hides the files whose name does not change in the preview (a display filter only: they are still renamed, and a hidden file is never hit by "Remove selected" or the move buttons); refresh the preview first |
| Hidden files | shows the hidden and system files of the list; off by default: they are hidden and left alone by every operation (not renamed). A warning appears before a renaming when it is on and the list holds some |
| Up / Down / Top / Bottom | changes the processing order (drag and drop in the list works too) |

- **Columns**: right-click the header to show Folder, File name, Full path, Ext., Preview, Size, Creation date, Modification date. They can be resized and moved; one column at least stays visible.
- **Sorting**: click a header (again to reverse). By default the sort is natural: "file 2" before "file 10" (Options > Files & Folders gives the alphabetical order back). **Sorting really reorders the list, so it sets the processing order**, hence the numbering order of an enumeration. Right-click > *Unsorted items* removes the sort indicator.
- Right-click in the list: remove selected / all, select all, select none, invert the selection, refresh the preview, **Filter files...**, **Find in the list...**, **Export preview...**, **Set dates from EXIF...**.
- **Filter files...** (the funnel button of the toolbar, F4, and the right-click menu) keeps (or removes) the files of the list that match a name, a date, a time of the day and a size, all the ticked criteria together. The name is a list of masks (`*.jpg;IMG_??.png`: `*` and `?`, the whole name must fit, several masks separated by `;`) or a regular expression (found anywhere in the name; `^` and `$` tie it to the start and the end); capitals do not matter unless "Case sensitive" is ticked, and a folder is judged on its name too. The date is the modification date, the creation date (not kept by every Linux file system: such a file never matches) or the shooting date (EXIF, else the modification date). "From" and "To" give a period; "Time of the day" keeps, for example, everything shot between 14:00 and 15:00 whatever the day (22:00 to 02:00 works across midnight); the size limits are for files (a folder is judged on its dates). The files are only taken out of the list, nothing is touched on the disk. Press the button again to correct the filter: the last criteria are shown and the files it took out can be put back first (each one after the file that was before it); while a filter hides files, the count at the bottom turns orange and the button stays pressed; "Clear the filter" gives every file back.
- **Find in the list...** (Ctrl+F, and the right-click menu) opens a small window that stays open while you work: type a text, and *Next* / *Previous* select, one by one, the files whose name, folder, modification date or creation date contains it (dates as `2024-05-01` or `14:30`, or as the system shows them; capitals do not matter; the list wraps round). *Select all* selects every match, to remove or move them together.
- **Add folders** and the drag and drop window have an *Only files named* line: only the files whose name fits (masks, or a regular expression with its box ticked) are added. Folders are not concerned, and the line is not remembered for the next addition.
- **Export preview...** writes the files shown (the "Changed only" and "Hidden files" filters apply) to a CSV file (columns Folder, Name, New name; semicolon, every field quoted, UTF-8 with a BOM so that Excel and LibreOffice read the accents) or to a text file with the new names only, one per line. A file with no preview keeps its current name: refresh the preview first. Useful to proofread a big batch or to keep a trace.
- **Set dates from EXIF...** (right-click menu only: no button, no shortcut) gives the files, as their modification date, the shooting date written in their EXIF data (or XMP sidecar). A typical case: photos that were copied and whose date was overwritten. It is never automatic: a table shows the old and the new date of every file and nothing changes before you press **Set the dates**. Only the modification date kept by the file system changes: the content of the file, its EXIF data and its tags are not touched, and no date is typed by hand or invented (a file with no EXIF shooting date, a folder and a hidden file are left alone, and the log says why). The sidecar files (`.xmp`, `.dop`, the RAW of a JPEG...) follow their picture like in a renaming: they get the same date. The log keeps the old and the new date, and the history (Undo) puts the old date back. **The modification date is not a proof of authenticity**: for originals that must stay evidence, work on copies (option *Copy instead of rename*). On the command line, `--set-dates-from-exif` replaces the renaming (see the table of the parameters).
- Double-click a file: opens it with its associated program, if "Launch file on double click" is ticked (Options > Files & Folders).
- Folders can be in the list too: they are renamed like files (in list order); the files of the list that are inside a renamed folder follow it.

### Sidecar files of a photo
When a photo is renamed, its sidecar files are renamed with it, with nothing more to do:
- **Recognised**: `.xmp` (Lightroom, Capture One: `IMG.xmp`; digiKam, darktable: `IMG.CR2.xmp`) DxO PhotoLab `.dop` (`IMG.dop`, `IMG.CR2.dop`), RawTherapee `.pp3`, Capture One `.cos`, Camera Raw `.acr`, ON1 `.on1`, camera `.thm` and Apple `.aae`, upper-case extensions included.
- **RAW files**: renaming a JPEG also renames the RAW file with the same name (`IMG.jpg` and `IMG.ORF`, `.CR2`, `.CR3`, `.NEF`, `.ARW`, `.RAF`, `.DNG`, `.RW2`, `.PEF`, `.SRW`... 27 formats), with its own sidecars. Renaming a RAW takes its sidecars along but not the JPEG: put the JPEG in the list to rename the pair.
- **Method**: in Options > Processing, tick "Also rename the sidecar files (.xmp, .dop) of a renamed picture" (on by default). Then rename the photo as usual (for example `IMG_0001.CR2` → `Paris 001.CR2`): `IMG_0001.xmp` or `IMG_0001.CR2.xmp` becomes `Paris 001.xmp` or `Paris 001.CR2.xmp`.
- **Undo** (F12): the sidecars get their old name back with the photo.
- **Log**: the photo's line mentions the renamed sidecar.
- **Special cases**: if a file with the new name already exists, the sidecar is left alone and the log says so (the photo is renamed anyway); a sidecar that is also in the list follows without being renamed twice; no effect in "Copy instead of rename" mode and for folders.
- The neighbouring `.xmp` file is also read by the EXIF / IPTC / XMP action (§7).

## 4. Actions page: the 15 actions

Pick the action in the list, set its parameters (the *Notes* area under the parameters recalls the available tags; the names of other actions in the notes are links, and "see Help" opens the help), then **Add to batch** (Ctrl+F2). Several actions can be stacked: they apply in order, each on the name already changed by the previous ones (except the metadata actions, which read the real file). If the batch is empty, **Go** and the preview use the action currently displayed, once.

**Presets.** Under the settings of every action (except the multiple string replacement, which has its own *Predefined sets*), the *Presets* field names the current settings: type a name ("Photos: date + counter"), click *Save*; pick a name in the list to get the settings back (the empty first line lets go of the chosen preset), *Delete* removes it. A preset belongs to one action and keeps all its settings. The program brings some ready-made ones, taken from the [recipes](USER_RECIPES.md) (spaces to underscores, numbering, date in front, EXIF names, regular expressions for the usual cleanups...): they are in the same list, marked with a star, and a preset of yours with the same name replaces them. They are kept with the program settings.

**Folders and extensions.** By default a folder name is treated like a file name without extension: actions that work on the extension do nothing on a folder, and `%ext%` is empty. Options > Processing ("The last dot of a folder name delimits the extension") changes that.

| # | Action | Purpose | How to use it |
|---|---|---|---|
| 1 | **Change extension** | Replace or add an extension | Enter the new extension (without the dot). Empty field = removes the extension. Option: add after the existing one instead of replacing. |
| 2 | **String replacement** | Replace one text with another | "Search" / "Replace by" fields. Empty = deletes the text. Options: replace all occurrences (on by default, otherwise only the first), case sensitive (on by default), include the extension in the search, apply to the extension instead of the name, **wildcards** (see below), and **where to replace**: only at the beginning (default), only at the end or anywhere in the name (this works with wildcards too). |
| 3 | **Multiple string replacement** | Several replacements at once (accents, etc.) | 2-column grid (searched / replaced), applied line after line. Ctrl++ adds a line, Ctrl+- deletes the current line. Options: include the extension, case sensitive, *Repair names written in UTF-8 but read as ISO-8859-1* (`CafÃ©` becomes `Café`, applied before the grid; a name that is not such a mistake is left alone). A grid can be named and saved ("Predefined sets" list + *Save*; *Delete* removes a set, *Clear Table* empties the grid). Copy/Export and Paste/Import exchange the grid with Excel or a text editor (tab between columns). A "Remove west-european accents" set is provided. |
| 4 | **String insertion** | Insert a text at a position | Text, position (0 = before the first character or after the last one), from the start or from the end. Option: apply to the extension instead of the name. Tags `%name%`, `%ext%`, `%folderN%`, `%%`. |
| 5 | **Move string** | Move N characters | Number of characters, "from" position and "to" position (the second counts after the characters are removed), each from the start or the end. E.g. `abcdef`, 1 character from 2 to 4 → `abdecf`. |
| 6 | **Characters deletion** | Erase N characters | Three modes: from a position (from the start or the end), after a given string, or before a given string. Nothing is deleted if the string is not found. Option: apply to the extension. |
| 7 | **Enumeration** | Number the files | Mask containing `%num%` (e.g. `File %num%%ext%`; tags `%name%`, `%ext%`, `%folderN%`). Settings: *Start at*, *Digits* (leading zeros), *Increment by* (start and increment may be negative), *Number as* digits or letters (`A`...`Z`, `AA`, `AB`...; 1 = `A`, 27 = `AA`; the digits setting does not apply). Options: *Go back to start value* in each new folder (list sorted by folder), *Same number for files with the same name* (IMG_1234.JPG + IMG_1234.CR2: they must follow each other, sort by name). |
| 8 | **MP3 tags** | Name from the ID3 tags (v1, v1.1, v2.2, v2.3, v2.4) | Mask with `%author%`, `%title%`, `%album%`, `%year%`, `%genre%`, `%comm%`, `%track%`, `%name%`, `%ext%`, `%folderN%`. E.g. `%author% - %title%%ext%`. v2 values win, v1 fills the gaps. Characters forbidden in a file name are always replaced in the values (`"` → `'`, `?` → `.`, `\ / : * < > \|` → `-`). Option: two-digit track number. `$if` available (§6). A file without ID3 tags is not renamed (blue line in the log). |
| 9 | **Date and time** | Name from the file date | Mask in letters: `yyyy` `yy`, `mm` `mmm` `mmmm` (month), `dd` `ddd` `dddd`, `hh` `nn` (minutes) `ss`, `zzz` (milliseconds), `am/pm` `a/p` `ampm` (12-hour clock), `f` (original name), `e` (extension). Any fixed text goes in quotes. E.g. `yyyy'-'mm'-'dd hh'-'nn'-'sse`. The names of days and months are in the language of the system. Choice of creation or modification date (the creation date is missing on many Linux file systems: the modification date is then used). **Offset** in seconds. Files that get the same name (bursts) are numbered `_01`, `_02`... automatically, in the order of the shooting. The `c`, `ddddd` and `dddddd` tags of the original program do not exist. |
| 10 | **Random names** | Generate a name with a random part | Mask with `%random%` (+ `%name%`, `%ext%`, `%folderN%`). Type: random number (8 digits), "Windows tick count" (a counter of milliseconds, so sequential) or GUID (`{...}`, unique), or **characters drawn from a set**: digits, lower case, capital letters, your own characters, with or without the look-alikes (`0 O o 1 l I`), a length (1 to 64), and a text before and after. In a run, a random name is never given twice, whatever the folder (if the set is too small, the name gets longer). |
| 11 | **Change case** | Upper / lower case | Four choices: upper the first letter following given characters (space, hyphen, dot... to type in; the rest goes lower), upper the first letter of the name, all upper, all lower. Keep "use locale" on to convert accents (é → É). Options: also apply to the extension, or only to the extension (by default the extension is left alone). On Linux "a.txt" and "A.txt" are two different names. |
| 12 | **Names from a list** | Apply a list of names | One line per file, in list order (typed, or loaded/saved with *Open...* / *Save...*; *Clear* empties it). Options: add the original extension; use the list as extensions. A file without a matching line, or with an empty line, is not renamed. |
| 13 | **Regular expressions** | Advanced splitting / rearranging | *Expression* (PCRE2, not case-sensitive by default; `(?-i)` makes it case-sensitive) and *New name* with `$1`, `$2`..., `$&` (all that was found), `${10}`, `\$` for a literal dollar. It applies to the whole name including the extension, and to every match in it. E.g. `(.*) - (.*)\.mp3` → `$2 - $1.mp3` swaps artist and title. An invalid expression shows `<RegExp Error>` in the preview and renames nothing; an empty one changes nothing. |
| 14 | **EXIF / IPTC / XMP** | Name photos from their metadata | Mask with the tags of §7, plus `%num%` (same settings as Enumeration) and `$if`. **Offset** in seconds shifts the date tags. A file without any metadata is not renamed ("No EXIF info found"). |
| 15 | **EPUB** | Name e-books from their metadata | Mask with `%author%` (several authors joined with ` & `), `%title%`, `%year%`, `%publisher%`, `%lang%`, `%isbn%`, `%series%`, `%seriesnum%`, `%name%`, `%ext%`, `%folderN%`. E.g. `%author% - %title%%ext%`. Option: two-digit series number. `$if` available (§6). A file that is not a valid EPUB is not renamed (blue line in the log). Kept separate from EXIF on purpose. |

#### Wildcards in string replacement
- **Enabling**: tick "Use wildcards (* = any text, ? = any character)", off by default. It only concerns the *String replacement* action.
- **In the "Search" field**: `*` stands for any text (even empty), `?` for exactly one character. Every other character is searched as it is (`.`, `(`, `[`... have no special meaning).
- **The "Replace by" field stays literal**: `*` and `?` are written as they are.
- **The text found is as short as possible**: `a*b` in `a1b2b` finds `a1b`, not `a1b2b`. With "all occurrences", the search then continues in the rest of the name.
- **Example**: search `IMG_*_copy`, replace by `Photo`: `IMG_001_copy (1).jpg` becomes `Photo (1).jpg`.
- The choice is saved in batch files (`.arb`); an older batch loads with wildcards off. The other actions have no wildcards: put a *String replacement* with wildcards before them in the same batch. For more complex patterns, use the *Regular expressions* action.
- Not to be confused with the `*` and `?` wildcards of the **command line** (§8), which select the files to add.

### Managing the batch
The **Batch contents** panel lists the planned actions (tick box to show/hide it).
- **Add to batch** (Ctrl+F2), **Remove selected** (Shift+F6), **Clear** (Shift+F7).
- **Open** (Ctrl+O) / **Save** (Ctrl+S): `.arb` files (XML), compatible with Ant Renamer 2 in both directions. The arrow next to *Open* lists the 9 most recently used batch files.
- Reorder by drag and drop or with the 4 move buttons.
- In the classic layout an added action cannot be edited (remove it and redo it). In the modern layout: double-click to reload it in the editor, then *Validate the modification* (or the *Modify* button).

## 5. Start, stop, undo

- **Go** (F9): renames in a separate thread; the window stays usable, but what would modify the list, the batch or the options is disabled until the end.
- **Stop** (Esc): interrupts the processing; the files already processed stay renamed.
- **Undo** (F12): restores the old names of the **last pass**, sidecar files included. Every action of the batch run by Go is a pass (a batch of three actions leaves three passes), so you can undo again and again, always from the last one.
- **History** (Shift+F12, clock): lists the passes, newest first, grouped by **session** (one session = one run of the program: the heading gives its date and time), with the date and time, number of moves and action of each pass. *Undo up to this pass* undoes the chosen pass and all those made after it **in the same session**; a pass in the middle of a session cannot be undone alone. The other sessions are not touched, so you can undo yesterday's session while keeping today's. If today's session has renamed the same files again, the undo of the older one stops (file not found or changed). If a file was moved, deleted or changed outside the program (another size or date than right after the renaming), the undo stops there and the pass stays in the list; *Clear the history* forgets all the passes if one of them blocks the others. The last 50 passes are kept, **also after the program is closed**: you can undo the next day. The history is saved next to the settings file (the program folder in portable mode, the user profile otherwise: `antrenamer-qt-history.json`). In *Options > Files & Folders* the Undo button can open the history instead of undoing the last pass.
- **Always on top** (F11): keeps the window above the others.
- **Light / dark** (half-filled circle): switches the theme at once; *Options > Display > Theme* also offers "Follow the system" (default).
- **Copy instead of rename** (Options > Processing): the originals stay, the copies carry the new names; undo deletes a copy if it has not been changed since (otherwise it is kept and the log says so).
- **Synchronized folders** (pCloud, Dropbox, Nextcloud, OneDrive, Syncthing, a network disk...): pause the synchronization before a renaming, or work on a copy of the folder (or with *Copy instead of rename*). A synchronization running at the same time can conflict with the renaming (duplicates, "conflict" copies, a file seen as deleted then created). The program cannot detect it; the log and Undo (F12) are your safety net.

## 6. Format masks (actions 4, 7, 8, 10, 14, 15)

| Syntax | Meaning |
|---|---|
| `%name%` / `%ext%` | name without extension / extension with the dot (empty for a folder) |
| `%folderN%` | N-th parent folder (`%folder1%` = the closest). Negative: from the root (`%folder-1%` = the drive on Windows, the first folder on Linux). |
| `%count%`, `%countr%`, `%countfiles%`, `%countfilesr%`, `%countfolders%`, `%countfoldersr%` | **for folders in the list**: number of items inside (`r` = recursive, `files` / `folders` = only those). On a file the result is 0. |
| `%size%` | size of the file in bytes (empty for a folder) |
| `%crc32%`, `%md5%`, `%sha1%` | checksum of the file content, in lower case hexadecimal (empty for a folder). The file is read only when the tag is used: on big files, the preview takes longer. |
| `%num%` | the counter (Enumeration, EXIF) |
| `%%` | a literal `%` |
| `$if(cond,then,else)` | (MP3, EXIF) if `cond` is not empty: `then`, otherwise `else`. Put values containing a comma or parenthesis in quotes (a quote itself: `""`); tags are not expanded inside quotes. `$$` = a literal `$`. |

An unknown tag (typing error) stays as it is in the name, "%" included: you notice it in the preview. Tag names are not case-sensitive.

`$if` example (MP3): `%author%$if(%title%, - %title%,)%ext%` only adds " - title" when the title exists.
A folder delimiter in the result moves the file into that folder (*Force folders* option creates it): `\` on Windows, **`/` on Linux** (it works on Windows too). `%name%/` puts each file in a folder named after it; `../%folder1% ` goes up one level.

## 7. EXIF, IPTC, XMP tags (action 14)

- **EXIF** (JPEG and TIFF/RAW files): `DateTimeOriginal`, `DateTimeDigitized`, `DateTime`, `Make`, `Model`, `BodySerialNumber`, `LensMake`, `LensModel`, `ExposureTime`, `FNumber`, `ISOSpeedRatings`, `FocalLength`, `FocalLengthIn35mmFilm`, `ExposureBiasValue`, `ShutterSpeedValue`, `ApertureValue`, `ExposureProgram`, `ExposureMode`, `MeteringMode`, `Flash`, `WhiteBalance`, `SceneCaptureType`, `Orientation`, `ExifImageWidth`, `ExifImageLength`, `XResolution`, `YResolution`, `ResolutionUnit`, `ColorSpace`, `Software`, `Artist`, `Copyright`, `ImageDescription`, `UserComment`, `ExifVersion`, `MakerNote`.
- **IPTC** (JPEG): `IptcKeywords`, `IptcCaption`, `IptcHeadline`, `IptcObjectName`, `IptcByline`, `IptcBylineTitle`, `IptcCopyright`, `IptcCredit`, `IptcSource`, `IptcCity`, `IptcSublocation`, `IptcState`, `IptcCountry`, `IptcCountryCode`, `IptcDateCreated`, `IptcTimeCreated`, `IptcCategory`, `IptcSupplementalCategories`, `IptcSpecialInstructions`, `IptcUrgency`, `IptcWriter`, `IptcTransmissionReference`.
- **XMP** (JPEG, PNG, WebP, TIFF, DNG, `.xmp` files): `XmpTitle`, `XmpDescription`, `XmpKeywords`, `XmpHierarchicalKeywords`, `XmpCreator`, `XmpRights`, `XmpRating`, `XmpLabel`, `XmpCreateDate`, `XmpModifyDate`, `XmpDateCreated`, `XmpCreatorTool`, `XmpHeadline`, `XmpCredit`, `XmpSource`, `XmpCity`, `XmpState`, `XmpCountry`, `XmpCountryCode`, `XmpLocation`, `XmpCategory`, `XmpInstructions`, `XmpAuthorsPosition`, `XmpCaptionWriter`, `XmpTransmissionReference`, `XmpLens`.

Good to know: a missing tag gives an empty text; multiple values are joined with ", "; dates (`yyyy:MM:dd HH:mm:ss`) become `yyyy-MM-dd HH-mm-ss`; only the first 512 KB of the file are read; the neighbouring `.xmp` (IMG.xmp, IMG.CR2.xmp) overrides the embedded XMP. To take the first tag available: `$if(%XmpTitle%,%XmpTitle%,%IptcObjectName%)%ext%`.

## 8. Command line

| Parameter | Effect |
|---|---|
| `-b file.arb` | loads a batch |
| `-g` | starts the processing once files and batch are loaded |
| `-x` | exits when the processing is done |
| `-q` | silent mode for scripts: no window, no dialog, same as `-g -x`. Exit code: 0 all done, 1 at least one file failed, 2 nothing done (no file, no batch, unreadable batch file, hidden files in the list), 4 an option of the line is not understood (nothing was renamed). Without `-q`, a launch with `-g` or `-x` while another window is open returns 3 (only one window at a time) |
| `--dry-run` | silent preview for scripts: no window, nothing is renamed. Prints `old path -> new name` (UTF-8) on stdout for each file that would change. On stderr: one `Refused: path: reason` line for each file the real run would not rename (a name already used on the disk or given twice in the list, an empty new name, a file that is gone, an action that leaves the file alone), `Skipped:` for a hidden file, then the totals. On Windows the program has no console of its own: redirect the output (`> plan.txt`) or pipe it (`\| more`) to read it. Exit code as the real `-q` run would give: 0 all done, 1 some file would fail (name already used, given twice, empty or missing; an action that leaves a file alone is not a failure), 2 nothing to do (no file, no batch, hidden files in the list), 4 an option is not understood (also `--set-dates-from-exif`). The texts are in English whatever the language of the program |
| `--set-dates-from-exif` | instead of renaming, gives the files their EXIF shooting date as modification date. With `-g` or `-q` it runs at once (the option is the consent), alone the window shows the table of the dates and asks first |
| `-af` / `-aF` / `-afr` | adds the following files / folders / recursive content of folders (wildcards `*` `?` accepted) |
| `--filter-name MASKS`, `--filter-regex EXPR` | after all the paths are added, keeps only the files whose name fits (masks separated by `;`, or a regular expression found anywhere in the name). `--filter-case` makes the comparison case sensitive |
| `--filter-date modified\|created\|shot`, `--filter-from DATE`, `--filter-to DATE` | the date to look at (default modified; shot = EXIF, else modified) and a period, `yyyy-MM-dd` or `yyyy-MM-ddTHH:mm[:ss]` (`--filter-to` with a date alone keeps that whole day) |
| `--filter-time-from HH:mm[:ss]`, `--filter-time-to HH:mm[:ss]` | a time of the day, whatever the day (from after to works across midnight) |
| `--filter-min-size N`, `--filter-max-size N` | size limits in bytes, or with `K`, `M`, `G` (1K = 1024 bytes) |
| `--filter-remove` | takes out the files that match the `--filter-*` criteria and keeps the others (every criterion given must hold) |
| `--log-keep ok,error,unchanged` | what the log file (Options > Events, *Save log to file*) keeps for this run; everything by default |
| `--shell path` | adds the path to the window that is already open (used by the Explorer menu) |
| `--install-shell` / `--remove-shell` | adds / removes the Explorer menu entry (Windows), then exits |

Only one window can be open at a time: a second launch shows a message and quits, except when it is given only paths (a file dropped on the program or its shortcut, "Open with"), which are then added to the open window, like `--shell`.

Examples: `antrenamer-qt.exe -b d:\test.arb -af c:\data\*.* --filter-name "*.jpg;*.png" --filter-from 2024-05-01 -g -x` (Windows: only the pictures dated from 1 May 2024), `antrenamer-qt.exe -b d:\test.arb -af c:\data\*.* -g -x` (Windows), `antrenamer-qt -b ~/test.arb -af "/data/*" -g -x` (Linux, quote the wildcards so that the shell does not expand them).
Without `-a`, 2.07 behaviour: a name ending in `.arb` is a batch, a folder is added recursively.

## 9. Log page

Each processed file gives one line: **green** (renamed, old → new name; the full path when the folder changes; sidecar files mentioned), **blue** (not renamed: identical name, missing tag, empty line or end of the list, file missing), **red** (error: name already used, invalid character, file locked).
Buttons: **Filter** (Successes / Errors / Not renamed), **Clear**, **Save** (CSV or text file), **Copy** (clipboard); right-click in the log: Clear, Copy.
The *Save log to file* option (Options > Events) saves it automatically after each run in UTF-8, with an option to append to an existing file (on the command line, `--log-keep` chooses which lines it keeps: successes, errors, unchanged files). With a `.csv` file name (the default choice in the file dialog) it is a CSV that Excel or LibreOffice open with the accents right, one line per file with four columns: Folder, Original name, New name, Reason (why it was not renamed), ready to filter; with `.log` or `.txt` it is two tab-separated columns (`v` success, `x` error). The *Save* button of the Log page offers the same two formats.

## 10. Options (F10)

Changes apply when you click OK; the language and the modern layout too, without restarting (the window is rebuilt, your files and batch stay).

| Page | Settings |
|---|---|
| **Display** | live update, automatic column resizing, icons by extension, modern layout and its page arrangement (Tabs, Single screen in bands, Single screen in columns), forced font and size, history size of the drop-down lists (1 to 200), **theme** (system, light, dark), **look for a new version at start** (off by default: once a day it asks GitHub for the list of releases, nothing else is sent; also the "Check for updates" button of the About window), **also tell me about beta and release candidates** (off by default: only final versions are announced), auto-completion, **icon set** (§12), **portable mode** (settings kept in the program folder) |
| **Files & Folders** | do not ask on drag and drop and the options to use, natural sort, open the file on double-click, include hidden and system files of added folders, what the Undo button does (undo the last pass, or open the history), Explorer menu entry (Windows) |
| **Processing** | copy instead of rename, generate a log, daylight saving by file date, also rename sidecar files (`.xmp`, `.dop`, `.pp3`..., and the RAW files of a renamed JPEG; they get their old name back on undo), force folders (creates them), detect `x:\` and `\\` (Linux: `/`) as absolute paths, last dot of a folder name = extension |
| **Events** | at the start of a run: switch to a page, clear the log; at the end: switch to a page, clear the files list, clear the batch, save the log to a file (with "append") |
| **Language** | interface language (27 `.lng` files; translator and version shown) |

Settings are stored in your profile (`%APPDATA%\AntRenamerQt` on Windows, `~/.local/share/AntRenamerQt` on Linux). Portable mode: an `antrenamer-qt.ini` file next to the program keeps all settings in that folder (the checkbox in Options > Display creates or removes it; an empty file is enough).

## 11. Modern layout

Same engine, other presentation, set in Options > Display. It is the default of a **new installation** since 3.1 (single screen, in bands: no settings file yet, or an empty one); if you already have settings, your layout is kept, and you can switch to the modern one in the options. Untick *Modern interface layout* to go back to the classic layout at any time. Counters "Files (100)", "Actions (2)" on the page buttons; a thin toolbar per page; in single-screen modes Ctrl+1/2/3 shows or hides a pane; splitters can be dragged and are remembered; the columns layout falls back to bands below ~900 pixels wide; batch actions can be edited by double-click.

## 12. Icons, help and languages

- **Icon set** (Options > Display): four sets, **Modern** (default since 3.0: line icons drawn by the program, sharp on any screen, light and dark theme), Scrows, Windows XP and Windows XP Large. The help shows the four sets side by side (Options page). The choice applies at once.
- **Help** (F1): 18 pages with screenshots, in English and French (every other language sees English).
- **Interface languages**: 28 language files (English and 27 translations). To add or fix one, see [TRANSLATING.md](TRANSLATING.md).

## 13. Windows and Linux

| Topic | Windows | Linux |
|---|---|---|
| Folder delimiter in a new name | `\` (and `/`) | `/` only; `\` and `:` are ordinary characters of a name |
| Absolute path option | `x:\...` or `\\server\...` | a name beginning with `/` |
| Case-only rename (`a.txt` → `A.txt`) | works (names are case-insensitive) | the two names are different files |
| Creation date | stored by the file system | often missing: the modification date is used |
| Explorer context menu | yes (Windows 11: *Show more options*) | no (use drag and drop or the command line) |
| Settings | `%APPDATA%\AntRenamerQt` | `~/.local/share/AntRenamerQt` |
| Program name | `antrenamer-qt.exe` | `antrenamer-qt` |
| Packages | installer and portable zip | `.deb` (amd64, arm64), AppImage, Flatpak (Flathub) |

## 14. Known limits

- EXIF: 36 tags only, MakerNote not decoded; IPTC read only in JPEG.
- Audio tags: ID3 only (MP3); FLAC, OGG, M4A are not read.
- Undo: pass after pass (the last 50, kept when the program is closed), inside a session only from its last pass; the copies made with "Copy instead of rename" are deleted by the undo if they have not been changed since (the originals are never touched).
- Set dates from EXIF: only the modification date is set (the creation date cannot be changed the same way on Linux), from the EXIF `DateTimeOriginal` tag or the XMP sidecar; a file without it is left alone.
- The short Windows 11 context menu is not supported (use "Show more options").
- Flatpak: the program sees only what you give it, through the system pickers, and the system keeps the permission. Add a folder with "Add folders". A file given alone (file picker, drag and drop) cannot be renamed on its own, since a renamer creates files next to the ones it is given: the program asks for the folder that contains it. A folder dropped from the file manager is asked again the same way (the file manager gives it read-only, for the session). If you decline, the file is refused, without being touched, and a warning is shown. Network shares mounted by the file manager (SMB, NFS) are not visible. The program has no network access, so the new-version check is not offered; the update comes from Flathub.
