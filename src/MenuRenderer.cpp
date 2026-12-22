#include "MenuRenderer.h"
#include "ui.h"

MenuRenderer::MenuRenderer(TFT_eSPI& display) : tft(display) {}


void MenuRenderer::drawLabel(const char* text, int x, int y, int maxChars){
    char buf[32];
    if (maxChars > 31) maxChars = 31;
    strncpy(buf, text, maxChars);
    buf[maxChars] = '\0';
    tft.drawString(buf, x, y);
}

void MenuRenderer::draw(Menu& menu) {
    tft.fillScreen(UIConfig::BACKGROUND);
    drawHeader(menu);
    drawBody(menu);
}

void MenuRenderer::drawHeader(Menu& menu) {
    tft.setTextSize(1);
    tft.setTextColor(UIConfig::FONT_COLOR);
    tft.drawString(menu.getTitle(), 5,5);
}

void MenuRenderer::drawBody(Menu& menu) {
    tft.fillRect(0, UIConfig::MENU_Y, UIConfig::SCREEN_WIDTH, UIConfig::VISIBLE_ROWS * UIConfig::ROW_HEIGHT, UIConfig::BACKGROUND);
    drawItems(menu);
}

void MenuRenderer::drawItems(Menu& menu) {
    const int maxChars = (UIConfig::MENU_WIDTH - 4) / 6;

    tft.setTextSize(1);
    tft.setTextColor(UIConfig::FONT_COLOR);

    for (int row = 0; row < UIConfig::VISIBLE_ROWS; row++) {
        MenuItem* item = menu.getVisibleItem(row);
        if(item == nullptr) {
            continue;
        }

        int y = UIConfig::MENU_Y + row * UIConfig::ROW_HEIGHT;
        drawLabel(item->name, UIConfig::MENU_X + 2, y + 2, maxChars);
    }

    drawSelection(menu.getVisibleRow());
}

void MenuRenderer::drawSelection(int row) {
    int y = UIConfig::MENU_Y + (row + 1) * UIConfig::ROW_HEIGHT - UIConfig::SELECTION_HEIGHT;

    tft.fillRect(UIConfig::MENU_X, y, UIConfig::MENU_WIDTH, UIConfig::SELECTION_HEIGHT, UIConfig::HIGHLIGHT);
}

void MenuRenderer::drawItemsCustom(Menu& menu, int startX, int startY, int visibleRows, int rowHeight) {
    tft.setTextSize(1);
    tft.setTextColor(UIConfig::FONT_COLOR);

    for (int row = 0; row < visibleRows; row++) {
        MenuItem* item = menu.getVisibleItem(row);

        if (item == nullptr) {
            continue;
        }

        drawLabel(item->name, startX + 2, startY + row * rowHeight + 2, 18);
    }
}
