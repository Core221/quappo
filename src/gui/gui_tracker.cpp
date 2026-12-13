#include "quappo/gui/gui_tracker.hpp"

GuiTracker::GuiTracker(QWidget *parent) : QDialog(parent), ui(new Ui::GuiTracker) {
    ui->setupUi(this);
}

GuiTracker::~GuiTracker() {
    delete ui;
}

// HSV HANDLER
void GuiTracker::show_tracker_settings() {
    if (isVisible()) {
        raise();
        activateWindow();
        return;
    }

    show();
    raise();
    activateWindow();
}

void GuiTracker::saveSettings() {
    QSettings settings("Quappo", "quappo");

    settings.sync();

    close();
}

void GuiTracker::loadSettings() {
    QSettings settings("Quappo", "quappo");
}

void GuiTracker::resetSettings() {}
