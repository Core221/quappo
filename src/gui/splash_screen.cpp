#include "quappo/gui/splash_screen.hpp"

#include <QCoreApplication>
#include <QDir>
#include <QVBoxLayout>
#include <QDebug>

SplashScreen::SplashScreen(QWidget* parent)
    : QWidget(parent)
{
    setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);

    label_ = new QLabel(this);
    label_->setAlignment(Qt::AlignCenter);

    label_->setAttribute(Qt::WA_TranslucentBackground);
    label_->setStyleSheet("background: transparent; border: none;");

    QString path = QDir(
        QCoreApplication::applicationDirPath()
    ).filePath("quappo_gotta_track_them_all.gif");

    movie_ = new QMovie(path);

    if (!movie_->isValid()) {
        qWarning() << "Could not load intro gif" << path;
    }

    label_->setMovie(movie_);

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(label_);

    connect(movie_, &QMovie::finished,
            this, &SplashScreen::finished);

    movie_->start();
    QTimer::singleShot(3500, this, [this]() {
        emit finished();
    });
}