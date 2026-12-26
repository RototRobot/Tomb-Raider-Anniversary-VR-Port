# Tomb Raider: Anniversary VR — 1.0.0

The first full release. New VR menus, wide photos you can share, gyro aiming, more picture controls, and climbing and crates that work properly for players who keep Gesture controls off.

**Download:** `TRAVRmod-1.0.0.zip`. Copy everything inside `Main - Copy these into the base game folder` into the folder containing `tra.exe`. Setup steps for Steam and GOG are in `READ ME FIRST.txt`.

**Updating from a beta:** copy all the files, not only `d3d9.dll`. Your `travr.ini` settings are kept.

---

## New since 0.0.12

### Main menu and pause menu made for VR
- Dark panels with a bronze frame and gold highlight. Point with your controller and pull the trigger; the sticks and buttons still work.
- Lara stands life-size beside the main menu.
- Size, distance, darkness and blur are on the **HUD** tab, along with switches to turn the new look off.

### Take a photo
**System > Take a photo** saves a wide, flat picture (up to 3840x2160) for sharing outside VR. The panel closes and counts down three seconds: look at the middle of what you want in the picture. Photos go into the `photos` folder next to the game.

### Gyro aiming
If you play on a DualShock 4 or DualSense, turn on **Controls > Weapons and aiming > Gyro aiming** and restart the game. The guns aim where the pad points, apart from where you look. Connect the pad before starting the game.

### Picture
All on **System > Picture**:
- **Vibrance**, **Temperature** and **Tint**, and a **Reset colour** button.
- With advanced settings shown: lift, gamma, gain, posterize and colour looks from LUT files. Three looks are included, and you can add your own to `travr_luts`.
- **Ambient occlusion**: soft shading in corners and where things touch. It is off by default because it costs frame time, more at higher resolutions.

### Playing with Gesture controls off
- Lara's own hands grip what she is holding on ledges, bars, ladders, poles, ropes and crates, and return to your controllers when she lets go.
- While she hangs, her hands and legs stay where they are when you look around. Only her upper body turns and leans with you.
- The view turns to face a ledge she catches and follows her round corners (**Face ledges when she grabs them**).
- **Draw guns**: *Auto* puts them away five seconds after you last use them. *Hold* keeps them out only while you hold the grip.
- Holstered guns stay on her hips while she walks.

### Crates
In first person the view faces a crate while Lara holds it, and either stick moves it (**Face crates while moving them**).

### More control options
- **Swap sticks and buttons**, for a full left-handed layout.
- **Invert turning**.
- **Start in**: choose the view the game starts in.
- The mod's keys now work on any keyboard layout, such as AZERTY.
- **Reverb G2 menu buttons** (Oasis driver): left pauses, or opens the settings panel when held; right opens the items screen, or recentres when held. They need the VR runtime set to **OpenVR / SteamVR only** under **System**, then a restart.

### Settings panel
**Holster setup** and **Hand calibration** are now in the top row next to Recentre. The layout is the same as in Tomb Raider: Legend VR 1.3.2.

## Fixes
- Lara no longer crouches by herself after hand calibration or holster setup.
- The shoulder weapon zone no longer reaches down over your chest.
- In first person, Lara's shadow turns with you when you turn on the spot.

---

## Known limitations
- The Setup dialog's **2.0 / 3.0 shader options** are not supported. Leave "Use 2.0 Shader Features" unticked where it is shown (GOG).
- **Graphics options** can only be changed in the Setup dialog, `travr.ini` or the main menu, not during a level.
- **Cinematics play in third person.** Theatre mode (`cutscene_mode = theatre`) shows them on a screen in the room instead.
- **OpenXR runtimes must support 32-bit games.** Without one, the mod uses OpenVR.
- **Windows Smart App Control** blocks unsigned mods like this one. See the README.

Thanks to Mr Kaizer, whose work on the Legend VR mod came across with it, and to everyone who tried the betas and sent in reports.

---

## Reporting problems
Describe what happened and roughly when, and attach these files from the game folder (whichever exist): `travr.log`, `travr.log.prev`, `travr_crash.dmp` (and `.prev`), `tra_vr_d3d9.log`. A screenshot from the SteamVR mirror helps with anything visual.

## Package
| File | SHA-256 |
|---|---|
| `TRAVRmod-1.0.0.zip` | `DFDE54E02FDE596F0BD84D7C1F4521E32936C432AC40CEFF096DAF29B0302849` |
| `d3d9.dll` | `0156A9508E7B7D3693BF71F972FEE323C6230F20BEA92ED841424EA7F666C091` |
| `d3d9_dxvk.dll` | `5F9115DFFFEF415FE28D1AB0A330CD1D5DD1F2CEB9EB54D7E6A95F431E0216CA` |

---

*This mod was made with heavy AI (Claude) assistance. It is unofficial and not affiliated with Crystal Dynamics or the Tomb Raider rights holders. A legitimate copy of the game is required.*
