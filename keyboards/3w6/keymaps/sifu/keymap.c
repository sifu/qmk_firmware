/* Copyright 2021 weteor
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include QMK_KEYBOARD_H

enum layers {
    _QWERTY = 0,
    _NAV,
    _NUM,
    _BRC,
    _SYM,
    _WIN,
    _TMUX,
    _MOUSE,
};

enum custom_keycodes {
  // tmux
  T_ALT = SAFE_RANGE,
  T_SPLIT,
  T_OTHER,
  T_NEW,
  T_COPY,
  T_PASTE,
  T_1,
  T_2,
  T_3,
  T_4,
  T_5,
  T_6,
  T_7,
  T_8,
  T_9,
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
#define EUR       LSA( KC_2 )

uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
  switch (keycode) {
    case SFT_T(KC_Z):
      return TAPPING_TERM - 50;
    case SFT_T(KC_SLSH):
      return TAPPING_TERM - 50;
    default:
      return TAPPING_TERM;
  }
}

// Chordal Hold handedness: thumb keys are '*' so Hyper (space) and the
// thumb layer keys work together with keys on either hand.
const char chordal_hold_layout[MATRIX_ROWS][MATRIX_COLS] PROGMEM =
    LAYOUT(
      'L', 'L', 'L', 'L', 'L',                 'R', 'R', 'R', 'R', 'R',
      'L', 'L', 'L', 'L', 'L',                 'R', 'R', 'R', 'R', 'R',
      'L', 'L', 'L', 'L', 'L',                 'R', 'R', 'R', 'R', 'R',
                     '*', '*', '*',       '*', '*', '*'
    );

// Flow Tap: QMK's default minus KC_SPC, so a quick space+key still sends Hyper.
bool is_flow_tap_key(uint16_t keycode) {
    if ((get_mods() & (MOD_MASK_CG | MOD_BIT_LALT)) != 0) {
        return false; // Disable Flow Tap on hotkeys.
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

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_QWERTY] = LAYOUT(
      KC_Q , WIN_W  , KC_E   , KC_R   , TMUX_T,                          KC_Y   , KC_U      , KC_I  , KC_O   , KC_P    ,
      KC_A , ALT_S  , CTL_D  , NUM_F  , KC_G  ,                          KC_H   , BRC_J     , CTL_K , ALT_L  , KC_SCLN ,
      SFT_Z, KC_X   , KC_C   , KC_V   , KC_B  ,                          KC_N   , KC_M      ,KC_COMM, KC_DOT , SFT_SLSH ,

                             SYM_ESC, NAV_BSPC, KC_LGUI,        EUR    , HYPER_SPC , SYM_ENT
    ),

    [_NUM] = LAYOUT(
      _______, _______, _______, _______, _______,                            KC_ASTR,  KC_7, KC_8, KC_9, KC_EQL ,
      _______, _______, _______, _______, _______,                            KC_PLUS,  KC_4, KC_5, KC_6, KC_0   ,
      _______, _______, _______, _______, _______,                            KC_MINUS, KC_1, KC_2, KC_3, KC_PIPE,

                                 _______, _______, _______,          _______, _______, _______
    ),

    [_BRC] = LAYOUT(
      KC_EXLM, KC_AT  , KC_LCBR, KC_RCBR, KC_PERCENT,                         KC_ASTR,  KC_7, KC_8, KC_9, KC_EQL ,
      KC_LABK, KC_RABK, KC_LBRC, KC_RBRC, KC_DOLLAR,                          KC_PLUS,  KC_4, KC_5, KC_6, KC_0   ,
      LSA(KC_GRV),KC_TILDE, KC_LPRN, KC_RPRN, KC_BSLS,                      KC_MINUS, KC_1, KC_2, KC_3, KC_PIPE,

                                 _______, _______, _______,          _______, _______, _______
    ),

    [_NAV] = LAYOUT(
      _______, KC_VOLD, KC_MUTE , KC_VOLU, _______,                           _______, _______, _______, _______, _______,
      _______, KC_MPRV, KC_MPLY,  KC_MNXT, _______,                           KC_LEFT, KC_DOWN, KC_UP  , KC_RGHT, _______,
      _______, KC_BRID, _______ , KC_BRIU, _______,                           KC_HOME, KC_PGDN, KC_PGUP, KC_END , _______,

                                  _______, _______, _______,         _______, KC_TAB , TO(_MOUSE)
    ),

    [_SYM] = LAYOUT(
      KC_EXLM    , KC_AT   , KC_HASH, KC_DLR , KC_PERC,                            KC_CIRC, KC_AMPR , KC_ASTR, KC_PLUS, KC_MINUS ,
      KC_EQL     , KC_RABK , EUR    , _______, _______,                            _______, KC_QUOTE, KC_DQT , _______, KC_UNDS  ,
      LSA(KC_GRV), KC_TILDE, _______, _______, _______,                            _______, _______ , _______, KC_PIPE, KC_BSLS,

                                      _______, _______, _______,          _______, _______, _______
    ),

    [_WIN] = LAYOUT(
      _______, _______, _______, _______, _______,                            LSA(KC_H), LSA(KC_J) , LSA(KC_U) , LSA(KC_L) , _______,
      _______, _______, _______, _______, _______,                            _______  , LGUI(KC_4), LGUI(KC_5), LGUI(KC_6), _______,
      _______, _______, _______, _______, _______,                            _______  , LGUI(KC_1), LGUI(KC_2), LGUI(KC_3), _______,

                                 _______, _______, _______,          _______, _______, _______
    ),

    [_TMUX] = LAYOUT(
      _______, _______, _______, _______, _______,                            T_SPLIT, T_7, T_8, T_9, T_PASTE,
      _______, _______, _______, _______, _______,                            T_OTHER, T_4, T_5, T_6, T_ALT  ,
      _______, _______, _______, _______, _______,                            T_NEW  , T_1, T_2, T_3, T_COPY,

                                 _______, _______, _______,          _______, _______, _______
    ),

    [_MOUSE] = LAYOUT(
      _______, MS_BTN1    , MS_UP   , MS_BTN2    , _______,                       _______, _______, _______, _______, _______,
      _______, MS_LEFT , MS_DOWN , MS_RGHT, _______,                       _______, MS_ACL0, MS_ACL1, MS_ACL2, _______,
      _______, _______    , _______    , _______    , _______,                       _______, MS_WHLU, MS_WHLD, _______, _______,
                                         TO(_QWERTY), MS_BTN1, _______,     MS_BTN3, MS_BTN2, _______
    ),
};


bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  if (record->event.pressed) {
    switch (keycode) {
      case T_1:
        SEND_STRING( SS_LCTL("y") "1" );
        break;
      case T_2:
        SEND_STRING( SS_LCTL("y") "2" );
        break;
      case T_3:
        SEND_STRING( SS_LCTL("y") "3" );
        break;
      case T_4:
        SEND_STRING( SS_LCTL("y") "4" );
        break;
      case T_5:
        SEND_STRING( SS_LCTL("y") "5" );
        break;
      case T_6:
        SEND_STRING( SS_LCTL("y") "6" );
        break;
      case T_7:
        SEND_STRING( SS_LCTL("y") "7" );
        break;
      case T_8:
        SEND_STRING( SS_LCTL("y") "8" );
        break;
      case T_9:
        SEND_STRING( SS_LCTL("y") "9" );
        break;
      case T_COPY:
        SEND_STRING( SS_LCTL("y") "v" );
        break;
      case T_PASTE:
        SEND_STRING( SS_LCTL("y") "p" );
        break;
      case T_ALT:
        SEND_STRING( SS_LCTL("yy") );
        break;
      case T_SPLIT:
        SEND_STRING( SS_LCTL("y") "|" );
        break;
      case T_OTHER:
        SEND_STRING( SS_LCTL("y") "o" );
        break;
      case T_NEW:
        SEND_STRING( SS_LCTL("y") "t" );
        break;
    }
  }
  return true;
};
