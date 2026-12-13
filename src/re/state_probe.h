#pragma once
// Research build only: checks addresses mapped from Legend on the live
// game. Four times a second, without touching anything, it reads the main
// game state, Lara's instance, PlayerData and her active movement state
// object, and logs every change (state table address and id). Hanging on
// a ledge, swinging on a bar, climbing a ladder and so on then names the
// state tables (research/address_map.tsv).

namespace trlvr
{
    void state_probe_start();
}
