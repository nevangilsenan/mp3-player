#include "MenuRenderer.h"
#include "ui.h"

MenuRenderer::MenuRenderer(TFT_eSPI& display) : tft(display) {}

void MenuRenderer::draw(Menu& menu) {
    tft.fillScreen(UIConfig::BACKGROUND);
    drawHeader(menu);
    drawItems(menu);
}

void MenuRenderer::drawHeader(Menu& menu) {
    tft.setTextColor(UIConfig::FONT_COLOR);
    tft.drawString(menu.getTitle(), 5,5);
}

void MenuRenderer::drawItems(Menu& menu) {
    for (int row = 0; row < UIConfig::VISIBLE_ROWS; row++) {
        MenuItem* item = menu.getVisibleItem(row);

        if(item == nullptr) {
            continue;
        }

        int y = UIConfig::MENU_Y + row * UIConfig::ROW_HEIGHT;

        tft.setTextColor(UIConfig::FONT_COLOR);
        //
        tft.drawString(item->name, UIConfig::MENU_X + 10, y + 8);
    }

    drawSelection(menu.getVisibleRow());
}


void MenuRenderer::drawSelection(int row) {
    int y = UIConfig::MENU_Y + (row + 1) * UIConfig::ROW_HEIGHT + UIConfig::SELECTION_HEIGHT;

    tft.fillRect(UIConfig::MENU_X, y, UIConfig::MENU_WIDTH, UIConfig::SELECTION_HEIGHT, UIConfig::HIGHLIGHT);
}