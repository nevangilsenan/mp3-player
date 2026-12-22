#include <Arduino.h>
#pragma once

namespace UIConfig {
    constexpr int SCREEN_WIDTH = 128;
    constexpr int SCREEN_HEIGHT = 160;

    constexpr int MENU_X = 10;
    constexpr int MENU_Y = 20;
    constexpr int MENU_WIDTH = 100;

    constexpr int ROW_HEIGHT = 16;
    constexpr int VISIBLE_ROWS = 3;

    constexpr int SELECTION_HEIGHT = 2;

    constexpr uint16_t BACKGROUND = 0x0000;
    constexpr uint16_t FONT_COLOR = 0xFFFF;
    constexpr uint16_t HIGHLIGHT = 0x00FF;

};

/*
const int MENU_ITEM_COUNT = sizeof(menuItems) / sizeof(menuItems[0]);


const uint8_t image_bluetooth_bits[] PROGMEM = {0x01,0x00,0x02,0x80,0x02,0x40,0x22,0x20,0x12,0x20,0x0a,0x40,0x06,0x80,0x03,0x00,0x06,0x80,0x0a,0x40,0x12,0x20,0x22,0x20,0x02,0x40,0x02,0x80,0x01,0x00,0x00,0x00};
const uint8_t image_menu_settings_sliders_square_bits[] PROGMEM = {0x00,0x00,0x78,0x00,0xcf,0xfc,0x78,0x00,0x00,0x00,0x00,0x00,0x00,0x78,0xff,0xcc,0x00,0x78,0x00,0x00,0x00,0x00,0x78,0x00,0xcf,0xfc,0x78,0x00,0x00,0x00,0x00,0x00};

const char* string_current_song = "Song that is playing";
const char* string_song_length = "4:24";
const char* string_song_from_playlist = "song_from_list";


void drawMenu() {
    tft.fillScreen(TFT_BLACK);
    tft.setTextSize(1);
    tft.setTextColor(TFT_WHITE);
    tft.drawString("some menu", 10,10);

    for(int row = 0; row < VISIBLE_ROWS; row++) {

    }
}

void drawScreen_init(){ 
    tft.fillRect(0,0, 128, 160, TFT_BLACK);
    tft.setTextColor(0xFFFF, 0X0000, true);
    tft.setTextSize(1);
    tft.drawString("Initializing.", 8, 12);
}

void drawScreen_1(void) {
    tft.fillRect(0,0, tft.width(), tft.height(), TFT_BLACK);
    // string 7
    tft.setTextColor(0xFFFF, 0x0000);
    tft.setTextSize(1);
    tft.drawString(string_song_from_playlist, 7, 96);
    // rect 6
    tft.drawRect(5, 94, 117, 12, 0xFFFF);
    // string 2
    tft.setTextColor(0xFFFF);
    tft.drawString(string_current_song, 4, 23);
    // rect 1
    tft.drawRect(2, 19, 124, 28, 0xFFFF);
    // string 7
    tft.drawString(string_song_length, 100, 34);
    // bluetooth
    tft.drawBitmap(113, 1, image_bluetooth_bits, 14, 16, 0xFFFF);
    // menu_settings_sliders_square
    tft.drawBitmap(2, 1, image_menu_settings_sliders_square_bits, 14, 16, 0xFFFF);
    // volume_bar
    tft.fillRect(4, 58, 102, 12, 0xDEFB);
    // volume_outline
    tft.drawRect(4, 57, 121, 13, 0xDEFB);

}

*/