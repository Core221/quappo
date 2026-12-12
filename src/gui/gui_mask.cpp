#include "quappo/gui/gui_mask.hpp"

#include <iostream>

GuiMask::GuiMask(QWidget *parent) : QDialog(parent), ui(new Ui::GuiMask) {
    ui->setupUi(this);
    init_hsv_sliders();
    connect_range_sliders();
    loadSettings();
}

GuiMask::~GuiMask() {
    delete ui;
}

void GuiMask::init_hsv_sliders() {
    // Range slider limits
    ui->hue_slider->setMinimum(0);
    ui->hue_slider->setMaximum(180);
    ui->saturation_slider->setMinimum(0);
    ui->saturation_slider->setMaximum(255);
    ui->value_slider->setMinimum(0);
    ui->value_slider->setMaximum(255);

    // Slider limits
    ui->median_filter_slider->setMinimum(1);
    ui->median_filter_slider->setMaximum(15);
    ui->gaussian_filter_slider->setMinimum(1);
    ui->gaussian_filter_slider->setMaximum(100);
    ui->opening_slider->setMinimum(1);
    ui->opening_slider->setMaximum(100);
    ui->closing_slider->setMinimum(1);
    ui->closing_slider->setMaximum(100);
    ui->size_tolerance_slider->setMinimum(0);
    ui->size_tolerance_slider->setMaximum(100);
}

void GuiMask::connect_range_sliders() {
    connect(ui->hue_slider, &RangeSlider::lowerValueChanged, this,
            &GuiMask::hue_min_slider_changed);
    connect(ui->hue_slider, &RangeSlider::upperValueChanged, this,
            &GuiMask::hue_max_slider_changed);

    connect(ui->saturation_slider, &RangeSlider::lowerValueChanged, this,
            &GuiMask::saturation_min_slider_changed);
    connect(ui->saturation_slider, &RangeSlider::upperValueChanged, this,
            &GuiMask::saturation_max_slider_changed);

    connect(ui->value_slider, &RangeSlider::lowerValueChanged, this,
            &GuiMask::value_min_slider_changed);
    connect(ui->value_slider, &RangeSlider::upperValueChanged, this,
            &GuiMask::value_max_slider_changed);
}

// HSV HANDLER
void GuiMask::show_mask_settings() {
    if (isVisible()) {
        raise();
        activateWindow();
        return;
    }

    show();
    raise();
    activateWindow();
}

void GuiMask::on_hue_min_edit_editingFinished() {
    int value = ui->hue_min_edit->text().toInt();
    if (value > ui->hue_slider->GetUpperValue()) {
        value = ui->hue_slider->GetUpperValue();
    }
    ui->hue_slider->setLowerValue(value);
}

void GuiMask::on_hue_max_edit_editingFinished() {
    int value = ui->hue_max_edit->text().toInt();
    if (value < ui->hue_slider->GetLowerValue()) {
        value = ui->hue_slider->GetLowerValue();
    }
    ui->hue_slider->setUpperValue(value);
}

void GuiMask::on_saturation_min_edit_editingFinished() {
    int value = ui->saturation_min_edit->text().toInt();
    if (value > ui->saturation_slider->GetUpperValue()) {
        value = ui->saturation_slider->GetUpperValue();
    }
    ui->saturation_slider->setLowerValue(value);
}

void GuiMask::on_saturation_max_edit_editingFinished() {
    int value = ui->saturation_max_edit->text().toInt();
    if (value < ui->saturation_slider->GetLowerValue()) {
        value = ui->saturation_slider->GetLowerValue();
    }
    ui->saturation_slider->setUpperValue(value);
}

void GuiMask::on_value_min_edit_editingFinished() {
    int value = ui->value_min_edit->text().toInt();
    if (value > ui->value_slider->GetUpperValue()) {
        value = ui->value_slider->GetUpperValue();
    }
    ui->value_slider->setLowerValue(value);
}

void GuiMask::on_value_max_edit_editingFinished() {
    int value = ui->value_max_edit->text().toInt();
    if (value < ui->value_slider->GetLowerValue()) {
        value = ui->value_slider->GetLowerValue();
    }
    ui->value_slider->setUpperValue(value);
}

