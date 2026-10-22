/****************************************************************************
** Meta object code from reading C++ file 'main.hpp'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.4.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../include/quappo/main.hpp"
#include <QtGui/qtextcursor.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'main.hpp' doesn't include <QObject>."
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
struct qt_meta_stringdata_Main_t {
    uint offsetsAndSizes[174];
    char stringdata0[5];
    char stringdata1[11];
    char stringdata2[1];
    char stringdata3[6];
    char stringdata4[21];
    char stringdata5[12];
    char stringdata6[5];
    char stringdata7[19];
    char stringdata8[28];
    char stringdata9[21];
    char stringdata10[12];
    char stringdata11[26];
    char stringdata12[23];
    char stringdata13[37];
    char stringdata14[34];
    char stringdata15[16];
    char stringdata16[6];
    char stringdata17[13];
    char stringdata18[24];
    char stringdata19[34];
    char stringdata20[10];
    char stringdata21[14];
    char stringdata22[12];
    char stringdata23[6];
    char stringdata24[32];
    char stringdata25[9];
    char stringdata26[15];
    char stringdata27[16];
    char stringdata28[16];
    char stringdata29[23];
    char stringdata30[23];
    char stringdata31[18];
    char stringdata32[18];
    char stringdata33[31];
    char stringdata34[28];
    char stringdata35[33];
    char stringdata36[30];
    char stringdata37[25];
    char stringdata38[22];
    char stringdata39[25];
    char stringdata40[22];
    char stringdata41[22];
    char stringdata42[26];
    char stringdata43[25];
    char stringdata44[29];
    char stringdata45[24];
    char stringdata46[5];
    char stringdata47[31];
    char stringdata48[31];
    char stringdata49[23];
    char stringdata50[25];
    char stringdata51[17];
    char stringdata52[6];
    char stringdata53[34];
    char stringdata54[12];
    char stringdata55[22];
    char stringdata56[21];
    char stringdata57[12];
    char stringdata58[19];
    char stringdata59[21];
    char stringdata60[18];
    char stringdata61[6];
    char stringdata62[17];
    char stringdata63[25];
    char stringdata64[25];
    char stringdata65[24];
    char stringdata66[24];
    char stringdata67[24];
    char stringdata68[22];
    char stringdata69[26];
    char stringdata70[39];
    char stringdata71[7];
    char stringdata72[22];
    char stringdata73[11];
    char stringdata74[7];
    char stringdata75[24];
    char stringdata76[24];
    char stringdata77[25];
    char stringdata78[22];
    char stringdata79[34];
    char stringdata80[20];
    char stringdata81[34];
    char stringdata82[21];
    char stringdata83[9];
    char stringdata84[24];
    char stringdata85[3];
    char stringdata86[26];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_Main_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_Main_t qt_meta_stringdata_Main = {
    {
        QT_MOC_LITERAL(0, 4),  // "Main"
        QT_MOC_LITERAL(5, 10),  // "seek_frame"
        QT_MOC_LITERAL(16, 0),  // ""
        QT_MOC_LITERAL(17, 5),  // "value"
        QT_MOC_LITERAL(23, 20),  // "video_folder_changed"
        QT_MOC_LITERAL(44, 11),  // "std::string"
        QT_MOC_LITERAL(56, 4),  // "text"
        QT_MOC_LITERAL(61, 18),  // "video_path_changed"
        QT_MOC_LITERAL(80, 27),  // "all_videos_selected_changed"
        QT_MOC_LITERAL(108, 20),  // "reset_button_clicked"
        QT_MOC_LITERAL(129, 11),  // "skip_frames"
        QT_MOC_LITERAL(141, 25),  // "play_pause_button_clicked"
        QT_MOC_LITERAL(167, 22),  // "playback_speed_changed"
        QT_MOC_LITERAL(190, 36),  // "skip_to_missing_frame_button_..."
        QT_MOC_LITERAL(227, 33),  // "start_stop_tracker_button_cli..."
        QT_MOC_LITERAL(261, 15),  // "tracker_changed"
        QT_MOC_LITERAL(277, 5),  // "index"
        QT_MOC_LITERAL(283, 12),  // "tail_changed"
        QT_MOC_LITERAL(296, 23),  // "show_all_button_clicked"
        QT_MOC_LITERAL(320, 33),  // "video_display_label_right_cli..."
        QT_MOC_LITERAL(354, 9),  // "sample_id"
        QT_MOC_LITERAL(364, 13),  // "current_frame"
        QT_MOC_LITERAL(378, 11),  // "cv::Point2f"
        QT_MOC_LITERAL(390, 5),  // "point"
        QT_MOC_LITERAL(396, 31),  // "start_tracking_at_frame_changed"
        QT_MOC_LITERAL(428, 8),  // "video_id"
        QT_MOC_LITERAL(437, 14),  // "starting_frame"
        QT_MOC_LITERAL(452, 15),  // "hue_min_changed"
        QT_MOC_LITERAL(468, 15),  // "hue_max_changed"
        QT_MOC_LITERAL(484, 22),  // "saturation_min_changed"
        QT_MOC_LITERAL(507, 22),  // "saturation_max_changed"
        QT_MOC_LITERAL(530, 17),  // "value_min_changed"
        QT_MOC_LITERAL(548, 17),  // "value_max_changed"
        QT_MOC_LITERAL(566, 30),  // "median_filter_selected_changed"
        QT_MOC_LITERAL(597, 27),  // "median_filter_value_changed"
        QT_MOC_LITERAL(625, 32),  // "gaussian_filter_selected_changed"
        QT_MOC_LITERAL(658, 29),  // "gaussian_filter_value_changed"
        QT_MOC_LITERAL(688, 24),  // "opening_selected_changed"
        QT_MOC_LITERAL(713, 21),  // "opening_value_changed"
        QT_MOC_LITERAL(735, 24),  // "closing_selected_changed"
        QT_MOC_LITERAL(760, 21),  // "closing_value_changed"
        QT_MOC_LITERAL(782, 21),  // "size_selected_changed"
        QT_MOC_LITERAL(804, 25),  // "size_height_value_changed"
        QT_MOC_LITERAL(830, 24),  // "size_width_value_changed"
        QT_MOC_LITERAL(855, 28),  // "size_tolerance_value_changed"
        QT_MOC_LITERAL(884, 23),  // "background_mode_changed"
        QT_MOC_LITERAL(908, 4),  // "mode"
        QT_MOC_LITERAL(913, 30),  // "background_image_value_changed"
        QT_MOC_LITERAL(944, 30),  // "background_frame_value_changed"
        QT_MOC_LITERAL(975, 22),  // "pipette_button_clicked"
        QT_MOC_LITERAL(998, 24),  // "rectangle_button_clicked"
        QT_MOC_LITERAL(1023, 16),  // "coordinate_ready"
        QT_MOC_LITERAL(1040, 5),  // "frame"
        QT_MOC_LITERAL(1046, 33),  // "std::map<std::string,cv::Poin..."
        QT_MOC_LITERAL(1080, 11),  // "coordinates"
        QT_MOC_LITERAL(1092, 21),  // "current_frame_changed"
        QT_MOC_LITERAL(1114, 20),  // "current_time_changed"
        QT_MOC_LITERAL(1135, 11),  // "fps_changed"
        QT_MOC_LITERAL(1147, 18),  // "total_time_changed"
        QT_MOC_LITERAL(1166, 20),  // "total_frames_changed"
        QT_MOC_LITERAL(1187, 17),  // "video_frame_ready"
        QT_MOC_LITERAL(1205, 5),  // "image"
        QT_MOC_LITERAL(1211, 16),  // "mask_frame_ready"
        QT_MOC_LITERAL(1228, 24),  // "tracker_progress_changed"
        QT_MOC_LITERAL(1253, 24),  // "clear_csv_button_changed"
        QT_MOC_LITERAL(1278, 23),  // "load_csv_button_changed"
        QT_MOC_LITERAL(1302, 23),  // "save_csv_button_changed"
        QT_MOC_LITERAL(1326, 23),  // "save_csv_status_changed"
        QT_MOC_LITERAL(1350, 21),  // "skip_to_missing_frame"
        QT_MOC_LITERAL(1372, 25),  // "clear_table_cells_changed"
        QT_MOC_LITERAL(1398, 38),  // "std::map<std::string,std::vec..."
        QT_MOC_LITERAL(1437, 6),  // "frames"
        QT_MOC_LITERAL(1444, 21),  // "mask_settings_changed"
        QT_MOC_LITERAL(1466, 10),  // "MaskConfig"
        QT_MOC_LITERAL(1477, 6),  // "config"
        QT_MOC_LITERAL(1484, 23),  // "mask_settings_requested"
        QT_MOC_LITERAL(1508, 23),  // "sample_id_table_changed"
        QT_MOC_LITERAL(1532, 24),  // "std::vector<std::string>"
        QT_MOC_LITERAL(1557, 21),  // "tracker_state_changed"
        QT_MOC_LITERAL(1579, 33),  // "tracker_requests_datasets_cha..."
        QT_MOC_LITERAL(1613, 19),  // "all_videos_selected"
        QT_MOC_LITERAL(1633, 33),  // "table_datasets_to_tracker_cha..."
        QT_MOC_LITERAL(1667, 20),  // "std::vector<Dataset>"
        QT_MOC_LITERAL(1688, 8),  // "datasets"
        QT_MOC_LITERAL(1697, 23),  // "dataset_cleared_changed"
        QT_MOC_LITERAL(1721, 2),  // "id"
        QT_MOC_LITERAL(1724, 25)   // "make_coordinates_manually"
    },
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
    "tracker_requests_datasets_changed",
    "all_videos_selected",
    "table_datasets_to_tracker_changed",
    "std::vector<Dataset>",
    "datasets",
    "dataset_cleared_changed",
    "id",
    "make_coordinates_manually"
};
#undef QT_MOC_LITERAL
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_Main[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
      61,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
      61,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    1,  380,    2, 0x06,    1 /* Public */,
       4,    1,  383,    2, 0x06,    3 /* Public */,
       7,    1,  386,    2, 0x06,    5 /* Public */,
       8,    1,  389,    2, 0x06,    7 /* Public */,
       9,    0,  392,    2, 0x06,    9 /* Public */,
      10,    1,  393,    2, 0x06,   10 /* Public */,
      11,    0,  396,    2, 0x06,   12 /* Public */,
      12,    1,  397,    2, 0x06,   13 /* Public */,
      13,    0,  400,    2, 0x06,   15 /* Public */,
      14,    0,  401,    2, 0x06,   16 /* Public */,
      15,    1,  402,    2, 0x06,   17 /* Public */,
      17,    1,  405,    2, 0x06,   19 /* Public */,
      18,    0,  408,    2, 0x06,   21 /* Public */,
      19,    3,  409,    2, 0x06,   22 /* Public */,
      24,    2,  416,    2, 0x06,   26 /* Public */,
      27,    1,  421,    2, 0x06,   29 /* Public */,
      28,    1,  424,    2, 0x06,   31 /* Public */,
      29,    1,  427,    2, 0x06,   33 /* Public */,
      30,    1,  430,    2, 0x06,   35 /* Public */,
      31,    1,  433,    2, 0x06,   37 /* Public */,
      32,    1,  436,    2, 0x06,   39 /* Public */,
      33,    1,  439,    2, 0x06,   41 /* Public */,
      34,    1,  442,    2, 0x06,   43 /* Public */,
      35,    1,  445,    2, 0x06,   45 /* Public */,
      36,    1,  448,    2, 0x06,   47 /* Public */,
      37,    1,  451,    2, 0x06,   49 /* Public */,
      38,    1,  454,    2, 0x06,   51 /* Public */,
      39,    1,  457,    2, 0x06,   53 /* Public */,
      40,    1,  460,    2, 0x06,   55 /* Public */,
      41,    1,  463,    2, 0x06,   57 /* Public */,
      42,    1,  466,    2, 0x06,   59 /* Public */,
      43,    1,  469,    2, 0x06,   61 /* Public */,
      44,    1,  472,    2, 0x06,   63 /* Public */,
      45,    1,  475,    2, 0x06,   65 /* Public */,
      47,    1,  478,    2, 0x06,   67 /* Public */,
      48,    1,  481,    2, 0x06,   69 /* Public */,
      49,    0,  484,    2, 0x06,   71 /* Public */,
      50,    0,  485,    2, 0x06,   72 /* Public */,
      51,    3,  486,    2, 0x06,   73 /* Public */,
      55,    1,  493,    2, 0x06,   77 /* Public */,
      56,    1,  496,    2, 0x06,   79 /* Public */,
      57,    1,  499,    2, 0x06,   81 /* Public */,
      58,    1,  502,    2, 0x06,   83 /* Public */,
      59,    1,  505,    2, 0x06,   85 /* Public */,
      60,    1,  508,    2, 0x06,   87 /* Public */,
      62,    1,  511,    2, 0x06,   89 /* Public */,
      63,    1,  514,    2, 0x06,   91 /* Public */,
      64,    0,  517,    2, 0x06,   93 /* Public */,
      65,    1,  518,    2, 0x06,   94 /* Public */,
      66,    1,  521,    2, 0x06,   96 /* Public */,
      67,    1,  524,    2, 0x06,   98 /* Public */,
      68,    2,  527,    2, 0x06,  100 /* Public */,
      69,    1,  532,    2, 0x06,  103 /* Public */,
      72,    1,  535,    2, 0x06,  105 /* Public */,
      75,    0,  538,    2, 0x06,  107 /* Public */,
      76,    2,  539,    2, 0x06,  108 /* Public */,
      78,    1,  544,    2, 0x06,  111 /* Public */,
      79,    1,  547,    2, 0x06,  113 /* Public */,
      81,    1,  550,    2, 0x06,  115 /* Public */,
      84,    1,  553,    2, 0x06,  117 /* Public */,
      86,    1,  556,    2, 0x06,  119 /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, 0x80000000 | 5,    6,
    QMetaType::Void, 0x80000000 | 5,    6,
    QMetaType::Void, QMetaType::Bool,    3,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Double,    3,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   16,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 5, QMetaType::Int, 0x80000000 | 22,   20,   21,   23,
    QMetaType::Void, 0x80000000 | 5, QMetaType::Int,   25,   26,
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
    QMetaType::Void, QMetaType::Int,   46,
    QMetaType::Void, 0x80000000 | 5,    3,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 5, QMetaType::Int, 0x80000000 | 53,   25,   52,   54,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Double,    3,
    QMetaType::Void, QMetaType::Double,    3,
    QMetaType::Void, QMetaType::Double,    3,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::QImage,   61,
    QMetaType::Void, QMetaType::QImage,   61,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 5,    6,
    QMetaType::Void, 0x80000000 | 5,    6,
    QMetaType::Void, QMetaType::Bool,    3,
    QMetaType::Void, 0x80000000 | 5, QMetaType::Int,   20,   52,
    QMetaType::Void, 0x80000000 | 70,   71,
    QMetaType::Void, 0x80000000 | 73,   74,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 5, 0x80000000 | 77,   25,   20,
    QMetaType::Void, QMetaType::Bool,    3,
    QMetaType::Void, QMetaType::Bool,   80,
    QMetaType::Void, 0x80000000 | 82,   83,
    QMetaType::Void, 0x80000000 | 5,   85,
    QMetaType::Void, 0x80000000 | 70,   71,

       0        // eod
};

