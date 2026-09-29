#include <iostream>

#include "quappo_gui/mask_settings_window.hpp"
#include "ui_mask_settings.h"


MaskSettingsWindow::MaskSettingsWindow(QWidget *parent): QDialog(parent), ui(new Ui::MaskSettingsWindow){
    ui->setupUi(this);

    // HSV settings
    connect(ui->pipetteButton, &QPushButton::clicked, this, &MaskSettingsWindow::onPipetteButtonClicked);
    connect(ui->hsvResetButton, &QPushButton::clicked, this, &MaskSettingsWindow::onHsvResetButtonClicked);
    connect(ui->hueSlider, &QSlider::valueChanged, this, &MaskSettingsWindow::onHueSliderChanged);
    connect(ui->saturationSlider, &QSlider::valueChanged, this, &MaskSettingsWindow::onSaturationSliderChanged);
    connect(ui->valueSlider, &QSlider::valueChanged, this, &MaskSettingsWindow::onValueSliderChanged);
    connect(ui->hueMinEdit, &QLineEdit::textChanged, this, &MaskSettingsWindow::onHueMinEditChanged);
    connect(ui->hueMaxEdit, &QLineEdit::textChanged, this, &MaskSettingsWindow::onHueMaxEditChanged);
    connect(ui->saturationMinEdit, &QLineEdit::textChanged, this, &MaskSettingsWindow::onSaturationMinEditChanged);
    connect(ui->saturationMaxEdit, &QLineEdit::textChanged, this, &MaskSettingsWindow::onSaturationMaxEditChanged);
    connect(ui->valueMinEdit, &QLineEdit::textChanged, this, &MaskSettingsWindow::onValueMinEditChanged);
    connect(ui->valueMaxEdit, &QLineEdit::textChanged, this, &MaskSettingsWindow::onValueMaxEditChanged);

    // Filter settings
    connect(ui->medianFilterCheckbox, &QCheckBox::stateChanged, this, &MaskSettingsWindow::onMedianFilterCheckboxChanged);
    connect(ui->medianFilterSlider, &QSlider::valueChanged, this, &MaskSettingsWindow::onMedianFilterSliderChanged);
    connect(ui->medianFilterSizeEdit, &QLineEdit::textChanged, this, &MaskSettingsWindow::onMedianFilterSizeEditChanged);

    connect(ui->gaussianFilterCheckbox, &QCheckBox::stateChanged, this, &MaskSettingsWindow::onGaussianFilterCheckboxChanged);
    connect(ui->gaussianFilterSlider, &QSlider::valueChanged, this, &MaskSettingsWindow::onGaussianFilterSliderChanged);
    connect(ui->gaussianFilterSizeEdit, &QLineEdit::textChanged, this, &MaskSettingsWindow::onGaussianFilterSizeEditChanged);

    connect(ui->openingCheckbox, &QCheckBox::stateChanged, this, &MaskSettingsWindow::onOpeningCheckboxChanged);
    connect(ui->openingSlider, &QSlider::valueChanged, this, &MaskSettingsWindow::onOpeningSliderChanged);
    connect(ui->openingSizeEdit, &QLineEdit::textChanged, this, &MaskSettingsWindow::onOpeningSizeEditChanged);

    connect(ui->closingCheckbox, &QCheckBox::stateChanged, this, &MaskSettingsWindow::onClosingCheckboxChanged);
    connect(ui->closingSlider, &QSlider::valueChanged, this, &MaskSettingsWindow::onClosingSliderChanged);
    connect(ui->closingSizeEdit, &QLineEdit::textChanged, this, &MaskSettingsWindow::onClosingSizeEditChanged);

    connect(ui->sizeCheckbox, &QCheckBox::stateChanged, this, &MaskSettingsWindow::onSizeCheckboxChanged);
    connect(ui->sizeHeightEdit, &QLineEdit::textChanged, this, &MaskSettingsWindow::onSizeHeightEditChanged);
    connect(ui->sizeWidthEdit, &QLineEdit::textChanged, this, &MaskSettingsWindow::onSizeWidthEditChanged);
    connect(ui->sizeToleranceEdit, &QLineEdit::textChanged, this, &MaskSettingsWindow::onSizeToleranceEditChanged);
    connect(ui->sizeToleranceSlider, &QSlider::valueChanged, this, &MaskSettingsWindow::onSizeToleranceSliderChanged);
    connect(ui->rectangleButton, &QPushButton::clicked, this, &MaskSettingsWindow::onRectangleButtonClicked);

    // Video slider
    connect(ui->videoSlider, &QSlider::valueChanged, this, &MaskSettingsWindow::onVideoSliderChanged);

    // Background settings
    connect(ui->noBackgroundRadioButton, &QRadioButton::toggled, this, &MaskSettingsWindow::onNoBackgroundRadioButtonToggled);
    connect(ui->imageBackgroundRadioButton, &QRadioButton::toggled, this, &MaskSettingsWindow::onImageBackgroundRadioButtonToggled);
    connect(ui->frameBackgroundRadioButton, &QRadioButton::toggled, this, &MaskSettingsWindow::onFrameBackgroundRadioButtonToggled);
    connect(ui->backgroundImageEdit, &QLineEdit::textChanged, this, &MaskSettingsWindow::onBackgroundImageEditChanged);
    connect(ui->backgroundFrameEdit, &QLineEdit::textChanged, this, &MaskSettingsWindow::onBackgroundFrameEditChanged);
    connect(ui->backgroundBrowseButton, &QPushButton::clicked, this, &MaskSettingsWindow::onBackgroundBrowseButtonClicked);

    // End settings
    connect(ui->okButton, &QPushButton::clicked, this, &MaskSettingsWindow::onOkButtonClicked);
    connect(ui->resetSettingsButton, &QPushButton::clicked, this, &MaskSettingsWindow::onResetSettingsButtonClicked);

}


