#pragma once
// The game's code as it runs. tra.exe on disk is packed (one compressed code
// section, a loader stub's handful of imports); in memory, by the time the
// game creates Direct3D, it is plain. This writes the loaded image (base to
// SizeOfImage, unreadable pages as zeros) beside the game, for the port's
// research only -- it is never shipped or shared.

namespace trlvr
{
    // Logs the image's layout; writes travr_image.bin unless it exists.
    void image_dump_once();
    // A second copy a minute in (travr_image_60s.bin), once the game's
    // globals hold live values. Starts a thread; returns at once.
    void image_dump_later();
}
