#include "quantum.h"
#include "sifu_keys.h"

// Flow Tap (typing fast forces a tap) is QMK's default, except for keys that
// must keep working mid-typing: Shift (Z, /) for "?" right after a word, the
// layer keys (F, J, W, T) for brackets/numbers, and Hyper on space. Chordal
// Hold already guards those against same-hand rolls. So it only applies to
// the Ctrl/Alt home-row mods, where a misfire triggers a shortcut.
// QMK calls this for the tap-hold key and the key typed before it, so plain
// letters must stay true.
bool is_flow_tap_key(uint16_t keycode) {
    if ((get_mods() & (MOD_MASK_CG | MOD_BIT_LALT)) != 0) {
        return false; // Disable Flow Tap on hotkeys.
    }
    switch (keycode) {
        case SFT_Z:
        case SFT_SLSH:
        case NUM_F:
        case BRC_J:
        case WIN_W:
        case TMUX_T:
        case HYPER_SPC:
            return false;
    }
    switch (get_tap_keycode(keycode)) {
        case KC_A ... KC_Z:
        case KC_DOT:
        case KC_COMM:
        case KC_SCLN:
        case KC_SLSH:
            return true;
    }
    return false;
}
