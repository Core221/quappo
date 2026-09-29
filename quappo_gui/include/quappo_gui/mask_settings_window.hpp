#pragma once

#include <QDialog>

QT_BEGIN_NAMESPACE

namespace Ui {
    class MaskSettingsWindow;
}

QT_END_NAMESPACE

class MaskSettingsWindow : public QDialog{
    Q_OBJECT

    public:
        explicit MaskSettingsWindow(QWidget *parent = nullptr);
        ~MaskSettingsWindow();

    private:
        Ui::MaskSettingsWindow *ui;

    private slots:
        // HSV settings
        void onPipetteButtonClicked();
        void onHsvResetButtonClicked();

        void onHueSliderChanged(int value);
        void onSaturationSliderChanged(int value);
        void onValueSliderChanged(int value);

        void onHueMinEditChanged(const QString &text);
        void onHueMaxEditChanged(const QString &text);
        void onSaturationMinEditChanged(const QString &text);
        void onSaturationMaxEditChanged(const QString &text);
        void onValueMinEditChanged(const QString &text);
        void onValueMaxEditChanged(const QString &text);

        // Filter settings
        void onMedianFilterCheckboxChanged(int state);
        void onMedianFilterSliderChanged(int value);
        void onMedianFilterSizeEditChanged(const QString &text);

        void onGaussianFilterCheckboxChanged(int state);
        void onGaussianFilterSliderChanged(int value);
        void onGaussianFilterSizeEditChanged(const QString &text);

        void onOpeningCheckboxChanged(int state);
        void onOpeningSliderChanged(int value);
        void onOpeningSizeEditChanged(const QString &text);

        void onClosingCheckboxChanged(int state);
        void onClosingSliderChanged(int value);
        void onClosingSizeEditChanged(const QString &text);

        void onSizeCheckboxChanged(int state);
        void onSizeHeightEditChanged(const QString &text);
        void onSizeWidthEditChanged(const QString &text);
        void onSizeToleranceEditChanged(const QString &text);
        void onSizeToleranceSliderChanged(int value);

        void onRectangleButtonClicked();

        // Video slider
        void onVideoSliderChanged(int value);

        // Background settings
        void onNoBackgroundRadioButtonToggled(bool checked);
        void onImageBackgroundRadioButtonToggled(bool checked);
        void onFrameBackgroundRadioButtonToggled(bool checked);

        void onBackgroundImageEditChanged(const QString &text);
        void onBackgroundFrameEditChanged(const QString &text);
        void onBackgroundBrowseButtonClicked();

        // End settings
        void onOkButtonClicked();
        void onResetSettingsButtonClicked();

};
