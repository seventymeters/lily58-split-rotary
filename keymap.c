#include QMK_KEYBOARD_H
#include "os_detection.h"

// ── Layer definitions ────────────────────────────────────────────────────────
enum layer_number {
    _QWERTY = 0,
    _LOWER,
    _RAISE,
    _ADJUST,
};

// ── Custom keycodes ──────────────────────────────────────────────────────────
enum my_keycodes {
    ALTAB = SAFE_RANGE,  // Sticky alt-tab with OS-aware modifier
    // Programming symbol digraphs (ADJUST layer)
    SYM_ARF,   // =>
    SYM_ARR,   // ->
    SYM_NEQ,   // !=
    SYM_EQQ,   // ==
    SYM_COL,   // ::
    SYM_AND,   // &&
    SYM_OR,    // ||
    SYM_GEQ,   // >=
    SYM_LEQ,   // <=
    SYM_PPE,   // |>
    SYM_SPR,   // ...
    SYM_NUL,   // ??
    SYM_OPT,   // ?.
    SYM_CMT,   // //
    // OS force override (useful with Synergy / KVM)
    OS_WIN,    // Force Windows modifier behaviour
    OS_MAC,    // Force macOS modifier behaviour
    OS_LNX,    // Force Linux modifier behaviour
    OS_AUTO,   // Return to auto-detect
};

// ── Tap dance ────────────────────────────────────────────────────────────────
// 1 tap = ESC   2 taps = Ctrl+C (terminal kill / cancel)
enum tap_dance_codes { TD_ESC_CTRLC };

tap_dance_action_t tap_dance_actions[] = {
    [TD_ESC_CTRLC] = ACTION_TAP_DANCE_DOUBLE(KC_ESC, C(KC_C)),
};

// Give the ESC tap dance extra time; everything else keeps the fast 100ms term
uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    if (keycode == TD(TD_ESC_CTRLC)) return 200;
    return TAPPING_TERM;
}

// ── Keymap ───────────────────────────────────────────────────────────────────
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

/* QWERTY
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |ESC/^C|   1  |   2  |   3  |   4  |   5  |                    |   6  |   7  |   8  |   9  |   0  |  `   |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * | Tab  |   Q  |   W  |   E  |   R  |   T  |                    |   Y  |   U  |   I  |   O  |   P  |  -   |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |LCTL  |   A  |   S  |   D  |   F  |   G  |-------.    ,-------|   H  |   J  |   K  |   L  |   ;  |  '   |
 * |------+------+------+------+------+------|ALTAB  |    | MUTE  |------+------+------+------+------+------|
 * |LShift|   Z  |   X  |   C  |   V  |   B  |-------|    |-------|   N  |   M  |   ,  |   .  |   /  |RShift|
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *                   | LAlt | LGUI |LOWER | /Space  /       \Enter \  |RAISE |BackSP| RGUI |
 *                   |      |      |      |/       /         \      \ |      |      |      |
 *                   `----------------------------'           '------''--------------------'
 * ESC/^C : tap = ESC, double-tap = Ctrl+C
 */
[_QWERTY] = LAYOUT(
    TD(TD_ESC_CTRLC), KC_1, KC_2, KC_3, KC_4, KC_5,                         KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_GRV,
    KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                       KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_MINS,
    KC_LCTL, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,                       KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,
    KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,  ALTAB,   KC_MUTE,   KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT,
                               KC_LALT, KC_LGUI, MO(_LOWER), KC_SPC, KC_ENT, MO(_RAISE), KC_BSPC, KC_RGUI
),

/* LOWER
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * | CAPS |      |      |      |      |      |                    |      |      |      |  [   |  ]   |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |  F1  |  F2  |  F3  |  F4  |  F5  |  F6  |                    |  F7  |  F8  |  F9  | F10  | F11  | F12  |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |   `  |   !  |   @  |   #  |   $  |   %  |-------.    ,-------|   ^  |   &  |   *  |   (  |   )  |   ~  |
 * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
 * |      |      |      |      |      |      |-------|    |-------|      |   _  |   +  |   {  |   }  |   |  |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *                   | LAlt | LGUI |LOWER | /Space  /       \Enter \  |RAISE |BackSP| RGUI |
 *                   `----------------------------'           '------''--------------------'
 * CAPS : hold LOWER + press top-left key to toggle Caps Lock
 */
[_LOWER] = LAYOUT(
    KC_CAPS, _______, _______, _______, _______, _______,                    _______, _______, _______, KC_LBRC, KC_RBRC, _______,
    KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,                      KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,
    KC_GRV,  KC_EXLM, KC_AT,   KC_HASH, KC_DLR,  KC_PERC,                    KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, KC_TILD,
    _______, _______, _______, _______, _______, _______, _______, _______,   XXXXXXX, KC_UNDS, KC_PLUS, KC_LCBR, KC_RCBR, KC_PIPE,
                               _______, _______, _______, _______, _______,   _______, _______, _______
),

