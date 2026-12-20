# What the cluster's USB port can do

Read from the cluster's own files in `firmware/`. Nothing here has been tried on a real cluster yet.

## USB stick (the normal use)

- The port is a USB host on builds r38174 and r39901: `etc/init.d/rcS` writes `usb_host` to `usbc0/otg_role`. A PC on a cable sees nothing.
- `mdev` runs `etc/mdev/update.sh` whenever a stick is mounted, so also when it is plugged in, not only at restart.
- It looks for `JLY_Dash.zip` (or the older `dashboard.zip`) in the top folder, unpacks it with a fixed password, and compares `REGION` in `etc/model`. Region 2 on either side is always accepted.
- It has no signature or checksum check, makes no backup, and cannot undo. It can also write the boot partitions (`fex/`).
- A folder named `private_backup` on the stick makes the cluster save `/private/Launcher` (its settings) there. This is not firmware, and each run deletes the previous archive.

## Reading the installed firmware

| Route | Evidence | Status |
|---|---|---|
| Update mechanism | `update.sh` only installs | Cannot read firmware |
| ADB over a cable | On the factory code screen (System menu), holding OK on code 9001 calls `VehicleEvent.adb()` to turn ADB on, and 9000 to turn it off (both confirmed in the emulator on r38174 and r39901). Nothing on screen says so. That library contains the commands to switch the port to `usb_device` and run `/etc/adb_start.sh`. USB ID `1f3a:1001` | Likely, needs a real test |
| ADB at startup | `rcS` in the Oct 2025 full build (r38578) starts ADB and leaves out the `usb_host` line | Likely on that build only |

To find out on the real cluster: enter 9001, connect the cable, and check that `lsusb` lists `1f3a:1001` and `adb devices` lists the cluster.
Unknown until then: which cable the connector needs, and whether ADB may read every file.
