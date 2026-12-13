#include "state_probe.h"

#include "../common/log.h"

#include <windows.h>
#include <cstdint>

namespace trlvr
{
    namespace
    {
        // Anniversary addresses (research/address_map.tsv), Legend's in
        // brackets.
        const uintptr_t kMainState = 0x00838838;      // [010E5868] int
        const uintptr_t kPlayerInstance = 0x0083833C; // [010E537C] Instance*
        const uintptr_t kPlayerWork = 0x0086C90C;     // [0111713C] PlayerData::work*
        // Legend: the CharacterState (owner instance, then the active state
        // object) sits 0x70 bytes before PlayerData::work.
        const int kLegendStateOffset = -0x70;

        struct Sample
        {
            int main_state = -1;
            uintptr_t instance = 0;
            uintptr_t work = 0;
            uintptr_t vtable = 0;
            int state_id = 0;
            int owner_offset = 0;      // where the owner was found
            bool owner_found = false;
        };

        bool read_u32(uintptr_t at, uint32_t* out)
        {
            __try
            {
                *out = *reinterpret_cast<const uint32_t*>(at);
                return true;
            }
            __except (EXCEPTION_EXECUTE_HANDLER)
            {
                return false;
            }
        }

        // The owner pointer near PlayerData::work: Legend's offset first,
        // then every dword from -0x200 to +0x40 holding the instance.
        bool find_owner(uintptr_t work, uintptr_t instance, int* offset)
        {
            uint32_t v = 0;
            if (read_u32(work + kLegendStateOffset, &v) && v == instance)
            {
                *offset = kLegendStateOffset;
                return true;
            }
            for (int o = -0x200; o <= 0x40; o += 4)
                if (read_u32(work + o, &v) && v == instance)
                {
                    *offset = o;
                    return true;
                }
            return false;
        }

        Sample sample()
        {
            Sample s;
            uint32_t v = 0;
            if (read_u32(kMainState, &v))
                s.main_state = (int)v;
            if (read_u32(kPlayerInstance, &v))
                s.instance = v;
            if (read_u32(kPlayerWork, &v))
                s.work = v;
            if (!s.instance || !s.work)
                return s;
            int offset = 0;
            if (!find_owner(s.work, s.instance, &offset))
                return s;
            s.owner_found = true;
            s.owner_offset = offset;
            uint32_t state = 0;
            if (read_u32(s.work + offset + 4, &state) && state &&
                read_u32(state, &v))
            {
                s.vtable = v;
                if (read_u32(state + 4, &v))
                    s.state_id = (int)v;
            }
            return s;
        }

        // Marks the user presses while doing each move (user 2026-12-04):
        // numpad 1-7 name a move, numpad 0 is a plain numbered mark.
        const char* const kMarkNames[8] = {
            "mark", "1 standing still", "2 running", "3 jumping",
            "4 ledge hang / shimmy", "5 horizontal bar", "6 ladder / vine",
            "7 swimming" };

        void poll_marks(int* lines)
        {
            static int count = 0;
            for (int k = 0; k < 8; ++k)
                if (GetAsyncKeyState(VK_NUMPAD0 + k) & 1)
                {
                    ++count;
                    log("probe: ===== MARK %d: %s =====", count,
                        kMarkNames[k]);
                    ++*lines;
                }
        }

        DWORD WINAPI probe_thread(void*)
        {
            Sample last;
            int lines = 0;
            bool owner_reported = false;
            // Clear key presses from before the probe started.
            for (int k = 0; k < 8; ++k)
                GetAsyncKeyState(VK_NUMPAD0 + k);
            while (lines < 2000)
            {
                Sleep(50);
                poll_marks(&lines);
                static int tick = 0;
                if (++tick % 5)
                    continue;
                const Sample s = sample();
                if (s.main_state != last.main_state)
                {
                    log("probe: main state %d", s.main_state);
                    ++lines;
                }
                if (s.instance != last.instance || s.work != last.work)
                {
                    log("probe: player instance %08X, PlayerData::work %08X",
                        (unsigned)s.instance, (unsigned)s.work);
                    ++lines;
                }
                if (s.owner_found && (!owner_reported ||
                                      s.owner_offset != last.owner_offset))
                {
                    log("probe: state owner found at work %s0x%X%s",
                        s.owner_offset < 0 ? "-" : "+",
                        (unsigned)(s.owner_offset < 0 ? -s.owner_offset
                                                      : s.owner_offset),
                        s.owner_offset == kLegendStateOffset
                            ? " (Legend's offset)" : " (NOT Legend's offset)");
                    owner_reported = true;
                    ++lines;
                }
                if (s.vtable != last.vtable || s.state_id != last.state_id)
                {
                    log("probe: state table %08X id %d", (unsigned)s.vtable,
                        s.state_id);
                    ++lines;
                }
                last = s;
            }
            return 0;
        }
    }

    void state_probe_start()
    {
        static bool started = false;
        if (started)
            return;
        started = true;
        HANDLE thread = CreateThread(nullptr, 0, probe_thread, nullptr, 0,
                                     nullptr);
        if (thread)
            CloseHandle(thread);
        log("probe: started (main state, player, state table every 0.25 s)");
    }
}
