#include "Menu.h"
#include "ui.h"

Menu::Menu(const char* title, MenuItem* items, int itemCount){
    this->title = title;
    this->items = items;
    this->itemCount = itemCount;
}

void Menu::moveDown() {
    if(selectedIndex < itemCount - 1) {
        selectedIndex++;
    }
    if(selectedIndex >= scrollOffset + UIConfig::VISIBLE_ROWS) {
        scrollOffset++;
    }
}

void Menu::moveUp() {
    if(selectedIndex > 0) {
        selectedIndex--;
    }

    if (selectedIndex < scrollOffset) {
        scrollOffset--;
    }
}

void Menu::reset() {
    selectedIndex = 0;
    scrollOffset = 0;
}

int Menu::getSelectedIndex() const {
    return selectedIndex;
}

int Menu::getSelectedID() const {
    return items[selectedIndex].id;
}

int Menu::getScrollOffset() const {
    return scrollOffset;
}

MenuItem* Menu::getVisibleItem(int row) const {
    int index = scrollOffset + row;

    if(index >= itemCount){
        return nullptr;
    }

    return &items[index];
}

int Menu::getVisibleRow() const {
    return selectedIndex - scrollOffset;
}

const char* Menu::getTitle() const {
    return title;
}