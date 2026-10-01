#include <iostream>

#include "quappo_gui/main_window.hpp"
#include "ui_main_window.h"


MainWindow::MainWindow(QWidget *parent): QMainWindow(parent), ui(new Ui::MainWindow), maskSettingsWindow(nullptr), playbackState_(false){
    ui->setupUi(this);
    fpsTimer_.start();

    // Video selection
    connect(ui->videoFolderEdit, &QLineEdit::textChanged, this, &MainWindow::onVideoFolderEditChanged);
    connect(ui->browseButton,&QPushButton::clicked, this, &MainWindow::onBrowseButtonClicked);
    connect(ui->videoComboBox,&QComboBox::currentIndexChanged, this,&MainWindow::onVideoComboBoxChanged);
    connect(ui->allVideosCheckbox, &QCheckBox::stateChanged, this, &MainWindow::onAllVideosCheckboxChanged);

    // Video controls
    connect(ui->resetButton,&QPushButton::clicked, this, &MainWindow::onResetButtonClicked);
    connect(ui->skipBackwardButton, &QPushButton::clicked, this, &MainWindow::onSkipBackwardButtonClicked);
    connect(ui->previousFrameButton, &QPushButton::clicked, this, &MainWindow::onPreviousFrameButtonClicked);
    connect(ui->playPauseButton, &QPushButton::clicked, this, &MainWindow::onPlayPauseButtonClicked);
    connect(ui->nextFrameButton, &QPushButton::clicked, this, &MainWindow::onNextFrameButtonClicked);
    connect(ui->skipForwardButton, &QPushButton::clicked, this, &MainWindow::onSkipForwardButtonClicked);
    connect(ui->playbackSpeedComboBox, &QComboBox::currentIndexChanged, this, &MainWindow::onPlaybackSpeedComboBoxChanged);
    connect(ui->positionSlider,  &QSlider::valueChanged, this, &MainWindow::onPositionSliderChanged);
    connect(ui->positionSlider,  &QSlider::sliderReleased, this, &MainWindow::onPositionSliderReleased);

    // Mask settings================================================================================================
    connect(ui->maskSettingsButton, &QPushButton::clicked, this, &MainWindow::onMaskSettingsButtonClicked);

    // CSV / table controls================================================================================================
    connect(ui->clearCsvButton, &QPushButton::clicked, this, &MainWindow::onClearCsvButtonClicked);
    connect(ui->loadCsvButton, &QPushButton::clicked, this, &MainWindow::onLoadCsvButtonClicked);
    connect(ui->saveCsvButton, &QPushButton::clicked, this, &MainWindow::onSaveCsvButtonClicked);
    connect(ui->skipToMissingFrameButton, &QPushButton::clicked, this, &MainWindow::onSkipToMissingFrameButtonClicked);

    // Tracker
    connect(ui->startTrackerButton, &QPushButton::clicked, this, &MainWindow::onStartTrackerButtonClicked);
    connect(ui->trackerComboBox, &QComboBox::currentIndexChanged, this, &MainWindow::onTrackerComboBoxChanged);
    connect(ui->tailEdit, &QLineEdit::textChanged, this, &MainWindow::onTailEditChanged);
    connect(ui->showAllButton, &QPushButton::clicked, this, &MainWindow::onShowAllButtonClicked);

    // Qt -> RosInterface
    connect(this, &MainWindow::resetClicked, &rosInterface_, &RosInterface::requestReset);
    connect(this, &MainWindow::frameSeeked, &rosInterface_, &RosInterface::requestSeekFrame);
    connect(this, &MainWindow::playPauseClicked, &rosInterface_, &RosInterface::requestSetPlaying);
    connect(this, &MainWindow::speedClicked, &rosInterface_, &RosInterface::requestSetSpeed);
    connect(this, &MainWindow::videoPathSelected, &rosInterface_, &RosInterface::requestVideoPath);
    

    //RosInterface -> Qt
    connect(&rosInterface_,&RosInterface::currentFrameChanged, this, &MainWindow::updateCurrentFrame);
    connect(&rosInterface_,&RosInterface::infoChanged, this, &MainWindow::updateInfo);
    connect(&rosInterface_,&RosInterface::stateChanged, this, &MainWindow::updateState);
    connect(&rosInterface_,&RosInterface::speedChanged, this, &MainWindow::updateSpeed);
    connect(&rosInterface_,&RosInterface::imageRawChanged, this, &MainWindow::updateImageRaw);


    executor_.add_node(rosInterface_.get_node_base_interface());
    rosThread_ = std::thread([this]() {
        executor_.spin();
    });
}


