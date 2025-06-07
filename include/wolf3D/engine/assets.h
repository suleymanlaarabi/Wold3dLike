/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** wolf3d program entry
*/

#ifndef __MY_ENGINE_ASSETS_H__
    #define __MY_ENGINE_ASSETS_H__
    #define RES_ENTRY const resource_entry_t textures[]
    #define TEXTURES_ARRAY(...) RES_ENTRY = { __VA_ARGS__, {NULL, NULL} }
    #include <stdio.h>

// Represent an entry of res can be added in the table
typedef struct {
    const char *key;
    const char *path;
} resource_entry_t;

static const resource_entry_t assets_table[] = {
    {"icon", "./assets/ui/icon.png"},
    {"background", "./assets/ui/Background.png"},
    {"SettingsBackground", "./assets/ui/settings/settings_background.png"},
    {"gun", "./assets/m4.png"},
    {"StartButton", "./assets/ui/Start.png"},
    {"StartButtonHover", "./assets/ui/hover/StartHover.png"},
    {"SettingsButton", "./assets/ui/Settings.png"},
    {"SettingsButtonHover", "./assets/ui/hover/SettingsHover.png"},
    {"QuitButton", "./assets/ui/QuitButton.png"},
    {"QuitButtonHover", "./assets/ui/hover/QuitButtonHover.png"},
    {"MapButton", "./assets/ui/MapButton.png"},
    {"MapButtonHover", "./assets/ui/hover/MapButtonHover.png"},
    {"SaveMapButton", "./assets/ui/SaveMapButton.png"},
    {"SaveMapButtonHover", "./assets/ui/hover/SaveMapButtonHover.png"},
    {"ResetMapButton", "./assets/ui/ResetMapButton.png"},
    {"ResetMapButtonHover", "./assets/ui/hover/ResetMapButtonHover.png"},
    {"UpscaleMapButton", "./assets/ui/UpscaleMapButton.png"},
    {"UpscaleMapButtonHover", "./assets/ui/hover/UpscaleMapButtonHover.png"},
    {"DownscaleMapButton", "./assets/ui/DownscaleMapButton.png"},
    {"DownscaleMapButtonHover", "./assets/ui/hover/"
        "DownscaleMapButtonHover.png"},
    {"ChangePenButton", "./assets/ui/ChangePenButton.png"},
    {"ChangePenButtonHover", "./assets/ui/hover/ChangePenButtonHover.png"},
    {"brick", "./assets/brick.png"},
    {"door", "./assets/door/door.png"},
    {"heart", "./assets/heart.png"},
    {"bullet", "./assets/bullet.png"},
    {"4kButton", "./assets/ui/settings/button_4k.png"},
    {"4kButtonHover", "./assets/ui/settings/hover/button_4k_hover.png"},
    {"900Button", "./assets/ui/settings/button_900.png"},
    {"900ButtonHover", "./assets/ui/settings/hover/button_900_hover.png"},
    {"FullHdButton", "./assets/ui/settings/button_1920.png"},
    {"FullHdButtonHover", "./assets/ui/settings/hover/button_1920_hover.png"},
    {"ChangeScreen", "./assets/ui/settings/change_window.png"},
    {"ChangeScreenHover", "./assets/ui/settings/hover/change_windowhover.png"},
    {"Host", "./assets/ui/host.png"},
    {"HostHover", "./assets/ui/hover/host_hover.png"},
    {"MapSelector", "./assets/ui/map_selector.png"},
    {"MapSelectorHover", "./assets/ui/hover/mapselector_hover.png"},
    {"Online", "./assets/ui/online.png"},
    {"OnlineHover", "./assets/ui/hover/online_hover.png"},
    {"ZombieSprite", "./assets/zombie_spritesheet.png"},
    {"pistole", "./assets/pistole.png"},
    {"game_over_bg", "./assets/game_over.png"},
    {"win_game", "./assets/win.png"},
    {"interact", "./assets/ui/interact_button.png"},
    {"key", "./assets/key.png"},
    {"player_spawner", "./assets/player.png"},
    {NULL, NULL}
};

#endif
