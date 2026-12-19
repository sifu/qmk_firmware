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
#include "sifu_keys.h"


enum custom_keycodes {
  // tmux
  T_ALT = SAFE_RANGE,
  MS_DRAG, // mouse: toggle-hold left button
  T_SPLIT,
  T_SPLITV,
  T_ZOOM,
  T_TREE,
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

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_QWERTY] = LAYOUT(
      KC_Q , WIN_W  , KC_E   , KC_R   , TMUX_T,                          KC_Y   , KC_U      , KC_I  , KC_O   , KC_P    ,
      KC_A , ALT_S  , CTL_D  , NUM_F  , KC_G  ,                          KC_H   , BRC_J     , CTL_K , ALT_L  , KC_SCLN ,
      SFT_Z, KC_X   , CLD_C  , KC_V   , KC_B  ,                          KC_N   , KC_M      ,KC_COMM, KC_DOT , SFT_SLSH ,

                             SYM_ESC, NAV_BSPC, KC_LGUI,        EUR    , HYPER_SPC , SYM_ENT
    ),

    [_NUM] = LAYOUT(
      _______, _______, _______, _______, _______,                            KC_ASTR,  KC_7, KC_8, KC_9, KC_EQL ,
      _______, _______, _______, _______, _______,                            KC_PLUS,  KC_4, KC_5, KC_6, KC_0   ,
      _______, _______, _______, _______, _______,                            KC_MINUS, KC_1, KC_2, KC_3, KC_SLSH,

                                 _______, _______, _______,          _______, _______, _______
    ),

    [_BRC] = LAYOUT(
      KC_EXLM, KC_AT  , KC_LCBR, KC_RCBR, KC_PERCENT,                                                _______, _______, _______, _______, _______,
      KC_LABK, KC_RABK, KC_LBRC, KC_RBRC, KC_DOLLAR,                                                 _______, _______, _______, _______, _______,
      LSA(KC_GRV),KC_TILDE, KC_LPRN, KC_RPRN, KC_BSLS,                                             _______, _______, _______, _______, _______,

                                 _______, _______, _______,          _______, _______, _______
    ),

    [_NAV] = LAYOUT(
      _______, KC_VOLD, KC_MUTE , KC_VOLU, _______,                           _______, _______, _______, _______, _______,
      _______, KC_MPRV, KC_MPLY,  KC_MNXT, _______,                           KC_LEFT, KC_DOWN, KC_UP  , KC_RGHT, _______,
      _______, KC_BRID, _______ , KC_BRIU, _______,                           KC_HOME, KC_PGDN, KC_PGUP, KC_END , _______,

                                  _______, _______, _______,         _______, KC_TAB , TO(_MOUSE)
    ),

    [_SYM] = LAYOUT(
      KC_EXLM    , KC_AT   , KC_HASH   , KC_DLR      , KC_PERC     ,                KC_CIRC   , KC_AMPR    , KC_ASTR  , KC_PLUS       , KC_MINUS ,
      KC_EQL     , KC_RABK , EUR       , LALT(KC_BSLS), LSA(KC_BSLS),               LSA(KC_W) , KC_QUOTE   , KC_DQT   , LALT(KC_LBRC) , KC_UNDS  ,
      LSA(KC_GRV), KC_TILDE, LALT(KC_X), LALT(KC_G)  , LALT(KC_2)  ,                LALT(KC_3), LALT(KC_V) , LSA(KC_8), KC_PIPE       , KC_BSLS  ,

                                      _______, _______, _______,          _______, _______, _______
    ),

    // Special characters above are macOS (US/ABC layout) Option combos:
    // « ⌥\  » ⌥⇧\  ≈ ⌥X  © ⌥G  ™ ⌥2  „ ⌥⇧W  “ ⌥[  £ ⌥3  √ ⌥V  ° ⌥⇧8

    [_WIN] = LAYOUT(
      _______, _______, _______, _______, _______,                            LSA(KC_H) , LSA(KC_J) , LSA(KC_U) , LSA(KC_L) , LSA(KC_K) ,
      _______, _______, _______, _______, _______,                            LCAG(KC_6), LGUI(KC_4), LGUI(KC_5), LGUI(KC_6), LCAG(KC_7),
      _______, _______, _______, _______, _______,                            LCAG(KC_5), LGUI(KC_1), LGUI(KC_2), LGUI(KC_3), LCAG(KC_8),

                                 _______, _______, _______,          _______, _______, _______
    ),

    // Windows layer, right hand. ⌥⇧ keys are Hammerspoon window halves/maximize,
    // ⌘1-6 switch desktops, ⌃⌥⌘5-8 are Hammerspoon (keybindings.lua):
    // 5 center, 6 window to previous desktop, 7 to next desktop, 8 app windows.

    [_TMUX] = LAYOUT(
      _______, _______, _______, _______, _______,                            T_TREE , T_7, T_8, T_9, T_PASTE,
      _______, _______, _______, _______, _______,                            T_OTHER, T_4, T_5, T_6, T_ALT  ,
      _______, _______, _______, _______, _______,                            T_NEW  , T_1, T_2, T_3, T_COPY,

                                 _______, _______, _______,          T_SPLIT, T_ZOOM, T_SPLITV
    ),

    [_MOUSE] = LAYOUT(
      _______, MS_BTN1    , MS_UP   , MS_BTN2    , _______,                       LGUI(MS_BTN1), MS_BTN4, MS_BTN5, LALT(MS_BTN1), LSFT(MS_BTN1),
      _______, MS_LEFT , MS_DOWN , MS_RGHT, _______,                       MS_DRAG, MS_ACL0, MS_ACL1, MS_ACL2, _______,
      _______, _______    , _______    , _______    , _______,                       MS_WHLL, MS_WHLU, MS_WHLD, _______, MS_WHLR,
                                         TO(_QWERTY), MS_BTN1, _______,     MS_BTN3, MS_BTN2, TO(_QWERTY)
    ),

    // Hold C: Claude shortcuts, right hand.
    // Top row: ⌃⌥⌘1-4 are Hammerspoon (last ping, sessions, reply, plans);
    //          ⇧⌘J next waiting session (Claude app).
    // Home row: ⇧⌘[ / ⇧⌘] previous/next session (Claude app); J/K/L are held
    //          while talking/typing: Dictate = Right Cmd, Speak = Right Cmd +
    //          Right Opt, Type = Right Opt.
    // Bottom:  ⌃⌥⌘N/M dictate a new chat / message Claude from anywhere,
    //          ⇧⌘H focus message box, ⇧⌘L attach selection, ⇧⌘D toggle changes.
    [_CLAUDE] = LAYOUT(
      _______, _______, _______, _______, _______,                            LCAG(KC_1)   , LCAG(KC_2), LCAG(KC_3)   , LCAG(KC_4), LSG(KC_J)    ,
      _______, _______, _______, _______, _______,                            LSG(KC_LBRC) , KC_RGUI   , RGUI(KC_RALT), KC_RALT   , LSG(KC_RBRC) ,
      _______, _______, _______, _______, _______,                            LCAG(KC_N)   , LCAG(KC_M), LSG(KC_H)    , LSG(KC_L) , LSG(KC_D)    ,
                                 _______, _______, _______,          _______, _______, _______
    ),
};


static bool ms_drag_locked = false;

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  if (record->event.pressed) {
    if (keycode == MS_DRAG) {
      ms_drag_locked = !ms_drag_locked;
      if (ms_drag_locked) register_code(MS_BTN1); else unregister_code(MS_BTN1);
      return false;
    }
    // never leave the mouse layer with the button still held
    if (ms_drag_locked && (keycode == TO(_QWERTY) || keycode == MS_BTN1)) {
      ms_drag_locked = false;
      unregister_code(MS_BTN1);
      return keycode == TO(_QWERTY);
    }
  }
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
      case T_SPLITV:
        SEND_STRING( SS_LCTL("y") "-" );
        break;
      case T_ZOOM:
        SEND_STRING( SS_LCTL("y") "z" );
        break;
      case T_TREE:
        SEND_STRING( SS_LCTL("y") "a" );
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