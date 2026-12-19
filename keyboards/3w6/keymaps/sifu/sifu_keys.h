// Layers and tap-hold keys of the sifu 3w6 keymap, shared with flow_tap.c
// and the unit test in tests/tap_hold_configurations/sifu_3w6/.
#pragma once

enum layers {
    _QWERTY = 0,
    _NAV,
    _NUM,
    _BRC,
    _SYM,
    _WIN,
    _TMUX,
    _MOUSE,
    _CLAUDE,
};

#define SFT_Z     MT( MOD_LSFT, KC_Z )
#define ALT_S     MT( MOD_LALT, KC_S )
#define CTL_D     MT( MOD_LCTL, KC_D )
#define NUM_F     LT( _NUM, KC_F )
#define BRC_J     LT( _BRC, KC_J )
#define CTL_K     MT( MOD_LCTL, KC_K )
#define ALT_L     MT( MOD_LALT, KC_L )
#define SFT_SLSH  MT( MOD_LSFT, KC_SLSH )

#define WIN_W     LT( _WIN, KC_W )
#define TMUX_T    LT( _TMUX, KC_T )
#define NAV_BSPC  LT( _NAV, KC_BSPC )
#define SYM_ENT   LT( _SYM, KC_ENT )
#define SYM_ESC   LT( _SYM, KC_ESC )
#define HYPER_SPC HYPR_T(KC_SPC)
#define CLD_C     LT( _CLAUDE, KC_C )