void GuiMask::hue_min_slider_changed(int value) {
    ui->hue_min_edit->setText(QString::number(value));
    emit hue_min_changed(value);
}

void GuiMask::hue_max_slider_changed(int value) {
    ui->hue_max_edit->setText(QString::number(value));
    emit hue_max_changed(value);
}

void GuiMask::saturation_min_slider_changed(int value) {
    ui->saturation_min_edit->setText(QString::number(value));
    emit saturation_min_changed(value);
}

void GuiMask::saturation_max_slider_changed(int value) {
    ui->saturation_max_edit->setText(QString::number(value));
    emit saturation_max_changed(value);
}

void GuiMask::value_min_slider_changed(int value) {
    ui->value_min_edit->setText(QString::number(value));
    emit value_min_changed(value);
}

void GuiMask::value_max_slider_changed(int value) {
    ui->value_max_edit->setText(QString::number(value));
    emit value_max_changed(value);
}

// FILTER HANDLER

void GuiMask::on_median_filter_checkbox_stateChanged(int state) {
    emit median_filter_selected_changed(state != 0);
}

void GuiMask::on_median_filter_slider_valueChanged(int value) {
    ui->median_filter_size_edit->setText(QString::number(value));
    emit median_filter_value_changed(value);
}

void GuiMask::on_median_filter_size_edit_editingFinished() {
    int value = ui->median_filter_size_edit->text().toInt();
    if (value < ui->median_filter_slider->minimum()) {
        value = ui->median_filter_slider->minimum();
    }
    if (value > ui->median_filter_slider->maximum()) {
        value = ui->median_filter_slider->maximum();
    }
    ui->median_filter_slider->setValue(value);
}

void GuiMask::on_gaussian_filter_checkbox_stateChanged(int state) {
    emit gaussian_filter_selected_changed(state != 0);
}

void GuiMask::on_gaussian_filter_slider_valueChanged(int value) {
    ui->gaussian_filter_size_edit->setText(QString::number(value));
    emit gaussian_filter_value_changed(value);
}

void GuiMask::on_gaussian_filter_size_edit_editingFinished() {
    int value = ui->gaussian_filter_size_edit->text().toInt();
    if (value < ui->gaussian_filter_slider->minimum()) {
        value = ui->gaussian_filter_slider->minimum();
    }
    if (value > ui->gaussian_filter_slider->maximum()) {
        value = ui->gaussian_filter_slider->maximum();
    }
    ui->gaussian_filter_slider->setValue(value);
}

void GuiMask::on_opening_checkbox_stateChanged(int state) {
    emit opening_selected_changed(state != 0);
}

void GuiMask::on_opening_slider_valueChanged(int value) {
    ui->opening_size_edit->setText(QString::number(value));
    emit opening_value_changed(value);
}

void GuiMask::on_opening_size_edit_editingFinished() {
    int value = ui->opening_size_edit->text().toInt();
    if (value < ui->opening_slider->minimum()) {
        value = ui->opening_slider->minimum();
    }
    if (value > ui->opening_slider->maximum()) {
        value = ui->opening_slider->maximum();
    }
    ui->opening_slider->setValue(value);
}

void GuiMask::on_closing_checkbox_stateChanged(int state) {
    emit closing_selected_changed(state != 0);
}

void GuiMask::on_closing_slider_valueChanged(int value) {
    ui->closing_size_edit->setText(QString::number(value));
    emit closing_value_changed(value);
}

void GuiMask::on_closing_size_edit_editingFinished() {
    int value = ui->closing_size_edit->text().toInt();
    if (value < ui->closing_slider->minimum()) {
        value = ui->closing_slider->minimum();
    }
    if (value > ui->closing_slider->maximum()) {
        value = ui->closing_slider->maximum();
    }
    ui->closing_slider->setValue(value);
}

void GuiMask::on_size_checkbox_stateChanged(int state) {
    emit size_selected_changed(state != 0);
}

void GuiMask::on_size_height_edit_editingFinished() {
    int value = ui->size_height_edit->text().toInt();
    emit size_height_value_changed(value);
}

