#pragma once

#include <QAbstractTableModel>
#include <QString>
#include <QFileInfo>
#include <QDir>
#include <vector>
#include <QPointF>
#include <algorithm>
#include <numeric>
#include <QFont>

#include "quappo/dataset.hpp"
#include "quappo/dataset_io.hpp"

class Table : public QAbstractTableModel
{
    Q_OBJECT

public:
    explicit Table(QObject* parent = nullptr);
    
    // QAbstractTableModel
    int rowCount(const QModelIndex& parent = {}) const override;
    int columnCount(const QModelIndex& parent = {}) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    Dataset* get_dataset(std::size_t index);
    Dataset* get_dataset(const QString& id);
    std::vector<Dataset>& get_datasets();
    const std::vector<Dataset>& get_datasets() const;

public slots:
    void on_video_folder_changed(const QString& text);
    void on_video_path_changed(const QString& text);
    void on_skip_to_missing_frame_button_clicked();
    void on_video_display_label_right_clicked(const QString& sample_id, const int current_frame, const QPointF& point);
    void on_coordinates_requested(int current_frame, int tail_length);
    void on_coordinate_ready(const QString& video_id, int frame, const QHash<QString, QPointF>& coordinates);
    void on_sample_id_changed(int index, const QString& id);
    void on_clear_csv_button_changed();
    void on_load_csv_button_changed(const QString& text);
    void on_save_csv_button_changed(const QString& text);
    void on_total_frames_changed(const int value);
    void on_fps_changed(const double value);
    void on_clear_table_cells_changed(const QHash<QString, QVector<int>>& frames);
    void on_tracker_requests_datasets_changed(bool all_videos_selected);
    void on_make_coordinates_manually(const QHash<QString, QVector<int>>& frames);

signals:
    void coordinates_ready(const QVector<QPointF>& coordinates);
    void seek_frame(int value);
    void save_csv_status_changed(bool value);
    void skip_to_missing_frame(const QString& sample_id, int frame);
    void sample_id_table_changed(const QString& video_id, const std::vector<QString>& sample_id);
    void table_datasets_to_tracker_changed(const std::vector<Dataset>& datasets);
    void dataset_cleared_changed(const QString& id);

private:
    std::vector<Dataset> datasets_;
    Dataset* active_dataset_;
    DatasetIO* dataset_io_;
    bool auto_id_;

    bool create_dataset(const QString& id);
};
