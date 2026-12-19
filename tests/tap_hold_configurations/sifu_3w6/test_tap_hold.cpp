// Flow Tap behaviour of keyboards/3w6/keymaps/sifu (is_flow_tap_key in flow_tap.c).

#include "keyboard_report_util.hpp"
#include "keycode.h"
#include "test_common.hpp"
#include "action_tapping.h"
#include "test_fixture.hpp"
#include "test_keymap_key.hpp"

extern "C" {
#include "../../../keyboards/3w6/keymaps/sifu/sifu_keys.h"
}

using testing::_;
using testing::InSequence;

class Sifu3w6FlowTap : public TestFixture {};

// "word?" typed fast: Shift on Z right after a letter must still hold Shift.
TEST_F(Sifu3w6FlowTap, shift_z_right_after_letter_gives_question_mark) {
    TestDriver driver;
    InSequence s;
    auto       letter = KeymapKey(0, 0, 0, KC_A);
    auto       sft_z  = KeymapKey(0, 1, 0, SFT_Z);
    auto       slash  = KeymapKey(0, 2, 0, KC_SLSH);
    set_keymap({letter, sft_z, slash});

    EXPECT_REPORT(driver, (KC_A));
    EXPECT_EMPTY_REPORT(driver);
    tap_key(letter);
    idle_for(30); // well inside FLOW_TAP_TERM

    EXPECT_REPORT(driver, (KC_LSFT));
    sft_z.press();
    idle_for(TAPPING_TERM + 1);
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_LSFT, KC_SLSH));
    EXPECT_REPORT(driver, (KC_LSFT));
    tap_key(slash);
    VERIFY_AND_CLEAR(driver);

    EXPECT_EMPTY_REPORT(driver);
    sft_z.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}

// ")" typed right after the text inside the brackets: holding BRC_J must
// activate the bracket layer instead of typing (and auto-repeating) "j".
TEST_F(Sifu3w6FlowTap, brc_j_right_after_letter_activates_layer) {
    TestDriver driver;
    InSequence s;
    auto       letter    = KeymapKey(0, 0, 0, KC_A);
    auto       brc_j     = KeymapKey(0, 1, 0, BRC_J);
    auto       base_key  = KeymapKey(0, 2, 0, KC_V);
    auto       layer_key = KeymapKey(_BRC, 2, 0, KC_X);
    set_keymap({letter, brc_j, base_key, layer_key});

    EXPECT_REPORT(driver, (KC_A));
    EXPECT_EMPTY_REPORT(driver);
    tap_key(letter);
    idle_for(30);

    EXPECT_NO_REPORT(driver);
    brc_j.press();
    idle_for(TAPPING_TERM + 1);
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_X));
    EXPECT_EMPTY_REPORT(driver);
    tap_key(base_key);
    VERIFY_AND_CLEAR(driver);

    EXPECT_NO_REPORT(driver);
    brc_j.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}

// Hold C, then J: the Claude "Dictate" shortcut holds Right Cmd while J is held.
TEST_F(Sifu3w6FlowTap, claude_layer_holds_right_cmd) {
    TestDriver driver;
    InSequence s;
    auto       cld_c   = KeymapKey(0, 0, 0, CLD_C);
    auto       base_j  = KeymapKey(0, 1, 0, KC_J);
    auto       layer_j = KeymapKey(_CLAUDE, 1, 0, KC_RGUI);
    set_keymap({cld_c, base_j, layer_j});

    EXPECT_NO_REPORT(driver);
    cld_c.press();
    idle_for(TAPPING_TERM + 1);
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_RGUI));
    base_j.press();
    idle_for(500); // held while dictating
    VERIFY_AND_CLEAR(driver);

    EXPECT_EMPTY_REPORT(driver);
    base_j.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_NO_REPORT(driver);
    cld_c.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}

// The Ctrl/Alt home-row mods keep Flow Tap: right after a letter they tap.
TEST_F(Sifu3w6FlowTap, ctrl_d_right_after_letter_still_taps) {
    TestDriver driver;
    InSequence s;
    auto       letter = KeymapKey(0, 0, 0, KC_A);
    auto       ctl_d  = KeymapKey(0, 1, 0, CTL_D);
    set_keymap({letter, ctl_d});

    EXPECT_REPORT(driver, (KC_A));
    EXPECT_EMPTY_REPORT(driver);
    tap_key(letter);
    idle_for(30);

    EXPECT_REPORT(driver, (KC_D));
    ctl_d.press();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);

    EXPECT_EMPTY_REPORT(driver);
    idle_for(TAPPING_TERM + 1);
    ctl_d.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}