void GuiMask::on_size_width_edit_editingFinished() {
    int value = ui->size_width_edit->text().toInt();
    emit size_width_value_changed(value);
}

void GuiMask::on_size_tolerance_slider_valueChanged(int value) {
    ui->size_tolerance_edit->setText(QString::number(value));
    emit size_tolerance_value_changed(value);
}

void GuiMask::on_size_tolerance_edit_editingFinished() {
    int value = ui->size_tolerance_edit->text().toInt();
    if (value < ui->size_tolerance_slider->minimum()) {
        value = ui->size_tolerance_slider->minimum();
    }
    if (value > ui->size_tolerance_slider->maximum()) {
        value = ui->size_tolerance_slider->maximum();
    }
    ui->size_tolerance_edit->setText(QString::number(value));
    ui->size_tolerance_slider->setValue(value);
}

void GuiMask::on_video_slider_sliderReleased() {
    emit seek_frame(ui->video_slider->value());
}

void GuiMask::on_background_image_edit_editingFinished() {
    emit background_image_value_changed(ui->background_image_edit->text().toStdString());
}

void GuiMask::on_background_frame_edit_editingFinished() {
    emit background_frame_value_changed(ui->background_frame_edit->text().toInt());
}

void GuiMask::on_pipette_button_clicked() {
    emit pipette_button_clicked();
}

void GuiMask::on_hsv_reset_button_clicked() {
    ui->hue_min_edit->setText("0");
    ui->hue_max_edit->setText("180");
    ui->saturation_min_edit->setText("0");
    ui->saturation_max_edit->setText("255");
    ui->value_min_edit->setText("0");
    ui->value_max_edit->setText("255");

    on_hue_min_edit_editingFinished();
    on_hue_max_edit_editingFinished();
    on_saturation_min_edit_editingFinished();
    on_saturation_max_edit_editingFinished();
    on_value_min_edit_editingFinished();
    on_value_max_edit_editingFinished();
}

void GuiMask::on_rectangle_button_clicked() {
    emit rectangle_button_clicked();
}

void GuiMask::on_background_browse_button_clicked() {
    QString file_name = QFileDialog::getOpenFileName(
        this, "Choose background file", "", "Bilder (*.png *.jpg *.jpeg *.bmp);;Alle Dateien (*)");
    if (!file_name.isEmpty()) {
        ui->background_image_edit->setText(file_name);
    }
}

void GuiMask::on_no_background_radio_button_clicked() {
    ui->background_image_edit->setEnabled(false);
    ui->background_browse_button->setEnabled(false);
    ui->background_frame_edit->setEnabled(false);
    emit background_mode_changed(0);
}

void GuiMask::on_image_background_radio_button_clicked() {
    ui->background_image_edit->setEnabled(true);
    ui->background_browse_button->setEnabled(true);
    ui->background_frame_edit->setEnabled(false);
    emit background_mode_changed(1);
}

void GuiMask::on_frame_background_radio_button_clicked() {
    ui->background_image_edit->setEnabled(false);
    ui->background_browse_button->setEnabled(false);
    ui->background_frame_edit->setEnabled(true);
    emit background_mode_changed(2);
}

void GuiMask::on_ok_button_clicked() {
    saveSettings();
    close();
}

void GuiMask::on_reset_settings_button_clicked() {
    resetSettings();
}

