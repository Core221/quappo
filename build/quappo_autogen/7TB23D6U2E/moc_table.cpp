/****************************************************************************
** Meta object code from reading C++ file 'table.hpp'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.4.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../include/quappo/table/table.hpp"
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'table.hpp' doesn't include <QObject>."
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
struct qt_meta_stringdata_Table_t {
    uint offsetsAndSizes[90];
    char stringdata0[6];
    char stringdata1[18];
    char stringdata2[1];
    char stringdata3[21];
    char stringdata4[12];
    char stringdata5[11];
    char stringdata6[6];
    char stringdata7[24];
    char stringdata8[22];
    char stringdata9[12];
    char stringdata10[10];
    char stringdata11[6];
    char stringdata12[24];
    char stringdata13[9];
    char stringdata14[25];
    char stringdata15[34];
    char stringdata16[21];
    char stringdata17[9];
    char stringdata18[24];
    char stringdata19[3];
    char stringdata20[24];
    char stringdata21[5];
    char stringdata22[22];
    char stringdata23[40];
    char stringdata24[37];
    char stringdata25[14];
    char stringdata26[12];
    char stringdata27[6];
    char stringdata28[25];
    char stringdata29[12];
    char stringdata30[20];
    char stringdata31[34];
    char stringdata32[21];
    char stringdata33[6];
    char stringdata34[28];
    char stringdata35[27];
    char stringdata36[27];
    char stringdata37[24];
    char stringdata38[15];
    char stringdata39[29];
    char stringdata40[39];
    char stringdata41[7];
    char stringdata42[37];
    char stringdata43[20];
    char stringdata44[29];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_Table_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_Table_t qt_meta_stringdata_Table = {
    {
        QT_MOC_LITERAL(0, 5),  // "Table"
        QT_MOC_LITERAL(6, 17),  // "coordinates_ready"
        QT_MOC_LITERAL(24, 0),  // ""
        QT_MOC_LITERAL(25, 20),  // "std::vector<QPointF>"
        QT_MOC_LITERAL(46, 11),  // "coordinates"
        QT_MOC_LITERAL(58, 10),  // "seek_frame"
        QT_MOC_LITERAL(69, 5),  // "value"
        QT_MOC_LITERAL(75, 23),  // "save_csv_status_changed"
        QT_MOC_LITERAL(99, 21),  // "skip_to_missing_frame"
        QT_MOC_LITERAL(121, 11),  // "std::string"
        QT_MOC_LITERAL(133, 9),  // "sample_id"
        QT_MOC_LITERAL(143, 5),  // "frame"
        QT_MOC_LITERAL(149, 23),  // "sample_id_table_changed"
        QT_MOC_LITERAL(173, 8),  // "video_id"
        QT_MOC_LITERAL(182, 24),  // "std::vector<std::string>"
        QT_MOC_LITERAL(207, 33),  // "table_datasets_to_tracker_cha..."
        QT_MOC_LITERAL(241, 20),  // "std::vector<Dataset>"
        QT_MOC_LITERAL(262, 8),  // "datasets"
        QT_MOC_LITERAL(271, 23),  // "dataset_cleared_changed"
        QT_MOC_LITERAL(295, 2),  // "id"
        QT_MOC_LITERAL(298, 23),  // "on_video_folder_changed"
        QT_MOC_LITERAL(322, 4),  // "text"
        QT_MOC_LITERAL(327, 21),  // "on_video_path_changed"
        QT_MOC_LITERAL(349, 39),  // "on_skip_to_missing_frame_butt..."
        QT_MOC_LITERAL(389, 36),  // "on_video_display_label_right_..."
        QT_MOC_LITERAL(426, 13),  // "current_frame"
        QT_MOC_LITERAL(440, 11),  // "cv::Point2f"
        QT_MOC_LITERAL(452, 5),  // "point"
        QT_MOC_LITERAL(458, 24),  // "on_coordinates_requested"
        QT_MOC_LITERAL(483, 11),  // "tail_length"
        QT_MOC_LITERAL(495, 19),  // "on_coordinate_ready"
        QT_MOC_LITERAL(515, 33),  // "std::map<std::string,cv::Poin..."
        QT_MOC_LITERAL(549, 20),  // "on_sample_id_changed"
        QT_MOC_LITERAL(570, 5),  // "index"
        QT_MOC_LITERAL(576, 27),  // "on_clear_csv_button_changed"
        QT_MOC_LITERAL(604, 26),  // "on_load_csv_button_changed"
        QT_MOC_LITERAL(631, 26),  // "on_save_csv_button_changed"
        QT_MOC_LITERAL(658, 23),  // "on_total_frames_changed"
        QT_MOC_LITERAL(682, 14),  // "on_fps_changed"
        QT_MOC_LITERAL(697, 28),  // "on_clear_table_cells_changed"
        QT_MOC_LITERAL(726, 38),  // "std::map<std::string,std::vec..."
        QT_MOC_LITERAL(765, 6),  // "frames"
        QT_MOC_LITERAL(772, 36),  // "on_tracker_requests_datasets_..."
        QT_MOC_LITERAL(809, 19),  // "all_videos_selected"
        QT_MOC_LITERAL(829, 28)   // "on_make_coordinates_manually"
    },
    "Table",
    "coordinates_ready",
    "",
    "std::vector<QPointF>",
    "coordinates",
    "seek_frame",
    "value",
    "save_csv_status_changed",
    "skip_to_missing_frame",
    "std::string",
    "sample_id",
    "frame",
    "sample_id_table_changed",
    "video_id",
    "std::vector<std::string>",
    "table_datasets_to_tracker_changed",
    "std::vector<Dataset>",
    "datasets",
    "dataset_cleared_changed",
    "id",
    "on_video_folder_changed",
    "text",
    "on_video_path_changed",
    "on_skip_to_missing_frame_button_clicked",
    "on_video_display_label_right_clicked",
    "current_frame",
    "cv::Point2f",
    "point",
    "on_coordinates_requested",
    "tail_length",
    "on_coordinate_ready",
    "std::map<std::string,cv::Point2f>",
    "on_sample_id_changed",
    "index",
    "on_clear_csv_button_changed",
    "on_load_csv_button_changed",
    "on_save_csv_button_changed",
    "on_total_frames_changed",
    "on_fps_changed",
    "on_clear_table_cells_changed",
    "std::map<std::string,std::vector<int>>",
    "frames",
    "on_tracker_requests_datasets_changed",
    "all_videos_selected",
    "on_make_coordinates_manually"
};
#undef QT_MOC_LITERAL
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_Table[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
      22,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       7,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    1,  146,    2, 0x06,    1 /* Public */,
       5,    1,  149,    2, 0x06,    3 /* Public */,
       7,    1,  152,    2, 0x06,    5 /* Public */,
       8,    2,  155,    2, 0x06,    7 /* Public */,
      12,    2,  160,    2, 0x06,   10 /* Public */,
      15,    1,  165,    2, 0x06,   13 /* Public */,
      18,    1,  168,    2, 0x06,   15 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
      20,    1,  171,    2, 0x0a,   17 /* Public */,
      22,    1,  174,    2, 0x0a,   19 /* Public */,
      23,    0,  177,    2, 0x0a,   21 /* Public */,
      24,    3,  178,    2, 0x0a,   22 /* Public */,
      28,    2,  185,    2, 0x0a,   26 /* Public */,
      30,    3,  190,    2, 0x0a,   29 /* Public */,
      32,    2,  197,    2, 0x0a,   33 /* Public */,
      34,    0,  202,    2, 0x0a,   36 /* Public */,
      35,    1,  203,    2, 0x0a,   37 /* Public */,
      36,    1,  206,    2, 0x0a,   39 /* Public */,
      37,    1,  209,    2, 0x0a,   41 /* Public */,
      38,    1,  212,    2, 0x0a,   43 /* Public */,
      39,    1,  215,    2, 0x0a,   45 /* Public */,
      42,    1,  218,    2, 0x0a,   47 /* Public */,
      44,    1,  221,    2, 0x0a,   49 /* Public */,

 // signals: parameters
    QMetaType::Void, 0x80000000 | 3,    4,
    QMetaType::Void, QMetaType::Int,    6,
    QMetaType::Void, QMetaType::Bool,    6,
    QMetaType::Void, 0x80000000 | 9, QMetaType::Int,   10,   11,
    QMetaType::Void, 0x80000000 | 9, 0x80000000 | 14,   13,   10,
    QMetaType::Void, 0x80000000 | 16,   17,
    QMetaType::Void, 0x80000000 | 9,   19,

 // slots: parameters
    QMetaType::Void, 0x80000000 | 9,   21,
    QMetaType::Void, 0x80000000 | 9,   21,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 9, QMetaType::Int, 0x80000000 | 26,   10,   25,   27,
    QMetaType::Void, QMetaType::Int, QMetaType::Int,   25,   29,
    QMetaType::Void, 0x80000000 | 9, QMetaType::Int, 0x80000000 | 31,   13,   11,    4,
    QMetaType::Void, QMetaType::Int, 0x80000000 | 9,   33,   19,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 9,   21,
    QMetaType::Void, 0x80000000 | 9,   21,
    QMetaType::Void, QMetaType::Int,    6,
    QMetaType::Void, QMetaType::Double,    6,
    QMetaType::Void, 0x80000000 | 40,   41,
    QMetaType::Void, QMetaType::Bool,   43,
    QMetaType::Void, 0x80000000 | 40,   41,

       0        // eod
};

