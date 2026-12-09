#include <gtest/gtest.h>

#include "quappo/gui/gui.hpp"
#include <QApplication>

TEST(GuiTest, ConstructionAndShowWithoutTableModel)
{
    int argc = 0;
    char* argv[] = {nullptr};
    QApplication app(argc, argv);

    Gui gui;
    gui.init(nullptr);
    gui.show();

    SUCCEED();
}

TEST(GuiTest, ThemeSlotIsAccepted)
{
    int argc = 0;
    char* argv[] = {nullptr};
    QApplication app(argc, argv);

    Gui gui;
    gui.on_window_appearance_style_changed(":/styles/monochrome.qss");

    SUCCEED();
}
