#pragma once

#include <stdint.h>

#ifdef BOARD_SEEED_RETERMINAL_E1003
// Set when a white button woke the device: -1 page up (previous screen), +1 page down (next), 0 none.
extern int8_t saved_screen_step;

// Shows the saved screen `step` places away from the one on the display, in the order the playlist
// showed them, straight from flash with no Wi-Fi. Wraps around at either end. Returns false, and
// draws nothing, when fewer than two screens are saved.
bool show_saved_screen(int8_t step);
#endif
