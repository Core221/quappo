#pragma once

#include <QDebug>
#include <QDialog>
#include <QFileDialog>
#include <QSettings>

#include "ui_gui_tracker.h"

QT_BEGIN_NAMESPACE

namespace Ui {
class GuiTracker;
}

QT_END_NAMESPACE

class GuiTracker : public QDialog {
    Q_OBJECT

  public:
    explicit GuiTracker(QWidget *parent = nullptr);
    ~GuiTracker();
    void show_tracker_settings();

  private:
    Ui::GuiTracker *ui;

  signals:

  private:
    void saveSettings();
    void loadSettings();
    void resetSettings();

  private slots:

  public slots:
};
