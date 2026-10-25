/********************************************************************************
** Form generated from reading UI file 'gui_mask.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_GUI_MASK_H
#define UI_GUI_MASK_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QSlider>
#include <QtWidgets/QVBoxLayout>
#include "quappo/gui/range_slider.hpp"

QT_BEGIN_NAMESPACE

class Ui_GuiMask
{
public:
    QVBoxLayout *vertical_layout_3;
    QLabel *hsv_settings_label;
    QGridLayout *hsv_settings_layout;
    QVBoxLayout *hsv_button_layout;
    QPushButton *pipette_button;
    QPushButton *hsv_reset_button;
    RangeSlider *saturation_slider;
    QLabel *hue_label;
    RangeSlider *hue_slider;
    RangeSlider *value_slider;
    QLineEdit *saturation_min_edit;
    QLabel *saturation_label;
    QLabel *value_label;
    QLineEdit *value_min_edit;
    QLineEdit *hue_min_edit;
    QLineEdit *hue_max_edit;
    QLineEdit *saturation_max_edit;
    QLineEdit *value_max_edit;
    QLabel *filter_settings_label;
    QGridLayout *filter_settings_layout;
    QLineEdit *size_width_edit;
    QCheckBox *closing_checkbox;
    QSlider *opening_slider;
    QCheckBox *median_filter_checkbox;
    QSlider *median_filter_slider;
    QSlider *gaussian_filter_slider;
    QPushButton *rectangle_button;
    QLineEdit *size_height_edit;
    QCheckBox *gaussian_filter_checkbox;
    QCheckBox *opening_checkbox;
    QLabel *size_height_label;
    QSlider *closing_slider;
    QCheckBox *size_checkbox;
    QLabel *size_tolerance_label;
    QSlider *size_tolerance_slider;
    QLabel *size_width_label;
    QLineEdit *closing_size_edit;
    QLineEdit *opening_size_edit;
    QLineEdit *gaussian_filter_size_edit;
    QLineEdit *median_filter_size_edit;
    QLineEdit *size_tolerance_edit;
    QLabel *video_slider_label;
    QSlider *video_slider;
    QLabel *background_settings_label;
    QGridLayout *background_settings_layout;
    QPushButton *background_browse_button;
    QRadioButton *frame_background_radio_button;
    QRadioButton *image_background_radio_button;
    QLineEdit *background_frame_edit;
    QRadioButton *no_background_radio_button;
    QLineEdit *background_image_edit;
    QHBoxLayout *end_settings_layout;
    QPushButton *ok_button;
    QPushButton *reset_settings_button;

    void setupUi(QDialog *GuiMask)
    {
        if (GuiMask->objectName().isEmpty())
            GuiMask->setObjectName("GuiMask");
        GuiMask->resize(409, 568);
        vertical_layout_3 = new QVBoxLayout(GuiMask);
        vertical_layout_3->setObjectName("vertical_layout_3");
        hsv_settings_label = new QLabel(GuiMask);
        hsv_settings_label->setObjectName("hsv_settings_label");

        vertical_layout_3->addWidget(hsv_settings_label);

        hsv_settings_layout = new QGridLayout();
        hsv_settings_layout->setObjectName("hsv_settings_layout");
        hsv_button_layout = new QVBoxLayout();
        hsv_button_layout->setObjectName("hsv_button_layout");
        pipette_button = new QPushButton(GuiMask);
        pipette_button->setObjectName("pipette_button");

        hsv_button_layout->addWidget(pipette_button);

        hsv_reset_button = new QPushButton(GuiMask);
        hsv_reset_button->setObjectName("hsv_reset_button");

        hsv_button_layout->addWidget(hsv_reset_button);


        hsv_settings_layout->addLayout(hsv_button_layout, 0, 4, 3, 1);

        saturation_slider = new RangeSlider(GuiMask);
        saturation_slider->setObjectName("saturation_slider");
        saturation_slider->setOrientation(Qt::Horizontal);

        hsv_settings_layout->addWidget(saturation_slider, 1, 2, 1, 1);

        hue_label = new QLabel(GuiMask);
        hue_label->setObjectName("hue_label");

        hsv_settings_layout->addWidget(hue_label, 0, 0, 1, 1);

        hue_slider = new RangeSlider(GuiMask);
        hue_slider->setObjectName("hue_slider");
        hue_slider->setOrientation(Qt::Horizontal);

        hsv_settings_layout->addWidget(hue_slider, 0, 2, 1, 1);

        value_slider = new RangeSlider(GuiMask);
        value_slider->setObjectName("value_slider");
        value_slider->setOrientation(Qt::Horizontal);

        hsv_settings_layout->addWidget(value_slider, 2, 2, 1, 1);

        saturation_min_edit = new QLineEdit(GuiMask);
        saturation_min_edit->setObjectName("saturation_min_edit");

        hsv_settings_layout->addWidget(saturation_min_edit, 1, 1, 1, 1);

        saturation_label = new QLabel(GuiMask);
        saturation_label->setObjectName("saturation_label");

        hsv_settings_layout->addWidget(saturation_label, 1, 0, 1, 1);

        value_label = new QLabel(GuiMask);
        value_label->setObjectName("value_label");

        hsv_settings_layout->addWidget(value_label, 2, 0, 1, 1);

        value_min_edit = new QLineEdit(GuiMask);
        value_min_edit->setObjectName("value_min_edit");

        hsv_settings_layout->addWidget(value_min_edit, 2, 1, 1, 1);

        hue_min_edit = new QLineEdit(GuiMask);
        hue_min_edit->setObjectName("hue_min_edit");

        hsv_settings_layout->addWidget(hue_min_edit, 0, 1, 1, 1);

        hue_max_edit = new QLineEdit(GuiMask);
        hue_max_edit->setObjectName("hue_max_edit");

        hsv_settings_layout->addWidget(hue_max_edit, 0, 3, 1, 1);

        saturation_max_edit = new QLineEdit(GuiMask);
        saturation_max_edit->setObjectName("saturation_max_edit");

        hsv_settings_layout->addWidget(saturation_max_edit, 1, 3, 1, 1);

        value_max_edit = new QLineEdit(GuiMask);
        value_max_edit->setObjectName("value_max_edit");

        hsv_settings_layout->addWidget(value_max_edit, 2, 3, 1, 1);

        hsv_settings_layout->setColumnStretch(0, 1);
        hsv_settings_layout->setColumnStretch(1, 1);
        hsv_settings_layout->setColumnStretch(2, 5);
        hsv_settings_layout->setColumnStretch(3, 1);
        hsv_settings_layout->setColumnStretch(4, 1);

        vertical_layout_3->addLayout(hsv_settings_layout);

        filter_settings_label = new QLabel(GuiMask);
        filter_settings_label->setObjectName("filter_settings_label");

        vertical_layout_3->addWidget(filter_settings_label);

        filter_settings_layout = new QGridLayout();
        filter_settings_layout->setObjectName("filter_settings_layout");
        size_width_edit = new QLineEdit(GuiMask);
        size_width_edit->setObjectName("size_width_edit");

        filter_settings_layout->addWidget(size_width_edit, 4, 4, 1, 1);

        closing_checkbox = new QCheckBox(GuiMask);
        closing_checkbox->setObjectName("closing_checkbox");

        filter_settings_layout->addWidget(closing_checkbox, 3, 0, 1, 1);

        opening_slider = new QSlider(GuiMask);
        opening_slider->setObjectName("opening_slider");
        opening_slider->setOrientation(Qt::Horizontal);

        filter_settings_layout->addWidget(opening_slider, 2, 4, 1, 2);

        median_filter_checkbox = new QCheckBox(GuiMask);
        median_filter_checkbox->setObjectName("median_filter_checkbox");

        filter_settings_layout->addWidget(median_filter_checkbox, 0, 0, 1, 1);

        median_filter_slider = new QSlider(GuiMask);
        median_filter_slider->setObjectName("median_filter_slider");
        median_filter_slider->setOrientation(Qt::Horizontal);

        filter_settings_layout->addWidget(median_filter_slider, 0, 4, 1, 2);

        gaussian_filter_slider = new QSlider(GuiMask);
        gaussian_filter_slider->setObjectName("gaussian_filter_slider");
        gaussian_filter_slider->setOrientation(Qt::Horizontal);

        filter_settings_layout->addWidget(gaussian_filter_slider, 1, 4, 1, 2);

        rectangle_button = new QPushButton(GuiMask);
        rectangle_button->setObjectName("rectangle_button");

        filter_settings_layout->addWidget(rectangle_button, 4, 5, 1, 1);

        size_height_edit = new QLineEdit(GuiMask);
        size_height_edit->setObjectName("size_height_edit");

        filter_settings_layout->addWidget(size_height_edit, 4, 2, 1, 1);

        gaussian_filter_checkbox = new QCheckBox(GuiMask);
        gaussian_filter_checkbox->setObjectName("gaussian_filter_checkbox");

        filter_settings_layout->addWidget(gaussian_filter_checkbox, 1, 0, 1, 1);

        opening_checkbox = new QCheckBox(GuiMask);
        opening_checkbox->setObjectName("opening_checkbox");

        filter_settings_layout->addWidget(opening_checkbox, 2, 0, 1, 1);

        size_height_label = new QLabel(GuiMask);
        size_height_label->setObjectName("size_height_label");

        filter_settings_layout->addWidget(size_height_label, 4, 1, 1, 1);

        closing_slider = new QSlider(GuiMask);
        closing_slider->setObjectName("closing_slider");
        closing_slider->setOrientation(Qt::Horizontal);

        filter_settings_layout->addWidget(closing_slider, 3, 4, 1, 2);

        size_checkbox = new QCheckBox(GuiMask);
        size_checkbox->setObjectName("size_checkbox");

        filter_settings_layout->addWidget(size_checkbox, 4, 0, 1, 1);

        size_tolerance_label = new QLabel(GuiMask);
        size_tolerance_label->setObjectName("size_tolerance_label");

        filter_settings_layout->addWidget(size_tolerance_label, 5, 0, 1, 1);

        size_tolerance_slider = new QSlider(GuiMask);
        size_tolerance_slider->setObjectName("size_tolerance_slider");
        size_tolerance_slider->setOrientation(Qt::Horizontal);

        filter_settings_layout->addWidget(size_tolerance_slider, 5, 4, 1, 2);

        size_width_label = new QLabel(GuiMask);
        size_width_label->setObjectName("size_width_label");

        filter_settings_layout->addWidget(size_width_label, 4, 3, 1, 1);

        closing_size_edit = new QLineEdit(GuiMask);
        closing_size_edit->setObjectName("closing_size_edit");

        filter_settings_layout->addWidget(closing_size_edit, 3, 1, 1, 3);

        opening_size_edit = new QLineEdit(GuiMask);
        opening_size_edit->setObjectName("opening_size_edit");

        filter_settings_layout->addWidget(opening_size_edit, 2, 1, 1, 3);

        gaussian_filter_size_edit = new QLineEdit(GuiMask);
        gaussian_filter_size_edit->setObjectName("gaussian_filter_size_edit");

        filter_settings_layout->addWidget(gaussian_filter_size_edit, 1, 1, 1, 3);

        median_filter_size_edit = new QLineEdit(GuiMask);
        median_filter_size_edit->setObjectName("median_filter_size_edit");

        filter_settings_layout->addWidget(median_filter_size_edit, 0, 1, 1, 3);

        size_tolerance_edit = new QLineEdit(GuiMask);
        size_tolerance_edit->setObjectName("size_tolerance_edit");

        filter_settings_layout->addWidget(size_tolerance_edit, 5, 1, 1, 3);

        filter_settings_layout->setColumnStretch(0, 1);
        filter_settings_layout->setColumnStretch(1, 1);
        filter_settings_layout->setColumnStretch(2, 1);
        filter_settings_layout->setColumnStretch(3, 4);

        vertical_layout_3->addLayout(filter_settings_layout);

        video_slider_label = new QLabel(GuiMask);
        video_slider_label->setObjectName("video_slider_label");

        vertical_layout_3->addWidget(video_slider_label);

        video_slider = new QSlider(GuiMask);
        video_slider->setObjectName("video_slider");
        video_slider->setOrientation(Qt::Horizontal);

        vertical_layout_3->addWidget(video_slider);

        background_settings_label = new QLabel(GuiMask);
        background_settings_label->setObjectName("background_settings_label");

        vertical_layout_3->addWidget(background_settings_label);

        background_settings_layout = new QGridLayout();
        background_settings_layout->setObjectName("background_settings_layout");
        background_browse_button = new QPushButton(GuiMask);
        background_browse_button->setObjectName("background_browse_button");

        background_settings_layout->addWidget(background_browse_button, 1, 3, 1, 1);

        frame_background_radio_button = new QRadioButton(GuiMask);
        frame_background_radio_button->setObjectName("frame_background_radio_button");

        background_settings_layout->addWidget(frame_background_radio_button, 2, 0, 1, 1);

        image_background_radio_button = new QRadioButton(GuiMask);
        image_background_radio_button->setObjectName("image_background_radio_button");

        background_settings_layout->addWidget(image_background_radio_button, 1, 0, 1, 1);

        background_frame_edit = new QLineEdit(GuiMask);
        background_frame_edit->setObjectName("background_frame_edit");

        background_settings_layout->addWidget(background_frame_edit, 2, 1, 1, 1);

        no_background_radio_button = new QRadioButton(GuiMask);
        no_background_radio_button->setObjectName("no_background_radio_button");

        background_settings_layout->addWidget(no_background_radio_button, 0, 0, 1, 1);

        background_image_edit = new QLineEdit(GuiMask);
        background_image_edit->setObjectName("background_image_edit");

        background_settings_layout->addWidget(background_image_edit, 1, 1, 1, 2);

        background_settings_layout->setColumnStretch(0, 1);
        background_settings_layout->setColumnStretch(1, 4);
        background_settings_layout->setColumnStretch(2, 7);
        background_settings_layout->setColumnStretch(3, 1);

        vertical_layout_3->addLayout(background_settings_layout);

        end_settings_layout = new QHBoxLayout();
        end_settings_layout->setSpacing(50);
        end_settings_layout->setObjectName("end_settings_layout");
        end_settings_layout->setContentsMargins(130, -1, -1, -1);
        ok_button = new QPushButton(GuiMask);
        ok_button->setObjectName("ok_button");

        end_settings_layout->addWidget(ok_button);

        reset_settings_button = new QPushButton(GuiMask);
        reset_settings_button->setObjectName("reset_settings_button");

        end_settings_layout->addWidget(reset_settings_button);

        end_settings_layout->setStretch(0, 1);
        end_settings_layout->setStretch(1, 1);

        vertical_layout_3->addLayout(end_settings_layout);

        vertical_layout_3->setStretch(0, 1);
        vertical_layout_3->setStretch(1, 3);
        vertical_layout_3->setStretch(2, 1);
        vertical_layout_3->setStretch(3, 3);
        vertical_layout_3->setStretch(6, 1);
        vertical_layout_3->setStretch(7, 3);
        vertical_layout_3->setStretch(8, 1);

        retranslateUi(GuiMask);

        QMetaObject::connectSlotsByName(GuiMask);
    } // setupUi

    void retranslateUi(QDialog *GuiMask)
    {
        GuiMask->setWindowTitle(QCoreApplication::translate("GuiMask", "Binary Mask Settings", nullptr));
        hsv_settings_label->setText(QCoreApplication::translate("GuiMask", "HSV Settings", nullptr));
        pipette_button->setText(QCoreApplication::translate("GuiMask", "Pipette", nullptr));
        hsv_reset_button->setText(QCoreApplication::translate("GuiMask", "Reset", nullptr));
        hue_label->setText(QCoreApplication::translate("GuiMask", "Hue", nullptr));
        saturation_label->setText(QCoreApplication::translate("GuiMask", "Saturation", nullptr));
        value_label->setText(QCoreApplication::translate("GuiMask", "Value", nullptr));
        filter_settings_label->setText(QCoreApplication::translate("GuiMask", "Filter Settings", nullptr));
        closing_checkbox->setText(QCoreApplication::translate("GuiMask", "Closing", nullptr));
        median_filter_checkbox->setText(QCoreApplication::translate("GuiMask", "Medianfilter", nullptr));
        rectangle_button->setText(QCoreApplication::translate("GuiMask", "Rectangle", nullptr));
        gaussian_filter_checkbox->setText(QCoreApplication::translate("GuiMask", "Gau\303\237filter", nullptr));
        opening_checkbox->setText(QCoreApplication::translate("GuiMask", "Opening", nullptr));
        size_height_label->setText(QCoreApplication::translate("GuiMask", "H:", nullptr));
        size_checkbox->setText(QCoreApplication::translate("GuiMask", "Size", nullptr));
        size_tolerance_label->setText(QCoreApplication::translate("GuiMask", "Size Tolerance (%):", nullptr));
        size_width_label->setText(QCoreApplication::translate("GuiMask", "W:", nullptr));
        video_slider_label->setText(QCoreApplication::translate("GuiMask", "Video Slider", nullptr));
        background_settings_label->setText(QCoreApplication::translate("GuiMask", "Background", nullptr));
        background_browse_button->setText(QCoreApplication::translate("GuiMask", "Browse", nullptr));
        frame_background_radio_button->setText(QCoreApplication::translate("GuiMask", "From Frame", nullptr));
        image_background_radio_button->setText(QCoreApplication::translate("GuiMask", "From Image", nullptr));
        no_background_radio_button->setText(QCoreApplication::translate("GuiMask", "None", nullptr));
        ok_button->setText(QCoreApplication::translate("GuiMask", "OK", nullptr));
        reset_settings_button->setText(QCoreApplication::translate("GuiMask", "Reset Settings", nullptr));
    } // retranslateUi

};

namespace Ui {
    class GuiMask: public Ui_GuiMask {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_GUI_MASK_H
