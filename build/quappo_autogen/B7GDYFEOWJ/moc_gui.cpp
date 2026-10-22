/****************************************************************************
** Meta object code from reading C++ file 'gui.hpp'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.4.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../include/quappo/gui/gui.hpp"
#include <QtCore/qmetatype.h>
#include <QtCore/QList>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'gui.hpp' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.4.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
namespace {
struct qt_meta_stringdata_Gui_t {
    uint offsetsAndSizes[148];
    char stringdata0[4];
    char stringdata1[11];
    char stringdata2[1];
    char stringdata3[6];
    char stringdata4[21];
    char stringdata5[5];
    char stringdata6[19];
    char stringdata7[28];
    char stringdata8[21];
    char stringdata9[12];
    char stringdata10[26];
    char stringdata11[23];
    char stringdata12[37];
    char stringdata13[34];
    char stringdata14[16];
    char stringdata15[6];
    char stringdata16[13];
    char stringdata17[24];
    char stringdata18[34];
    char stringdata19[10];
    char stringdata20[14];
    char stringdata21[6];
    char stringdata22[18];
    char stringdata23[3];
    char stringdata24[25];
    char stringdata25[24];
    char stringdata26[24];
    char stringdata27[32];
    char stringdata28[9];
    char stringdata29[15];
    char stringdata30[27];
    char stringdata31[6];
    char stringdata32[26];
    char stringdata33[26];
    char stringdata34[7];
    char stringdata35[16];
    char stringdata36[16];
    char stringdata37[23];
    char stringdata38[23];
    char stringdata39[18];
    char stringdata40[18];
    char stringdata41[31];
    char stringdata42[28];
    char stringdata43[33];
    char stringdata44[30];
    char stringdata45[25];
    char stringdata46[22];
    char stringdata47[25];
    char stringdata48[22];
    char stringdata49[22];
    char stringdata50[26];
    char stringdata51[25];
    char stringdata52[29];
    char stringdata53[24];
    char stringdata54[5];
    char stringdata55[31];
    char stringdata56[31];
    char stringdata57[23];
    char stringdata58[25];
    char stringdata59[22];
    char stringdata60[21];
    char stringdata61[19];
    char stringdata62[21];
    char stringdata63[18];
    char stringdata64[6];
    char stringdata65[17];
    char stringdata66[25];
    char stringdata67[24];
    char stringdata68[22];
    char stringdata69[6];
    char stringdata70[26];
    char stringdata71[24];
    char stringdata72[22];
    char stringdata73[32];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_Gui_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_Gui_t qt_meta_stringdata_Gui = {
    {
        QT_MOC_LITERAL(0, 3),  // "Gui"
        QT_MOC_LITERAL(4, 10),  // "seek_frame"
        QT_MOC_LITERAL(15, 0),  // ""
        QT_MOC_LITERAL(16, 5),  // "value"
        QT_MOC_LITERAL(22, 20),  // "video_folder_changed"
        QT_MOC_LITERAL(43, 4),  // "text"
        QT_MOC_LITERAL(48, 18),  // "video_path_changed"
        QT_MOC_LITERAL(67, 27),  // "all_videos_selected_changed"
        QT_MOC_LITERAL(95, 20),  // "reset_button_clicked"
        QT_MOC_LITERAL(116, 11),  // "skip_frames"
        QT_MOC_LITERAL(128, 25),  // "play_pause_button_clicked"
        QT_MOC_LITERAL(154, 22),  // "playback_speed_changed"
        QT_MOC_LITERAL(177, 36),  // "skip_to_missing_frame_button_..."
        QT_MOC_LITERAL(214, 33),  // "start_stop_tracker_button_cli..."
        QT_MOC_LITERAL(248, 15),  // "tracker_changed"
        QT_MOC_LITERAL(264, 5),  // "index"
        QT_MOC_LITERAL(270, 12),  // "tail_changed"
        QT_MOC_LITERAL(283, 23),  // "show_all_button_clicked"
        QT_MOC_LITERAL(307, 33),  // "video_display_label_right_cli..."
        QT_MOC_LITERAL(341, 9),  // "sample_id"
        QT_MOC_LITERAL(351, 13),  // "current_frame"
        QT_MOC_LITERAL(365, 5),  // "point"
        QT_MOC_LITERAL(371, 17),  // "sample_id_changed"
        QT_MOC_LITERAL(389, 2),  // "id"
        QT_MOC_LITERAL(392, 24),  // "clear_csv_button_changed"
        QT_MOC_LITERAL(417, 23),  // "load_csv_button_changed"
        QT_MOC_LITERAL(441, 23),  // "save_csv_button_changed"
        QT_MOC_LITERAL(465, 31),  // "start_tracking_at_frame_changed"
        QT_MOC_LITERAL(497, 8),  // "video_id"
        QT_MOC_LITERAL(506, 14),  // "starting_frame"
        QT_MOC_LITERAL(521, 26),  // "video_player_state_changed"
        QT_MOC_LITERAL(548, 5),  // "state"
        QT_MOC_LITERAL(554, 25),  // "make_coordinates_manually"
        QT_MOC_LITERAL(580, 25),  // "QHash<QString,QList<int>>"
        QT_MOC_LITERAL(606, 6),  // "frames"
        QT_MOC_LITERAL(613, 15),  // "hue_min_changed"
        QT_MOC_LITERAL(629, 15),  // "hue_max_changed"
        QT_MOC_LITERAL(645, 22),  // "saturation_min_changed"
        QT_MOC_LITERAL(668, 22),  // "saturation_max_changed"
        QT_MOC_LITERAL(691, 17),  // "value_min_changed"
        QT_MOC_LITERAL(709, 17),  // "value_max_changed"
        QT_MOC_LITERAL(727, 30),  // "median_filter_selected_changed"
        QT_MOC_LITERAL(758, 27),  // "median_filter_value_changed"
        QT_MOC_LITERAL(786, 32),  // "gaussian_filter_selected_changed"
        QT_MOC_LITERAL(819, 29),  // "gaussian_filter_value_changed"
        QT_MOC_LITERAL(849, 24),  // "opening_selected_changed"
        QT_MOC_LITERAL(874, 21),  // "opening_value_changed"
        QT_MOC_LITERAL(896, 24),  // "closing_selected_changed"
        QT_MOC_LITERAL(921, 21),  // "closing_value_changed"
        QT_MOC_LITERAL(943, 21),  // "size_selected_changed"
        QT_MOC_LITERAL(965, 25),  // "size_height_value_changed"
        QT_MOC_LITERAL(991, 24),  // "size_width_value_changed"
        QT_MOC_LITERAL(1016, 28),  // "size_tolerance_value_changed"
        QT_MOC_LITERAL(1045, 23),  // "background_mode_changed"
        QT_MOC_LITERAL(1069, 4),  // "mode"
        QT_MOC_LITERAL(1074, 30),  // "background_image_value_changed"
        QT_MOC_LITERAL(1105, 30),  // "background_frame_value_changed"
        QT_MOC_LITERAL(1136, 22),  // "pipette_button_clicked"
        QT_MOC_LITERAL(1159, 24),  // "rectangle_button_clicked"
        QT_MOC_LITERAL(1184, 21),  // "current_frame_changed"
        QT_MOC_LITERAL(1206, 20),  // "current_time_changed"
        QT_MOC_LITERAL(1227, 18),  // "total_time_changed"
        QT_MOC_LITERAL(1246, 20),  // "total_frames_changed"
        QT_MOC_LITERAL(1267, 17),  // "video_frame_ready"
        QT_MOC_LITERAL(1285, 5),  // "image"
        QT_MOC_LITERAL(1291, 16),  // "mask_frame_ready"
        QT_MOC_LITERAL(1308, 24),  // "tracker_progress_changed"
        QT_MOC_LITERAL(1333, 23),  // "save_csv_status_changed"
        QT_MOC_LITERAL(1357, 21),  // "skip_to_missing_frame"
        QT_MOC_LITERAL(1379, 5),  // "frame"
        QT_MOC_LITERAL(1385, 25),  // "clear_table_cells_changed"
        QT_MOC_LITERAL(1411, 23),  // "mask_settings_requested"
        QT_MOC_LITERAL(1435, 21),  // "tracker_state_changed"
        QT_MOC_LITERAL(1457, 31)   // "on_mask_settings_button_clicked"
    },
    "Gui",
    "seek_frame",
    "",
    "value",
    "video_folder_changed",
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
    "point",
    "sample_id_changed",
    "id",
    "clear_csv_button_changed",
    "load_csv_button_changed",
    "save_csv_button_changed",
    "start_tracking_at_frame_changed",
    "video_id",
    "starting_frame",
    "video_player_state_changed",
    "state",
    "make_coordinates_manually",
    "QHash<QString,QList<int>>",
    "frames",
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
    "image",
    "mask_frame_ready",
    "tracker_progress_changed",
    "save_csv_status_changed",
    "skip_to_missing_frame",
    "frame",
    "clear_table_cells_changed",
    "mask_settings_requested",
    "tracker_state_changed",
    "on_mask_settings_button_clicked"
};
#undef QT_MOC_LITERAL
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_Gui[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
      57,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
      56,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    1,  356,    2, 0x06,    1 /* Public */,
       4,    1,  359,    2, 0x06,    3 /* Public */,
       6,    1,  362,    2, 0x06,    5 /* Public */,
       7,    1,  365,    2, 0x06,    7 /* Public */,
       8,    0,  368,    2, 0x06,    9 /* Public */,
       9,    1,  369,    2, 0x06,   10 /* Public */,
      10,    0,  372,    2, 0x06,   12 /* Public */,
      11,    1,  373,    2, 0x06,   13 /* Public */,
      12,    0,  376,    2, 0x06,   15 /* Public */,
      13,    0,  377,    2, 0x06,   16 /* Public */,
      14,    1,  378,    2, 0x06,   17 /* Public */,
      16,    1,  381,    2, 0x06,   19 /* Public */,
      17,    0,  384,    2, 0x06,   21 /* Public */,
      18,    3,  385,    2, 0x06,   22 /* Public */,
      22,    2,  392,    2, 0x06,   26 /* Public */,
      24,    0,  397,    2, 0x06,   29 /* Public */,
      25,    1,  398,    2, 0x06,   30 /* Public */,
      26,    1,  401,    2, 0x06,   32 /* Public */,
      27,    2,  404,    2, 0x06,   34 /* Public */,
      30,    1,  409,    2, 0x06,   37 /* Public */,
      32,    1,  412,    2, 0x06,   39 /* Public */,
      35,    1,  415,    2, 0x06,   41 /* Public */,
      36,    1,  418,    2, 0x06,   43 /* Public */,
      37,    1,  421,    2, 0x06,   45 /* Public */,
      38,    1,  424,    2, 0x06,   47 /* Public */,
      39,    1,  427,    2, 0x06,   49 /* Public */,
      40,    1,  430,    2, 0x06,   51 /* Public */,
      41,    1,  433,    2, 0x06,   53 /* Public */,
      42,    1,  436,    2, 0x06,   55 /* Public */,
      43,    1,  439,    2, 0x06,   57 /* Public */,
      44,    1,  442,    2, 0x06,   59 /* Public */,
      45,    1,  445,    2, 0x06,   61 /* Public */,
      46,    1,  448,    2, 0x06,   63 /* Public */,
      47,    1,  451,    2, 0x06,   65 /* Public */,
      48,    1,  454,    2, 0x06,   67 /* Public */,
      49,    1,  457,    2, 0x06,   69 /* Public */,
      50,    1,  460,    2, 0x06,   71 /* Public */,
      51,    1,  463,    2, 0x06,   73 /* Public */,
      52,    1,  466,    2, 0x06,   75 /* Public */,
      53,    1,  469,    2, 0x06,   77 /* Public */,
      55,    1,  472,    2, 0x06,   79 /* Public */,
      56,    1,  475,    2, 0x06,   81 /* Public */,
      57,    0,  478,    2, 0x06,   83 /* Public */,
      58,    0,  479,    2, 0x06,   84 /* Public */,
      59,    1,  480,    2, 0x06,   85 /* Public */,
      60,    1,  483,    2, 0x06,   87 /* Public */,
      61,    1,  486,    2, 0x06,   89 /* Public */,
      62,    1,  489,    2, 0x06,   91 /* Public */,
      63,    1,  492,    2, 0x06,   93 /* Public */,
      65,    1,  495,    2, 0x06,   95 /* Public */,
      66,    1,  498,    2, 0x06,   97 /* Public */,
      67,    1,  501,    2, 0x06,   99 /* Public */,
      68,    2,  504,    2, 0x06,  101 /* Public */,
      70,    1,  509,    2, 0x06,  104 /* Public */,
      71,    0,  512,    2, 0x06,  106 /* Public */,
      72,    1,  513,    2, 0x06,  107 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
      73,    0,  516,    2, 0x08,  109 /* Private */,

 // signals: parameters
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::QString,    5,
    QMetaType::Void, QMetaType::QString,    5,
    QMetaType::Void, QMetaType::Bool,    3,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Double,    3,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   15,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString, QMetaType::Int, QMetaType::QPointF,   19,   20,   21,
    QMetaType::Void, QMetaType::Int, QMetaType::QString,   15,   23,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,    5,
    QMetaType::Void, QMetaType::QString,    5,
    QMetaType::Void, QMetaType::QString, QMetaType::Int,   28,   29,
    QMetaType::Void, QMetaType::Bool,   31,
    QMetaType::Void, 0x80000000 | 33,   34,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Bool,    3,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Bool,    3,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Bool,    3,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Bool,    3,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Bool,    3,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Int,   54,
    QMetaType::Void, QMetaType::QString,    3,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Double,    3,
    QMetaType::Void, QMetaType::Double,    3,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::QImage,   64,
    QMetaType::Void, QMetaType::QImage,   64,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Bool,    3,
    QMetaType::Void, QMetaType::QString, QMetaType::Int,   19,   69,
    QMetaType::Void, 0x80000000 | 33,   34,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Bool,    3,

 // slots: parameters
    QMetaType::Void,

       0        // eod
};

