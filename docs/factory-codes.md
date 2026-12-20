# Factory Settings codes

System Settings > Factory Settings: set four digits, then hold OK. Nothing on screen confirms a code.
The same 18 codes are in Sep 2025 (r38174), Dec 2025 (r39901) and the "Newest, editable layouts" firmware.
Each was entered in the emulator on all three. None has been tried on a real cluster. "Code" in the last column means read from the program, not seen happening.

## Do not use

| Code | What it does | Basis |
|---|---|---|
| **5001** | Starts flashing the cluster's MCU with an experimental file (`/etc/mcu/Experiment/...bin`) after half a second, without asking. The file is not in any of our firmware packages | Emulator (r38174, r39901) |

## Open a page

| Code | Page | Basis |
|---|---|---|
| 0168 | Odometer, fuel tank and vehicle model | Emulator |
| 0169 | General factory settings (door swap, gauges, fuel type, units and more) | Emulator |
| 0856 | Fuel tank setup. The cluster's log calls it "camera setup" | Emulator |
| 0862 | Phone mirroring resolution | Emulator |
| 4321 | Shell commands: runs command files found on storage | Emulator |

## Switches

| Code | What it does | Basis |
|---|---|---|
| 9001 / 9000 | ADB on / off | Emulator |
| 0337 | Wi-Fi Direct on, and apparently SSH | Code |
| 3902 | Adds or removes one extra dashboard style. Enter again to undo | Emulator |
| 0181 | Ignores the gear signal and shows P. Saved; enter again to undo | Emulator |
| 0186 | Demo: gauges and warnings run by themselves. Off after a restart | Emulator, code |
| 8001 | Media pictures on. No code turns it off | Emulator |

## Debugging

| Code | What it does | Basis |
|---|---|---|
| 0241 | Program warnings | Emulator |
| 0242 | Serial data received | Emulator |
| 0244 | Serial data sent | Emulator |
| 0248 | MCU data | Emulator |
| 5110 | Runs the built-in command file "ShowCmsg SetID 0 21A", which appears to show CAN messages | Emulator (r38174, r39901), purpose from code |
