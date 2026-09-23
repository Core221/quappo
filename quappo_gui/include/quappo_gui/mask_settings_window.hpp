#pragma once

#include <QDialog>

QT_BEGIN_NAMESPACE

namespace Ui {
class MaskSettingsWindow;
}

QT_END_NAMESPACE

class MaskSettingsWindow : public QDialog
{
    Q_OBJECT

public:
    explicit MaskSettingsWindow(QWidget *parent = nullptr);
    ~MaskSettingsWindow();

private:
    Ui::MaskSettingsWindow *ui;
};
