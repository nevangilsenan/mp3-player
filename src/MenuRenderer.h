#pragma once

#include <TFT_eSPI.h>
#include "Menu.h"

class MenuRenderer {
public:
    MenuRenderer(TFT_eSPI& display);

    void draw(Menu& menu);
private:
    TFT_eSPI& tft;

    void drawHeader(Menu& menu);
    void drawItems(Menu& menu);
    void drawSelection(int row
    );
};