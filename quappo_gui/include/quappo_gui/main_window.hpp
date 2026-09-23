#pragma once

#include <QMainWindow>
#include "quappo_gui/mask_settings_window.hpp"

QT_BEGIN_NAMESPACE
namespace Ui {class MainWindow;}
QT_END_NAMESPACE

class MainWindow : public QMainWindow{
    Q_OBJECT

    public:
        explicit MainWindow(QWidget *parent = nullptr);
        ~MainWindow();

    private:
        Ui::MainWindow *ui;
        MaskSettingsWindow *maskSettingsWindow;

    private slots:  //QT specific to call handler functions
        void openMaskSettings();

};
