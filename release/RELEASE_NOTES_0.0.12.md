# Tomb Raider: Anniversary VR — 0.0.12 Beta

New in this update: a round-table diorama on a carved tray you can grab and spin, plus saturation and fake HDR picture settings.

**Download:** `TRAVRmod-0.0.12.zip`. Copy everything inside `Main - Copy these into the base game folder` into the folder containing `tra.exe`, replacing the old files (this includes the new `d3d9_dxvk.dll` and the `travr_models` folder). Your `travr.ini` settings are kept. The setup notes in `READ ME FIRST.txt` are unchanged.

## New

- **Round-table diorama:** in board mode, turn on *Board mode as a diorama* and then *Round table* (settings panel, *Board diorama* section). *Table diameter* sets its size. The level is shown on a round table in front of you, looked down on like a tabletop game, with everything outside it dark. Walk round it in your playspace to see it from any side.
  - Scenery outside the table (bridges, walls, cliffs) is cut away so it cannot block your view of the table.
  - The HUD stays visible over the dark surround.
- **Carved tray:** the round table sits in a carved stone tray with four handles. Turn off *Base plate* to hide it; *Base plate size* scales it.
  - **One hand** on a handle turns the table. Yank it and let go to set it spinning like a prize wheel. It slows to a stop, and grabbing a handle again stops it at once.
  - **Two hands** on the handles (or both on one) move and lift the table.
  - A handle glows when your hand is close enough to grab it.
- **Saturation** (*System → Picture*): colour strength of the headset image. 1 = as the game draws it, 0 = black and white, 2 = double.
- **Fake HDR** (*System → Picture*): dark areas are lifted and bright ones rolled off while local detail and contrast are boosted, like an HDR photo. 0 = off; 0.3–0.6 is a good start.

## Notes

- The box diorama hides the world only inside its box. If you make the box so deep that you end up standing inside it, the dark surround seems to disappear. Shrink it or increase *Seat distance*.
- Picking up enemies in board mode is still in development and switched off in this release.

## Reporting problems
Describe what happened and roughly when, and send these files from the game folder (whichever exist): `travr.log`, `travr.log.prev`, `travr_crash.dmp` (and `.prev`), `tra_vr_d3d9.log`. A screenshot from the SteamVR mirror helps with anything visual.