Q_CONSTINIT const QMetaObject Gui::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_Gui.offsetsAndSizes,
    qt_meta_data_Gui,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_Gui_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<Gui, std::true_type>,
        // method 'seek_frame'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'video_folder_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'video_path_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'all_videos_selected_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'reset_button_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'skip_frames'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'play_pause_button_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'playback_speed_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<double, std::false_type>,
        // method 'skip_to_missing_frame_button_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'start_stop_tracker_button_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'tracker_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'tail_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'show_all_button_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'video_display_label_right_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const int, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QPointF &, std::false_type>,
        // method 'sample_id_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'clear_csv_button_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'load_csv_button_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'save_csv_button_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'start_tracking_at_frame_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<QString, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'video_player_state_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'make_coordinates_manually'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QHash<QString,QVector<int>> &, std::false_type>,
        // method 'hue_min_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'hue_max_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'saturation_min_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'saturation_max_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'value_min_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'value_max_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'median_filter_selected_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'median_filter_value_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'gaussian_filter_selected_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'gaussian_filter_value_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'opening_selected_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'opening_value_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'closing_selected_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'closing_value_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'size_selected_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'size_height_value_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'size_width_value_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'size_tolerance_value_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'background_mode_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'background_image_value_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'background_frame_value_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'pipette_button_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'rectangle_button_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'current_frame_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'current_time_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<double, std::false_type>,
        // method 'total_time_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<double, std::false_type>,
        // method 'total_frames_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'video_frame_ready'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QImage &, std::false_type>,
        // method 'mask_frame_ready'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QImage &, std::false_type>,
        // method 'tracker_progress_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'save_csv_status_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'skip_to_missing_frame'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'clear_table_cells_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QHash<QString,QVector<int>> &, std::false_type>,
        // method 'mask_settings_requested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'tracker_state_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'on_mask_settings_button_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void Gui::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<Gui *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->seek_frame((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 1: _t->video_folder_changed((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 2: _t->video_path_changed((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 3: _t->all_videos_selected_changed((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 4: _t->reset_button_clicked(); break;
        case 5: _t->skip_frames((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 6: _t->play_pause_button_clicked(); break;
        case 7: _t->playback_speed_changed((*reinterpret_cast< std::add_pointer_t<double>>(_a[1]))); break;
        case 8: _t->skip_to_missing_frame_button_clicked(); break;
        case 9: _t->start_stop_tracker_button_clicked(); break;
        case 10: _t->tracker_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 11: _t->tail_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 12: _t->show_all_button_clicked(); break;
        case 13: _t->video_display_label_right_clicked((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<QPointF>>(_a[3]))); break;
        case 14: _t->sample_id_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2]))); break;
        case 15: _t->clear_csv_button_changed(); break;
        case 16: _t->load_csv_button_changed((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 17: _t->save_csv_button_changed((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 18: _t->start_tracking_at_frame_changed((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2]))); break;
        case 19: _t->video_player_state_changed((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 20: _t->make_coordinates_manually((*reinterpret_cast< std::add_pointer_t<QHash<QString,QList<int>>>>(_a[1]))); break;
        case 21: _t->hue_min_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 22: _t->hue_max_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 23: _t->saturation_min_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 24: _t->saturation_max_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 25: _t->value_min_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 26: _t->value_max_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 27: _t->median_filter_selected_changed((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 28: _t->median_filter_value_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 29: _t->gaussian_filter_selected_changed((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 30: _t->gaussian_filter_value_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 31: _t->opening_selected_changed((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 32: _t->opening_value_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 33: _t->closing_selected_changed((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 34: _t->closing_value_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 35: _t->size_selected_changed((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 36: _t->size_height_value_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 37: _t->size_width_value_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 38: _t->size_tolerance_value_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 39: _t->background_mode_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 40: _t->background_image_value_changed((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 41: _t->background_frame_value_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 42: _t->pipette_button_clicked(); break;
        case 43: _t->rectangle_button_clicked(); break;
        case 44: _t->current_frame_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 45: _t->current_time_changed((*reinterpret_cast< std::add_pointer_t<double>>(_a[1]))); break;
        case 46: _t->total_time_changed((*reinterpret_cast< std::add_pointer_t<double>>(_a[1]))); break;
        case 47: _t->total_frames_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 48: _t->video_frame_ready((*reinterpret_cast< std::add_pointer_t<QImage>>(_a[1]))); break;
        case 49: _t->mask_frame_ready((*reinterpret_cast< std::add_pointer_t<QImage>>(_a[1]))); break;
        case 50: _t->tracker_progress_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 51: _t->save_csv_status_changed((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 52: _t->skip_to_missing_frame((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2]))); break;
        case 53: _t->clear_table_cells_changed((*reinterpret_cast< std::add_pointer_t<QHash<QString,QList<int>>>>(_a[1]))); break;
        case 54: _t->mask_settings_requested(); break;
        case 55: _t->tracker_state_changed((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 56: _t->on_mask_settings_button_clicked(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (Gui::*)(int );
            if (_t _q_method = &Gui::seek_frame; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (Gui::*)(const QString & );
            if (_t _q_method = &Gui::video_folder_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (Gui::*)(const QString & );
            if (_t _q_method = &Gui::video_path_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (Gui::*)(bool );
            if (_t _q_method = &Gui::all_videos_selected_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (Gui::*)();
            if (_t _q_method = &Gui::reset_button_clicked; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (Gui::*)(int );
            if (_t _q_method = &Gui::skip_frames; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (Gui::*)();
            if (_t _q_method = &Gui::play_pause_button_clicked; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 6;
                return;
            }
        }
        {
            using _t = void (Gui::*)(double );
            if (_t _q_method = &Gui::playback_speed_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 7;
                return;
            }
        }
        {
            using _t = void (Gui::*)();
            if (_t _q_method = &Gui::skip_to_missing_frame_button_clicked; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 8;
                return;
            }
        }
        {
            using _t = void (Gui::*)();
            if (_t _q_method = &Gui::start_stop_tracker_button_clicked; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 9;
                return;
            }
        }
        {
            using _t = void (Gui::*)(int );
            if (_t _q_method = &Gui::tracker_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 10;
                return;
            }
        }
        {
            using _t = void (Gui::*)(int );
            if (_t _q_method = &Gui::tail_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 11;
                return;
            }
        }
        {
            using _t = void (Gui::*)();
            if (_t _q_method = &Gui::show_all_button_clicked; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 12;
                return;
            }
        }
        {
            using _t = void (Gui::*)(const QString & , const int , const QPointF & );
            if (_t _q_method = &Gui::video_display_label_right_clicked; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 13;
                return;
            }
        }
        {
            using _t = void (Gui::*)(int , const QString & );
            if (_t _q_method = &Gui::sample_id_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 14;
                return;
            }
        }
        {
            using _t = void (Gui::*)();
            if (_t _q_method = &Gui::clear_csv_button_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 15;
                return;
            }
        }
        {
            using _t = void (Gui::*)(const QString & );
            if (_t _q_method = &Gui::load_csv_button_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 16;
                return;
            }
        }
        {
            using _t = void (Gui::*)(const QString & );
            if (_t _q_method = &Gui::save_csv_button_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 17;
                return;
            }
        }
        {
            using _t = void (Gui::*)(QString , int );
            if (_t _q_method = &Gui::start_tracking_at_frame_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 18;
                return;
            }
        }
        {
            using _t = void (Gui::*)(bool );
            if (_t _q_method = &Gui::video_player_state_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 19;
                return;
            }
        }
        {
            using _t = void (Gui::*)(const QHash<QString,QVector<int>> & );
            if (_t _q_method = &Gui::make_coordinates_manually; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 20;
                return;
            }
        }
        {
            using _t = void (Gui::*)(int );
            if (_t _q_method = &Gui::hue_min_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 21;
                return;
            }
        }
        {
            using _t = void (Gui::*)(int );
            if (_t _q_method = &Gui::hue_max_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 22;
                return;
            }
        }
        {
            using _t = void (Gui::*)(int );
            if (_t _q_method = &Gui::saturation_min_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 23;
                return;
            }
        }
        {
            using _t = void (Gui::*)(int );
            if (_t _q_method = &Gui::saturation_max_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 24;
                return;
            }
        }
        {
            using _t = void (Gui::*)(int );
            if (_t _q_method = &Gui::value_min_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 25;
                return;
            }
        }
        {
            using _t = void (Gui::*)(int );
            if (_t _q_method = &Gui::value_max_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 26;
                return;
            }
        }
        {
            using _t = void (Gui::*)(bool );
            if (_t _q_method = &Gui::median_filter_selected_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 27;
                return;
            }
        }
        {
            using _t = void (Gui::*)(int );
            if (_t _q_method = &Gui::median_filter_value_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 28;
                return;
            }
        }
        {
            using _t = void (Gui::*)(bool );
            if (_t _q_method = &Gui::gaussian_filter_selected_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 29;
                return;
            }
        }
        {
            using _t = void (Gui::*)(int );
            if (_t _q_method = &Gui::gaussian_filter_value_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 30;
                return;
            }
        }
        {
            using _t = void (Gui::*)(bool );
            if (_t _q_method = &Gui::opening_selected_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 31;
                return;
            }
        }
        {
            using _t = void (Gui::*)(int );
            if (_t _q_method = &Gui::opening_value_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 32;
                return;
            }
        }
        {
            using _t = void (Gui::*)(bool );
            if (_t _q_method = &Gui::closing_selected_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 33;
                return;
            }
        }
        {
            using _t = void (Gui::*)(int );
            if (_t _q_method = &Gui::closing_value_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 34;
                return;
            }
        }
        {
            using _t = void (Gui::*)(bool );
            if (_t _q_method = &Gui::size_selected_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 35;
                return;
            }
        }
        {
            using _t = void (Gui::*)(int );
            if (_t _q_method = &Gui::size_height_value_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 36;
                return;
            }
        }
        {
            using _t = void (Gui::*)(int );
            if (_t _q_method = &Gui::size_width_value_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 37;
                return;
            }
        }
        {
            using _t = void (Gui::*)(int );
            if (_t _q_method = &Gui::size_tolerance_value_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 38;
                return;
            }
        }
        {
            using _t = void (Gui::*)(int );
            if (_t _q_method = &Gui::background_mode_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 39;
                return;
            }
        }
        {
            using _t = void (Gui::*)(const QString & );
            if (_t _q_method = &Gui::background_image_value_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 40;
                return;
            }
        }
        {
            using _t = void (Gui::*)(int );
            if (_t _q_method = &Gui::background_frame_value_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 41;
                return;
            }
        }
        {
            using _t = void (Gui::*)();
            if (_t _q_method = &Gui::pipette_button_clicked; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 42;
                return;
            }
        }
        {
            using _t = void (Gui::*)();
            if (_t _q_method = &Gui::rectangle_button_clicked; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 43;
                return;
            }
        }
        {
            using _t = void (Gui::*)(int );
            if (_t _q_method = &Gui::current_frame_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 44;
                return;
            }
        }
        {
            using _t = void (Gui::*)(double );
            if (_t _q_method = &Gui::current_time_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 45;
                return;
            }
        }
        {
            using _t = void (Gui::*)(double );
            if (_t _q_method = &Gui::total_time_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 46;
                return;
            }
        }
        {
            using _t = void (Gui::*)(int );
            if (_t _q_method = &Gui::total_frames_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 47;
                return;
            }
        }
        {
            using _t = void (Gui::*)(const QImage & );
            if (_t _q_method = &Gui::video_frame_ready; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 48;
                return;
            }
        }
        {
            using _t = void (Gui::*)(const QImage & );
            if (_t _q_method = &Gui::mask_frame_ready; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 49;
                return;
            }
        }
        {
            using _t = void (Gui::*)(int );
            if (_t _q_method = &Gui::tracker_progress_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 50;
                return;
            }
        }
        {
            using _t = void (Gui::*)(bool );
            if (_t _q_method = &Gui::save_csv_status_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 51;
                return;
            }
        }
        {
            using _t = void (Gui::*)(const QString & , int );
            if (_t _q_method = &Gui::skip_to_missing_frame; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 52;
                return;
            }
        }
        {
            using _t = void (Gui::*)(const QHash<QString,QVector<int>> & );
            if (_t _q_method = &Gui::clear_table_cells_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 53;
                return;
            }
        }
        {
            using _t = void (Gui::*)();
            if (_t _q_method = &Gui::mask_settings_requested; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 54;
                return;
            }
        }
        {
            using _t = void (Gui::*)(bool );
            if (_t _q_method = &Gui::tracker_state_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 55;
                return;
            }
        }
    }
}

const QMetaObject *Gui::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Gui::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_Gui.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int Gui::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 57)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 57;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 57)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 57;
    }
    return _id;
}

// SIGNAL 0
void Gui::seek_frame(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void Gui::video_folder_changed(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void Gui::video_path_changed(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void Gui::all_videos_selected_changed(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void Gui::reset_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void Gui::skip_frames(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}

// SIGNAL 6
void Gui::play_pause_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}

// SIGNAL 7
void Gui::playback_speed_changed(double _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 7, _a);
}

// SIGNAL 8
void Gui::skip_to_missing_frame_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 8, nullptr);
}

// SIGNAL 9
void Gui::start_stop_tracker_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 9, nullptr);
}

// SIGNAL 10
void Gui::tracker_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 10, _a);
}

// SIGNAL 11
void Gui::tail_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 11, _a);
}

// SIGNAL 12
void Gui::show_all_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 12, nullptr);
}

// SIGNAL 13
void Gui::video_display_label_right_clicked(const QString & _t1, const int _t2, const QPointF & _t3)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t3))) };
    QMetaObject::activate(this, &staticMetaObject, 13, _a);
}

// SIGNAL 14
void Gui::sample_id_changed(int _t1, const QString & _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 14, _a);
}

// SIGNAL 15
void Gui::clear_csv_button_changed()
{
    QMetaObject::activate(this, &staticMetaObject, 15, nullptr);
}

// SIGNAL 16
void Gui::load_csv_button_changed(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 16, _a);
}

// SIGNAL 17
void Gui::save_csv_button_changed(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 17, _a);
}

// SIGNAL 18
void Gui::start_tracking_at_frame_changed(QString _t1, int _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 18, _a);
}

// SIGNAL 19
void Gui::video_player_state_changed(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 19, _a);
}

