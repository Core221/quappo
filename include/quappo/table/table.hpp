#pragma once

#include <algorithm>
#include <iostream>
#include <map>
#include <numeric>
#include <opencv2/opencv.hpp>
#include <string>
#include <vector>

#include <QAbstractTableModel>
#include <QDataStream>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QFont>
#include <QPointF>
#include <QSettings>
#include <QStandardPaths>


#include "quappo/table/dataset.hpp"
#include "quappo/table/dataset_io.hpp"

class Table : public QAbstractTableModel {
    Q_OBJECT

  public:
    explicit Table(QObject *parent = nullptr);

    // QAbstractTableModel
    int rowCount(const QModelIndex &parent = {}) const override;
    int columnCount(const QModelIndex &parent = {}) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;

    Dataset *get_dataset(std::size_t index);
    Dataset *get_dataset(const std::string &id);
    std::vector<Dataset> &get_datasets();
    const std::vector<Dataset> &get_datasets() const;

  public slots:
    void on_video_folder_changed(const std::string &text);
    void on_video_path_changed(const std::string &text);
    void on_skip_to_missing_frame_button_clicked(int current_frame);
    void on_video_display_label_right_clicked(const std::string &sample_id, const int current_frame,
                                              const cv::Point2f &point);
    void on_coordinates_requested(int current_frame, int tail_length);
    void on_coordinate_ready(const std::string &video_id, int frame,
                             const std::map<std::string, cv::Point2f> &coordinates);
    void on_sample_id_changed(int index, const std::string &id);
    void on_sample_added_changed(int index, bool place_right);
    void on_sample_removed_changed(int index);
    void on_clear_csv_button_changed();
    void on_load_csv_button_changed(const std::string &text);
    void on_save_csv_button_changed(const std::string &text);
    void on_total_frames_changed(const int value);
    void on_fps_changed(const double value);
    void on_clear_table_cells_changed(const std::map<std::string, std::vector<int>> &frames);
    void on_tracker_request_datasets_changed();
    void on_tracker_request_dataset_changed(const std::string &id);
    void on_make_coordinates_manually(const std::map<std::string, std::vector<int>> &frames);

  signals:
    void coordinates_ready(const std::map<std::string, std::vector<QPointF>> &coordinates);
    void seek_frame(int value);
    void save_csv_status_changed(bool value);
    void skip_to_missing_frame(const std::string &sample_id, int frame);
    void sample_id_table_changed(const std::string &video_id,
                                 const std::vector<std::string> &sample_id);
    void table_datasets_to_tracker_changed(const std::vector<Dataset> &datasets);
    void dataset_cleared_changed(const std::string &id);
    void missing_data_count_changed(std::size_t count);

  private:
    std::vector<Dataset> datasets_;
    Dataset *active_dataset_;
    DatasetIO *dataset_io_;
    bool auto_id_;

    bool create_dataset(const std::string &id);
    std::string get_next_default_sample_id() const;
};
