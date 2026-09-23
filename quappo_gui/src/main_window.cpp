#include <iostream>

#include "quappo_gui/main_window.hpp"
#include "ui_main_window.h"


MainWindow::MainWindow(QWidget *parent): QMainWindow(parent), ui(new Ui::MainWindow), maskSettingsWindow(nullptr){
    ui->setupUi(this);
    connect(ui->maskSettingsButton,
        &QPushButton::clicked,
        this, 
        &MainWindow::openMaskSettings
    );
}

MainWindow::~MainWindow(){
    delete ui;
}


void MainWindow::openMaskSettings(){
    std::cout << "Open Mask Settings triggered" << std::endl;
    if(maskSettingsWindow == nullptr){
        maskSettingsWindow = new MaskSettingsWindow(this);
    }
    maskSettingsWindow->show();
    maskSettingsWindow->raise();
    maskSettingsWindow->activateWindow();
}