// SIGNAL 20
void Gui::make_coordinates_manually(const QHash<QString,QVector<int>> & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 20, _a);
}

// SIGNAL 21
void Gui::hue_min_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 21, _a);
}

// SIGNAL 22
void Gui::hue_max_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 22, _a);
}

// SIGNAL 23
void Gui::saturation_min_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 23, _a);
}

// SIGNAL 24
void Gui::saturation_max_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 24, _a);
}

// SIGNAL 25
void Gui::value_min_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 25, _a);
}

// SIGNAL 26
void Gui::value_max_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 26, _a);
}

// SIGNAL 27
void Gui::median_filter_selected_changed(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 27, _a);
}

// SIGNAL 28
void Gui::median_filter_value_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 28, _a);
}

// SIGNAL 29
void Gui::gaussian_filter_selected_changed(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 29, _a);
}

// SIGNAL 30
void Gui::gaussian_filter_value_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 30, _a);
}

// SIGNAL 31
void Gui::opening_selected_changed(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 31, _a);
}

// SIGNAL 32
void Gui::opening_value_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 32, _a);
}

// SIGNAL 33
void Gui::closing_selected_changed(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 33, _a);
}

// SIGNAL 34
void Gui::closing_value_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 34, _a);
}

// SIGNAL 35
void Gui::size_selected_changed(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 35, _a);
}

