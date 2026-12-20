#include <saved_screens.h>

#ifdef BOARD_SEEED_RETERMINAL_E1003
#include <Arduino.h>
#include <config.h>
#include <display.h>
#include <filesystem.h>
#include <globals.h>
#include <trmnl_log.h>

#include <vector>

#include "displayed_image.h"

int8_t saved_screen_step = 0;

// The saved screens, oldest first in playlist order. Each plugin or mashup keeps only its newest image,
// and images older than 24 hours are purged, so this is the last day's playlist.
static std::vector<String> saved_screen_paths(void) {
  std::vector<String> paths;
  const String order = preferences.getString(PREFERENCES_PLAYLIST_ORDER_KEY, "");
  int start = 0;
  while (start <= (int)order.length()) {
    const int sep = order.indexOf('|', start);
    const String entry = (sep < 0) ? order.substring(start) : order.substring(start, sep);
    if (!entry.isEmpty() && filesystem_file_exists(entry.c_str())) paths.push_back(entry);
    if (sep < 0) break;
    start = sep + 1;
  }
  return paths;
}

bool show_saved_screen(int8_t step) {
  const std::vector<String> paths = saved_screen_paths();
  const int count = (int)paths.size();
  Log_info("Saved screens: %d", count);
  if (count < 2) return false;

  // Where we are: the screen last paged to, or else the one the playlist last showed
  String here = preferences.getString(PREFERENCES_BROWSE_PATH_KEY, "");
  if (here.isEmpty()) here = preferences.getString(PREFERENCES_CURRENT_PATH_KEY, "");
  int index = -1;
  for (int i = 0; i < count; i++) {
    if (paths[i] == here) index = i;
  }
  if (index < 0) index = step < 0 ? 0 : count - 1; // unknown: start from the newest end

  // Try each saved screen in turn, in case one can't be read
  for (int tries = 1; tries < count; tries++) {
    index = ((index + step) % count + count) % count;
    const String &path = paths[index];
    int size = 0;
    uint8_t *buf = display_read_file(path.c_str(), &size);
    if (!buf || size <= 0) {
      if (buf) free(buf);
      Log_error("Saved screen %s unreadable", path.c_str());
      continue;
    }
    Log_info("Showing saved screen %d of %d: %s", index + 1, count, path.c_str());
    display_show_image(buf, size, true);
    free(buf);
    DisplayedImage::remember(path.c_str());
    preferences.putString(PREFERENCES_BROWSE_PATH_KEY, path);
    return true;
  }
  return false;
}
#endif
