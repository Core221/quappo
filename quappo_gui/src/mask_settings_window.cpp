#include "quappo_gui/mask_settings_window.hpp"
#include "ui_mask_settings.h"

MaskSettingsWindow::MaskSettingsWindow(QWidget *parent): 
    QDialog(parent), 
    ui(new Ui::MaskSettingsWindow)
{
    ui->setupUi(this);
}

MaskSettingsWindow::~MaskSettingsWindow()
{
    delete ui;
}
