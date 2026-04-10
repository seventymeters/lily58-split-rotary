LTO_ENABLE = yes            # Link Time Optimization enabled
BOOTMAGIC_ENABLE = yes       # Enable Bootmagic Lite
MOUSEKEY_ENABLE = no        # Mouse keys
EXTRAKEY_ENABLE = yes       # Audio control and System control
CONSOLE_ENABLE = no         # Console for debug
COMMAND_ENABLE = no         # Commands for debug and configuration
NKRO_ENABLE = no            # N-Key Rollover
BACKLIGHT_ENABLE = no       # Enable keyboard backlight functionality
AUDIO_ENABLE = no           # Audio output
RGBLIGHT_ENABLE = no        # Enable WS2812 RGB underlight.
SWAP_HANDS_ENABLE = no      # Enable one-hand typing
OLED_ENABLE = yes           # OLED display
WPM_ENABLE = yes
OS_DETECTION_ENABLE = yes
OS_DETECTION_KEYBOARD = yes # Helps with KVM
ENCODER_ENABLE  = yes       # Activate Encoder
TAP_DANCE_ENABLE = yes      # Tap dance (ESC single/double)
DYNAMIC_MACRO_ENABLE = yes  # On-the-fly macro record/play

# If you want to change the display of OLED, you need to change here
SRC +=  ./lib/layer_state_reader.c \
        bongocat.c \
        # ./lib/keylogger.c \
        # ./lib/mode_icon_reader.c \
        # ./lib/host_led_state_reader.c \
        # ./lib/timelogger.c \