Q_CONSTINIT const QMetaObject Main::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_Main.offsetsAndSizes,
    qt_meta_data_Main,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_Main_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<Main, std::true_type>,
        // method 'seek_frame'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'video_folder_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::string &, std::false_type>,
        // method 'video_path_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::string &, std::false_type>,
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
        QtPrivate::TypeAndForceComplete<const std::string &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const int, std::false_type>,
        QtPrivate::TypeAndForceComplete<const cv::Point2f &, std::false_type>,
        // method 'start_tracking_at_frame_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<std::string, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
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
        QtPrivate::TypeAndForceComplete<const std::string &, std::false_type>,
        // method 'background_frame_value_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'pipette_button_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'rectangle_button_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'coordinate_ready'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::string &, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::map<std::string,cv::Point2f> &, std::false_type>,
        // method 'current_frame_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'current_time_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<double, std::false_type>,
        // method 'fps_changed'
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
        // method 'clear_csv_button_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'load_csv_button_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::string &, std::false_type>,
        // method 'save_csv_button_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::string &, std::false_type>,
        // method 'save_csv_status_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'skip_to_missing_frame'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::string &, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'clear_table_cells_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::map<std::string,std::vector<int>> &, std::false_type>,
        // method 'mask_settings_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const MaskConfig &, std::false_type>,
        // method 'mask_settings_requested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'sample_id_table_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::string &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::vector<std::string> &, std::false_type>,
        // method 'tracker_state_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'tracker_requests_datasets_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'table_datasets_to_tracker_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::vector<Dataset> &, std::false_type>,
        // method 'dataset_cleared_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::string &, std::false_type>,
        // method 'make_coordinates_manually'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::map<std::string,std::vector<int>> &, std::false_type>
    >,
    nullptr
} };

