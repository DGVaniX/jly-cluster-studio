# Changes

Versions are MAJOR.MINOR.PATCH: MAJOR breaks saved themes, MINOR adds features, PATCH fixes faults.

## 1.3.0

- The CarPlay mirroring window can be edited in every style, not only the 6WB looks.
- In styles other than the 6WB ones, CarPlay still shows the way the cluster does until you switch on **Custom window** for that style. Each style keeps its own window (position, size, shape, fade and opacity) for each drive mode.
- Experimental: the custom window has not been tried on a real cluster.

## 1.2.1

- Fixed "Create update" being refused for a 6WB look made on older software (introduced in 1.2.0).
- Removed the Translation.qml change from 1.2.0 that caused it.
- The update dialog no longer names a theme, and the update files now go to a plain folder: `update-builder/out/install` and `out/restore`.
- The note about replaced layout files names the software you opened instead of a fixed build.
- A button next to "Create update" opens the folder with the update files.

## 1.2.0

- Edit mode can limit a change to one drive mode and/or headlights on or off.
- Loader: an X on each firmware to remove it, with a confirmation.
- The theme dropdown is gone: the styles are the themes. A dot marks styles with your changes.
- Fixed "Unable to assign QJSValue to QString" in a theme's Translation.qml.

## 1.1.1

- Fixed an error message when using the cluster's Style menu.

## 1.1.0

- The app checks GitHub for a newer version and installs it when you ask.
- "Car model" switch in the cluster's Vehicle Settings menu.
- Fixed the theme reloading over and over when two copies are open.

## 1.0.0

- First release.
