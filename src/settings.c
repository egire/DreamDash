#include <kos.h>
#include <stdio.h>
#include <string.h>

#include <dc/fs_vmu.h>
#include <dc/vmu_pkg.h>

#include "drawing.h"
#include "input.h"
#include "log.h"
#include "settings.h"
#include "utility.h"

#define SETTINGS_FILE "/vmu/a1/DASH_CFG"
#define SETTINGS_MAGIC 0x44415348 // "DASH"

dash_settings_t settings;

void settings_load(void) {

    file_t f;
    dash_settings_t loaded;

    settings.magic = SETTINGS_MAGIC;
    settings.autolaunch = AUTOLAUNCH_OFF;
    settings.autolaunch_timer = AUTOLAUNCH_TIMER_5S;

    f = fs_open(SETTINGS_FILE, O_RDONLY);
    if (f == FILEHND_INVALID) {
        return;
    }

    memset(&loaded, 0, sizeof(loaded));
    fs_read(f, &loaded, sizeof(loaded));
    fs_close(f);

    if (loaded.magic == SETTINGS_MAGIC) {
        settings = loaded;
    }
}

void settings_save(void) {

    vmu_pkg_t pkg;
    file_t f;

    settings.magic = SETTINGS_MAGIC;

    memset(&pkg, 0, sizeof(pkg));
    strcpy(pkg.desc_short, "DreamDash");
    strcpy(pkg.desc_long, "DreamDash Settings");
    strcpy(pkg.app_id, "DreamDash");
    pkg.eyecatch_type = VMUPKG_EC_NONE;

    fs_unlink(SETTINGS_FILE);

    f = fs_open(SETTINGS_FILE, O_WRONLY);
    if (f == FILEHND_INVALID) {
        dash_log(DBG_ERROR, "SETTINGS: could not save to VMU");
        return;
    }

    fs_write(f, &settings, sizeof(settings));
    fs_vmu_set_header(f, &pkg);
    fs_close(f);
}

const char *settings_autolaunch_name(uint8_t value) {
    switch (value) {
        case AUTOLAUNCH_DCLOAD_SERIAL:
            return "dcload-serial";
        case AUTOLAUNCH_DCLOAD_IP:
            return "dcload-ip";
        default:
            return "Off";
    }
}

const char *settings_timer_name(uint8_t value) {
    switch (value) {
        case AUTOLAUNCH_TIMER_1S:
            return "1 sec";
        case AUTOLAUNCH_TIMER_10S:
            return "10 sec";
        default:
            return "5 sec";
    }
}

int settings_timer_secs(uint8_t value) {
    switch (value) {
        case AUTOLAUNCH_TIMER_1S:
            return 1;
        case AUTOLAUNCH_TIMER_10S:
            return 10;
        default:
            return 5;
    }
}

void settings_autolaunch_check(void) {

    char buf[64];
    timer_val_t start;
    timer_val_t now;
    int remaining;
    const char *name;

    if (settings.autolaunch == AUTOLAUNCH_OFF) {
        return;
    }

    name = settings_autolaunch_name(settings.autolaunch);
    start = __dreamcast_get_ticks();

    while (1) {
        now = __dreamcast_get_ticks();
        remaining = settings_timer_secs(settings.autolaunch_timer) - (int) (now.secs - start.secs);

        if (remaining <= 0) {
            break;
        }

        if (get_input() != 0) {
            return;
        }

        draw_start();

        draw_box_outline(120, 150, 400, 180, 100, COL_BLACK_TRANS1, COL_BLACK_TRANS2, 4);
        draw_string(224, 162, 103, COL_TRUE_BLUE, "AUTO LAUNCH");
        draw_string(132, 162 + (DRAW_FONT_HEIGHT + DRAW_FONT_LINE_SPACING), 103, COL_WHITE, (char *) name);
        snprintf(buf, sizeof(buf), "Starting in %d second%s...", remaining, remaining == 1 ? "" : "s");
        draw_string(132, 162 + (DRAW_FONT_HEIGHT + DRAW_FONT_LINE_SPACING) * 2, 103, COL_YELLOW, buf);
        draw_string(132, 162 + (DRAW_FONT_HEIGHT + DRAW_FONT_LINE_SPACING) * 4, 103, COL_WHITE,
                    "Press any button to cancel");

        draw_back();

        draw_end();
    }

    if (settings.autolaunch == AUTOLAUNCH_DCLOAD_SERIAL) {
        launch_dcload_serial();
    } else if (settings.autolaunch == AUTOLAUNCH_DCLOAD_IP) {
        launch_dcload_ip();
    }
}

