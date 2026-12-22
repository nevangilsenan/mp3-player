#pragma once

struct MenuItem
{
    const char* name;
    int id;
};


class Menu {
public:
    Menu(const char* title, MenuItem* items, int itemCount);

    void moveUp();
    void moveDown();
    void reset();

    int getSelectedIndex() const;
    int getSelectedID() const;

    int getScrollOffset() const;
    
    MenuItem* getVisibleItem(int row) const;

    int getVisibleRow() const;

    const char* getTitle() const;

private:
    const char* title;

    MenuItem* items;
    int itemCount;
    
    int selectedIndex = 0;
    int scrollOffset = 0;

};