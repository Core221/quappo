#pragma once

#include <opencv2/core.hpp>

#include <QObject>

#include "quappo/mask/mask_config.hpp"

class Mask : public QObject {
    Q_OBJECT

  public:
    explicit Mask(const MaskConfig &config, QObject *parent = nullptr);
    ~Mask() override = default;

    void init();
    MaskConfig get_mask_config() const;

  signals:
    void mask_to_video_player(const cv::Mat &image);
    void mask_settings_changed(const MaskConfig &config);
    void mask_settings_requested();

  public slots:
    void on_mask_settings_changed(const MaskConfig &config);

  private:
    MaskConfig config_;
};