MaskSettingsWindow::~MaskSettingsWindow(){
    delete ui;
}


// ---------------------------------------------------------
// HSV settings
// ---------------------------------------------------------

void MaskSettingsWindow::onPipetteButtonClicked(){
    std::cout << "Pipette button clicked" << std::endl;
}

void MaskSettingsWindow::onHsvResetButtonClicked(){
    std::cout << "HSV reset button clicked" << std::endl;
}

void MaskSettingsWindow::onHueSliderChanged(int value){
    std::cout << "Hue slider changed" << std::endl;
}

void MaskSettingsWindow::onSaturationSliderChanged(int value){
    std::cout << "Saturation slider changed" << std::endl;
}

void MaskSettingsWindow::onValueSliderChanged(int value){
    std::cout << "Value slider changed" << std::endl;
}

void MaskSettingsWindow::onHueMinEditChanged(const QString &text){
    std::cout << "Hue min changed" << std::endl;
}

void MaskSettingsWindow::onHueMaxEditChanged(const QString &text){
    std::cout << "Hue max changed" << std::endl;
}

void MaskSettingsWindow::onSaturationMinEditChanged(const QString &text){
    std::cout << "Saturation min changed" << std::endl;
}

void MaskSettingsWindow::onSaturationMaxEditChanged(const QString &text){
    std::cout << "Saturation max changed" << std::endl;
}

void MaskSettingsWindow::onValueMinEditChanged(const QString &text){
    std::cout << "Value min changed" << std::endl;
}

void MaskSettingsWindow::onValueMaxEditChanged(const QString &text){
    std::cout << "Value max changed" << std::endl;
}


// ---------------------------------------------------------
// Filter settings
// ---------------------------------------------------------

void MaskSettingsWindow::onMedianFilterCheckboxChanged(int state){
    std::cout << "Median filter checkbox changed" << std::endl;
}