MainWindow::~MainWindow(){
    executor_.cancel();

    if (rosThread_.joinable()) {
        rosThread_.join();
    }

    delete ui;
}



// ---------------------------------------------------------
// Video selection
// ---------------------------------------------------------

void MainWindow::onVideoFolderEditChanged(const QString &text){
    std::cout << "Video folder changed" << std::endl;
    videoDirectory_ = text;
    QDir dir(videoDirectory_);
    ui->videoComboBox->clear();
    QStringList filters;
    filters << "*.mp4" << "*.avi" << "*.mkv" << "*.mov";
    QFileInfoList videos = dir.entryInfoList(filters, QDir::Files | QDir::Readable, QDir::Name);
    for (const QFileInfo &video : videos) {
        ui->videoComboBox->addItem(video.fileName(), video.absoluteFilePath());
    }
}


void MainWindow::onBrowseButtonClicked(){
    std::cout << "Browse button clicked" << std::endl;
    videoDirectory_ = QFileDialog::getExistingDirectory(this, "Video-Ordner auswählen", "");
    if (!videoDirectory_.isEmpty()) {
        ui->videoFolderEdit->setText(videoDirectory_);
    }
}

void MainWindow::onVideoComboBoxChanged(int index){
    std::cout << "Video selection changed" << std::endl;
    if (index < 0)
        return;
    videoPath_ = ui->videoComboBox->itemData(index).toString();
    emit videoPathSelected(videoPath_.toStdString());
}

void MainWindow::onAllVideosCheckboxChanged(int state){
    std::cout << "All videos checkbox changed" << std::endl;
}


// ---------------------------------------------------------
// Video controls
// ---------------------------------------------------------

void MainWindow::onResetButtonClicked(){
    std::cout << "Reset button clicked" << std::endl;
    emit resetClicked();
}

void MainWindow::onSkipBackwardButtonClicked(){
    std::cout << "Skip backward button clicked" << std::endl;
    if(currentFrame_ - 10 < 0){
        emit frameSeeked(0);
    }else{
        emit frameSeeked(currentFrame_-10);
    }
}

void MainWindow::onPreviousFrameButtonClicked(){
    std::cout << "Previous frame button clicked" << std::endl;
    if(currentFrame_ - 1 < 0){
        emit frameSeeked(0);
    }else{
        emit frameSeeked(currentFrame_-1);
    }
    
}

void MainWindow::onPlayPauseButtonClicked(){
    std::cout << "Play/Pause button clicked" << std::endl;
    emit playPauseClicked(!playbackState_);
}

void MainWindow::onNextFrameButtonClicked(){
    std::cout << "Next frame button clicked" << std::endl;
    emit frameSeeked(currentFrame_+1);
}

void MainWindow::onSkipForwardButtonClicked(){
    std::cout << "Skip forward button clicked" << std::endl;
    emit frameSeeked(currentFrame_+10);
}

void MainWindow::onPlaybackSpeedComboBoxChanged(int index){
    //std::cout << "Playback speed changed: " << ui->playbackSpeedComboBox->currentText().toStdString()<< std::endl;
    (void) index;
    std::string speedString = ui->playbackSpeedComboBox->currentText().toStdString();
    speedString.pop_back();
    double speed = stod(speedString);
    emit speedClicked(speed);
}

void MainWindow::onPositionSliderChanged(int value){
    (void) value;
    //std::cout << "Position slider changed" << std::endl;
    //emit frameSeeked(value);
}