// SIGNAL 36
void Gui::size_height_value_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 36, _a);
}

// SIGNAL 37
void Gui::size_width_value_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 37, _a);
}

// SIGNAL 38
void Gui::size_tolerance_value_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 38, _a);
}

// SIGNAL 39
void Gui::background_mode_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 39, _a);
}

// SIGNAL 40
void Gui::background_image_value_changed(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 40, _a);
}

// SIGNAL 41
void Gui::background_frame_value_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 41, _a);
}

// SIGNAL 42
void Gui::pipette_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 42, nullptr);
}

// SIGNAL 43
void Gui::rectangle_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 43, nullptr);
}

// SIGNAL 44
void Gui::current_frame_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 44, _a);
}

// SIGNAL 45
void Gui::current_time_changed(double _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 45, _a);
}

// SIGNAL 46
void Gui::total_time_changed(double _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 46, _a);
}

// SIGNAL 47
void Gui::total_frames_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 47, _a);
}

// SIGNAL 48
void Gui::video_frame_ready(const QImage & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 48, _a);
}

// SIGNAL 49
void Gui::mask_frame_ready(const QImage & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 49, _a);
}

// SIGNAL 50
void Gui::tracker_progress_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 50, _a);
}

// SIGNAL 51
void Gui::save_csv_status_changed(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 51, _a);
}

// SIGNAL 52
void Gui::skip_to_missing_frame(const QString & _t1, int _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 52, _a);
}

// SIGNAL 53
void Gui::clear_table_cells_changed(const QHash<QString,QVector<int>> & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 53, _a);
}

// SIGNAL 54
void Gui::mask_settings_requested()
{
    QMetaObject::activate(this, &staticMetaObject, 54, nullptr);
}

// SIGNAL 55
void Gui::tracker_state_changed(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 55, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
