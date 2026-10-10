#pragma once

#include <QWidget>
#include <QLabel>
#include <QMovie>
#include <QTimer>

class SplashScreen : public QWidget
{
    Q_OBJECT

public:
    explicit SplashScreen(const QString& gif_path);

    void show_for(int milliseconds = 2000);

private:
    QLabel* label_;
    QMovie* movie_;
    QTimer* timer_;
};