Q_CONSTINIT const QMetaObject Table::staticMetaObject = { {
    QMetaObject::SuperData::link<QAbstractTableModel::staticMetaObject>(),
    qt_meta_stringdata_Table.offsetsAndSizes,
    qt_meta_data_Table,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_Table_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<Table, std::true_type>,
        // method 'coordinates_ready'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::vector<QPointF> &, std::false_type>,
        // method 'seek_frame'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'save_csv_status_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'skip_to_missing_frame'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::string &, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'sample_id_table_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::string &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::vector<std::string> &, std::false_type>,
        // method 'table_datasets_to_tracker_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::vector<Dataset> &, std::false_type>,
        // method 'dataset_cleared_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::string &, std::false_type>,
        // method 'on_video_folder_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::string &, std::false_type>,
        // method 'on_video_path_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::string &, std::false_type>,
        // method 'on_skip_to_missing_frame_button_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_video_display_label_right_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::string &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const int, std::false_type>,
        QtPrivate::TypeAndForceComplete<const cv::Point2f &, std::false_type>,
        // method 'on_coordinates_requested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'on_coordinate_ready'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::string &, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::map<std::string,cv::Point2f> &, std::false_type>,
        // method 'on_sample_id_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::string &, std::false_type>,
        // method 'on_clear_csv_button_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_load_csv_button_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::string &, std::false_type>,
        // method 'on_save_csv_button_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::string &, std::false_type>,
        // method 'on_total_frames_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const int, std::false_type>,
        // method 'on_fps_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const double, std::false_type>,
        // method 'on_clear_table_cells_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::map<std::string,std::vector<int>> &, std::false_type>,
        // method 'on_tracker_requests_datasets_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'on_make_coordinates_manually'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::map<std::string,std::vector<int>> &, std::false_type>
    >,
    nullptr
} };