void Main::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<Main *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->seek_frame((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 1: _t->video_folder_changed((*reinterpret_cast< std::add_pointer_t<std::string>>(_a[1]))); break;
        case 2: _t->video_path_changed((*reinterpret_cast< std::add_pointer_t<std::string>>(_a[1]))); break;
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
        case 13: _t->video_display_label_right_clicked((*reinterpret_cast< std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<cv::Point2f>>(_a[3]))); break;
        case 14: _t->start_tracking_at_frame_changed((*reinterpret_cast< std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2]))); break;
        case 15: _t->hue_min_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 16: _t->hue_max_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 17: _t->saturation_min_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 18: _t->saturation_max_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 19: _t->value_min_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 20: _t->value_max_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 21: _t->median_filter_selected_changed((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 22: _t->median_filter_value_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 23: _t->gaussian_filter_selected_changed((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 24: _t->gaussian_filter_value_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 25: _t->opening_selected_changed((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 26: _t->opening_value_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 27: _t->closing_selected_changed((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 28: _t->closing_value_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 29: _t->size_selected_changed((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 30: _t->size_height_value_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 31: _t->size_width_value_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 32: _t->size_tolerance_value_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 33: _t->background_mode_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 34: _t->background_image_value_changed((*reinterpret_cast< std::add_pointer_t<std::string>>(_a[1]))); break;
        case 35: _t->background_frame_value_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 36: _t->pipette_button_clicked(); break;
        case 37: _t->rectangle_button_clicked(); break;
        case 38: _t->coordinate_ready((*reinterpret_cast< std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<std::map<std::string,cv::Point2f>>>(_a[3]))); break;
        case 39: _t->current_frame_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 40: _t->current_time_changed((*reinterpret_cast< std::add_pointer_t<double>>(_a[1]))); break;
        case 41: _t->fps_changed((*reinterpret_cast< std::add_pointer_t<double>>(_a[1]))); break;
        case 42: _t->total_time_changed((*reinterpret_cast< std::add_pointer_t<double>>(_a[1]))); break;
        case 43: _t->total_frames_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 44: _t->video_frame_ready((*reinterpret_cast< std::add_pointer_t<QImage>>(_a[1]))); break;
        case 45: _t->mask_frame_ready((*reinterpret_cast< std::add_pointer_t<QImage>>(_a[1]))); break;
        case 46: _t->tracker_progress_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 47: _t->clear_csv_button_changed(); break;
        case 48: _t->load_csv_button_changed((*reinterpret_cast< std::add_pointer_t<std::string>>(_a[1]))); break;
        case 49: _t->save_csv_button_changed((*reinterpret_cast< std::add_pointer_t<std::string>>(_a[1]))); break;
        case 50: _t->save_csv_status_changed((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 51: _t->skip_to_missing_frame((*reinterpret_cast< std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2]))); break;
        case 52: _t->clear_table_cells_changed((*reinterpret_cast< std::add_pointer_t<std::map<std::string,std::vector<int>>>>(_a[1]))); break;
        case 53: _t->mask_settings_changed((*reinterpret_cast< std::add_pointer_t<MaskConfig>>(_a[1]))); break;
        case 54: _t->mask_settings_requested(); break;
        case 55: _t->sample_id_table_changed((*reinterpret_cast< std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<std::vector<std::string>>>(_a[2]))); break;
        case 56: _t->tracker_state_changed((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 57: _t->tracker_requests_datasets_changed((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 58: _t->table_datasets_to_tracker_changed((*reinterpret_cast< std::add_pointer_t<std::vector<Dataset>>>(_a[1]))); break;
        case 59: _t->dataset_cleared_changed((*reinterpret_cast< std::add_pointer_t<std::string>>(_a[1]))); break;
        case 60: _t->make_coordinates_manually((*reinterpret_cast< std::add_pointer_t<std::map<std::string,std::vector<int>>>>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (Main::*)(int );
            if (_t _q_method = &Main::seek_frame; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (Main::*)(const std::string & );
            if (_t _q_method = &Main::video_folder_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (Main::*)(const std::string & );
            if (_t _q_method = &Main::video_path_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (Main::*)(bool );
            if (_t _q_method = &Main::all_videos_selected_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (Main::*)();
            if (_t _q_method = &Main::reset_button_clicked; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (Main::*)(int );
            if (_t _q_method = &Main::skip_frames; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (Main::*)();
            if (_t _q_method = &Main::play_pause_button_clicked; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 6;
                return;
            }
        }
        {
            using _t = void (Main::*)(double );
            if (_t _q_method = &Main::playback_speed_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 7;
                return;
            }
        }
        {
            using _t = void (Main::*)();
            if (_t _q_method = &Main::skip_to_missing_frame_button_clicked; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 8;
                return;
            }
        }
        {
            using _t = void (Main::*)();
            if (_t _q_method = &Main::start_stop_tracker_button_clicked; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 9;
                return;
            }
        }
        {
            using _t = void (Main::*)(int );
            if (_t _q_method = &Main::tracker_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 10;
                return;
            }
        }
        {
            using _t = void (Main::*)(int );
            if (_t _q_method = &Main::tail_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 11;
                return;
            }
        }
        {
            using _t = void (Main::*)();
            if (_t _q_method = &Main::show_all_button_clicked; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 12;
                return;
            }
        }
        {
            using _t = void (Main::*)(const std::string & , const int , const cv::Point2f & );
            if (_t _q_method = &Main::video_display_label_right_clicked; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 13;
                return;
            }
        }
        {
            using _t = void (Main::*)(std::string , int );
            if (_t _q_method = &Main::start_tracking_at_frame_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 14;
                return;
            }
        }
        {
            using _t = void (Main::*)(int );
            if (_t _q_method = &Main::hue_min_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 15;
                return;
            }
        }
        {
            using _t = void (Main::*)(int );
            if (_t _q_method = &Main::hue_max_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 16;
                return;
            }
        }
        {
            using _t = void (Main::*)(int );
            if (_t _q_method = &Main::saturation_min_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 17;
                return;
            }
        }
        {
            using _t = void (Main::*)(int );
            if (_t _q_method = &Main::saturation_max_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 18;
                return;
            }
        }
        {
            using _t = void (Main::*)(int );
            if (_t _q_method = &Main::value_min_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 19;
                return;
            }
        }
        {
            using _t = void (Main::*)(int );
            if (_t _q_method = &Main::value_max_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 20;
                return;
            }
        }
        {
            using _t = void (Main::*)(bool );
            if (_t _q_method = &Main::median_filter_selected_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 21;
                return;
            }
        }
        {
            using _t = void (Main::*)(int );
            if (_t _q_method = &Main::median_filter_value_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 22;
                return;
            }
        }
        {
            using _t = void (Main::*)(bool );
            if (_t _q_method = &Main::gaussian_filter_selected_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 23;
                return;
            }
        }
        {
            using _t = void (Main::*)(int );
            if (_t _q_method = &Main::gaussian_filter_value_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 24;
                return;
            }
        }
        {
            using _t = void (Main::*)(bool );
            if (_t _q_method = &Main::opening_selected_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 25;
                return;
            }
        }
        {
            using _t = void (Main::*)(int );
            if (_t _q_method = &Main::opening_value_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 26;
                return;
            }
        }
        {
            using _t = void (Main::*)(bool );
            if (_t _q_method = &Main::closing_selected_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 27;
                return;
            }
        }
        {
            using _t = void (Main::*)(int );
            if (_t _q_method = &Main::closing_value_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 28;
                return;
            }
        }
        {
            using _t = void (Main::*)(bool );
            if (_t _q_method = &Main::size_selected_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 29;
                return;
            }
        }
        {
            using _t = void (Main::*)(int );
            if (_t _q_method = &Main::size_height_value_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 30;
                return;
            }
        }
        {
            using _t = void (Main::*)(int );
            if (_t _q_method = &Main::size_width_value_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 31;
                return;
            }
        }
        {
            using _t = void (Main::*)(int );
            if (_t _q_method = &Main::size_tolerance_value_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 32;
                return;
            }
        }
        {
            using _t = void (Main::*)(int );
            if (_t _q_method = &Main::background_mode_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 33;
                return;
            }
        }
        {
            using _t = void (Main::*)(const std::string & );
            if (_t _q_method = &Main::background_image_value_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 34;
                return;
            }
        }
        {
            using _t = void (Main::*)(int );
            if (_t _q_method = &Main::background_frame_value_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 35;
                return;
            }
        }
        {
            using _t = void (Main::*)();
            if (_t _q_method = &Main::pipette_button_clicked; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 36;
                return;
            }
        }
        {
            using _t = void (Main::*)();
            if (_t _q_method = &Main::rectangle_button_clicked; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 37;
                return;
            }
        }
        {
            using _t = void (Main::*)(const std::string & , int , const std::map<std::string,cv::Point2f> & );
            if (_t _q_method = &Main::coordinate_ready; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 38;
                return;
            }
        }
        {
            using _t = void (Main::*)(int );
            if (_t _q_method = &Main::current_frame_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 39;
                return;
            }
        }
        {
            using _t = void (Main::*)(double );
            if (_t _q_method = &Main::current_time_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 40;
                return;
            }
        }
        {
            using _t = void (Main::*)(double );
            if (_t _q_method = &Main::fps_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 41;
                return;
            }
        }
        {
            using _t = void (Main::*)(double );
            if (_t _q_method = &Main::total_time_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 42;
                return;
            }
        }
        {
            using _t = void (Main::*)(int );
            if (_t _q_method = &Main::total_frames_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 43;
                return;
            }
        }
        {
            using _t = void (Main::*)(const QImage & );
            if (_t _q_method = &Main::video_frame_ready; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 44;
                return;
            }
        }
        {
            using _t = void (Main::*)(const QImage & );
            if (_t _q_method = &Main::mask_frame_ready; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 45;
                return;
            }
        }
        {
            using _t = void (Main::*)(int );
            if (_t _q_method = &Main::tracker_progress_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 46;
                return;
            }
        }
        {
            using _t = void (Main::*)();
            if (_t _q_method = &Main::clear_csv_button_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 47;
                return;
            }
        }
        {
            using _t = void (Main::*)(const std::string & );
            if (_t _q_method = &Main::load_csv_button_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 48;
                return;
            }
        }
        {
            using _t = void (Main::*)(const std::string & );
            if (_t _q_method = &Main::save_csv_button_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 49;
                return;
            }
        }
        {
            using _t = void (Main::*)(bool );
            if (_t _q_method = &Main::save_csv_status_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 50;
                return;
            }
        }
        {
            using _t = void (Main::*)(const std::string & , int );
            if (_t _q_method = &Main::skip_to_missing_frame; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 51;
                return;
            }
        }
        {
            using _t = void (Main::*)(const std::map<std::string,std::vector<int>> & );
            if (_t _q_method = &Main::clear_table_cells_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 52;
                return;
            }
        }
        {
            using _t = void (Main::*)(const MaskConfig & );
            if (_t _q_method = &Main::mask_settings_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 53;
                return;
            }
        }
        {
            using _t = void (Main::*)();
            if (_t _q_method = &Main::mask_settings_requested; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 54;
                return;
            }
        }
        {
            using _t = void (Main::*)(const std::string & , const std::vector<std::string> & );
            if (_t _q_method = &Main::sample_id_table_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 55;
                return;
            }
        }
        {
            using _t = void (Main::*)(bool );
            if (_t _q_method = &Main::tracker_state_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 56;
                return;
            }
        }
        {
            using _t = void (Main::*)(bool );
            if (_t _q_method = &Main::tracker_requests_datasets_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 57;
                return;
            }
        }
        {
            using _t = void (Main::*)(const std::vector<Dataset> & );
            if (_t _q_method = &Main::table_datasets_to_tracker_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 58;
                return;
            }
        }
        {
            using _t = void (Main::*)(const std::string & );
            if (_t _q_method = &Main::dataset_cleared_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 59;
                return;
            }
        }
        {
            using _t = void (Main::*)(const std::map<std::string,std::vector<int>> & );
            if (_t _q_method = &Main::make_coordinates_manually; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 60;
                return;
            }
        }
    }
}

const QMetaObject *Main::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Main::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_Main.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int Main::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 61)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 61;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 61)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 61;
    }
    return _id;
}

// SIGNAL 0
void Main::seek_frame(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void Main::video_folder_changed(const std::string & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void Main::video_path_changed(const std::string & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void Main::all_videos_selected_changed(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void Main::reset_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void Main::skip_frames(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}

// SIGNAL 6
void Main::play_pause_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}

// SIGNAL 7
void Main::playback_speed_changed(double _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 7, _a);
}

// SIGNAL 8
void Main::skip_to_missing_frame_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 8, nullptr);
}

// SIGNAL 9
void Main::start_stop_tracker_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 9, nullptr);
}

// SIGNAL 10
void Main::tracker_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 10, _a);
}

// SIGNAL 11
void Main::tail_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 11, _a);
}

// SIGNAL 12
void Main::show_all_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 12, nullptr);
}

// SIGNAL 13
void Main::video_display_label_right_clicked(const std::string & _t1, const int _t2, const cv::Point2f & _t3)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t3))) };
    QMetaObject::activate(this, &staticMetaObject, 13, _a);
}

// SIGNAL 14
void Main::start_tracking_at_frame_changed(std::string _t1, int _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 14, _a);
}

// SIGNAL 15
void Main::hue_min_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 15, _a);
}

