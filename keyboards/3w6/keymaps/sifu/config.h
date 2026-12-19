// Mod-taps only become a hold when the next key is on the other hand
// (thumb keys are exempt, see chordal_hold_layout in keymap.c)
#define CHORDAL_HOLD

// While typing fast (keys within 150ms), mod-taps on letters are always taps
#define FLOW_TAP_TERM 150

// Was set in keyboards/3w6/rev2/config.h before the move to keyboard.json
#define DEBOUNCE 8

#define TAPPING_TERM 200
#define TAPPING_TERM_PER_KEY

// Allows media codes to properly register in macros and rotary encoder code
#define TAP_CODE_DELAY 10

// default for TT is 5, I want double tap
#define TAPPING_TOGGLE 2

#define MOUSEKEY_INTERVAL 16

#define MOUSEKEY_DELAY 0

#define MOUSEKEY_TIME_TO_MAX 60

#define MOUSEKEY_MAX_SPEED 7

#define MOUSEKEY_WHEEL_DELAY 0