void GuiMask::saveSettings() {
    QSettings settings("Quappo", "quappo");

    // HSV
    settings.setValue("hue/min", ui->hue_slider->GetLowerValue());
    settings.setValue("hue/max", ui->hue_slider->GetUpperValue());
    settings.setValue("saturation/min", ui->saturation_slider->GetLowerValue());
    settings.setValue("saturation/max", ui->saturation_slider->GetUpperValue());
    settings.setValue("value/min", ui->value_slider->GetLowerValue());
    settings.setValue("value/max", ui->value_slider->GetUpperValue());

    // Median Filter
    settings.setValue("median/enabled", ui->median_filter_checkbox->isChecked());
    settings.setValue("median/size", ui->median_filter_size_edit->text());
    settings.setValue("median/slider_value", ui->median_filter_slider->value());

    // Gaussian Filter
    settings.setValue("gaussian/enabled", ui->gaussian_filter_checkbox->isChecked());
    settings.setValue("gaussian/size", ui->gaussian_filter_size_edit->text());
    settings.setValue("gaussian/slider_value", ui->gaussian_filter_slider->value());

    // Opening
    settings.setValue("opening/enabled", ui->opening_checkbox->isChecked());
    settings.setValue("opening/size", ui->opening_size_edit->text());
    settings.setValue("opening/slider_value", ui->opening_slider->value());

    // Closing
    settings.setValue("closing/enabled", ui->closing_checkbox->isChecked());
    settings.setValue("closing/size", ui->closing_size_edit->text());
    settings.setValue("closing/slider_value", ui->closing_slider->value());

    // Size
    settings.setValue("size/enabled", ui->size_checkbox->isChecked());
    settings.setValue("size/height", ui->size_height_edit->text());
    settings.setValue("size/width", ui->size_width_edit->text());
    settings.setValue("size/tolerance", ui->size_tolerance_edit->text());
    settings.setValue("size/tolerance_slider_value", ui->size_tolerance_slider->value());

    // Background
    settings.setValue("background/none", ui->no_background_radio_button->isChecked());
    settings.setValue("background/image", ui->image_background_radio_button->isChecked());
    settings.setValue("background/frame", ui->frame_background_radio_button->isChecked());

    settings.setValue("background/image_path", ui->background_image_edit->text());
    settings.setValue("background/frame_number", ui->background_frame_edit->text());

    settings.sync();

    close();
}

void GuiMask::loadSettings() {
    QSettings settings("Quappo", "quappo");

    // HSV
    ui->hue_slider->setLowerValue(settings.value("hue/min", 0).toInt());
    ui->hue_slider->setUpperValue(settings.value("hue/max", 180).toInt());
    ui->saturation_slider->setLowerValue(settings.value("saturation/min", 0).toInt());
    ui->saturation_slider->setUpperValue(settings.value("saturation/max", 255).toInt());
    ui->value_slider->setLowerValue(settings.value("value/min", 0).toInt());
    ui->value_slider->setUpperValue(settings.value("value/max", 255).toInt());

    // Median Filter
    ui->median_filter_checkbox->setChecked(settings.value("median/enabled", false).toBool());
    ui->median_filter_size_edit->setText(settings.value("median/size", "0").toString());
    ui->median_filter_slider->setValue(settings.value("median/slider_value", 1).toInt());

    // Gaussian Filter
    ui->gaussian_filter_checkbox->setChecked(settings.value("gaussian/enabled", false).toBool());
    ui->gaussian_filter_size_edit->setText(settings.value("gaussian/size", "0").toString());
    ui->gaussian_filter_slider->setValue(settings.value("gaussian/slider_value", 1).toInt());

    // Opening
    ui->opening_checkbox->setChecked(settings.value("opening/enabled", false).toBool());
    ui->opening_size_edit->setText(settings.value("opening/size", "0").toString());
    ui->opening_slider->setValue(settings.value("opening/slider_value", 1).toInt());

    // Closing
    ui->closing_checkbox->setChecked(settings.value("closing/enabled", false).toBool());
    ui->closing_size_edit->setText(settings.value("closing/size", "0").toString());
    ui->closing_slider->setValue(settings.value("closing/slider_value", 1).toInt());

    // Size
    ui->size_checkbox->setChecked(settings.value("size/enabled", false).toBool());
    ui->size_height_edit->setText(settings.value("size/height", "0").toString());
    ui->size_width_edit->setText(settings.value("size/width", "0").toString());
    ui->size_tolerance_edit->setText(settings.value("size/tolerance", "100").toString());
    ui->size_tolerance_slider->setValue(settings.value("size/tolerance_slider_value", 100).toInt());

    // Background RadioButtons
    ui->no_background_radio_button->setChecked(settings.value("background/none", true).toBool());
    ui->image_background_radio_button->setChecked(
        settings.value("background/image", false).toBool());
    ui->frame_background_radio_button->setChecked(
        settings.value("background/frame", false).toBool());

    // Background Dateien
    ui->background_image_edit->setText(settings.value("background/image_path", "").toString());
    ui->background_frame_edit->setText(settings.value("background/frame_number", "").toString());

    if (ui->no_background_radio_button->isChecked()) {
        on_no_background_radio_button_clicked();
    } else if (ui->image_background_radio_button->isChecked()) {
        on_image_background_radio_button_clicked();
    } else {
        on_frame_background_radio_button_clicked();
    }

    emit_current_settings();
}

