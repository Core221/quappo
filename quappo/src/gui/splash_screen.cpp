#include "quappo/gui/splash_screen.hpp"

#include <QVBoxLayout>
#include <QScreen>

SplashScreen::SplashScreen(const QString& gif_path): 
    QWidget(nullptr),
    label_(new QLabel(this)),
    movie_(new QMovie(gif_path)),
    timer_(new QTimer(this))
{
    setWindowFlags(Qt::SplashScreen | Qt::FramelessWindowHint);

    label_->setAlignment(Qt::AlignCenter);
    label_->setMovie(movie_);

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(label_);
    layout->setContentsMargins(0, 0, 0, 0);

    connect(timer_, &QTimer::timeout, this, [this]() {
        movie_->stop();
        hide();
    });
}

void SplashScreen::show_for(int milliseconds)
{
    if (!movie_->isValid()) {
        return;
    }

    adjustSize();

    if (QScreen* screen = this->screen()) {
        move(screen->geometry().center() - rect().center());
    }

    show();
    movie_->start();
    timer_->start(milliseconds);
}