# Tomb Raider: Anniversary VR — 0.0.9 Beta

The first release of the Anniversary port of the Tomb Raider: Legend VR mod. Anniversary was built on Legend's engine, so nearly everything from the Legend mod comes across, plus new features made for this game. It is a beta: bug reports with logs are very welcome (see **Reporting problems** below).

**Download:** `TRAVRmod-0.0.9.zip`. Copy everything inside `Main - Copy these into the base game folder` into the folder containing `tra.exe` and follow `READ ME FIRST.txt`. On GOG, leave **Use 2.0 Shader Features** unticked in the game's Setup dialog (Steam hides the option and leaves it off). On the GOG release, rename GOG's own `d3d9.dll` first.

Much of the Legend mod this builds on comes from **Mr Kaizer**: OpenXR support, the in-headset settings panel, smooth view changes, the picture controls, body physics and much of god mode. Thank you!

---

## New in the Anniversary port

### Physical climbing
- **Ladders**: grab a rung (your hand snaps to it) and pull yourself up or down, Boneworks / Vertigo style. Lara's body follows your pull, and you can lean in, out and to the sides. Let go mid-pull and she finishes the climb to where you are. `[controls] ladder_climb = stroke` brings back the gesture climb.
- **Ledges**: hang from your hands and pull along the ledge to shimmy, hand over hand, on braced and free-hanging stretches alike. Lara follows the way you pull (fast-shimmying to catch up if you get well ahead), the view holds steady while one hand reaches for the next hold, and a deliberate pull down with both hands climbs up. `ledge_climb = stroke` for the gesture climb.
- On a ladder, stick left / right jumps off to Lara's left / right, wherever you look.

### Hands-on interactions
- **Levers**: grab the handle and pull it.
- **Wall buttons**: push them with your finger.
- **Medipack pouch**: a 3D medipack in the pouch while you carry any; bring it to your mouth.

### Weapons
- The **.50 cals** and the **Uzis** are drawn from the hip holsters as well as the standard pistols; the hips draw the pair you have selected.
- **Each hip can draw its own pistol** (Settings panel > Controls > "Pistols from the hips"). A single drawn pistol fires, flashes and smokes from the gun in your hand; with both drawn, they fire as a pair.
- Reaching over a shoulder always draws the **shotgun** when you have it.
- One easter egg, for gunslingers.

### First-person body
- **Arms that reach**: past Lara's arm length, her shoulder reaches a little and both arm bones lengthen evenly (`first_person_arm_stretch`, 1.5 by default), instead of the hand coming away at the wrist.
- **Forearm twist**: turning your hand twists her forearm, not just the wrist joint.
- **Walking backwards** no longer swings the view round as Lara turns to face the way she walks.

### Picture
- Optional **sharpening** (`sharpening`) and an optional **underwater tint** (`underwater_tint`), since the game's own underwater colouring needs the Fullscreen Effects the mod turns off.

## Known limitations
- The Setup dialog's 2.0 / 3.0 shader options are not supported; on GOG leave Use 2.0 Shader Features unticked. Steam users can show the options with the `ExtendedDialog` registry value in `READ ME FIRST.txt`.
- Anniversary has no grenades, flares, binoculars, personal light or PDA, so the buttons the Legend layout gives those do nothing.
- Graphics options can only be changed in the Setup dialog.
- Cinematics play in third person (or in theatre mode).

## Reporting problems
Describe what happened and roughly when, and send these files from the game folder (whichever exist): `travr.log`, `travr.log.prev`, `travr_crash.dmp` (and `.prev`), `tra_vr_d3d9.log`. A screenshot from the SteamVR mirror helps with anything visual.