// SIGNAL 16
void Main::hue_max_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 16, _a);
}

// SIGNAL 17
void Main::saturation_min_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 17, _a);
}

// SIGNAL 18
void Main::saturation_max_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 18, _a);
}

// SIGNAL 19
void Main::value_min_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 19, _a);
}

// SIGNAL 20
void Main::value_max_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 20, _a);
}

// SIGNAL 21
void Main::median_filter_selected_changed(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 21, _a);
}

// SIGNAL 22
void Main::median_filter_value_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 22, _a);
}

// SIGNAL 23
void Main::gaussian_filter_selected_changed(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 23, _a);
}

// SIGNAL 24
void Main::gaussian_filter_value_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 24, _a);
}

// SIGNAL 25
void Main::opening_selected_changed(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 25, _a);
}

// SIGNAL 26
void Main::opening_value_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 26, _a);
}

// SIGNAL 27
void Main::closing_selected_changed(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 27, _a);
}

// SIGNAL 28
void Main::closing_value_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 28, _a);
}

// SIGNAL 29
void Main::size_selected_changed(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 29, _a);
}

// SIGNAL 30
void Main::size_height_value_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 30, _a);
}

// SIGNAL 31
void Main::size_width_value_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 31, _a);
}

// SIGNAL 32
void Main::size_tolerance_value_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 32, _a);
}

