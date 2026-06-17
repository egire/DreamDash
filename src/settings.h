#ifndef DREAMDASH_SETTINGS_H
#define DREAMDASH_SETTINGS_H

#include <stdint.h>

enum AutoLaunch {
    AUTOLAUNCH_OFF,
    AUTOLAUNCH_DCLOAD_SERIAL,
    AUTOLAUNCH_DCLOAD_IP,
    AUTOLAUNCH_COUNT
};

enum AutoLaunchTimer {
    AUTOLAUNCH_TIMER_1S,
    AUTOLAUNCH_TIMER_5S,
    AUTOLAUNCH_TIMER_10S,
    AUTOLAUNCH_TIMER_COUNT
};

enum SettingItem {
    SETTING_AUTOLAUNCH,
    SETTING_TIMER,
    SETTING_SAVE
};

typedef struct dash_settings {
    uint32_t magic;
    uint8_t autolaunch;
    uint8_t autolaunch_timer;
} dash_settings_t;

extern dash_settings_t settings;

void settings_load(void);

void settings_save(void);

const char *settings_autolaunch_name(uint8_t value);

const char *settings_timer_name(uint8_t value);

int settings_timer_secs(uint8_t value);

void settings_autolaunch_check(void);

#endif //DREAMDASH_SETTINGS_H