void Table::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<Table *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->coordinates_ready((*reinterpret_cast< std::add_pointer_t<std::vector<QPointF>>>(_a[1]))); break;
        case 1: _t->seek_frame((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 2: _t->save_csv_status_changed((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 3: _t->skip_to_missing_frame((*reinterpret_cast< std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2]))); break;
        case 4: _t->sample_id_table_changed((*reinterpret_cast< std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<std::vector<std::string>>>(_a[2]))); break;
        case 5: _t->table_datasets_to_tracker_changed((*reinterpret_cast< std::add_pointer_t<std::vector<Dataset>>>(_a[1]))); break;
        case 6: _t->dataset_cleared_changed((*reinterpret_cast< std::add_pointer_t<std::string>>(_a[1]))); break;
        case 7: _t->on_video_folder_changed((*reinterpret_cast< std::add_pointer_t<std::string>>(_a[1]))); break;
        case 8: _t->on_video_path_changed((*reinterpret_cast< std::add_pointer_t<std::string>>(_a[1]))); break;
        case 9: _t->on_skip_to_missing_frame_button_clicked(); break;
        case 10: _t->on_video_display_label_right_clicked((*reinterpret_cast< std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<cv::Point2f>>(_a[3]))); break;
        case 11: _t->on_coordinates_requested((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2]))); break;
        case 12: _t->on_coordinate_ready((*reinterpret_cast< std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<std::map<std::string,cv::Point2f>>>(_a[3]))); break;
        case 13: _t->on_sample_id_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<std::string>>(_a[2]))); break;
        case 14: _t->on_clear_csv_button_changed(); break;
        case 15: _t->on_load_csv_button_changed((*reinterpret_cast< std::add_pointer_t<std::string>>(_a[1]))); break;
        case 16: _t->on_save_csv_button_changed((*reinterpret_cast< std::add_pointer_t<std::string>>(_a[1]))); break;
        case 17: _t->on_total_frames_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 18: _t->on_fps_changed((*reinterpret_cast< std::add_pointer_t<double>>(_a[1]))); break;
        case 19: _t->on_clear_table_cells_changed((*reinterpret_cast< std::add_pointer_t<std::map<std::string,std::vector<int>>>>(_a[1]))); break;
        case 20: _t->on_tracker_requests_datasets_changed((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 21: _t->on_make_coordinates_manually((*reinterpret_cast< std::add_pointer_t<std::map<std::string,std::vector<int>>>>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (Table::*)(const std::vector<QPointF> & );
            if (_t _q_method = &Table::coordinates_ready; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (Table::*)(int );
            if (_t _q_method = &Table::seek_frame; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (Table::*)(bool );
            if (_t _q_method = &Table::save_csv_status_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (Table::*)(const std::string & , int );
            if (_t _q_method = &Table::skip_to_missing_frame; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (Table::*)(const std::string & , const std::vector<std::string> & );
            if (_t _q_method = &Table::sample_id_table_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (Table::*)(const std::vector<Dataset> & );
            if (_t _q_method = &Table::table_datasets_to_tracker_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (Table::*)(const std::string & );
            if (_t _q_method = &Table::dataset_cleared_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 6;
                return;
            }
        }
    }
}

const QMetaObject *Table::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Table::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_Table.stringdata0))
        return static_cast<void*>(this);
    return QAbstractTableModel::qt_metacast(_clname);
}

int Table::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QAbstractTableModel::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 22)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 22;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 22)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 22;
    }
    return _id;
}

// SIGNAL 0
void Table::coordinates_ready(const std::vector<QPointF> & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void Table::seek_frame(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void Table::save_csv_status_changed(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void Table::skip_to_missing_frame(const std::string & _t1, int _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void Table::sample_id_table_changed(const std::string & _t1, const std::vector<std::string> & _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}

// SIGNAL 5
void Table::table_datasets_to_tracker_changed(const std::vector<Dataset> & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}

// SIGNAL 6
void Table::dataset_cleared_changed(const std::string & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