// SIGNAL 33
void Main::background_mode_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 33, _a);
}

// SIGNAL 34
void Main::background_image_value_changed(const std::string & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 34, _a);
}

// SIGNAL 35
void Main::background_frame_value_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 35, _a);
}

// SIGNAL 36
void Main::pipette_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 36, nullptr);
}

// SIGNAL 37
void Main::rectangle_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 37, nullptr);
}

// SIGNAL 38
void Main::coordinate_ready(const std::string & _t1, int _t2, const std::map<std::string,cv::Point2f> & _t3)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t3))) };
    QMetaObject::activate(this, &staticMetaObject, 38, _a);
}

// SIGNAL 39
void Main::current_frame_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 39, _a);
}

// SIGNAL 40
void Main::current_time_changed(double _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 40, _a);
}

// SIGNAL 41
void Main::fps_changed(double _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 41, _a);
}

// SIGNAL 42
void Main::total_time_changed(double _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 42, _a);
}

// SIGNAL 43
void Main::total_frames_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 43, _a);
}

// SIGNAL 44
void Main::video_frame_ready(const QImage & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 44, _a);
}

// SIGNAL 45
void Main::mask_frame_ready(const QImage & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 45, _a);
}

// SIGNAL 46
void Main::tracker_progress_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 46, _a);
}

