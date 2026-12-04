// kweaver-keys, ported from Oryx layout JzaoO (ergodox-ez) to the Hotdox76 v2.
// Layers: 0 Base, 1 Symbols (TG/hold), 2 Media (hold ;).
#include QMK_KEYBOARD_H

enum custom_keycodes {
    CLR_GREEN = SAFE_RANGE,
    CLR_BLUE,
    CLR_ORANGE,
    CLR_SOLID,
};

enum tap_dances {
    TD_MINS,
    TD_BSLS
};

tap_dance_action_t tap_dance_actions[] = {
    [TD_MINS] = ACTION_TAP_DANCE_DOUBLE(KC_MINS, KC_F11),
    [TD_BSLS] = ACTION_TAP_DANCE_DOUBLE(KC_BSLS, KC_F12)
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    // Base
    [0] = LAYOUT_ergodox(
        // left
        KC_EQL   , LT(0, KC_1), LT(0, KC_2), LT(0, KC_3), LT(0, KC_4), LT(0, KC_5), KC_LEFT,
        KC_LCTL  , KC_Q     , KC_W     , KC_E     , KC_R     , KC_T     , TG(1),
        LCTL_T(KC_ESC), KC_A     , KC_S     , KC_D     , KC_F     , KC_G,
        KC_LSFT  , KC_Z     , KC_X     , KC_C     , KC_V     , KC_B     , KC_HYPR,
        LALT_T(KC_GRV), LGUI_T(KC_QUOT), _______  , KC_LEFT  , KC_RIGHT,
        LALT_T(KC_APP), KC_LGUI,
        KC_HOME,
        KC_SPC   , KC_BSPC  , KC_DEL,
        // right
        KC_RIGHT , LT(0, KC_6), LT(0, KC_7), LT(0, KC_8), LT(0, KC_9), LT(0, KC_0), TD(TD_MINS),
        TG(1)    , KC_Y     , KC_U     , KC_I     , KC_O     , KC_P     , TD(TD_BSLS),
        KC_H     , KC_J     , KC_K     , KC_L     , LT(2, KC_SCLN), LGUI_T(KC_QUOT),
        KC_MEH   , KC_N     , KC_M     , KC_COMM  , KC_DOT   , RCTL_T(KC_SLSH), KC_RSFT,
        KC_DOWN  , KC_UP    , KC_LBRC  , KC_RBRC  , MO(1),
        KC_PSCR  , LCTL_T(KC_ESC),
        KC_PGUP,
        KC_PGDN  , KC_TAB   , KC_ENT
    ),
    // Symbols
    [1] = LAYOUT_ergodox(
        // left
        KC_ESC   , KC_F1    , KC_F2    , KC_F3    , KC_F4    , KC_F5    , _______,
        _______  , KC_EXLM  , KC_AT    , KC_LCBR  , KC_RCBR  , KC_PIPE  , _______,
        _______  , KC_HASH  , KC_DLR   , KC_LPRN  , KC_RPRN  , KC_GRV,
        _______  , KC_PERC  , KC_CIRC  , KC_LBRC  , KC_RBRC  , KC_TILD  , _______,
        _______  , KC_EQL   , _______  , _______  , _______,
        RM_NEXT  , RM_VALU,
        CLR_GREEN,
        RM_VALD  , CLR_BLUE , CLR_ORANGE,
        // right
        _______  , KC_F6    , KC_F7    , KC_F8    , KC_F9    , KC_F10   , KC_F11,
        _______  , KC_UP    , KC_7     , KC_8     , KC_9     , KC_ASTR  , KC_F12,
        KC_DOWN  , KC_4     , KC_5     , KC_6     , KC_PLUS  , _______,
        _______  , KC_AMPR  , KC_1     , KC_2     , KC_3     , KC_BSLS  , _______,
        _______  , KC_DOT   , KC_0     , KC_EQL   , _______,
        RM_TOGG  , CLR_SOLID,
        XXXXXXX,
        _______  , RM_HUED  , RM_HUEU
    ),
    // Media
    [2] = LAYOUT_ergodox(
        // left
        _______  , _______  , _______  , _______  , _______  , _______  , _______,
        _______  , _______  , _______  , MS_UP    , _______  , _______  , _______,
        _______  , _______  , MS_LEFT  , MS_DOWN  , MS_RGHT  , _______,
        _______  , _______  , _______  , _______  , _______  , _______  , _______,
        _______  , _______  , _______  , MS_BTN1  , MS_BTN2,
        _______  , _______,
        _______,
        _______  , _______  , _______,
        // right
        _______  , _______  , _______  , _______  , _______  , _______  , QK_BOOT,
        _______  , _______  , _______  , _______  , _______  , _______  , _______,
        _______  , _______  , _______  , _______  , _______  , KC_MPLY,
        _______  , _______  , _______  , KC_MPRV  , KC_MNXT  , _______  , _______,
        KC_VOLU  , KC_VOLD  , KC_MUTE  , _______  , _______,
        _______  , _______,
        _______,
        _______  , _______  , KC_WBAK
    )
};

// Tap sends the base key, long-press sends the F-key (Oryx "tap and hold").
static bool hold_tap(keyrecord_t *record, uint16_t held) {
    if (record->tap.count) return true;
    if (record->event.pressed) tap_code16(held);
    return false;
}

// Colour keys tweak hue/sat/val only, so the rainbow animation keeps running.
static void tint(uint8_t h, uint8_t s, uint8_t v) {
    rgb_matrix_sethsv(h, s, v);
}

// Forces the rainbow at boot so a solid colour saved in EEPROM cannot stick.
void keyboard_post_init_user(void) {
    rgb_matrix_mode_noeeprom(RGB_MATRIX_DEFAULT_MODE);
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case LT(0, KC_1): return hold_tap(record, KC_F1);
        case LT(0, KC_2): return hold_tap(record, KC_F2);
        case LT(0, KC_3): return hold_tap(record, KC_F3);
        case LT(0, KC_4): return hold_tap(record, KC_F4);
        case LT(0, KC_5): return hold_tap(record, KC_F5);
        case LT(0, KC_6): return hold_tap(record, KC_F6);
        case LT(0, KC_7): return hold_tap(record, KC_F7);
        case LT(0, KC_8): return hold_tap(record, KC_F8);
        case LT(0, KC_9): return hold_tap(record, KC_F9);
        case LT(0, KC_0): return hold_tap(record, KC_F10);
    }
    if (!record->event.pressed) return true;
    switch (keycode) {
        case CLR_GREEN:  tint(HSV_GREEN);  return false;
        case CLR_BLUE:   tint(HSV_BLUE);   return false;
        case CLR_ORANGE: tint(HSV_ORANGE); return false;
        case CLR_SOLID:  rgb_matrix_mode(RGB_MATRIX_DEFAULT_MODE); return false;
    }
    return true;
}
