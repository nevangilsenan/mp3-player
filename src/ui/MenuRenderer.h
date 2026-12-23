#pragma once

#include <TFT_eSPI.h>
#include "Menu.h"

class MenuRenderer {
public:
    MenuRenderer(TFT_eSPI& display);

    void draw(Menu& menu);
    void drawBody(Menu& menu);
    void drawItemsCustom(Menu& menu, int startX, int startY, int visibleRows, int rowHeight);
private:
    TFT_eSPI& tft;

    void drawHeader(Menu& menu);
    void drawItems(Menu& menu);
    void drawSelection(int row);
    void drawLabel(const char* text, int x, int y, int maxChars);
};