void MainWindow::onPositionSliderReleased(){
    std::cout << "Position slider released" << std::endl;
    emit frameSeeked(ui->positionSlider->value());
}

// ---------------------------------------------------------
// Mask settings
// ---------------------------------------------------------

void MainWindow::onMaskSettingsButtonClicked(){
    std::cout << "Mask settings button clicked" << std::endl;

    if (maskSettingsWindow == nullptr) {
        maskSettingsWindow = new MaskSettingsWindow(this);
    }

    maskSettingsWindow->show();
    maskSettingsWindow->raise();
    maskSettingsWindow->activateWindow();
}


// ---------------------------------------------------------
// CSV / table controls
// ---------------------------------------------------------

void MainWindow::onClearCsvButtonClicked(){
    std::cout << "Clear CSV button clicked" << std::endl;
}

void MainWindow::onLoadCsvButtonClicked(){
    std::cout << "Load CSV button clicked" << std::endl;
}

void MainWindow::onSaveCsvButtonClicked(){
    std::cout << "Save CSV button clicked" << std::endl;
}

void MainWindow::onSkipToMissingFrameButtonClicked(){
    std::cout << "Skip to missing frame button clicked" << std::endl;
}


// ---------------------------------------------------------
// Tracker
// ---------------------------------------------------------

void MainWindow::onStartTrackerButtonClicked(){
    std::cout << "Start tracker button clicked" << std::endl;
}

void MainWindow::onTrackerComboBoxChanged(int index){
    std::cout << "Tracker selection changed" << std::endl;
}

void MainWindow::onTailEditChanged(const QString &text){
    std::cout << "Tail changed" << std::endl;
}

void MainWindow::onShowAllButtonClicked(){
    std::cout << "Show all button clicked" << std::endl;
}




//RosInterface -> Qt

void MainWindow::updateCurrentFrame(int64_t currentFrame, double currentTime){
    currentFrame_ = currentFrame;
    currentTime_ = currentTime;

    if(!ui->positionSlider->isSliderDown()){
        ui->positionSlider->setValue(static_cast<int>(currentFrame_));
    }

    ui->frameLabel->setText(QString("%1/%2").arg(currentFrame_).arg(totalFrames_));
    ui->timeLabel->setText(QString("%1/%2").arg(formatTime(currentTime_)).arg(formatTime(totalTime_)));


    ++fpsFrameCount_;
    const qint64 elapsed = fpsTimer_.elapsed();
    if (elapsed >= 1000) {
        const double fps =
            fpsFrameCount_ * 1000.0 / elapsed;
        ui->fpsLabel->setText(QString("%1 FPS").arg(fps, 0, 'f', 1));
        fpsFrameCount_ = 0;
        fpsTimer_.restart();
    }
}

QString MainWindow::formatTime(double seconds){
    int totalSeconds = static_cast<int>(seconds);
    int minutes = totalSeconds / 60;
    int secs = totalSeconds % 60;
    return QString("%1:%2").arg(minutes, 2, 10, QChar('0')).arg(secs, 2, 10, QChar('0'));
}


void MainWindow::updateInfo(int64_t totalFrames, double totalTime){
    totalFrames_ = totalFrames;
    totalTime_ = totalTime;
    ui->positionSlider->setRange(0, static_cast<int>(totalFrames_ - 1));
}

void MainWindow::updateState(bool state){
    if(state == playbackState_){return;}
    playbackState_ = state;

    if (state) {
        std::cout << "Play" << std::endl;
    } else {
        std::cout << "Pause" << std::endl;
    }
}

void MainWindow::updateSpeed(double speed){
    QString speedText = QString::number(speed) + "x";
    int index = ui->playbackSpeedComboBox->findText(speedText);
    if (index != -1){
        ui->playbackSpeedComboBox->setCurrentIndex(index);
    }
}


void MainWindow::updateImageRaw(const QImage& image){
    QPixmap pixmap = QPixmap::fromImage(image);
    ui->videoDisplayLabel->setPixmap(
        pixmap.scaled(ui->videoDisplayLabel->size(),Qt::KeepAspectRatio,Qt::FastTransformation));
}
