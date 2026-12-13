#pragma once
// Loading the real d3d9 that we forward to.
//
// The game finds Direct3D by LoadLibrary("d3d9.dll"), which searches its own
// folder first, so dropping this DLL beside tra.exe is enough to get in front
// of it. That also means we must never load "d3d9.dll" by name ourselves --
// we would find ourselves. Everything here loads by full path.

#include <windows.h>

namespace trlvr
{
    // Loads the backend if it is not loaded yet. Returns nullptr on failure.
    HMODULE backend();

    // Full path of whatever got loaded, for the log.
    const wchar_t* backend_path();

    // GetProcAddress against the backend, or nullptr.
    FARPROC backend_proc(const char* name);

    // True when TRLVR_VANILLA=1 is set (play_flat.bat). The proxy then does
    // nothing but forward to the system d3d9: no config, log, hooks, wrapper
    // or DXVK, so the game runs as if this DLL were not installed.
    bool vanilla_mode();

    // Anniversary port, research stage: [developer] research_mode = 1 in
    // travr.ini makes the proxy run as in vanilla mode (system d3d9,
    // nothing touched) and only log, dump the unpacked game image and
    // probe a few mapped variables. 0 by default since the addresses were
    // mapped (2026-12-04; it was 1 before). vanilla_mode() is true while
    // this is.
    bool research_mode();
}
