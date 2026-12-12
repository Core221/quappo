#pragma once

#include <QFile>
#include <QImageReader>
#include <QLabel>
#include <QMovie>
#include <QString>
#include <QTimer>
#include <QWidget>


class SplashScreen : public QWidget {
    Q_OBJECT

  public:
    explicit SplashScreen(QWidget *parent = nullptr);

  signals:
    void finished();

  private:
    QLabel *label_;
    QMovie *movie_;
};