// SIGNAL 47
void Main::clear_csv_button_changed()
{
    QMetaObject::activate(this, &staticMetaObject, 47, nullptr);
}

// SIGNAL 48
void Main::load_csv_button_changed(const std::string & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 48, _a);
}

// SIGNAL 49
void Main::save_csv_button_changed(const std::string & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 49, _a);
}

// SIGNAL 50
void Main::save_csv_status_changed(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 50, _a);
}

// SIGNAL 51
void Main::skip_to_missing_frame(const std::string & _t1, int _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 51, _a);
}

// SIGNAL 52
void Main::clear_table_cells_changed(const std::map<std::string,std::vector<int>> & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 52, _a);
}

// SIGNAL 53
void Main::mask_settings_changed(const MaskConfig & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 53, _a);
}

// SIGNAL 54
void Main::mask_settings_requested()
{
    QMetaObject::activate(this, &staticMetaObject, 54, nullptr);
}

// SIGNAL 55
void Main::sample_id_table_changed(const std::string & _t1, const std::vector<std::string> & _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 55, _a);
}

// SIGNAL 56
void Main::tracker_state_changed(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 56, _a);
}

// SIGNAL 57
void Main::tracker_requests_datasets_changed(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 57, _a);
}

// SIGNAL 58
void Main::table_datasets_to_tracker_changed(const std::vector<Dataset> & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 58, _a);
}

// SIGNAL 59
void Main::dataset_cleared_changed(const std::string & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 59, _a);
}

// SIGNAL 60
void Main::make_coordinates_manually(const std::map<std::string,std::vector<int>> & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 60, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