/* RAISE
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |      |      |      |      |      |      |                    |      |      |      |  {   |   }  |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |   `  |   1  |   2  |   3  |   4  |   5  |                    |   6  |   7  |   8  |   9  |   0  |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |  F1  |  F2  |  F3  |  F4  |  F5  |  F6  |-------.    ,-------|      | Left | Down |  Up  |Right |      |
 * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
 * |  F7  |  F8  |  F9  | F10  | F11  | F12  |-------|    |-------|   +  |   -  |   =  |   [  |   ]  |   \  |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *                   | LAlt | LGUI |LOWER | /Space  /       \Enter \  |RAISE |BackSP| RGUI |
 *                   `----------------------------'           '------''--------------------'
 */
[_RAISE] = LAYOUT(
    _______, _______, _______, _______, _______, _______,                     _______, _______, _______, KC_LCBR, KC_RCBR, _______,
    KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                        KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    _______,
    KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,                       XXXXXXX, KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, XXXXXXX,
    KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,  _______, _______,   KC_PLUS, KC_MINS, KC_EQL,  KC_LBRC, KC_RBRC, KC_BSLS,
                               _______, _______, _______, _______, _______,   _______, _______, _______
),

/* ADJUST (LOWER + RAISE) — symbols + config
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * | BOOT |      |      |      |      |      |                    |      |      |      |      |      |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * | CAPS |  =>  |  ->  |  !=  |  ==  |  ::  |                    |      |DM_RC1|DM_PL1|DM_STP|      |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      |  &&  |  ||  |  >=  |  <=  |  |>  |-------.    ,-------|      | WIN  | MAC  | LNX  |AUTO  |      |
 * |------+------+------+------+------+------|  enc  |    |  enc  |------+------+------+------+------+------|
 * |      |  ... |  ??  |  ?.  |  //  |      |-------|    |-------|      |      |      |      |      |      |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *                   |      |      |LOWER | /Space  /       \Enter \  |RAISE |BackSP|      |
 *                   `----------------------------'           '------''--------------------'
 * BOOT           : enter bootloader — no BOOT button needed
 * =>, ->, etc    : programming digraph macros (single keypress → two-char output)
 * DM_RC1/PL1/STP : dynamic macro record / play / stop
 * WIN/MAC/LNX/AUTO : override OS detection (useful with Synergy / KVM)
 * Left enc  : CCW=Undo  CW=Redo  (Cmd on Mac, Ctrl elsewhere)
 * Right enc : CCW=ZoomOut  CW=ZoomIn  (Cmd on Mac, Ctrl elsewhere)
 */
[_ADJUST] = LAYOUT(
    QK_BOOT, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
    KC_CAPS, SYM_ARF, SYM_ARR, SYM_NEQ, SYM_EQQ, SYM_COL,                    XXXXXXX, DM_REC1, DM_PLY1, DM_RSTP, XXXXXXX, XXXXXXX,
    XXXXXXX, SYM_AND, SYM_OR,  SYM_GEQ, SYM_LEQ, SYM_PPE,                    XXXXXXX, OS_WIN,  OS_MAC,  OS_LNX,  OS_AUTO, XXXXXXX,
    XXXXXXX, SYM_SPR, SYM_NUL, SYM_OPT, SYM_CMT, XXXXXXX, XXXXXXX, XXXXXXX,  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                               _______, _______, _______, _______, _______,   _______, _______, _______
)
};

layer_state_t layer_state_set_user(layer_state_t state) {
    return update_tri_layer_state(state, _LOWER, _RAISE, _ADJUST);
}

// ── OS override (persists until keyboard is unplugged — useful with Synergy) ─
static os_variant_t os_override_val = 0;  // 0 = use auto-detect

static os_variant_t get_effective_os(void) {
    return os_override_val ? os_override_val : detected_host_os();
}

// ── ALTAB: sticky Alt/Cmd that releases after a short idle ──────────────────
#define ALTAB_TIMEOUT 600  // ms before the modifier auto-releases

static bool     altab_active = false;
static uint16_t altab_timer  = 0;
static uint16_t altab_mod    = KC_LALT;

