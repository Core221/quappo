#pragma once

#include <QWidget>
#include <QLabel>
#include <QMovie>
#include <QString>
#include <QFile>
#include <QImageReader>
#include <QTimer>

class SplashScreen : public QWidget
{
    Q_OBJECT

public:
    explicit SplashScreen(QWidget* parent = nullptr);

signals:
    void finished();

private:
    QLabel* label_;
    QMovie* movie_;
};