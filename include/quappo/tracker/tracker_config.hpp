#pragma once

struct TrackerConfig {
    int assignment_method_ = 0; // 0 = Nearest Neighbor, 1 = Hungarian

    double calibration_reference_distance_ = 10.0;
    int calibration_reference_unit_index_ = 1; // 0=mm, 1=cm, 2=m, 3=km
    double calibration_pixel_distance_ = 0.0;
    double calibration_scale_ = 0.0; // mm per pixel
    bool calibration_valid_ = false;

    double assignment_distance_ = 50.0;
    int assignment_distance_unit_index_ = 0; // 0=px, 1=mm, 2=cm, 3=m
    double assignment_distance_px_ = 50.0;   // Berechnete Pixel-Distanz für den Tracker

    bool lost_object_recovery_enabled_ = true;
    int lost_object_timeout_frames_ = 30;
};