void GuiMask::resetSettings() {
    QSettings settings("Quappo", "quappo");

    ui->hue_min_edit->setText("0");
    ui->hue_max_edit->setText("180");
    ui->saturation_min_edit->setText("0");
    ui->saturation_max_edit->setText("255");
    ui->value_min_edit->setText("0");
    ui->value_max_edit->setText("255");

    ui->hue_slider->setLowerValue(0);
    ui->hue_slider->setUpperValue(180);
    ui->saturation_slider->setLowerValue(0);
    ui->saturation_slider->setUpperValue(255);
    ui->value_slider->setLowerValue(0);
    ui->value_slider->setUpperValue(255);

    ui->median_filter_checkbox->setChecked(false);
    ui->median_filter_size_edit->setText("1");
    ui->median_filter_slider->setValue(1);
    ui->gaussian_filter_checkbox->setChecked(false);
    ui->gaussian_filter_size_edit->setText("1");
    ui->gaussian_filter_slider->setValue(1);
    ui->opening_checkbox->setChecked(false);
    ui->opening_size_edit->setText("1");
    ui->opening_slider->setValue(1);
    ui->closing_checkbox->setChecked(false);
    ui->closing_size_edit->setText("1");
    ui->closing_slider->setValue(1);
    ui->size_checkbox->setChecked(false);
    ui->size_height_edit->setText("0");
    ui->size_width_edit->setText("0");
    ui->size_tolerance_edit->setText("100");
    ui->size_tolerance_slider->setValue(100);

    ui->no_background_radio_button->setChecked(true);
    ui->background_image_edit->setText("");
    ui->background_frame_edit->setText("");

    emit_current_settings();
}

void GuiMask::emit_current_settings() {
    emit hue_min_changed(ui->hue_min_edit->text().toInt());
    emit hue_max_changed(ui->hue_max_edit->text().toInt());
    emit saturation_min_changed(ui->saturation_min_edit->text().toInt());
    emit saturation_max_changed(ui->saturation_max_edit->text().toInt());
    emit value_min_changed(ui->value_min_edit->text().toInt());
    emit value_max_changed(ui->value_max_edit->text().toInt());

    emit median_filter_selected_changed(ui->median_filter_checkbox->isChecked());
    emit median_filter_value_changed(ui->median_filter_slider->value());

    emit gaussian_filter_selected_changed(ui->gaussian_filter_checkbox->isChecked());
    emit gaussian_filter_value_changed(ui->gaussian_filter_slider->value());

    emit opening_selected_changed(ui->opening_checkbox->isChecked());
    emit opening_value_changed(ui->opening_slider->value());

    emit closing_selected_changed(ui->closing_checkbox->isChecked());
    emit closing_value_changed(ui->closing_slider->value());

    emit size_selected_changed(ui->size_checkbox->isChecked());
    emit size_height_value_changed(ui->size_height_edit->text().toInt());
    emit size_width_value_changed(ui->size_width_edit->text().toInt());
    emit size_tolerance_value_changed(ui->size_tolerance_slider->value());

    emit background_image_value_changed(ui->background_image_edit->text().toStdString());
    emit background_frame_value_changed(ui->background_frame_edit->text().toInt());

    if (ui->no_background_radio_button->isChecked())
        emit background_mode_changed(0);
    else if (ui->image_background_radio_button->isChecked())
        emit background_mode_changed(1);
    else if (ui->frame_background_radio_button->isChecked())
        emit background_mode_changed(2);
}

void GuiMask::on_current_frame_changed(int value) {
    if (!ui->video_slider->isSliderDown()) {
        ui->video_slider->setValue(value);
    }
}

void GuiMask::on_total_frames_changed(int value) {
    ui->video_slider->setRange(0, value - 1);
}

void GuiMask::on_mask_settings_requested() {
    emit_current_settings();
}
