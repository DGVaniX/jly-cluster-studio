<img src="docs/icon.png" width="96" alt="">

# Cluster Studio

A Windows app that shows a JLY instrument cluster's own interface with a simulated car, and lets you design themes for it.
It has no connection to a car. It uses the network only to ask the maker's server for the latest BMW software and GitHub for a newer version of the app.

**[User guide with screenshots](docs/GUIDE.md)**

<img src="docs/img/editor.png" width="800" alt="The editor">

## Make themes, share them, build a community

**A whole theme is one file.** Design a look, save it as a `.cstheme` file and share it; anyone can import it into their own
Cluster Studio in two clicks. Create your own, try other people's, and let's build a community of custom cluster themes.
See [Share your themes](docs/GUIDE.md#share-your-themes).

## Download and install

1. From the repository's **Releases** page, get `ClusterStudio-1.0.0-Setup.exe` (or the `.zip`: unzip it and run `Cluster Studio.exe`, no installing).
2. Run it. No administrator rights are needed. The program is not code-signed, so Windows SmartScreen may warn you:
   choose **More info**, then **Run anyway**.
3. On the start screen, choose the `JLY_Dash.zip` update file from your cluster's seller. Use a **full** update.

**No cluster firmware, pictures, fonts, logos or themes come with the program.** Everything you see is read from your own file.

### Getting the latest cluster software

The latest version for these clusters can be downloaded from the maker's server:

- Version details: <http://api.sntron.cn/download/t5q/JLY_Dash/bmw/GW/bmw.json>
- Download folder: <http://api.sntron.cn/download/t5q/JLY_Dash/bmw/GW/>

The start screen shows the latest version from this listing and has a **Download** button (**BMW clusters only**).
Press it, then **Import and open**. The latest file is a partial update, so the first time the app also fetches the
maker's full BMW update (93 MB) and takes from it the car pictures, warning icons and fonts the latest leaves out. Both
files are checked against a known checksum. You can also choose your own update files on the start screen; import a full
one before a partial one. These are plain `http` links to a server this project does
not control, so check that the file is the one for your cluster before installing anything on it.

## Updates and versions

When it starts, the app asks GitHub whether there is a newer release. Nothing is downloaded until you press **Download**, and
**Install now** closes the app and runs the new setup over the copy you are using. Themes, imported firmware and settings stay.
The download is checked against the checksum GitHub lists for it. Changes are in [CHANGELOG.md](CHANGELOG.md).

To publish a version: raise `VERSION`, add it to `CHANGELOG.md`, build, commit, push, then run `package/release.py`.

## Start screen

Pick firmware that is already loaded, or choose or drop a `JLY_Dash.zip`. The app checks the file and shows its version,
size, region and whether it can run here before you import it. The home button in the editor brings this screen back.

- `--data <folder>` skips the start screen; `--start` forces it. The log is `emulator/settings/studio.log`.
- Firmware formats are in `importer/firmware_formats.py`. To support another cluster, add a class there.
- What the cluster's USB port can do: see `docs/usb.md`.

## Theme tools

- **Theme tools** (the ··· button): save a theme as one `.cstheme` file or import one, check it against the open firmware, save a preview sheet of every style and drive mode, and replace fonts. A replacement font takes the original font's name.
- **Show original** compares with the look before your changes. **Redo** sits beside Undo. **Adjust the whole set** changes hue, saturation and brightness.
- **Factory codes** (top right) lists the codes from `docs/factory-codes.md`.

## Headlights

**Headlights** switches the position lamps on in the preview. In the Theme tab, choose **Headlights** to make picture and colour changes that apply only then, or add a 1920 x 720 overlay picture for new elements. Positions of things cannot differ with the headlights. Not tried on a real cluster.

## Connection information

The start screen's **Connection** tab, and the ⓘ button next to the firmware list in the editor, show the login settings written in that firmware's `etc` folder: username, hostname, address, port and type. Anything not written there shows **Not available**. These describe the real cluster's Linux system; the emulator itself cannot be connected to. `tests/ui/startconn.qml` tests it (it needs a test firmware `emulator/data-zzconn`, described in the file).

## Using the cluster

| Action | On screen | Keyboard | Mouse on the cluster |
|---|---|---|---|
| Open or close the menu | Menu | M | |
| Move | Arrow buttons | Arrows | Scroll |
| OK | OK | Enter | Click |
| Back | Back | Esc | Right-click |

## Making a theme

- **Change a colour:** click a colour circle, choose a new one, then Apply. It changes in every image of the set.
- **Change one picture:** press *Pick from screen* and click that part of the cluster, or choose it from the list. Then use Replace, or Edit to open it in your own picture editor. The cluster updates when you save there.
- Pictures are fitted to the original size automatically. Undo, Reset and *Changed only* are always available.
- Themes are saved in `emulator/themes`. Only changed files are stored.

## Cluster software versions (top right)

| Version | Use it for |
|---|---|
| Sep 2025 (r38174) | Previewing and making updates |
| Dec 2025 (r39901) | Previewing and making updates; newer styles |
| Newest, editable layouts (experimental) | Editing the screen layouts |
| **Import firmware…** | Turn your own `JLY_Dash.zip` into a version you can preview and theme |

**Importing:** pick *Import firmware…* in that menu and choose a firmware zip. If it is locked, the app tries the
known password and asks you for one only if that fails. It takes about half a minute and adds the firmware to the list.

## What you can change

- **Pictures:** colours (click a colour, pick a new one, Apply) and single pictures (Replace, or Edit in your own editor). Drive modes Eco, Comfort and Sport edit separately.
- **Cars:** change a factory car or add your own, with your pictures, your door pictures or the built-in 3D door sets. Uploads are sized to match the original.
- **Edit:** the car, door diagram, warning lights, texts, gauges and the message box. The screen edge is shown; nothing can leave it. Hold Shift, or use ↔ ↕, to move in a straight line. Positions are saved per style.
- **Styles:** add a new style (with a checklist of what a safe cluster needs) or the close 6WB look. Each gets its own entry in the cluster's style menu; the originals stay.
- **Messages:** show any car message on the cluster and edit its text and picture. The Messages tab lists each one's car message ID, read from the CAN firmware.
- **Texts and languages:** edit any text, add a language (starts in English) and show a text where it appears.

## Cluster software versions (top right)

| Version | Use it for |
|---|---|
| Sep 2025 (r38174) | Previewing and making updates |
| Dec 2025 (r39901) | Previewing and making updates; newer styles |
| Newest, editable layouts (experimental) | Editing the screen layouts. Built from decompiled source, so a few details differ from the real cluster |

## Making an update for the real cluster

**Experimental: not yet tried on a car. A wrong update can leave the cluster unable to start.**

**Create update** turns the current theme into two files in the seller's format, built for the software you have open:

- `update-builder/out/<theme>/theme/JLY_Dash.zip` installs the theme
- `update-builder/out/<theme>/restore/JLY_Dash.zip` removes it and puts the original files back

Before installing: your cluster must run **the same software** you built from; have the seller's recovery file and the
restore file on a second USB stick; install only while parked. The file must be named `JLY_Dash.zip`.

Updates can be made for Sep 2025 (r38174) and Dec 2025 (r39901). The app recognises the software by its startup file and
refuses anything else. For Sep 2025 you choose the worldwide or Chinese region.

How it works: the cluster's `Launcher` program is not changed. A small add-on in `/etc/theme` makes Launcher find the
theme's files first. The startup file `/etc/qtenv.sh` gets a few lines to load it, and starts the original interface if
the themed one crashes. It cannot detect a theme that runs but looks wrong; use the restore file for that.

## Building from source

Needs Visual Studio 2019 (C++), Qt 5.14.2 (msvc2017_64) in `tools/qt/5.14.2`, and Python 3.10 or newer with
`pyelftools` and `capstone` in `tools/venv`.

```powershell
source\build.bat
package\build_installer.bat
python package\build_package.py --python <Python folder> --redist <VC runtime folder> --out dist
```

- `source`: the app. `importer`: reads update files. `update-builder`: makes update files. `package`: makes the download.
- `tests`: click-through and file-check tests. Most need firmware you have imported yourself.

Third-party licences are in `NOTICES.md`. This project is not connected with BMW, JLY or any seller of these clusters.