void MaskSettingsWindow::onMedianFilterSliderChanged(int value){
    std::cout << "Median filter slider changed" << std::endl;
}

void MaskSettingsWindow::onMedianFilterSizeEditChanged(const QString &text){
    std::cout << "Median filter size changed" << std::endl;
}


void MaskSettingsWindow::onGaussianFilterCheckboxChanged(int state){
    std::cout << "Gaussian filter checkbox changed" << std::endl;
}

void MaskSettingsWindow::onGaussianFilterSliderChanged(int value){
    std::cout << "Gaussian filter slider changed" << std::endl;
}

void MaskSettingsWindow::onGaussianFilterSizeEditChanged(const QString &text){
    std::cout << "Gaussian filter size changed" << std::endl;
}


void MaskSettingsWindow::onOpeningCheckboxChanged(int state){
    std::cout << "Opening checkbox changed" << std::endl;
}

void MaskSettingsWindow::onOpeningSliderChanged(int value){
    std::cout << "Opening slider changed" << std::endl;
}

void MaskSettingsWindow::onOpeningSizeEditChanged(const QString &text){
    std::cout << "Opening size changed" << std::endl;
}


void MaskSettingsWindow::onClosingCheckboxChanged(int state){
    std::cout << "Closing checkbox changed" << std::endl;
}

void MaskSettingsWindow::onClosingSliderChanged(int value){
    std::cout << "Closing slider changed" << std::endl;
}

void MaskSettingsWindow::onClosingSizeEditChanged(const QString &text){
    std::cout << "Closing size changed" << std::endl;
}


void MaskSettingsWindow::onSizeCheckboxChanged(int state){
    std::cout << "Size checkbox changed" << std::endl;
}

void MaskSettingsWindow::onSizeHeightEditChanged(const QString &text){
    std::cout << "Size height changed" << std::endl;
}

void MaskSettingsWindow::onSizeWidthEditChanged(const QString &text){
    std::cout << "Size width changed" << std::endl;
}

void MaskSettingsWindow::onSizeToleranceEditChanged(const QString &text){
    std::cout << "Size tolerance changed" << std::endl;
}

void MaskSettingsWindow::onSizeToleranceSliderChanged(int value){
    std::cout << "Size tolerance slider changed" << std::endl;
}

void MaskSettingsWindow::onRectangleButtonClicked(){
    std::cout << "Rectangle button clicked" << std::endl;
}


// ---------------------------------------------------------
// Video slider
// ---------------------------------------------------------

void MaskSettingsWindow::onVideoSliderChanged(int value){
    std::cout << "Video slider changed" << std::endl;
}


// ---------------------------------------------------------
// Background settings
// ---------------------------------------------------------

void MaskSettingsWindow::onNoBackgroundRadioButtonToggled(bool checked){
    std::cout << "No background option changed" << std::endl;
}

void MaskSettingsWindow::onImageBackgroundRadioButtonToggled(bool checked){
    std::cout << "Image background option changed" << std::endl;
}

void MaskSettingsWindow::onFrameBackgroundRadioButtonToggled(bool checked){
    std::cout << "Frame background option changed" << std::endl;
}

void MaskSettingsWindow::onBackgroundImageEditChanged(const QString &text){
    std::cout << "Background image changed" << std::endl;
}

void MaskSettingsWindow::onBackgroundFrameEditChanged(const QString &text){
    std::cout << "Background frame changed" << std::endl;
}

void MaskSettingsWindow::onBackgroundBrowseButtonClicked(){
    std::cout << "Background browse button clicked" << std::endl;
}


// ---------------------------------------------------------
// End settings
// ---------------------------------------------------------

void MaskSettingsWindow::onOkButtonClicked(){
    std::cout << "OK button clicked" << std::endl;
}

void MaskSettingsWindow::onResetSettingsButtonClicked(){
    std::cout << "Reset settings button clicked" << std::endl;
}