void matrix_scan_user(void) {
    if (altab_active && timer_elapsed(altab_timer) > ALTAB_TIMEOUT) {
        unregister_code(altab_mod);
        altab_active = false;
    }
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {

        // ── Sticky alt-tab ─────────────────────────────────────────────────
        case ALTAB:
            if (record->event.pressed) {
                altab_mod = (get_effective_os() == OS_MACOS) ? KC_LGUI : KC_LALT;
                if (!altab_active) {
                    altab_active = true;
                    register_code(altab_mod);
                }
                tap_code(KC_TAB);
                altab_timer = timer_read();
            }
            return false;

        // ── Programming digraphs ───────────────────────────────────────────
        case SYM_ARF: if (record->event.pressed) SEND_STRING("=>");  return false;
        case SYM_ARR: if (record->event.pressed) SEND_STRING("->");  return false;
        case SYM_NEQ: if (record->event.pressed) SEND_STRING("!=");  return false;
        case SYM_EQQ: if (record->event.pressed) SEND_STRING("==");  return false;
        case SYM_COL: if (record->event.pressed) SEND_STRING("::");  return false;
        case SYM_AND: if (record->event.pressed) SEND_STRING("&&");  return false;
        case SYM_OR:  if (record->event.pressed) SEND_STRING("||");  return false;
        case SYM_GEQ: if (record->event.pressed) SEND_STRING(">=");  return false;
        case SYM_LEQ: if (record->event.pressed) SEND_STRING("<=");  return false;
        case SYM_PPE: if (record->event.pressed) SEND_STRING("|>");  return false;
        case SYM_SPR: if (record->event.pressed) SEND_STRING("..."); return false;
        case SYM_NUL: if (record->event.pressed) SEND_STRING("??");  return false;
        case SYM_OPT: if (record->event.pressed) SEND_STRING("?.");  return false;
        case SYM_CMT: if (record->event.pressed) SEND_STRING("//");  return false;

        // ── OS override (for KVM / Synergy) ───────────────────────────────
        case OS_WIN:  if (record->event.pressed) os_override_val = OS_WINDOWS; return false;
        case OS_MAC:  if (record->event.pressed) os_override_val = OS_MACOS;   return false;
        case OS_LNX:  if (record->event.pressed) os_override_val = OS_LINUX;   return false;
        case OS_AUTO: if (record->event.pressed) os_override_val = 0;          return false;

        default:
            return true;
    }
}

// ── OLED ────────────────────────────────────────────────────────────────────
#ifdef OLED_ENABLE

#include "bongocat.h"

oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    if (!is_keyboard_master())
        return OLED_ROTATION_180;  // slave OLED faces the other way
    return rotation;
}

const char *read_layer_state(void);

static const char *get_os_name(void) {
    switch (get_effective_os()) {
        case OS_LINUX:   return "Linux";
        case OS_WINDOWS: return "Windows";
        case OS_MACOS:   return "macOS";
        case OS_IOS:     return "iOS";
        default:         return "IDK??";
    }
}

bool oled_task_user(void) {
    if (is_keyboard_master()) {
        // Line 1: active layer
        oled_write_ln(read_layer_state(), false);

        // Line 2: WPM
        char wpm_str[10];
        snprintf(wpm_str, sizeof(wpm_str), "WPM: %d", get_current_wpm());
        oled_write_ln(wpm_str, false);

        // Line 3: Caps Lock — shows "CAPS ON" when active, blank when off
        led_t leds = host_keyboard_led_state();
        oled_write_ln(leds.caps_lock ? "CAPS ON" : "       ", false);

        // Line 4: OS name + [!] badge when manually overridden via Synergy keys
        char os_str[22];
        snprintf(os_str, sizeof(os_str), "OS: %-7s%s",
                 get_os_name(),
                 os_override_val ? " [!]" : "    ");
        oled_write_ln(os_str, false);
    } else {
        render_bongocat();
    }
    return false;
}

#endif // OLED_ENABLE

// ── Encoders ─────────────────────────────────────────────────────────────────
#ifdef ENCODER_ENABLE

bool encoder_update_user(uint8_t index, bool clockwise) {
    uint8_t layer  = get_highest_layer(layer_state);
    bool    is_mac = (get_effective_os() == OS_MACOS);

    if (index == 0) {  // Left encoder
        switch (layer) {
            case _LOWER:
                // Page navigation
                tap_code(clockwise ? KC_PGDN : KC_PGUP);
                break;
            case _RAISE:
                // Brightness
                tap_code(clockwise ? KC_BRIU : KC_BRID);
                break;
            case _ADJUST:
                // Undo / Redo — Cmd+Z / Cmd+Shift+Z on Mac; Ctrl+Z / Ctrl+Y elsewhere
                if (is_mac) {
                    tap_code16(clockwise ? S(G(KC_Z)) : G(KC_Z));
                } else {
                    tap_code16(clockwise ? C(KC_Y) : C(KC_Z));
                }
                break;
            default:
                // Scroll
                tap_code(clockwise ? KC_DOWN : KC_UP);
                break;
        }
    } else if (index == 1) {  // Right encoder
        switch (layer) {
            case _LOWER:
                // Media skip
                tap_code(clockwise ? KC_MNXT : KC_MPRV);
                break;
            case _RAISE:
                // Arrow keys (hold Ctrl/Cmd outside for word-jump)
                tap_code(clockwise ? KC_RGHT : KC_LEFT);
                break;
            case _ADJUST:
                // Zoom in / out — Cmd+= / Cmd+- on Mac; Ctrl+= / Ctrl+- elsewhere
                if (is_mac) {
                    tap_code16(clockwise ? G(KC_EQL) : G(KC_MINS));
                } else {
                    tap_code16(clockwise ? C(KC_EQL) : C(KC_MINS));
                }
                break;
            default:
                // Volume
                tap_code(clockwise ? KC_VOLU : KC_VOLD);
                break;
        }
    }
    return false;
}

#endif // ENCODER_ENABLE
