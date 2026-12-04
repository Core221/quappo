/****************************************************************************
** Meta object code from reading C++ file 'gui.hpp'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../include/quappo/gui/gui.hpp"
#include <QtGui/qtextcursor.h>
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'gui.hpp' doesn't include <QObject>."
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
struct qt_meta_tag_ZN3GuiE_t {};
} // unnamed namespace

template <> constexpr inline auto Gui::qt_create_metaobjectdata<qt_meta_tag_ZN3GuiE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "Gui",
        "video_folder_changed",
        "",
        "std::string",
        "text",
        "video_path_changed",
        "all_videos_selected_changed",
        "value",
        "reset_button_clicked",
        "skip_frames",
        "seek_frame",
        "play_pause_button_clicked",
        "playback_speed_changed",
        "mask_settings_button_clicked",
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
        "sample_id_changed",
        "id",
        "clear_csv_button_changed",
        "load_csv_button_changed",
        "save_csv_button_changed",
        "clear_table_cells_changed",
        "std::map<std::string,std::vector<int>>",
        "frames",
        "start_tracking_at_frame_changed",
        "video_id",
        "starting_frame",
        "start_tracking_from_clicked",
        "make_coordinates_manually",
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
        "current_frame_changed",
        "current_time_changed",
        "total_time_changed",
        "total_frames_changed",
        "video_frame_ready",
        "QImage",
        "image",
        "mask_frame_ready",
        "tracker_progress_changed",
        "save_csv_status_changed",
        "skip_to_missing_frame",
        "frame",
        "mask_settings_requested",
        "tracker_state_changed",
        "video_player_state_changed",
        "state",
        "sample_added_changed",
        "place_right",
        "sample_removed_changed",
        "missing_data_count_changed",
        "std::size_t",
        "count",
        "on_mask_settings_button_clicked",
        "on_window_appearance_style_changed",
        "style"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'video_folder_changed'
        QtMocHelpers::SignalData<void(const std::string &)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 },
        }}),
        // Signal 'video_path_changed'
        QtMocHelpers::SignalData<void(const std::string &)>(5, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 },
        }}),
        // Signal 'all_videos_selected_changed'
        QtMocHelpers::SignalData<void(bool)>(6, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 },
        }}),
        // Signal 'reset_button_clicked'
        QtMocHelpers::SignalData<void()>(8, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'skip_frames'
        QtMocHelpers::SignalData<void(int)>(9, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 7 },
        }}),
        // Signal 'seek_frame'
        QtMocHelpers::SignalData<void(int)>(10, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 7 },
        }}),
        // Signal 'play_pause_button_clicked'
        QtMocHelpers::SignalData<void()>(11, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'playback_speed_changed'
        QtMocHelpers::SignalData<void(double)>(12, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Double, 7 },
        }}),
        // Signal 'mask_settings_button_clicked'
        QtMocHelpers::SignalData<void()>(13, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'skip_to_missing_frame_button_clicked'
        QtMocHelpers::SignalData<void()>(14, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'start_stop_tracker_button_clicked'
        QtMocHelpers::SignalData<void(const std::string &)>(15, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 },
        }}),
        // Signal 'tracker_changed'
        QtMocHelpers::SignalData<void(int)>(16, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 17 },
        }}),
        // Signal 'tail_changed'
        QtMocHelpers::SignalData<void(int)>(18, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 7 },
        }}),
        // Signal 'show_all_button_clicked'
        QtMocHelpers::SignalData<void()>(19, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'video_display_label_right_clicked'
        QtMocHelpers::SignalData<void(const std::string &, const int, const cv::Point2f &)>(20, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 21 }, { QMetaType::Int, 22 }, { 0x80000000 | 23, 24 },
        }}),
        // Signal 'sample_id_changed'
        QtMocHelpers::SignalData<void(int, const std::string &)>(25, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 17 }, { 0x80000000 | 3, 26 },
        }}),
        // Signal 'clear_csv_button_changed'
        QtMocHelpers::SignalData<void()>(27, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'load_csv_button_changed'
        QtMocHelpers::SignalData<void(const std::string &)>(28, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 },
        }}),
        // Signal 'save_csv_button_changed'
        QtMocHelpers::SignalData<void(const std::string &)>(29, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 },
        }}),
        // Signal 'clear_table_cells_changed'
        QtMocHelpers::SignalData<void(const std::map<std::string,std::vector<int>> &)>(30, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 31, 32 },
        }}),
        // Signal 'start_tracking_at_frame_changed'
        QtMocHelpers::SignalData<void(const std::string &, int)>(33, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 34 }, { QMetaType::Int, 35 },
        }}),
        // Signal 'start_tracking_from_clicked'
        QtMocHelpers::SignalData<void(const std::string &, int)>(36, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 26 }, { QMetaType::Int, 17 },
        }}),
        // Signal 'make_coordinates_manually'
        QtMocHelpers::SignalData<void(const std::map<std::string,std::vector<int>> &)>(37, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 31, 32 },
        }}),
        // Signal 'hue_min_changed'
        QtMocHelpers::SignalData<void(int)>(38, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 7 },
        }}),
        // Signal 'hue_max_changed'
        QtMocHelpers::SignalData<void(int)>(39, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 7 },
        }}),
        // Signal 'saturation_min_changed'
        QtMocHelpers::SignalData<void(int)>(40, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 7 },
        }}),
        // Signal 'saturation_max_changed'
        QtMocHelpers::SignalData<void(int)>(41, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 7 },
        }}),
        // Signal 'value_min_changed'
        QtMocHelpers::SignalData<void(int)>(42, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 7 },
        }}),
        // Signal 'value_max_changed'
        QtMocHelpers::SignalData<void(int)>(43, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 7 },
        }}),
        // Signal 'median_filter_selected_changed'
        QtMocHelpers::SignalData<void(bool)>(44, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 },
        }}),
        // Signal 'median_filter_value_changed'
        QtMocHelpers::SignalData<void(int)>(45, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 7 },
        }}),
        // Signal 'gaussian_filter_selected_changed'
        QtMocHelpers::SignalData<void(bool)>(46, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 },
        }}),
        // Signal 'gaussian_filter_value_changed'
        QtMocHelpers::SignalData<void(int)>(47, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 7 },
        }}),
        // Signal 'opening_selected_changed'
        QtMocHelpers::SignalData<void(bool)>(48, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 },
        }}),
        // Signal 'opening_value_changed'
        QtMocHelpers::SignalData<void(int)>(49, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 7 },
        }}),
        // Signal 'closing_selected_changed'
        QtMocHelpers::SignalData<void(bool)>(50, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 },
        }}),
        // Signal 'closing_value_changed'
        QtMocHelpers::SignalData<void(int)>(51, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 7 },
        }}),
        // Signal 'size_selected_changed'
        QtMocHelpers::SignalData<void(bool)>(52, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 },
        }}),
        // Signal 'size_height_value_changed'
        QtMocHelpers::SignalData<void(int)>(53, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 7 },
        }}),
        // Signal 'size_width_value_changed'
        QtMocHelpers::SignalData<void(int)>(54, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 7 },
        }}),
        // Signal 'size_tolerance_value_changed'
        QtMocHelpers::SignalData<void(int)>(55, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 7 },
        }}),
        // Signal 'background_mode_changed'
        QtMocHelpers::SignalData<void(int)>(56, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 57 },
        }}),
        // Signal 'background_image_value_changed'
        QtMocHelpers::SignalData<void(const std::string &)>(58, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 7 },
        }}),
        // Signal 'background_frame_value_changed'
        QtMocHelpers::SignalData<void(int)>(59, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 7 },
        }}),
        // Signal 'pipette_button_clicked'
        QtMocHelpers::SignalData<void()>(60, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'rectangle_button_clicked'
        QtMocHelpers::SignalData<void()>(61, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'current_frame_changed'
        QtMocHelpers::SignalData<void(int)>(62, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 7 },
        }}),
        // Signal 'current_time_changed'
        QtMocHelpers::SignalData<void(double)>(63, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Double, 7 },
        }}),
        // Signal 'total_time_changed'
        QtMocHelpers::SignalData<void(double)>(64, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Double, 7 },
        }}),
        // Signal 'total_frames_changed'
        QtMocHelpers::SignalData<void(int)>(65, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 7 },
        }}),
        // Signal 'video_frame_ready'
        QtMocHelpers::SignalData<void(const QImage &)>(66, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 67, 68 },
        }}),
        // Signal 'mask_frame_ready'
        QtMocHelpers::SignalData<void(const QImage &)>(69, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 67, 68 },
        }}),
        // Signal 'tracker_progress_changed'
        QtMocHelpers::SignalData<void(int)>(70, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 7 },
        }}),
        // Signal 'save_csv_status_changed'
        QtMocHelpers::SignalData<void(bool)>(71, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 },
        }}),
        // Signal 'skip_to_missing_frame'
        QtMocHelpers::SignalData<void(const std::string &, int)>(72, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 21 }, { QMetaType::Int, 73 },
        }}),
        // Signal 'mask_settings_requested'
        QtMocHelpers::SignalData<void()>(74, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'tracker_state_changed'
        QtMocHelpers::SignalData<void(bool)>(75, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 },
        }}),
        // Signal 'video_player_state_changed'
        QtMocHelpers::SignalData<void(bool)>(76, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 77 },
        }}),
        // Signal 'sample_added_changed'
        QtMocHelpers::SignalData<void(int, bool)>(78, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 17 }, { QMetaType::Bool, 79 },
        }}),
        // Signal 'sample_removed_changed'
        QtMocHelpers::SignalData<void(int)>(80, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 17 },
        }}),
        // Signal 'missing_data_count_changed'
        QtMocHelpers::SignalData<void(std::size_t)>(81, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 82, 83 },
        }}),
        // Slot 'on_mask_settings_button_clicked'
        QtMocHelpers::SlotData<void()>(84, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_window_appearance_style_changed'
        QtMocHelpers::SlotData<void(const std::string &)>(85, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 86 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<Gui, qt_meta_tag_ZN3GuiE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject Gui::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN3GuiE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN3GuiE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN3GuiE_t>.metaTypes,
    nullptr
} };

void Gui::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<Gui *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->video_folder_changed((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1]))); break;
        case 1: _t->video_path_changed((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1]))); break;
        case 2: _t->all_videos_selected_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 3: _t->reset_button_clicked(); break;
        case 4: _t->skip_frames((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 5: _t->seek_frame((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 6: _t->play_pause_button_clicked(); break;
        case 7: _t->playback_speed_changed((*reinterpret_cast<std::add_pointer_t<double>>(_a[1]))); break;
        case 8: _t->mask_settings_button_clicked(); break;
        case 9: _t->skip_to_missing_frame_button_clicked(); break;
        case 10: _t->start_stop_tracker_button_clicked((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1]))); break;
        case 11: _t->tracker_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 12: _t->tail_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 13: _t->show_all_button_clicked(); break;
        case 14: _t->video_display_label_right_clicked((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<cv::Point2f>>(_a[3]))); break;
        case 15: _t->sample_id_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<std::string>>(_a[2]))); break;
        case 16: _t->clear_csv_button_changed(); break;
        case 17: _t->load_csv_button_changed((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1]))); break;
        case 18: _t->save_csv_button_changed((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1]))); break;
        case 19: _t->clear_table_cells_changed((*reinterpret_cast<std::add_pointer_t<std::map<std::string,std::vector<int>>>>(_a[1]))); break;
        case 20: _t->start_tracking_at_frame_changed((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2]))); break;
        case 21: _t->start_tracking_from_clicked((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2]))); break;
        case 22: _t->make_coordinates_manually((*reinterpret_cast<std::add_pointer_t<std::map<std::string,std::vector<int>>>>(_a[1]))); break;
        case 23: _t->hue_min_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 24: _t->hue_max_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 25: _t->saturation_min_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 26: _t->saturation_max_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 27: _t->value_min_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 28: _t->value_max_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 29: _t->median_filter_selected_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 30: _t->median_filter_value_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 31: _t->gaussian_filter_selected_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 32: _t->gaussian_filter_value_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 33: _t->opening_selected_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 34: _t->opening_value_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 35: _t->closing_selected_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 36: _t->closing_value_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 37: _t->size_selected_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 38: _t->size_height_value_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 39: _t->size_width_value_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 40: _t->size_tolerance_value_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 41: _t->background_mode_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 42: _t->background_image_value_changed((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1]))); break;
        case 43: _t->background_frame_value_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 44: _t->pipette_button_clicked(); break;
        case 45: _t->rectangle_button_clicked(); break;
        case 46: _t->current_frame_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 47: _t->current_time_changed((*reinterpret_cast<std::add_pointer_t<double>>(_a[1]))); break;
        case 48: _t->total_time_changed((*reinterpret_cast<std::add_pointer_t<double>>(_a[1]))); break;
        case 49: _t->total_frames_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 50: _t->video_frame_ready((*reinterpret_cast<std::add_pointer_t<QImage>>(_a[1]))); break;
        case 51: _t->mask_frame_ready((*reinterpret_cast<std::add_pointer_t<QImage>>(_a[1]))); break;
        case 52: _t->tracker_progress_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 53: _t->save_csv_status_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 54: _t->skip_to_missing_frame((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2]))); break;
        case 55: _t->mask_settings_requested(); break;
        case 56: _t->tracker_state_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 57: _t->video_player_state_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 58: _t->sample_added_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2]))); break;
        case 59: _t->sample_removed_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 60: _t->missing_data_count_changed((*reinterpret_cast<std::add_pointer_t<std::size_t>>(_a[1]))); break;
        case 61: _t->on_mask_settings_button_clicked(); break;
        case 62: _t->on_window_appearance_style_changed((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(const std::string & )>(_a, &Gui::video_folder_changed, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(const std::string & )>(_a, &Gui::video_path_changed, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(bool )>(_a, &Gui::all_videos_selected_changed, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)()>(_a, &Gui::reset_button_clicked, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(int )>(_a, &Gui::skip_frames, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(int )>(_a, &Gui::seek_frame, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)()>(_a, &Gui::play_pause_button_clicked, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(double )>(_a, &Gui::playback_speed_changed, 7))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)()>(_a, &Gui::mask_settings_button_clicked, 8))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)()>(_a, &Gui::skip_to_missing_frame_button_clicked, 9))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(const std::string & )>(_a, &Gui::start_stop_tracker_button_clicked, 10))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(int )>(_a, &Gui::tracker_changed, 11))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(int )>(_a, &Gui::tail_changed, 12))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)()>(_a, &Gui::show_all_button_clicked, 13))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(const std::string & , const int , const cv::Point2f & )>(_a, &Gui::video_display_label_right_clicked, 14))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(int , const std::string & )>(_a, &Gui::sample_id_changed, 15))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)()>(_a, &Gui::clear_csv_button_changed, 16))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(const std::string & )>(_a, &Gui::load_csv_button_changed, 17))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(const std::string & )>(_a, &Gui::save_csv_button_changed, 18))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(const std::map<std::string,std::vector<int>> & )>(_a, &Gui::clear_table_cells_changed, 19))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(const std::string & , int )>(_a, &Gui::start_tracking_at_frame_changed, 20))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(const std::string & , int )>(_a, &Gui::start_tracking_from_clicked, 21))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(const std::map<std::string,std::vector<int>> & )>(_a, &Gui::make_coordinates_manually, 22))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(int )>(_a, &Gui::hue_min_changed, 23))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(int )>(_a, &Gui::hue_max_changed, 24))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(int )>(_a, &Gui::saturation_min_changed, 25))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(int )>(_a, &Gui::saturation_max_changed, 26))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(int )>(_a, &Gui::value_min_changed, 27))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(int )>(_a, &Gui::value_max_changed, 28))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(bool )>(_a, &Gui::median_filter_selected_changed, 29))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(int )>(_a, &Gui::median_filter_value_changed, 30))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(bool )>(_a, &Gui::gaussian_filter_selected_changed, 31))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(int )>(_a, &Gui::gaussian_filter_value_changed, 32))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(bool )>(_a, &Gui::opening_selected_changed, 33))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(int )>(_a, &Gui::opening_value_changed, 34))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(bool )>(_a, &Gui::closing_selected_changed, 35))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(int )>(_a, &Gui::closing_value_changed, 36))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(bool )>(_a, &Gui::size_selected_changed, 37))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(int )>(_a, &Gui::size_height_value_changed, 38))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(int )>(_a, &Gui::size_width_value_changed, 39))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(int )>(_a, &Gui::size_tolerance_value_changed, 40))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(int )>(_a, &Gui::background_mode_changed, 41))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(const std::string & )>(_a, &Gui::background_image_value_changed, 42))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(int )>(_a, &Gui::background_frame_value_changed, 43))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)()>(_a, &Gui::pipette_button_clicked, 44))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)()>(_a, &Gui::rectangle_button_clicked, 45))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(int )>(_a, &Gui::current_frame_changed, 46))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(double )>(_a, &Gui::current_time_changed, 47))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(double )>(_a, &Gui::total_time_changed, 48))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(int )>(_a, &Gui::total_frames_changed, 49))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(const QImage & )>(_a, &Gui::video_frame_ready, 50))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(const QImage & )>(_a, &Gui::mask_frame_ready, 51))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(int )>(_a, &Gui::tracker_progress_changed, 52))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(bool )>(_a, &Gui::save_csv_status_changed, 53))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(const std::string & , int )>(_a, &Gui::skip_to_missing_frame, 54))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)()>(_a, &Gui::mask_settings_requested, 55))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(bool )>(_a, &Gui::tracker_state_changed, 56))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(bool )>(_a, &Gui::video_player_state_changed, 57))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(int , bool )>(_a, &Gui::sample_added_changed, 58))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(int )>(_a, &Gui::sample_removed_changed, 59))
            return;
        if (QtMocHelpers::indexOfMethod<void (Gui::*)(std::size_t )>(_a, &Gui::missing_data_count_changed, 60))
            return;
    }
}

const QMetaObject *Gui::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Gui::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN3GuiE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int Gui::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 63)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 63;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 63)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 63;
    }
    return _id;
}

// SIGNAL 0
void Gui::video_folder_changed(const std::string & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1);
}

// SIGNAL 1
void Gui::video_path_changed(const std::string & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1);
}

// SIGNAL 2
void Gui::all_videos_selected_changed(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 2, nullptr, _t1);
}

// SIGNAL 3
void Gui::reset_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void Gui::skip_frames(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 4, nullptr, _t1);
}

// SIGNAL 5
void Gui::seek_frame(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 5, nullptr, _t1);
}

// SIGNAL 6
void Gui::play_pause_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}

// SIGNAL 7
void Gui::playback_speed_changed(double _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 7, nullptr, _t1);
}

// SIGNAL 8
void Gui::mask_settings_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 8, nullptr);
}

// SIGNAL 9
void Gui::skip_to_missing_frame_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 9, nullptr);
}

// SIGNAL 10
void Gui::start_stop_tracker_button_clicked(const std::string & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 10, nullptr, _t1);
}

// SIGNAL 11
void Gui::tracker_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 11, nullptr, _t1);
}

// SIGNAL 12
void Gui::tail_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 12, nullptr, _t1);
}

// SIGNAL 13
void Gui::show_all_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 13, nullptr);
}

// SIGNAL 14
void Gui::video_display_label_right_clicked(const std::string & _t1, const int _t2, const cv::Point2f & _t3)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 14, nullptr, _t1, _t2, _t3);
}

// SIGNAL 15
void Gui::sample_id_changed(int _t1, const std::string & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 15, nullptr, _t1, _t2);
}

// SIGNAL 16
void Gui::clear_csv_button_changed()
{
    QMetaObject::activate(this, &staticMetaObject, 16, nullptr);
}

// SIGNAL 17
void Gui::load_csv_button_changed(const std::string & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 17, nullptr, _t1);
}

// SIGNAL 18
void Gui::save_csv_button_changed(const std::string & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 18, nullptr, _t1);
}

// SIGNAL 19
void Gui::clear_table_cells_changed(const std::map<std::string,std::vector<int>> & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 19, nullptr, _t1);
}

// SIGNAL 20
void Gui::start_tracking_at_frame_changed(const std::string & _t1, int _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 20, nullptr, _t1, _t2);
}

// SIGNAL 21
void Gui::start_tracking_from_clicked(const std::string & _t1, int _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 21, nullptr, _t1, _t2);
}

// SIGNAL 22
void Gui::make_coordinates_manually(const std::map<std::string,std::vector<int>> & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 22, nullptr, _t1);
}

// SIGNAL 23
void Gui::hue_min_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 23, nullptr, _t1);
}

// SIGNAL 24
void Gui::hue_max_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 24, nullptr, _t1);
}

// SIGNAL 25
void Gui::saturation_min_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 25, nullptr, _t1);
}

// SIGNAL 26
void Gui::saturation_max_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 26, nullptr, _t1);
}

// SIGNAL 27
void Gui::value_min_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 27, nullptr, _t1);
}

// SIGNAL 28
void Gui::value_max_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 28, nullptr, _t1);
}

// SIGNAL 29
void Gui::median_filter_selected_changed(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 29, nullptr, _t1);
}

// SIGNAL 30
void Gui::median_filter_value_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 30, nullptr, _t1);
}

// SIGNAL 31
void Gui::gaussian_filter_selected_changed(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 31, nullptr, _t1);
}

// SIGNAL 32
void Gui::gaussian_filter_value_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 32, nullptr, _t1);
}

// SIGNAL 33
void Gui::opening_selected_changed(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 33, nullptr, _t1);
}

// SIGNAL 34
void Gui::opening_value_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 34, nullptr, _t1);
}

// SIGNAL 35
void Gui::closing_selected_changed(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 35, nullptr, _t1);
}

// SIGNAL 36
void Gui::closing_value_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 36, nullptr, _t1);
}

// SIGNAL 37
void Gui::size_selected_changed(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 37, nullptr, _t1);
}

// SIGNAL 38
void Gui::size_height_value_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 38, nullptr, _t1);
}

// SIGNAL 39
void Gui::size_width_value_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 39, nullptr, _t1);
}

// SIGNAL 40
void Gui::size_tolerance_value_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 40, nullptr, _t1);
}

// SIGNAL 41
void Gui::background_mode_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 41, nullptr, _t1);
}

// SIGNAL 42
void Gui::background_image_value_changed(const std::string & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 42, nullptr, _t1);
}

// SIGNAL 43
void Gui::background_frame_value_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 43, nullptr, _t1);
}

// SIGNAL 44
void Gui::pipette_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 44, nullptr);
}

// SIGNAL 45
void Gui::rectangle_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 45, nullptr);
}

// SIGNAL 46
void Gui::current_frame_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 46, nullptr, _t1);
}

// SIGNAL 47
void Gui::current_time_changed(double _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 47, nullptr, _t1);
}

// SIGNAL 48
void Gui::total_time_changed(double _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 48, nullptr, _t1);
}

// SIGNAL 49
void Gui::total_frames_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 49, nullptr, _t1);
}

// SIGNAL 50
void Gui::video_frame_ready(const QImage & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 50, nullptr, _t1);
}

// SIGNAL 51
void Gui::mask_frame_ready(const QImage & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 51, nullptr, _t1);
}

// SIGNAL 52
void Gui::tracker_progress_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 52, nullptr, _t1);
}

// SIGNAL 53
void Gui::save_csv_status_changed(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 53, nullptr, _t1);
}

// SIGNAL 54
void Gui::skip_to_missing_frame(const std::string & _t1, int _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 54, nullptr, _t1, _t2);
}

// SIGNAL 55
void Gui::mask_settings_requested()
{
    QMetaObject::activate(this, &staticMetaObject, 55, nullptr);
}

// SIGNAL 56
void Gui::tracker_state_changed(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 56, nullptr, _t1);
}

// SIGNAL 57
void Gui::video_player_state_changed(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 57, nullptr, _t1);
}

// SIGNAL 58
void Gui::sample_added_changed(int _t1, bool _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 58, nullptr, _t1, _t2);
}

// SIGNAL 59
void Gui::sample_removed_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 59, nullptr, _t1);
}

// SIGNAL 60
void Gui::missing_data_count_changed(std::size_t _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 60, nullptr, _t1);
}
QT_WARNING_POP
