# Cluster Studio user guide

Cluster Studio shows a JLY instrument cluster's own interface on your PC, with a simulated car, and lets you make themes for it.

**Contents:** [Install](#install) · [Start screen](#start-screen) · [The editor](#the-editor) · [Theme](#theme) · [New styles](#new-styles) · [Cars](#cars) · [Drive](#drive) · [Lights](#lights) · [Messages](#messages) · [Texts](#texts-and-languages) · [Edit mode](#edit-mode-moving-things) · [CarPlay and mirroring](#carplay-and-mirroring) · [Theme tools](#theme-tools) · **[Share your themes](#share-your-themes)** · [Software versions](#software-versions) · [Connection information](#connection-information) · [Factory codes](#factory-codes) · [Create update](#create-an-update-for-the-cluster) · [If something goes wrong](#if-something-goes-wrong)

## Install

From [Releases](https://github.com/DGVaniX/jly-cluster-studio/releases) take either:

- `ClusterStudio-…-Setup.exe`: installs, and adds Start menu and desktop shortcuts.
- `ClusterStudio-…-win64.zip`: unzip anywhere you can write to, and run `Cluster Studio.exe`.

The program is not code-signed. If Windows SmartScreen appears, choose **More info**, then **Run anyway**.

## Updating the app

The app shows its version at the top of the start screen and at the bottom of the editor, and tells you when GitHub has a newer one. Nothing is downloaded until you press **Download**; **Install now** then closes the app and runs the new setup over the copy you use. Your themes, imported software and settings stay. **What's new** opens the release notes. Versions before 1.1.0 have no updater: download 1.1.0 once from Releases.

## Start screen

![Start screen](img/start.png)

1. **Loaded firmware**: cluster software you have already imported. Double-click one to open it.
2. **Latest software (BMW clusters only)**: press **Download**. The first time it also fetches the maker's full update (about 130 MB in total), so that car pictures and warning icons are there.
3. **Choose a firmware file**, or drop a `JLY_Dash.zip` on the window. Import a full update before a partial one.
4. **Details** of what you selected: version, size, region and whether it can be opened. **Connection** shows the login settings written in that software.
5. **Import and open** (or **Open**). Importing takes a minute or so.

## The editor

![The editor](img/editor.png)

1. **Theme**: pick one, or make a new one, duplicate, rename, delete or open its folder.
2. **Undo** and **Redo**.
3. **···**: [theme tools](#theme-tools).
4. The open **software version**, the list of **factory codes** and **connection information**.
5. **[Create update](#create-an-update-for-the-cluster)**.
6. The **cluster**, running live. Your changes show here at once.
7. The car's buttons: arrows, **OK**, **Menu** and **Back**.
8. **Drive mode**: Eco, Comfort or Sport. Each can look different.
9. **Pick** (click a part of the cluster to find its picture), **Headlights**, **CarPlay**, show the original look, and **Edit**.
10. **Styles**: the cluster's gauge layouts, plus any you add with **New style**.
11. The **tabs**, described below.

| Action | Keyboard | Mouse on the cluster |
|---|---|---|
| Menu | M | |
| Move | Arrows | Scroll |
| OK | Enter | Click |
| Back | Esc | Right-click |

## Theme

![Theme tab](img/theme-tab.png)

1. **This style**: show only the pictures of the style on screen, or all of them.
2. **All modes, Eco, Comfort, Sport, Headlights**: which look you are changing. Changes made under **Headlights** apply only with the lights on.
3. **Colours**: click one, choose a new colour and **Apply**. It changes in every picture of the set.
4. **Adjust the whole set**: hue, saturation and brightness.
5. **Changed only** and **Reset set**.
6. The **pictures**. Click one to **Replace** it with your own file, **Edit** it in your picture editor, export it or reset it. Sizes are matched to the original automatically.

The quickest way to find a picture is **Pick**, then click that part of the cluster.

**More in the Theme tab**

- Click a picture to open it: **Replace**, **Edit** (opens in your picture editor; saving there updates the cluster), **Save a copy**, **Reset**, or **Move on screen**. Where several pictures lie on top of each other, **Also at this spot** lists the others.
- **Hold to see original** shows the untouched picture while you hold it.
- You can drop a picture file straight onto the preview.
- Under **Headlights** you can add a 1920 x 720 **overlay** picture with transparency, for new elements that appear with the lights on. Positions of things cannot differ with the headlights.
- The **eye** button under the cluster shows the whole original look; press it again to return.

## New styles

**New style** at the end of the style strip adds your own gauge layout; the originals stay.

- Choose a **background picture** and **colours**.
- Tick the parts it has: speed dial, RPM dial, fuel bar, coolant bar, gear, clock. The editor says which parts needed for driving are **missing**.
- **Position the elements** to arrange them.
- Warning lights, turn signals, messages and the door diagram are always included. You can move them, not remove them.
- **Delete this style** removes it.

## Cars

![Cars tab](img/cars.png)

1. **Search** the car list.
2. **New car**: add your own.
3. Click any car in the list to edit it.

### Add your own car, step by step

1. Open the **Cars** tab and press **New car**. It starts as "My car".
2. Type its **name**, as it should appear in the cluster's car list.
3. In **Based on**, choose the model you really drive. The cluster uses it to talk to the car, so a wrong choice can show wrong values.
4. Add **pictures**, one per colour: **Add your own picture**, or drop a file on a row to replace it. A PNG with a transparent background is best. A picture with a solid background would show as a box, so the app offers to remove the background. Sizes are matched to the original. Type a name for each colour, and remove the ones you don't need.
5. Choose the **open doors** pictures (below).
6. Press **Show on cluster**, then open doors in the **Drive** tab to check them.

![Car editor](img/car-edit.png)

1. Back to the list, and **Show on cluster**.
2. The car's **name**.
3. **Based on**.
4. The **colour pictures**: Replace or remove each.
5. **Add your own picture**, or one of the pictures already in the cluster's software.
6. **Open doors**: Standard (the cluster's own diagram), a ready-made 3D set (Sedan, Coupé, Cabrio, SUV), or **Own**.
7. **Own** door pictures. Add **All closed** first, then each open door, hood and trunk (scroll down for Trunk). Use pictures with the same canvas size as the closed car. A picture of the whole car with one door open is fine: only the door is kept, so doors can be combined.

**Delete this car** is at the bottom.

### Edit a car that is already there

Click it in the list. You get the same page: rename it, replace its colour pictures, add colours or choose other door pictures, then **Show on cluster**. **Back to the original** undoes all your changes to that car.

### Show or hide the car on the cluster

In the cluster's own menu, open **My Car > Vehicle Settings** and switch **Car model** (just above **Back**). The cluster remembers it for every style and theme. With only the BC button: tap to move down, hold to select. Door diagrams and warnings still show.

## Drive

![Drive tab](img/drive.png)

1. **Demo drive**: speed and revs move on their own.
2. **Sliders** for speed, engine speed, fuel, temperatures.
3. **Gear**.
4. **Doors and signals**: open doors, the trunk or hood, and switch the indicators on.

## Lights

![Lights tab](img/lights.png)

1. Click any **warning light** to switch it on or off and see where it appears.

## Messages

![Messages tab](img/messages.png)

1. **Search** the car's messages.
2. **Edited only**: the ones you changed.
3. Click a message to show it on the cluster, then change its text or picture.

## Texts and languages

![Texts tab](img/texts.png)

1. The **language** you are editing.
2. **+ Language**: add one. It starts as a copy of English.
3. **Search** all texts.
4. Filter by menus, messages, lights or edited.
5. Click a text to change it, or to see where it appears.

## Edit mode: moving things

Press **Edit** under the cluster.

![Edit mode](img/edit-mode.png)

1. The blue frame is the **edge of the screen**. Nothing can leave it.
2. What you are moving: **Car**, **Door diagram**, **Warning lights**, **Texts** (and the message box), or **Anything**, which adds a list of every element with thumbnails.
3. **Show or hide** the selected thing in this style.
4. Move **freely**, only sideways or only up and down. Holding **Shift** also keeps a straight line.
5. **Size**.
6. **Reset** the selection, **copy to all styles**, or reset the whole style.
7. **Done**.

Arrow keys move by 1 pixel (10 with Shift). Positions are saved separately for each style.

## CarPlay and mirroring

![CarPlay preview](img/carplay.png)

1. **CarPlay** pretends a phone is connected.
2. The **window editor** button. See the note below.
3. A drawn **stand-in map** shows where the phone's picture would appear. Real CarPlay or Android mirroring cannot run on a PC.

**Note:** the extras made for the "6WB Original" look (map in the centre or on the rev counter, the mirroring window editor, and the swipe rows in *Mobile Connectivity*) only work in a theme with that look's settings. **That theme is not included in the download**, so in other themes the window editor button only tells you this.

Where the editor is available, it sets position, width, height, shape, corner rounding, edge fade and opacity, separately for the centre and the rev counter and for each drive mode. In the car, a short press of **BC** moves down the menu and a hold selects.

## Theme tools

![Theme tools](img/theme-tools.png)

1. **Save theme as a file** (`.cstheme`) to back up or share it.
2. **Import a theme file.** Only import themes from people you trust: a theme can contain screen code.
3. **Check** the theme against the open software.
4. Save a **preview sheet** of every style and drive mode.
5. Replace **fonts**.

## Software versions

The version button at the top (for example **Dec 2025 (r39901), imported**) lists every software you have loaded.

- Pick one to switch. A theme keeps only your changed files, so you can check it on each version.
- **Import firmware…** turns your own `JLY_Dash.zip` into another version. If it is locked, the known password is tried first and you are asked only if that fails.
- **Pictures in the cluster's software** browses the pictures that come with it.
- The **home** button returns to the start screen.

## Connection information

The **ⓘ** button, or the **Connection** tab on the start screen, shows the login settings written in that software: username, hostname, address, port and type, with copy buttons. Anything not written there shows **Not available**. These describe the real cluster's Linux system; the emulator itself cannot be connected to.

## Factory codes

The list button next to the version opens the codes inside the app, with a search box.

> **Warning: these are hidden service functions, and none has been tried on a real cluster. Never enter 5001: it starts flashing the cluster without asking.**

System Settings > Factory Settings: set four digits, then hold OK. Nothing on screen confirms a code.
The same 18 codes are in Sep 2025 (r38174), Dec 2025 (r39901) and the "Newest, editable layouts" firmware.
Each was entered in the emulator on all three. None has been tried on a real cluster. "Code" in the last column means read from the program, not seen happening.

### Do not use

| Code | What it does | Basis |
|---|---|---|
| **5001** | Starts flashing the cluster's MCU with an experimental file (`/etc/mcu/Experiment/...bin`) after half a second, without asking. The file is not in any of our firmware packages | Emulator (r38174, r39901) |

### Open a page

| Code | Page | Basis |
|---|---|---|
| 0168 | Odometer, fuel tank and vehicle model | Emulator |
| 0169 | General factory settings (door swap, gauges, fuel type, units and more) | Emulator |
| 0856 | Fuel tank setup. The cluster's log calls it "camera setup" | Emulator |
| 0862 | Phone mirroring resolution | Emulator |
| 4321 | Shell commands: runs command files found on storage | Emulator |

### Switches

| Code | What it does | Basis |
|---|---|---|
| 9001 / 9000 | ADB on / off | Emulator |
| 0337 | Wi-Fi Direct on, and apparently SSH | Code |
| 3902 | Adds or removes one extra dashboard style. Enter again to undo | Emulator |
| 0181 | Ignores the gear signal and shows P. Saved; enter again to undo | Emulator |
| 0186 | Demo: gauges and warnings run by themselves. Off after a restart | Emulator, code |
| 8001 | Media pictures on. No code turns it off | Emulator |

### Debugging

| Code | What it does | Basis |
|---|---|---|
| 0241 | Program warnings | Emulator |
| 0242 | Serial data received | Emulator |
| 0244 | Serial data sent | Emulator |
| 0248 | MCU data | Emulator |
| 5110 | Runs the built-in command file "ShowCmsg SetID 0 21A", which appears to show CAN messages | Emulator (r38174, r39901), purpose from code |


## Share your themes

**A whole theme fits in one file.** Save yours as a `.cstheme` file, send it to anyone, and they open it in their own Cluster Studio. That means you don't have to make everything yourself: **one person can design a look and many can enjoy it**, and we can start building a community that creates and shares themes for these clusters.

A theme file carries what you changed: colours and pictures, your cars and door pictures, new gauge styles, positions, texts and languages, warning pictures and fonts.

**Export:** press **···** at the top, then **Save theme as a file…**.

**Import:** press **···**, then **Import a theme file…**. It appears as a new theme, next to yours, which stays untouched. Then use **Check against this firmware** to see whether anything does not fit your software version.

**Sharing well**

- Say which software you made it on (Sep or Dec 2025), and add a picture: **Preview sheet of every style and mode…** makes one for you.
- Share only artwork you made or are allowed to share. The pictures that come with the cluster belong to its maker.
- Look over your car pictures first, for example for a number plate.
- **Only import themes from people you trust: a theme can contain screen code.** A theme someone else made is as experimental on a real cluster as your own.

## Create an update for the cluster

> **Experimental: not tried on a real cluster. A wrong update can leave the cluster unable to start.**

![Create update](img/create-update.png)

1. Read the warning.
2. **Create** (available once the theme has changes).

Updates can be made for **Sep 2025 (r38174)** and **Dec 2025 (r39901)**, from whichever you have open. Your cluster must run that same version (**System Settings > Version**).

You get two files, both named `JLY_Dash.zip`, in the program's `update-builder\out\<theme>` folder:

- `theme\JLY_Dash.zip` installs your theme.
- `restore\JLY_Dash.zip` puts the original files back.

To install:

1. Before you start, have the seller's recovery file, and put the **restore** file on a second USB stick.
2. Copy the **theme** `JLY_Dash.zip` to the top folder of a USB stick.
3. With the car parked and powered, plug the stick into the cluster. It starts by itself as soon as the stick is detected.
4. Do not cut the power until it has finished.

## If something goes wrong

- **The firmware could not be imported:** close other copies of the app, and try the file again. Check you have free disk space.
- **No car pictures or warning icons:** you imported a partial update on its own. Import a full one, then the partial one again.
- **Create is greyed out:** the theme has no changes yet.
- **Log file:** `emulator\settings\studio.log` in the program's folder.

Themes are kept in `emulator\themes`. Downloads are in `emulator\settings\downloads`.

This project is not connected with BMW, JLY or any seller of these clusters.
