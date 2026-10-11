/****************************************************************************
** Meta object code from reading C++ file 'table.hpp'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../include/quappo/table.hpp"
#include <QtCore/qmetatype.h>
#include <QtCore/QList>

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
        "QList<QPointF>",
        "coordinates",
        "seek_frame",
        "value",
        "save_csv_status_changed",
        "skip_to_missing_frame",
        "sample_id",
        "frame",
        "sample_id_table_changed",
        "video_id",
        "std::vector<QString>",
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
        "QPointF",
        "point",
        "on_coordinates_requested",
        "tail_length",
        "on_coordinate_ready",
        "QHash<QString,QPointF>",
        "on_sample_id_changed",
        "index",
        "on_clear_csv_button_changed",
        "on_load_csv_button_changed",
        "on_save_csv_button_changed",
        "on_total_frames_changed",
        "on_fps_changed",
        "on_clear_table_cells_changed",
        "QHash<QString,QList<int>>",
        "frames",
        "on_tracker_requests_datasets_changed",
        "all_videos_selected",
        "on_make_coordinates_manually"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'coordinates_ready'
        QtMocHelpers::SignalData<void(const QVector<QPointF> &)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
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
        QtMocHelpers::SignalData<void(const QString &, int)>(8, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 9 }, { QMetaType::Int, 10 },
        }}),
        // Signal 'sample_id_table_changed'
        QtMocHelpers::SignalData<void(const QString &, const std::vector<QString> &)>(11, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 12 }, { 0x80000000 | 13, 9 },
        }}),
        // Signal 'table_datasets_to_tracker_changed'
        QtMocHelpers::SignalData<void(const std::vector<Dataset> &)>(14, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 15, 16 },
        }}),
        // Signal 'dataset_cleared_changed'
        QtMocHelpers::SignalData<void(const QString &)>(17, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 18 },
        }}),
        // Slot 'on_video_folder_changed'
        QtMocHelpers::SlotData<void(const QString &)>(19, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 20 },
        }}),
        // Slot 'on_video_path_changed'
        QtMocHelpers::SlotData<void(const QString &)>(21, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 20 },
        }}),
        // Slot 'on_skip_to_missing_frame_button_clicked'
        QtMocHelpers::SlotData<void()>(22, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'on_video_display_label_right_clicked'
        QtMocHelpers::SlotData<void(const QString &, const int, const QPointF &)>(23, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 9 }, { QMetaType::Int, 24 }, { 0x80000000 | 25, 26 },
        }}),
        // Slot 'on_coordinates_requested'
        QtMocHelpers::SlotData<void(int, int)>(27, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 24 }, { QMetaType::Int, 28 },
        }}),
        // Slot 'on_coordinate_ready'
        QtMocHelpers::SlotData<void(const QString &, int, const QHash<QString,QPointF> &)>(29, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 12 }, { QMetaType::Int, 10 }, { 0x80000000 | 30, 4 },
        }}),
        // Slot 'on_sample_id_changed'
        QtMocHelpers::SlotData<void(int, const QString &)>(31, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 32 }, { QMetaType::QString, 18 },
        }}),
        // Slot 'on_clear_csv_button_changed'
        QtMocHelpers::SlotData<void()>(33, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'on_load_csv_button_changed'
        QtMocHelpers::SlotData<void(const QString &)>(34, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 20 },
        }}),
        // Slot 'on_save_csv_button_changed'
        QtMocHelpers::SlotData<void(const QString &)>(35, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 20 },
        }}),
        // Slot 'on_total_frames_changed'
        QtMocHelpers::SlotData<void(const int)>(36, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 6 },
        }}),
        // Slot 'on_fps_changed'
        QtMocHelpers::SlotData<void(const double)>(37, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Double, 6 },
        }}),
        // Slot 'on_clear_table_cells_changed'
        QtMocHelpers::SlotData<void(const QHash<QString,QVector<int>> &)>(38, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 39, 40 },
        }}),
        // Slot 'on_tracker_requests_datasets_changed'
        QtMocHelpers::SlotData<void(bool)>(41, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 42 },
        }}),
        // Slot 'on_make_coordinates_manually'
        QtMocHelpers::SlotData<void(const QHash<QString,QVector<int>> &)>(43, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 39, 40 },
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
        case 0: _t->coordinates_ready((*reinterpret_cast<std::add_pointer_t<QList<QPointF>>>(_a[1]))); break;
        case 1: _t->seek_frame((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 2: _t->save_csv_status_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 3: _t->skip_to_missing_frame((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2]))); break;
        case 4: _t->sample_id_table_changed((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<std::vector<QString>>>(_a[2]))); break;
        case 5: _t->table_datasets_to_tracker_changed((*reinterpret_cast<std::add_pointer_t<std::vector<Dataset>>>(_a[1]))); break;
        case 6: _t->dataset_cleared_changed((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 7: _t->on_video_folder_changed((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 8: _t->on_video_path_changed((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 9: _t->on_skip_to_missing_frame_button_clicked(); break;
        case 10: _t->on_video_display_label_right_clicked((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QPointF>>(_a[3]))); break;
        case 11: _t->on_coordinates_requested((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2]))); break;
        case 12: _t->on_coordinate_ready((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QHash<QString,QPointF>>>(_a[3]))); break;
        case 13: _t->on_sample_id_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 14: _t->on_clear_csv_button_changed(); break;
        case 15: _t->on_load_csv_button_changed((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 16: _t->on_save_csv_button_changed((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 17: _t->on_total_frames_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 18: _t->on_fps_changed((*reinterpret_cast<std::add_pointer_t<double>>(_a[1]))); break;
        case 19: _t->on_clear_table_cells_changed((*reinterpret_cast<std::add_pointer_t<QHash<QString,QList<int>>>>(_a[1]))); break;
        case 20: _t->on_tracker_requests_datasets_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 21: _t->on_make_coordinates_manually((*reinterpret_cast<std::add_pointer_t<QHash<QString,QList<int>>>>(_a[1]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (Table::*)(const QVector<QPointF> & )>(_a, &Table::coordinates_ready, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (Table::*)(int )>(_a, &Table::seek_frame, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (Table::*)(bool )>(_a, &Table::save_csv_status_changed, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (Table::*)(const QString & , int )>(_a, &Table::skip_to_missing_frame, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (Table::*)(const QString & , const std::vector<QString> & )>(_a, &Table::sample_id_table_changed, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (Table::*)(const std::vector<Dataset> & )>(_a, &Table::table_datasets_to_tracker_changed, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (Table::*)(const QString & )>(_a, &Table::dataset_cleared_changed, 6))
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
        if (_id < 22)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 22;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 22)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 22;
    }
    return _id;
}

// SIGNAL 0
void Table::coordinates_ready(const QVector<QPointF> & _t1)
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
void Table::skip_to_missing_frame(const QString & _t1, int _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 3, nullptr, _t1, _t2);
}

// SIGNAL 4
void Table::sample_id_table_changed(const QString & _t1, const std::vector<QString> & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 4, nullptr, _t1, _t2);
}

// SIGNAL 5
void Table::table_datasets_to_tracker_changed(const std::vector<Dataset> & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 5, nullptr, _t1);
}

// SIGNAL 6
void Table::dataset_cleared_changed(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 6, nullptr, _t1);
}
QT_WARNING_POP
