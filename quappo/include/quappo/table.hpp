#pragma once

#include <QAbstractTableModel>
#include <QString>
#include <QFileInfo>
#include <vector>

#include "quappo/dataset.hpp"
#include "quappo/coordinate.hpp"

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

public slots:
    void on_video_path_changed(const QString& text);
    void on_clear_csv_button_clicked();
    void on_load_csv_button_clicked();
    void on_save_csv_button_clicked();
    void on_skip_to_missing_frame_button_clicked();
    void on_current_frame_changed(int value);
    void on_video_display_label_right_clicked(const QPointF& point);
    void on_coordinates_requested(int current_frame, int tail_length);
    void on_coordinate_ready(const Coordinate& coordinate);
    void on_sample_id_changed(int index, const QString& id);

signals:
    void coordinates_ready(const QVector<Coordinate>& coordinates);
    void seek_frame(int value);

private:
    std::vector<Dataset> datasets_;
    Dataset* active_dataset_;
    bool auto_id_;


    bool dataset_exists(const QString& video_path) const;
    void create_dataset(const QString& video_path);
    void load_dataset(const QString& video_path);
    Dataset* get_dataset(const QString& video_path);
    std::vector<QString> get_sample_ids_from_video_path(const QString& video_path) const;
};
