/****************************************************************************
** Meta object code from reading C++ file 'main.hpp'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../include/quappo/main.hpp"
#include <QtGui/qtextcursor.h>
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'main.hpp' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.12.0. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN4MainE_t {};
} // unnamed namespace

template <> constexpr inline auto Main::qt_create_metaobjectdata<qt_meta_tag_ZN4MainE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "Main",
        "seek_frame",
        "",
        "value",
        "video_folder_changed",
        "std::string",
        "text",
        "video_path_changed",
        "all_videos_selected_changed",
        "reset_button_clicked",
        "skip_frames",
        "play_pause_button_clicked",
        "playback_speed_changed",
        "skip_to_missing_frame_button_clicked",
        "start_stop_tracker_button_clicked",
        "tracker_changed",
        "index",
        "tail_changed",
        "show_all_button_clicked",
        "video_display_label_right_clicked",
        "sample_id",
        "current_frame",
        "cv::Point2f",
        "point",
        "start_tracking_at_frame_changed",
        "video_id",
        "starting_frame",
        "start_tracking_from_clicked",
        "id",
        "hue_min_changed",
        "hue_max_changed",
        "saturation_min_changed",
        "saturation_max_changed",
        "value_min_changed",
        "value_max_changed",
        "median_filter_selected_changed",
        "median_filter_value_changed",
        "gaussian_filter_selected_changed",
        "gaussian_filter_value_changed",
        "opening_selected_changed",
        "opening_value_changed",
        "closing_selected_changed",
        "closing_value_changed",
        "size_selected_changed",
        "size_height_value_changed",
        "size_width_value_changed",
        "size_tolerance_value_changed",
        "background_mode_changed",
        "mode",
        "background_image_value_changed",
        "background_frame_value_changed",
        "pipette_button_clicked",
        "rectangle_button_clicked",
        "coordinate_ready",
        "frame",
        "std::map<std::string,cv::Point2f>",
        "coordinates",
        "current_frame_changed",
        "current_time_changed",
        "fps_changed",
        "total_time_changed",
        "total_frames_changed",
        "video_frame_ready",
        "QImage",
        "image",
        "mask_frame_ready",
        "tracker_progress_changed",
        "clear_csv_button_changed",
        "load_csv_button_changed",
        "save_csv_button_changed",
        "save_csv_status_changed",
        "skip_to_missing_frame",
        "clear_table_cells_changed",
        "std::map<std::string,std::vector<int>>",
        "frames",
        "mask_settings_changed",
        "MaskConfig",
        "config",
        "mask_settings_requested",
        "sample_id_table_changed",
        "std::vector<std::string>",
        "tracker_state_changed",
        "tracker_request_datasets_changed",
        "tracker_request_dataset_changed",
        "table_datasets_to_tracker_changed",
        "std::vector<Dataset>",
        "datasets",
        "table_dataset_to_tracker_changed",
        "const Dataset*",
        "dataset",
        "dataset_cleared_changed",
        "make_coordinates_manually",
        "missing_data_count_changed",
        "std::size_t",
        "count"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'seek_frame'
        QtMocHelpers::SignalData<void(int)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'video_folder_changed'
        QtMocHelpers::SignalData<void(const std::string &)>(4, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 5, 6 },
        }}),
        // Signal 'video_path_changed'
        QtMocHelpers::SignalData<void(const std::string &)>(7, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 5, 6 },
        }}),
        // Signal 'all_videos_selected_changed'
        QtMocHelpers::SignalData<void(bool)>(8, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 3 },
        }}),
        // Signal 'reset_button_clicked'
        QtMocHelpers::SignalData<void()>(9, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'skip_frames'
        QtMocHelpers::SignalData<void(int)>(10, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'play_pause_button_clicked'
        QtMocHelpers::SignalData<void()>(11, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'playback_speed_changed'
        QtMocHelpers::SignalData<void(double)>(12, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Double, 3 },
        }}),
        // Signal 'skip_to_missing_frame_button_clicked'
        QtMocHelpers::SignalData<void()>(13, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'start_stop_tracker_button_clicked'
        QtMocHelpers::SignalData<void(const std::string &)>(14, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 5, 6 },
        }}),
        // Signal 'tracker_changed'
        QtMocHelpers::SignalData<void(int)>(15, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 16 },
        }}),
        // Signal 'tail_changed'
        QtMocHelpers::SignalData<void(int)>(17, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'show_all_button_clicked'
        QtMocHelpers::SignalData<void()>(18, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'video_display_label_right_clicked'
        QtMocHelpers::SignalData<void(const std::string &, const int, const cv::Point2f &)>(19, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 5, 20 }, { QMetaType::Int, 21 }, { 0x80000000 | 22, 23 },
        }}),
        // Signal 'start_tracking_at_frame_changed'
        QtMocHelpers::SignalData<void(std::string, int)>(24, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 5, 25 }, { QMetaType::Int, 26 },
        }}),
        // Signal 'start_tracking_from_clicked'
        QtMocHelpers::SignalData<void(const std::string &, int)>(27, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 5, 28 }, { QMetaType::Int, 16 },
        }}),
        // Signal 'hue_min_changed'
        QtMocHelpers::SignalData<void(int)>(29, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'hue_max_changed'
        QtMocHelpers::SignalData<void(int)>(30, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'saturation_min_changed'
        QtMocHelpers::SignalData<void(int)>(31, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'saturation_max_changed'
        QtMocHelpers::SignalData<void(int)>(32, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'value_min_changed'
        QtMocHelpers::SignalData<void(int)>(33, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'value_max_changed'
        QtMocHelpers::SignalData<void(int)>(34, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'median_filter_selected_changed'
        QtMocHelpers::SignalData<void(bool)>(35, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 3 },
        }}),
        // Signal 'median_filter_value_changed'
        QtMocHelpers::SignalData<void(int)>(36, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'gaussian_filter_selected_changed'
        QtMocHelpers::SignalData<void(bool)>(37, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 3 },
        }}),
        // Signal 'gaussian_filter_value_changed'
        QtMocHelpers::SignalData<void(int)>(38, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'opening_selected_changed'
        QtMocHelpers::SignalData<void(bool)>(39, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 3 },
        }}),
        // Signal 'opening_value_changed'
        QtMocHelpers::SignalData<void(int)>(40, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'closing_selected_changed'
        QtMocHelpers::SignalData<void(bool)>(41, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 3 },
        }}),
        // Signal 'closing_value_changed'
        QtMocHelpers::SignalData<void(int)>(42, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'size_selected_changed'
        QtMocHelpers::SignalData<void(bool)>(43, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 3 },
        }}),
        // Signal 'size_height_value_changed'
        QtMocHelpers::SignalData<void(int)>(44, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'size_width_value_changed'
        QtMocHelpers::SignalData<void(int)>(45, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'size_tolerance_value_changed'
        QtMocHelpers::SignalData<void(int)>(46, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'background_mode_changed'
        QtMocHelpers::SignalData<void(int)>(47, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 48 },
        }}),
        // Signal 'background_image_value_changed'
        QtMocHelpers::SignalData<void(const std::string &)>(49, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 5, 3 },
        }}),
        // Signal 'background_frame_value_changed'
        QtMocHelpers::SignalData<void(int)>(50, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'pipette_button_clicked'
        QtMocHelpers::SignalData<void()>(51, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'rectangle_button_clicked'
        QtMocHelpers::SignalData<void()>(52, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'coordinate_ready'
        QtMocHelpers::SignalData<void(const std::string &, int, const std::map<std::string,cv::Point2f> &)>(53, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 5, 25 }, { QMetaType::Int, 54 }, { 0x80000000 | 55, 56 },
        }}),
        // Signal 'current_frame_changed'
        QtMocHelpers::SignalData<void(int)>(57, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'current_time_changed'
        QtMocHelpers::SignalData<void(double)>(58, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Double, 3 },
        }}),
        // Signal 'fps_changed'
        QtMocHelpers::SignalData<void(double)>(59, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Double, 3 },
        }}),
        // Signal 'total_time_changed'
        QtMocHelpers::SignalData<void(double)>(60, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Double, 3 },
        }}),
        // Signal 'total_frames_changed'
        QtMocHelpers::SignalData<void(int)>(61, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'video_frame_ready'
        QtMocHelpers::SignalData<void(const QImage &)>(62, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 63, 64 },
        }}),
        // Signal 'mask_frame_ready'
        QtMocHelpers::SignalData<void(const QImage &)>(65, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 63, 64 },
        }}),
        // Signal 'tracker_progress_changed'
        QtMocHelpers::SignalData<void(int)>(66, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'clear_csv_button_changed'
        QtMocHelpers::SignalData<void()>(67, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'load_csv_button_changed'
        QtMocHelpers::SignalData<void(const std::string &)>(68, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 5, 6 },
        }}),
        // Signal 'save_csv_button_changed'
        QtMocHelpers::SignalData<void(const std::string &)>(69, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 5, 6 },
        }}),
        // Signal 'save_csv_status_changed'
        QtMocHelpers::SignalData<void(bool)>(70, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 3 },
        }}),
        // Signal 'skip_to_missing_frame'
        QtMocHelpers::SignalData<void(const std::string &, int)>(71, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 5, 20 }, { QMetaType::Int, 54 },
        }}),
        // Signal 'clear_table_cells_changed'
        QtMocHelpers::SignalData<void(const std::map<std::string,std::vector<int>> &)>(72, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 73, 74 },
        }}),
        // Signal 'mask_settings_changed'
        QtMocHelpers::SignalData<void(const MaskConfig &)>(75, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 76, 77 },
        }}),
        // Signal 'mask_settings_requested'
        QtMocHelpers::SignalData<void()>(78, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'sample_id_table_changed'
        QtMocHelpers::SignalData<void(const std::string &, const std::vector<std::string> &)>(79, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 5, 25 }, { 0x80000000 | 80, 20 },
        }}),
        // Signal 'tracker_state_changed'
        QtMocHelpers::SignalData<void(bool)>(81, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 3 },
        }}),
        // Signal 'tracker_request_datasets_changed'
        QtMocHelpers::SignalData<void()>(82, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'tracker_request_dataset_changed'
        QtMocHelpers::SignalData<void(const std::string &)>(83, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 5, 28 },
        }}),
        // Signal 'table_datasets_to_tracker_changed'
        QtMocHelpers::SignalData<void(const std::vector<Dataset> &)>(84, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 85, 86 },
        }}),
        // Signal 'table_dataset_to_tracker_changed'
        QtMocHelpers::SignalData<void(const std::string &, const Dataset *)>(87, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 5, 28 }, { 0x80000000 | 88, 89 },
        }}),
        // Signal 'dataset_cleared_changed'
        QtMocHelpers::SignalData<void(const std::string &)>(90, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 5, 28 },
        }}),
        // Signal 'make_coordinates_manually'
        QtMocHelpers::SignalData<void(const std::map<std::string,std::vector<int>> &)>(91, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 73, 74 },
        }}),
        // Signal 'missing_data_count_changed'
        QtMocHelpers::SignalData<void(std::size_t)>(92, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 93, 94 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<Main, qt_meta_tag_ZN4MainE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject Main::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN4MainE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN4MainE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN4MainE_t>.metaTypes,
    nullptr
} };

void Main::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<Main *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->seek_frame((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 1: _t->video_folder_changed((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1]))); break;
        case 2: _t->video_path_changed((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1]))); break;
        case 3: _t->all_videos_selected_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 4: _t->reset_button_clicked(); break;
        case 5: _t->skip_frames((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 6: _t->play_pause_button_clicked(); break;
        case 7: _t->playback_speed_changed((*reinterpret_cast<std::add_pointer_t<double>>(_a[1]))); break;
        case 8: _t->skip_to_missing_frame_button_clicked(); break;
        case 9: _t->start_stop_tracker_button_clicked((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1]))); break;
        case 10: _t->tracker_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 11: _t->tail_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 12: _t->show_all_button_clicked(); break;
        case 13: _t->video_display_label_right_clicked((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<cv::Point2f>>(_a[3]))); break;
        case 14: _t->start_tracking_at_frame_changed((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2]))); break;
        case 15: _t->start_tracking_from_clicked((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2]))); break;
        case 16: _t->hue_min_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 17: _t->hue_max_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 18: _t->saturation_min_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 19: _t->saturation_max_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 20: _t->value_min_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 21: _t->value_max_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 22: _t->median_filter_selected_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 23: _t->median_filter_value_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 24: _t->gaussian_filter_selected_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 25: _t->gaussian_filter_value_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 26: _t->opening_selected_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 27: _t->opening_value_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 28: _t->closing_selected_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 29: _t->closing_value_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 30: _t->size_selected_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 31: _t->size_height_value_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 32: _t->size_width_value_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 33: _t->size_tolerance_value_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 34: _t->background_mode_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 35: _t->background_image_value_changed((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1]))); break;
        case 36: _t->background_frame_value_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 37: _t->pipette_button_clicked(); break;
        case 38: _t->rectangle_button_clicked(); break;
        case 39: _t->coordinate_ready((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<std::map<std::string,cv::Point2f>>>(_a[3]))); break;
        case 40: _t->current_frame_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 41: _t->current_time_changed((*reinterpret_cast<std::add_pointer_t<double>>(_a[1]))); break;
        case 42: _t->fps_changed((*reinterpret_cast<std::add_pointer_t<double>>(_a[1]))); break;
        case 43: _t->total_time_changed((*reinterpret_cast<std::add_pointer_t<double>>(_a[1]))); break;
        case 44: _t->total_frames_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 45: _t->video_frame_ready((*reinterpret_cast<std::add_pointer_t<QImage>>(_a[1]))); break;
        case 46: _t->mask_frame_ready((*reinterpret_cast<std::add_pointer_t<QImage>>(_a[1]))); break;
        case 47: _t->tracker_progress_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 48: _t->clear_csv_button_changed(); break;
        case 49: _t->load_csv_button_changed((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1]))); break;
        case 50: _t->save_csv_button_changed((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1]))); break;
        case 51: _t->save_csv_status_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 52: _t->skip_to_missing_frame((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2]))); break;
        case 53: _t->clear_table_cells_changed((*reinterpret_cast<std::add_pointer_t<std::map<std::string,std::vector<int>>>>(_a[1]))); break;
        case 54: _t->mask_settings_changed((*reinterpret_cast<std::add_pointer_t<MaskConfig>>(_a[1]))); break;
        case 55: _t->mask_settings_requested(); break;
        case 56: _t->sample_id_table_changed((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<std::vector<std::string>>>(_a[2]))); break;
        case 57: _t->tracker_state_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 58: _t->tracker_request_datasets_changed(); break;
        case 59: _t->tracker_request_dataset_changed((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1]))); break;
        case 60: _t->table_datasets_to_tracker_changed((*reinterpret_cast<std::add_pointer_t<std::vector<Dataset>>>(_a[1]))); break;
        case 61: _t->table_dataset_to_tracker_changed((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<const Dataset*>>(_a[2]))); break;
        case 62: _t->dataset_cleared_changed((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1]))); break;
        case 63: _t->make_coordinates_manually((*reinterpret_cast<std::add_pointer_t<std::map<std::string,std::vector<int>>>>(_a[1]))); break;
        case 64: _t->missing_data_count_changed((*reinterpret_cast<std::add_pointer_t<std::size_t>>(_a[1]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (Main::*)(int )>(_a, &Main::seek_frame, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(const std::string & )>(_a, &Main::video_folder_changed, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(const std::string & )>(_a, &Main::video_path_changed, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(bool )>(_a, &Main::all_videos_selected_changed, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)()>(_a, &Main::reset_button_clicked, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(int )>(_a, &Main::skip_frames, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)()>(_a, &Main::play_pause_button_clicked, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(double )>(_a, &Main::playback_speed_changed, 7))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)()>(_a, &Main::skip_to_missing_frame_button_clicked, 8))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(const std::string & )>(_a, &Main::start_stop_tracker_button_clicked, 9))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(int )>(_a, &Main::tracker_changed, 10))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(int )>(_a, &Main::tail_changed, 11))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)()>(_a, &Main::show_all_button_clicked, 12))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(const std::string & , const int , const cv::Point2f & )>(_a, &Main::video_display_label_right_clicked, 13))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(std::string , int )>(_a, &Main::start_tracking_at_frame_changed, 14))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(const std::string & , int )>(_a, &Main::start_tracking_from_clicked, 15))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(int )>(_a, &Main::hue_min_changed, 16))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(int )>(_a, &Main::hue_max_changed, 17))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(int )>(_a, &Main::saturation_min_changed, 18))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(int )>(_a, &Main::saturation_max_changed, 19))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(int )>(_a, &Main::value_min_changed, 20))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(int )>(_a, &Main::value_max_changed, 21))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(bool )>(_a, &Main::median_filter_selected_changed, 22))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(int )>(_a, &Main::median_filter_value_changed, 23))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(bool )>(_a, &Main::gaussian_filter_selected_changed, 24))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(int )>(_a, &Main::gaussian_filter_value_changed, 25))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(bool )>(_a, &Main::opening_selected_changed, 26))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(int )>(_a, &Main::opening_value_changed, 27))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(bool )>(_a, &Main::closing_selected_changed, 28))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(int )>(_a, &Main::closing_value_changed, 29))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(bool )>(_a, &Main::size_selected_changed, 30))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(int )>(_a, &Main::size_height_value_changed, 31))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(int )>(_a, &Main::size_width_value_changed, 32))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(int )>(_a, &Main::size_tolerance_value_changed, 33))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(int )>(_a, &Main::background_mode_changed, 34))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(const std::string & )>(_a, &Main::background_image_value_changed, 35))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(int )>(_a, &Main::background_frame_value_changed, 36))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)()>(_a, &Main::pipette_button_clicked, 37))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)()>(_a, &Main::rectangle_button_clicked, 38))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(const std::string & , int , const std::map<std::string,cv::Point2f> & )>(_a, &Main::coordinate_ready, 39))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(int )>(_a, &Main::current_frame_changed, 40))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(double )>(_a, &Main::current_time_changed, 41))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(double )>(_a, &Main::fps_changed, 42))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(double )>(_a, &Main::total_time_changed, 43))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(int )>(_a, &Main::total_frames_changed, 44))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(const QImage & )>(_a, &Main::video_frame_ready, 45))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(const QImage & )>(_a, &Main::mask_frame_ready, 46))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(int )>(_a, &Main::tracker_progress_changed, 47))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)()>(_a, &Main::clear_csv_button_changed, 48))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(const std::string & )>(_a, &Main::load_csv_button_changed, 49))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(const std::string & )>(_a, &Main::save_csv_button_changed, 50))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(bool )>(_a, &Main::save_csv_status_changed, 51))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(const std::string & , int )>(_a, &Main::skip_to_missing_frame, 52))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(const std::map<std::string,std::vector<int>> & )>(_a, &Main::clear_table_cells_changed, 53))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(const MaskConfig & )>(_a, &Main::mask_settings_changed, 54))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)()>(_a, &Main::mask_settings_requested, 55))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(const std::string & , const std::vector<std::string> & )>(_a, &Main::sample_id_table_changed, 56))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(bool )>(_a, &Main::tracker_state_changed, 57))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)()>(_a, &Main::tracker_request_datasets_changed, 58))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(const std::string & )>(_a, &Main::tracker_request_dataset_changed, 59))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(const std::vector<Dataset> & )>(_a, &Main::table_datasets_to_tracker_changed, 60))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(const std::string & , const Dataset * )>(_a, &Main::table_dataset_to_tracker_changed, 61))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(const std::string & )>(_a, &Main::dataset_cleared_changed, 62))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(const std::map<std::string,std::vector<int>> & )>(_a, &Main::make_coordinates_manually, 63))
            return;
        if (QtMocHelpers::indexOfMethod<void (Main::*)(std::size_t )>(_a, &Main::missing_data_count_changed, 64))
            return;
    }
}

const QMetaObject *Main::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Main::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN4MainE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int Main::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 65)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 65;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 65)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 65;
    }
    return _id;
}

// SIGNAL 0
void Main::seek_frame(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1);
}

// SIGNAL 1
void Main::video_folder_changed(const std::string & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1);
}

// SIGNAL 2
void Main::video_path_changed(const std::string & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 2, nullptr, _t1);
}

// SIGNAL 3
void Main::all_videos_selected_changed(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 3, nullptr, _t1);
}

// SIGNAL 4
void Main::reset_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void Main::skip_frames(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 5, nullptr, _t1);
}

// SIGNAL 6
void Main::play_pause_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}

// SIGNAL 7
void Main::playback_speed_changed(double _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 7, nullptr, _t1);
}

// SIGNAL 8
void Main::skip_to_missing_frame_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 8, nullptr);
}

// SIGNAL 9
void Main::start_stop_tracker_button_clicked(const std::string & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 9, nullptr, _t1);
}

// SIGNAL 10
void Main::tracker_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 10, nullptr, _t1);
}

// SIGNAL 11
void Main::tail_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 11, nullptr, _t1);
}

// SIGNAL 12
void Main::show_all_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 12, nullptr);
}

// SIGNAL 13
void Main::video_display_label_right_clicked(const std::string & _t1, const int _t2, const cv::Point2f & _t3)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 13, nullptr, _t1, _t2, _t3);
}

// SIGNAL 14
void Main::start_tracking_at_frame_changed(std::string _t1, int _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 14, nullptr, _t1, _t2);
}

// SIGNAL 15
void Main::start_tracking_from_clicked(const std::string & _t1, int _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 15, nullptr, _t1, _t2);
}

// SIGNAL 16
void Main::hue_min_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 16, nullptr, _t1);
}

// SIGNAL 17
void Main::hue_max_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 17, nullptr, _t1);
}

// SIGNAL 18
void Main::saturation_min_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 18, nullptr, _t1);
}

// SIGNAL 19
void Main::saturation_max_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 19, nullptr, _t1);
}

// SIGNAL 20
void Main::value_min_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 20, nullptr, _t1);
}

// SIGNAL 21
void Main::value_max_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 21, nullptr, _t1);
}

// SIGNAL 22
void Main::median_filter_selected_changed(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 22, nullptr, _t1);
}

// SIGNAL 23
void Main::median_filter_value_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 23, nullptr, _t1);
}

// SIGNAL 24
void Main::gaussian_filter_selected_changed(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 24, nullptr, _t1);
}

// SIGNAL 25
void Main::gaussian_filter_value_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 25, nullptr, _t1);
}

// SIGNAL 26
void Main::opening_selected_changed(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 26, nullptr, _t1);
}

// SIGNAL 27
void Main::opening_value_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 27, nullptr, _t1);
}

// SIGNAL 28
void Main::closing_selected_changed(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 28, nullptr, _t1);
}

// SIGNAL 29
void Main::closing_value_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 29, nullptr, _t1);
}

// SIGNAL 30
void Main::size_selected_changed(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 30, nullptr, _t1);
}

// SIGNAL 31
void Main::size_height_value_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 31, nullptr, _t1);
}

// SIGNAL 32
void Main::size_width_value_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 32, nullptr, _t1);
}

// SIGNAL 33
void Main::size_tolerance_value_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 33, nullptr, _t1);
}

// SIGNAL 34
void Main::background_mode_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 34, nullptr, _t1);
}

// SIGNAL 35
void Main::background_image_value_changed(const std::string & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 35, nullptr, _t1);
}

// SIGNAL 36
void Main::background_frame_value_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 36, nullptr, _t1);
}

// SIGNAL 37
void Main::pipette_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 37, nullptr);
}

// SIGNAL 38
void Main::rectangle_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 38, nullptr);
}

// SIGNAL 39
void Main::coordinate_ready(const std::string & _t1, int _t2, const std::map<std::string,cv::Point2f> & _t3)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 39, nullptr, _t1, _t2, _t3);
}

// SIGNAL 40
void Main::current_frame_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 40, nullptr, _t1);
}

// SIGNAL 41
void Main::current_time_changed(double _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 41, nullptr, _t1);
}

// SIGNAL 42
void Main::fps_changed(double _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 42, nullptr, _t1);
}

// SIGNAL 43
void Main::total_time_changed(double _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 43, nullptr, _t1);
}

// SIGNAL 44
void Main::total_frames_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 44, nullptr, _t1);
}

// SIGNAL 45
void Main::video_frame_ready(const QImage & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 45, nullptr, _t1);
}

// SIGNAL 46
void Main::mask_frame_ready(const QImage & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 46, nullptr, _t1);
}

// SIGNAL 47
void Main::tracker_progress_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 47, nullptr, _t1);
}

// SIGNAL 48
void Main::clear_csv_button_changed()
{
    QMetaObject::activate(this, &staticMetaObject, 48, nullptr);
}

// SIGNAL 49
void Main::load_csv_button_changed(const std::string & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 49, nullptr, _t1);
}

// SIGNAL 50
void Main::save_csv_button_changed(const std::string & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 50, nullptr, _t1);
}

// SIGNAL 51
void Main::save_csv_status_changed(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 51, nullptr, _t1);
}

// SIGNAL 52
void Main::skip_to_missing_frame(const std::string & _t1, int _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 52, nullptr, _t1, _t2);
}

// SIGNAL 53
void Main::clear_table_cells_changed(const std::map<std::string,std::vector<int>> & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 53, nullptr, _t1);
}

// SIGNAL 54
void Main::mask_settings_changed(const MaskConfig & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 54, nullptr, _t1);
}

// SIGNAL 55
void Main::mask_settings_requested()
{
    QMetaObject::activate(this, &staticMetaObject, 55, nullptr);
}

// SIGNAL 56
void Main::sample_id_table_changed(const std::string & _t1, const std::vector<std::string> & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 56, nullptr, _t1, _t2);
}

// SIGNAL 57
void Main::tracker_state_changed(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 57, nullptr, _t1);
}

// SIGNAL 58
void Main::tracker_request_datasets_changed()
{
    QMetaObject::activate(this, &staticMetaObject, 58, nullptr);
}

// SIGNAL 59
void Main::tracker_request_dataset_changed(const std::string & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 59, nullptr, _t1);
}

// SIGNAL 60
void Main::table_datasets_to_tracker_changed(const std::vector<Dataset> & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 60, nullptr, _t1);
}

// SIGNAL 61
void Main::table_dataset_to_tracker_changed(const std::string & _t1, const Dataset * _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 61, nullptr, _t1, _t2);
}

// SIGNAL 62
void Main::dataset_cleared_changed(const std::string & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 62, nullptr, _t1);
}

// SIGNAL 63
void Main::make_coordinates_manually(const std::map<std::string,std::vector<int>> & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 63, nullptr, _t1);
}

// SIGNAL 64
void Main::missing_data_count_changed(std::size_t _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 64, nullptr, _t1);
}
QT_WARNING_POP
