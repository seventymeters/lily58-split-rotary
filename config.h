/*
This is the c configuration file for the keymap

Copyright 2012 Jun Wako <wakojun@gmail.com>
Copyright 2015 Jack Humbert

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#pragma once

#define MASTER_LEFT
#define SPLIT_WPM_ENABLE        // Sync WPM from master to slave for bongocat
// esc for bootloader on master
// double tap boot on slave for bootloader
#define QUICK_TAP_TERM 0
#define TAPPING_TERM 100
#define OS_DETECTION_DEBOUNCE 250

// Encoder — pins are defined in keyboard.json, only behaviour overrides here
#ifdef ENCODER_ENABLE
  // Right encoder: override keyboard.json (F5) back to the actual hardware pin (D4)
  #undef  ENCODER_A_PINS_RIGHT
  #undef  ENCODER_B_PINS_RIGHT
  #define ENCODER_A_PINS_RIGHT { D4 }
  #define ENCODER_B_PINS_RIGHT { F4 }
  #define ENCODER_DIRECTION_FLIP              // Flip direction for master (left) encoder
  #define ENCODER_RESOLUTIONS { 20 }          // Master's pulses between each detent
  #define ENCODER_RESOLUTIONS_RIGHT { 8 }     // Slave's pulses between each detent
#endif
