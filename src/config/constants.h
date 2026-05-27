#ifndef CONSTANTS_H
#define CONSTANTS_H

// LVGL-related constants
#define LVGL_LOCK_TIMEOUT_MS 300
#define tab_count 6

// Image switching mode
#define UI_IMAGE_SWITCH_MODE_MANUAL 0
#define UI_IMAGE_SWITCH_MODE_AUTO   1
#define UI_IMAGE_SWITCH_MODE        UI_IMAGE_SWITCH_MODE_AUTO
#define UI_IMAGE_AUTO_SWITCH_MS     5000

// LVGL multi-thread protection
#define LVGL_LOCK() rt_mutex_take(lvglMutex, LVGL_LOCK_TIMEOUT_MS)
#define LVGL_UNLOCK() rt_mutex_release(lvglMutex)

#define COMPARTMENT_ALERT 4000.0
#define COMPARTMENT_MAX 5000.0

#endif // CONSTANTS_H
