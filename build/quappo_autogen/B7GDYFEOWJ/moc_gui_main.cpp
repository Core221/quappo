/****************************************************************************
** Meta object code from reading C++ file 'gui_main.hpp'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../include/quappo/gui/gui_main.hpp"
#include <QtGui/qtextcursor.h>
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'gui_main.hpp' doesn't include <QObject>."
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
struct qt_meta_tag_ZN7GuiMainE_t {};
} // unnamed namespace

template <> constexpr inline auto GuiMain::qt_create_metaobjectdata<qt_meta_tag_ZN7GuiMainE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "GuiMain",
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
        "window_appearance_style_changed",
        "style",
        "sample_added_changed",
        "place_right",
        "sample_removed_changed",
        "on_video_folder_edit_editingFinished",
        "on_browse_button_clicked",
        "on_video_combo_box_currentIndexChanged",
        "on_all_videos_checkbox_stateChanged",
        "state",
        "on_reset_button_clicked",
        "on_skip_backward_button_clicked",
        "on_previous_frame_button_clicked",
        "on_play_pause_button_clicked",
        "on_next_frame_button_clicked",
        "on_skip_forward_button_clicked",
        "on_playback_speed_combo_box_currentIndexChanged",
        "on_position_slider_valueChanged",
        "on_position_slider_sliderReleased",
        "on_mask_settings_button_clicked",
        "on_clear_csv_button_clicked",
        "on_load_csv_button_clicked",
        "on_save_csv_button_clicked",
        "on_skip_to_missing_frame_button_clicked",
        "on_start_stop_tracker_button_clicked",
        "on_tracker_combo_box_currentIndexChanged",
        "on_tail_edit_editingFinished",
        "on_show_all_button_clicked",
        "on_table_view_clicked",
        "QModelIndex",
        "on_video_display_label_right_clicked",
        "index_id",
        "QPointF",
        "on_start_tracking_at_frame_edit_textChanged",
        "show_table_context_menu",
        "QPoint",
        "pos",
        "on_sample_id_changed",
        "on_midnight_purple_action_triggered",
        "on_graphite_orange_action_triggered",
        "on_crimson_obsidian_action_triggered",
        "on_obsidian_violet_action_triggered",
        "on_midnight_ocean_action_triggered",
        "on_emerald_noir_action_triggered",
        "on_graphite_pro_action_triggered",
        "on_rosewood_action_triggered",
        "on_arctic_silver_action_triggered",
        "on_amber_noir_action_triggered",
        "on_cyberpunk_neon_action_triggered",
        "on_sage_stone_action_triggered",
        "on_nordic_frost_action_triggered",
        "on_ruby_dark_action_triggered",
        "on_sapphire_action_triggered",
        "on_copper_luxe_action_triggered",
        "on_monochrome_action_triggered",
        "on_lavender_mist_action_triggered",
        "on_midnight_teal_action_triggered",
        "on_sunset_ember_action_triggered",
        "on_amethyst_night_action_triggered",
        "on_alpine_mint_action_triggered",
        "on_champagne_noir_action_triggered",
        "on_current_frame_changed",
        "on_current_time_changed",
        "on_total_time_changed",
        "on_total_frames_changed",
        "on_video_frame_ready",
        "QImage",
        "image",
        "on_mask_frame_ready",
        "on_tracker_progress_changed",
        "on_save_csv_status_changed",
        "on_skip_to_missing_frame",
        "frame",
        "on_tracker_state_changed",
        "on_tail_changed",
        "on_video_player_state_changed",
        "on_missing_data_count_changed",
        "std::size_t",
        "count"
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
        // Signal 'window_appearance_style_changed'
        QtMocHelpers::SignalData<void(const std::string &)>(38, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 39 },
        }}),
        // Signal 'sample_added_changed'
        QtMocHelpers::SignalData<void(int, bool)>(40, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 17 }, { QMetaType::Bool, 41 },
        }}),
        // Signal 'sample_removed_changed'
        QtMocHelpers::SignalData<void(int)>(42, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 17 },
        }}),
        // Slot 'on_video_folder_edit_editingFinished'
        QtMocHelpers::SlotData<void()>(43, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_browse_button_clicked'
        QtMocHelpers::SlotData<void()>(44, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_video_combo_box_currentIndexChanged'
        QtMocHelpers::SlotData<void(int)>(45, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 17 },
        }}),
        // Slot 'on_all_videos_checkbox_stateChanged'
        QtMocHelpers::SlotData<void(int)>(46, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 47 },
        }}),
        // Slot 'on_reset_button_clicked'
        QtMocHelpers::SlotData<void()>(48, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_skip_backward_button_clicked'
        QtMocHelpers::SlotData<void()>(49, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_previous_frame_button_clicked'
        QtMocHelpers::SlotData<void()>(50, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_play_pause_button_clicked'
        QtMocHelpers::SlotData<void()>(51, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_next_frame_button_clicked'
        QtMocHelpers::SlotData<void()>(52, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_skip_forward_button_clicked'
        QtMocHelpers::SlotData<void()>(53, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_playback_speed_combo_box_currentIndexChanged'
        QtMocHelpers::SlotData<void(int)>(54, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 17 },
        }}),
        // Slot 'on_position_slider_valueChanged'
        QtMocHelpers::SlotData<void(int)>(55, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 7 },
        }}),
        // Slot 'on_position_slider_sliderReleased'
        QtMocHelpers::SlotData<void()>(56, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_mask_settings_button_clicked'
        QtMocHelpers::SlotData<void()>(57, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_clear_csv_button_clicked'
        QtMocHelpers::SlotData<void()>(58, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_load_csv_button_clicked'
        QtMocHelpers::SlotData<void()>(59, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_save_csv_button_clicked'
        QtMocHelpers::SlotData<void()>(60, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_skip_to_missing_frame_button_clicked'
        QtMocHelpers::SlotData<void()>(61, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_start_stop_tracker_button_clicked'
        QtMocHelpers::SlotData<void()>(62, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_tracker_combo_box_currentIndexChanged'
        QtMocHelpers::SlotData<void(int)>(63, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 17 },
        }}),
        // Slot 'on_tail_edit_editingFinished'
        QtMocHelpers::SlotData<void()>(64, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_show_all_button_clicked'
        QtMocHelpers::SlotData<void()>(65, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_table_view_clicked'
        QtMocHelpers::SlotData<void(const QModelIndex &)>(66, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 67, 17 },
        }}),
        // Slot 'on_video_display_label_right_clicked'
        QtMocHelpers::SlotData<void(const int, const QPointF &)>(68, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 69 }, { 0x80000000 | 70, 24 },
        }}),
        // Slot 'on_start_tracking_at_frame_edit_textChanged'
        QtMocHelpers::SlotData<void(const QString &)>(71, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 4 },
        }}),
        // Slot 'show_table_context_menu'
        QtMocHelpers::SlotData<void(const QPoint &)>(72, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 73, 74 },
        }}),
        // Slot 'on_sample_id_changed'
        QtMocHelpers::SlotData<void(int, const QString &)>(75, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 17 }, { QMetaType::QString, 26 },
        }}),
        // Slot 'on_midnight_purple_action_triggered'
        QtMocHelpers::SlotData<void()>(76, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_graphite_orange_action_triggered'
        QtMocHelpers::SlotData<void()>(77, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_crimson_obsidian_action_triggered'
        QtMocHelpers::SlotData<void()>(78, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_obsidian_violet_action_triggered'
        QtMocHelpers::SlotData<void()>(79, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_midnight_ocean_action_triggered'
        QtMocHelpers::SlotData<void()>(80, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_emerald_noir_action_triggered'
        QtMocHelpers::SlotData<void()>(81, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_graphite_pro_action_triggered'
        QtMocHelpers::SlotData<void()>(82, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_rosewood_action_triggered'
        QtMocHelpers::SlotData<void()>(83, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_arctic_silver_action_triggered'
        QtMocHelpers::SlotData<void()>(84, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_amber_noir_action_triggered'
        QtMocHelpers::SlotData<void()>(85, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_cyberpunk_neon_action_triggered'
        QtMocHelpers::SlotData<void()>(86, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_sage_stone_action_triggered'
        QtMocHelpers::SlotData<void()>(87, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_nordic_frost_action_triggered'
        QtMocHelpers::SlotData<void()>(88, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_ruby_dark_action_triggered'
        QtMocHelpers::SlotData<void()>(89, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_sapphire_action_triggered'
        QtMocHelpers::SlotData<void()>(90, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_copper_luxe_action_triggered'
        QtMocHelpers::SlotData<void()>(91, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_monochrome_action_triggered'
        QtMocHelpers::SlotData<void()>(92, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_lavender_mist_action_triggered'
        QtMocHelpers::SlotData<void()>(93, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_midnight_teal_action_triggered'
        QtMocHelpers::SlotData<void()>(94, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_sunset_ember_action_triggered'
        QtMocHelpers::SlotData<void()>(95, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_amethyst_night_action_triggered'
        QtMocHelpers::SlotData<void()>(96, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_alpine_mint_action_triggered'
        QtMocHelpers::SlotData<void()>(97, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_champagne_noir_action_triggered'
        QtMocHelpers::SlotData<void()>(98, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_current_frame_changed'
        QtMocHelpers::SlotData<void(int)>(99, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 7 },
        }}),
        // Slot 'on_current_time_changed'
        QtMocHelpers::SlotData<void(double)>(100, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Double, 7 },
        }}),
        // Slot 'on_total_time_changed'
        QtMocHelpers::SlotData<void(double)>(101, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Double, 7 },
        }}),
        // Slot 'on_total_frames_changed'
        QtMocHelpers::SlotData<void(int)>(102, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 7 },
        }}),
        // Slot 'on_video_frame_ready'
        QtMocHelpers::SlotData<void(const QImage &)>(103, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 104, 105 },
        }}),
        // Slot 'on_mask_frame_ready'
        QtMocHelpers::SlotData<void(const QImage &)>(106, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 104, 105 },
        }}),
        // Slot 'on_tracker_progress_changed'
        QtMocHelpers::SlotData<void(int)>(107, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 7 },
        }}),
        // Slot 'on_save_csv_status_changed'
        QtMocHelpers::SlotData<void(bool)>(108, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 },
        }}),
        // Slot 'on_skip_to_missing_frame'
        QtMocHelpers::SlotData<void(const std::string &, int)>(109, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 21 }, { QMetaType::Int, 110 },
        }}),
        // Slot 'on_tracker_state_changed'
        QtMocHelpers::SlotData<void(bool)>(111, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 },
        }}),
        // Slot 'on_tail_changed'
        QtMocHelpers::SlotData<void(int)>(112, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 7 },
        }}),
        // Slot 'on_video_player_state_changed'
        QtMocHelpers::SlotData<void(bool)>(113, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 47 },
        }}),
        // Slot 'on_missing_data_count_changed'
        QtMocHelpers::SlotData<void(std::size_t)>(114, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 115, 116 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<GuiMain, qt_meta_tag_ZN7GuiMainE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject GuiMain::staticMetaObject = { {
    QMetaObject::SuperData::link<QMainWindow::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN7GuiMainE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN7GuiMainE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN7GuiMainE_t>.metaTypes,
    nullptr
} };

void GuiMain::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<GuiMain *>(_o);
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
        case 23: _t->window_appearance_style_changed((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1]))); break;
        case 24: _t->sample_added_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2]))); break;
        case 25: _t->sample_removed_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 26: _t->on_video_folder_edit_editingFinished(); break;
        case 27: _t->on_browse_button_clicked(); break;
        case 28: _t->on_video_combo_box_currentIndexChanged((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 29: _t->on_all_videos_checkbox_stateChanged((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 30: _t->on_reset_button_clicked(); break;
        case 31: _t->on_skip_backward_button_clicked(); break;
        case 32: _t->on_previous_frame_button_clicked(); break;
        case 33: _t->on_play_pause_button_clicked(); break;
        case 34: _t->on_next_frame_button_clicked(); break;
        case 35: _t->on_skip_forward_button_clicked(); break;
        case 36: _t->on_playback_speed_combo_box_currentIndexChanged((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 37: _t->on_position_slider_valueChanged((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 38: _t->on_position_slider_sliderReleased(); break;
        case 39: _t->on_mask_settings_button_clicked(); break;
        case 40: _t->on_clear_csv_button_clicked(); break;
        case 41: _t->on_load_csv_button_clicked(); break;
        case 42: _t->on_save_csv_button_clicked(); break;
        case 43: _t->on_skip_to_missing_frame_button_clicked(); break;
        case 44: _t->on_start_stop_tracker_button_clicked(); break;
        case 45: _t->on_tracker_combo_box_currentIndexChanged((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 46: _t->on_tail_edit_editingFinished(); break;
        case 47: _t->on_show_all_button_clicked(); break;
        case 48: _t->on_table_view_clicked((*reinterpret_cast<std::add_pointer_t<QModelIndex>>(_a[1]))); break;
        case 49: _t->on_video_display_label_right_clicked((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QPointF>>(_a[2]))); break;
        case 50: _t->on_start_tracking_at_frame_edit_textChanged((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 51: _t->show_table_context_menu((*reinterpret_cast<std::add_pointer_t<QPoint>>(_a[1]))); break;
        case 52: _t->on_sample_id_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 53: _t->on_midnight_purple_action_triggered(); break;
        case 54: _t->on_graphite_orange_action_triggered(); break;
        case 55: _t->on_crimson_obsidian_action_triggered(); break;
        case 56: _t->on_obsidian_violet_action_triggered(); break;
        case 57: _t->on_midnight_ocean_action_triggered(); break;
        case 58: _t->on_emerald_noir_action_triggered(); break;
        case 59: _t->on_graphite_pro_action_triggered(); break;
        case 60: _t->on_rosewood_action_triggered(); break;
        case 61: _t->on_arctic_silver_action_triggered(); break;
        case 62: _t->on_amber_noir_action_triggered(); break;
        case 63: _t->on_cyberpunk_neon_action_triggered(); break;
        case 64: _t->on_sage_stone_action_triggered(); break;
        case 65: _t->on_nordic_frost_action_triggered(); break;
        case 66: _t->on_ruby_dark_action_triggered(); break;
        case 67: _t->on_sapphire_action_triggered(); break;
        case 68: _t->on_copper_luxe_action_triggered(); break;
        case 69: _t->on_monochrome_action_triggered(); break;
        case 70: _t->on_lavender_mist_action_triggered(); break;
        case 71: _t->on_midnight_teal_action_triggered(); break;
        case 72: _t->on_sunset_ember_action_triggered(); break;
        case 73: _t->on_amethyst_night_action_triggered(); break;
        case 74: _t->on_alpine_mint_action_triggered(); break;
        case 75: _t->on_champagne_noir_action_triggered(); break;
        case 76: _t->on_current_frame_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 77: _t->on_current_time_changed((*reinterpret_cast<std::add_pointer_t<double>>(_a[1]))); break;
        case 78: _t->on_total_time_changed((*reinterpret_cast<std::add_pointer_t<double>>(_a[1]))); break;
        case 79: _t->on_total_frames_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 80: _t->on_video_frame_ready((*reinterpret_cast<std::add_pointer_t<QImage>>(_a[1]))); break;
        case 81: _t->on_mask_frame_ready((*reinterpret_cast<std::add_pointer_t<QImage>>(_a[1]))); break;
        case 82: _t->on_tracker_progress_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 83: _t->on_save_csv_status_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 84: _t->on_skip_to_missing_frame((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2]))); break;
        case 85: _t->on_tracker_state_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 86: _t->on_tail_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 87: _t->on_video_player_state_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 88: _t->on_missing_data_count_changed((*reinterpret_cast<std::add_pointer_t<std::size_t>>(_a[1]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (GuiMain::*)(const std::string & )>(_a, &GuiMain::video_folder_changed, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMain::*)(const std::string & )>(_a, &GuiMain::video_path_changed, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMain::*)(bool )>(_a, &GuiMain::all_videos_selected_changed, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMain::*)()>(_a, &GuiMain::reset_button_clicked, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMain::*)(int )>(_a, &GuiMain::skip_frames, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMain::*)(int )>(_a, &GuiMain::seek_frame, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMain::*)()>(_a, &GuiMain::play_pause_button_clicked, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMain::*)(double )>(_a, &GuiMain::playback_speed_changed, 7))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMain::*)()>(_a, &GuiMain::mask_settings_button_clicked, 8))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMain::*)()>(_a, &GuiMain::skip_to_missing_frame_button_clicked, 9))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMain::*)(const std::string & )>(_a, &GuiMain::start_stop_tracker_button_clicked, 10))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMain::*)(int )>(_a, &GuiMain::tracker_changed, 11))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMain::*)(int )>(_a, &GuiMain::tail_changed, 12))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMain::*)()>(_a, &GuiMain::show_all_button_clicked, 13))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMain::*)(const std::string & , const int , const cv::Point2f & )>(_a, &GuiMain::video_display_label_right_clicked, 14))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMain::*)(int , const std::string & )>(_a, &GuiMain::sample_id_changed, 15))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMain::*)()>(_a, &GuiMain::clear_csv_button_changed, 16))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMain::*)(const std::string & )>(_a, &GuiMain::load_csv_button_changed, 17))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMain::*)(const std::string & )>(_a, &GuiMain::save_csv_button_changed, 18))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMain::*)(const std::map<std::string,std::vector<int>> & )>(_a, &GuiMain::clear_table_cells_changed, 19))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMain::*)(const std::string & , int )>(_a, &GuiMain::start_tracking_at_frame_changed, 20))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMain::*)(const std::string & , int )>(_a, &GuiMain::start_tracking_from_clicked, 21))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMain::*)(const std::map<std::string,std::vector<int>> & )>(_a, &GuiMain::make_coordinates_manually, 22))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMain::*)(const std::string & )>(_a, &GuiMain::window_appearance_style_changed, 23))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMain::*)(int , bool )>(_a, &GuiMain::sample_added_changed, 24))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMain::*)(int )>(_a, &GuiMain::sample_removed_changed, 25))
            return;
    }
}

const QMetaObject *GuiMain::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *GuiMain::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN7GuiMainE_t>.strings))
        return static_cast<void*>(this);
    return QMainWindow::qt_metacast(_clname);
}

int GuiMain::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 89)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 89;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 89)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 89;
    }
    return _id;
}

// SIGNAL 0
void GuiMain::video_folder_changed(const std::string & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1);
}

// SIGNAL 1
void GuiMain::video_path_changed(const std::string & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1);
}

// SIGNAL 2
void GuiMain::all_videos_selected_changed(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 2, nullptr, _t1);
}

// SIGNAL 3
void GuiMain::reset_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void GuiMain::skip_frames(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 4, nullptr, _t1);
}

// SIGNAL 5
void GuiMain::seek_frame(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 5, nullptr, _t1);
}

// SIGNAL 6
void GuiMain::play_pause_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}

// SIGNAL 7
void GuiMain::playback_speed_changed(double _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 7, nullptr, _t1);
}

// SIGNAL 8
void GuiMain::mask_settings_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 8, nullptr);
}

// SIGNAL 9
void GuiMain::skip_to_missing_frame_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 9, nullptr);
}

// SIGNAL 10
void GuiMain::start_stop_tracker_button_clicked(const std::string & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 10, nullptr, _t1);
}

// SIGNAL 11
void GuiMain::tracker_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 11, nullptr, _t1);
}

// SIGNAL 12
void GuiMain::tail_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 12, nullptr, _t1);
}

// SIGNAL 13
void GuiMain::show_all_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 13, nullptr);
}

// SIGNAL 14
void GuiMain::video_display_label_right_clicked(const std::string & _t1, const int _t2, const cv::Point2f & _t3)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 14, nullptr, _t1, _t2, _t3);
}

// SIGNAL 15
void GuiMain::sample_id_changed(int _t1, const std::string & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 15, nullptr, _t1, _t2);
}

// SIGNAL 16
void GuiMain::clear_csv_button_changed()
{
    QMetaObject::activate(this, &staticMetaObject, 16, nullptr);
}

// SIGNAL 17
void GuiMain::load_csv_button_changed(const std::string & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 17, nullptr, _t1);
}

// SIGNAL 18
void GuiMain::save_csv_button_changed(const std::string & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 18, nullptr, _t1);
}

// SIGNAL 19
void GuiMain::clear_table_cells_changed(const std::map<std::string,std::vector<int>> & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 19, nullptr, _t1);
}

// SIGNAL 20
void GuiMain::start_tracking_at_frame_changed(const std::string & _t1, int _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 20, nullptr, _t1, _t2);
}

// SIGNAL 21
void GuiMain::start_tracking_from_clicked(const std::string & _t1, int _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 21, nullptr, _t1, _t2);
}

// SIGNAL 22
void GuiMain::make_coordinates_manually(const std::map<std::string,std::vector<int>> & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 22, nullptr, _t1);
}

// SIGNAL 23
void GuiMain::window_appearance_style_changed(const std::string & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 23, nullptr, _t1);
}

// SIGNAL 24
void GuiMain::sample_added_changed(int _t1, bool _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 24, nullptr, _t1, _t2);
}

// SIGNAL 25
void GuiMain::sample_removed_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 25, nullptr, _t1);
}
QT_WARNING_POP
