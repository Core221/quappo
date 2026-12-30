#include "quappo/mask/mask.hpp"

Mask::Mask(const MaskConfig &config, QObject *parent) : QObject(parent), config_(config) {}

void Mask::init() {
    emit mask_settings_requested();
    emit mask_settings_changed(config_);
}

MaskConfig Mask::get_mask_config() const {
    return config_;
}

void Mask::on_mask_settings_changed(const MaskConfig &config) {
    config_ = config;
    emit mask_settings_changed(config_);
}
