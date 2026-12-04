/****************************************************************************
** Meta object code from reading C++ file 'table.hpp'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../include/quappo/table/table.hpp"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'table.hpp' doesn't include <QObject>."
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
struct qt_meta_tag_ZN5TableE_t {};
} // unnamed namespace

template <> constexpr inline auto Table::qt_create_metaobjectdata<qt_meta_tag_ZN5TableE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "Table",
        "coordinates_ready",
        "",
        "std::map<std::string,std::vector<QPointF>>",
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
        "missing_data_count_changed",
        "std::size_t",
        "count",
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
        "on_sample_added_changed",
        "place_right",
        "on_sample_removed_changed",
        "on_clear_csv_button_changed",
        "on_load_csv_button_changed",
        "on_save_csv_button_changed",
        "on_total_frames_changed",
        "on_fps_changed",
        "on_clear_table_cells_changed",
        "std::map<std::string,std::vector<int>>",
        "frames",
        "on_tracker_request_datasets_changed",
        "on_tracker_request_dataset_changed",
        "on_make_coordinates_manually"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'coordinates_ready'
        QtMocHelpers::SignalData<void(const std::map<std::string,std::vector<QPointF>> &)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 },
        }}),
        // Signal 'seek_frame'
        QtMocHelpers::SignalData<void(int)>(5, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 6 },
        }}),
        // Signal 'save_csv_status_changed'
        QtMocHelpers::SignalData<void(bool)>(7, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 6 },
        }}),
        // Signal 'skip_to_missing_frame'
        QtMocHelpers::SignalData<void(const std::string &, int)>(8, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 9, 10 }, { QMetaType::Int, 11 },
        }}),
        // Signal 'sample_id_table_changed'
        QtMocHelpers::SignalData<void(const std::string &, const std::vector<std::string> &)>(12, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 9, 13 }, { 0x80000000 | 14, 10 },
        }}),
        // Signal 'table_datasets_to_tracker_changed'
        QtMocHelpers::SignalData<void(const std::vector<Dataset> &)>(15, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 16, 17 },
        }}),
        // Signal 'dataset_cleared_changed'
        QtMocHelpers::SignalData<void(const std::string &)>(18, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 9, 19 },
        }}),
        // Signal 'missing_data_count_changed'
        QtMocHelpers::SignalData<void(std::size_t)>(20, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 21, 22 },
        }}),
        // Slot 'on_video_folder_changed'
        QtMocHelpers::SlotData<void(const std::string &)>(23, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 9, 24 },
        }}),
        // Slot 'on_video_path_changed'
        QtMocHelpers::SlotData<void(const std::string &)>(25, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 9, 24 },
        }}),
        // Slot 'on_skip_to_missing_frame_button_clicked'
        QtMocHelpers::SlotData<void()>(26, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'on_video_display_label_right_clicked'
        QtMocHelpers::SlotData<void(const std::string &, const int, const cv::Point2f &)>(27, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 9, 10 }, { QMetaType::Int, 28 }, { 0x80000000 | 29, 30 },
        }}),
        // Slot 'on_coordinates_requested'
        QtMocHelpers::SlotData<void(int, int)>(31, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 28 }, { QMetaType::Int, 32 },
        }}),
        // Slot 'on_coordinate_ready'
        QtMocHelpers::SlotData<void(const std::string &, int, const std::map<std::string,cv::Point2f> &)>(33, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 9, 13 }, { QMetaType::Int, 11 }, { 0x80000000 | 34, 4 },
        }}),
        // Slot 'on_sample_id_changed'
        QtMocHelpers::SlotData<void(int, const std::string &)>(35, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 36 }, { 0x80000000 | 9, 19 },
        }}),
        // Slot 'on_sample_added_changed'
        QtMocHelpers::SlotData<void(int, bool)>(37, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 36 }, { QMetaType::Bool, 38 },
        }}),
        // Slot 'on_sample_removed_changed'
        QtMocHelpers::SlotData<void(int)>(39, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 36 },
        }}),
        // Slot 'on_clear_csv_button_changed'
        QtMocHelpers::SlotData<void()>(40, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'on_load_csv_button_changed'
        QtMocHelpers::SlotData<void(const std::string &)>(41, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 9, 24 },
        }}),
        // Slot 'on_save_csv_button_changed'
        QtMocHelpers::SlotData<void(const std::string &)>(42, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 9, 24 },
        }}),
        // Slot 'on_total_frames_changed'
        QtMocHelpers::SlotData<void(const int)>(43, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 6 },
        }}),
        // Slot 'on_fps_changed'
        QtMocHelpers::SlotData<void(const double)>(44, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Double, 6 },
        }}),
        // Slot 'on_clear_table_cells_changed'
        QtMocHelpers::SlotData<void(const std::map<std::string,std::vector<int>> &)>(45, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 46, 47 },
        }}),
        // Slot 'on_tracker_request_datasets_changed'
        QtMocHelpers::SlotData<void()>(48, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'on_tracker_request_dataset_changed'
        QtMocHelpers::SlotData<void(const std::string &)>(49, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 9, 19 },
        }}),
        // Slot 'on_make_coordinates_manually'
        QtMocHelpers::SlotData<void(const std::map<std::string,std::vector<int>> &)>(50, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 46, 47 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<Table, qt_meta_tag_ZN5TableE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject Table::staticMetaObject = { {
    QMetaObject::SuperData::link<QAbstractTableModel::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN5TableE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN5TableE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN5TableE_t>.metaTypes,
    nullptr
} };

void Table::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<Table *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->coordinates_ready((*reinterpret_cast<std::add_pointer_t<std::map<std::string,std::vector<QPointF>>>>(_a[1]))); break;
        case 1: _t->seek_frame((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 2: _t->save_csv_status_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 3: _t->skip_to_missing_frame((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2]))); break;
        case 4: _t->sample_id_table_changed((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<std::vector<std::string>>>(_a[2]))); break;
        case 5: _t->table_datasets_to_tracker_changed((*reinterpret_cast<std::add_pointer_t<std::vector<Dataset>>>(_a[1]))); break;
        case 6: _t->dataset_cleared_changed((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1]))); break;
        case 7: _t->missing_data_count_changed((*reinterpret_cast<std::add_pointer_t<std::size_t>>(_a[1]))); break;
        case 8: _t->on_video_folder_changed((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1]))); break;
        case 9: _t->on_video_path_changed((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1]))); break;
        case 10: _t->on_skip_to_missing_frame_button_clicked(); break;
        case 11: _t->on_video_display_label_right_clicked((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<cv::Point2f>>(_a[3]))); break;
        case 12: _t->on_coordinates_requested((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2]))); break;
        case 13: _t->on_coordinate_ready((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<std::map<std::string,cv::Point2f>>>(_a[3]))); break;
        case 14: _t->on_sample_id_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<std::string>>(_a[2]))); break;
        case 15: _t->on_sample_added_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2]))); break;
        case 16: _t->on_sample_removed_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 17: _t->on_clear_csv_button_changed(); break;
        case 18: _t->on_load_csv_button_changed((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1]))); break;
        case 19: _t->on_save_csv_button_changed((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1]))); break;
        case 20: _t->on_total_frames_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 21: _t->on_fps_changed((*reinterpret_cast<std::add_pointer_t<double>>(_a[1]))); break;
        case 22: _t->on_clear_table_cells_changed((*reinterpret_cast<std::add_pointer_t<std::map<std::string,std::vector<int>>>>(_a[1]))); break;
        case 23: _t->on_tracker_request_datasets_changed(); break;
        case 24: _t->on_tracker_request_dataset_changed((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1]))); break;
        case 25: _t->on_make_coordinates_manually((*reinterpret_cast<std::add_pointer_t<std::map<std::string,std::vector<int>>>>(_a[1]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (Table::*)(const std::map<std::string,std::vector<QPointF>> & )>(_a, &Table::coordinates_ready, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (Table::*)(int )>(_a, &Table::seek_frame, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (Table::*)(bool )>(_a, &Table::save_csv_status_changed, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (Table::*)(const std::string & , int )>(_a, &Table::skip_to_missing_frame, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (Table::*)(const std::string & , const std::vector<std::string> & )>(_a, &Table::sample_id_table_changed, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (Table::*)(const std::vector<Dataset> & )>(_a, &Table::table_datasets_to_tracker_changed, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (Table::*)(const std::string & )>(_a, &Table::dataset_cleared_changed, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (Table::*)(std::size_t )>(_a, &Table::missing_data_count_changed, 7))
            return;
    }
}

const QMetaObject *Table::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Table::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN5TableE_t>.strings))
        return static_cast<void*>(this);
    return QAbstractTableModel::qt_metacast(_clname);
}

int Table::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QAbstractTableModel::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 26)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 26;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 26)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 26;
    }
    return _id;
}

// SIGNAL 0
void Table::coordinates_ready(const std::map<std::string,std::vector<QPointF>> & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1);
}

// SIGNAL 1
void Table::seek_frame(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1);
}

// SIGNAL 2
void Table::save_csv_status_changed(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 2, nullptr, _t1);
}

// SIGNAL 3
void Table::skip_to_missing_frame(const std::string & _t1, int _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 3, nullptr, _t1, _t2);
}

// SIGNAL 4
void Table::sample_id_table_changed(const std::string & _t1, const std::vector<std::string> & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 4, nullptr, _t1, _t2);
}

// SIGNAL 5
void Table::table_datasets_to_tracker_changed(const std::vector<Dataset> & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 5, nullptr, _t1);
}

// SIGNAL 6
void Table::dataset_cleared_changed(const std::string & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 6, nullptr, _t1);
}

// SIGNAL 7
void Table::missing_data_count_changed(std::size_t _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 7, nullptr, _t1);
}
QT_WARNING_POP
