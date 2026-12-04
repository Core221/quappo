/****************************************************************************
** Meta object code from reading C++ file 'gui_mask.hpp'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../include/quappo/gui/gui_mask.hpp"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'gui_mask.hpp' doesn't include <QObject>."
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
struct qt_meta_tag_ZN7GuiMaskE_t {};
} // unnamed namespace

template <> constexpr inline auto GuiMask::qt_create_metaobjectdata<qt_meta_tag_ZN7GuiMaskE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "GuiMask",
        "hue_min_changed",
        "",
        "value",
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
        "std::string",
        "background_frame_value_changed",
        "pipette_button_clicked",
        "rectangle_button_clicked",
        "seek_frame",
        "on_hue_min_edit_editingFinished",
        "on_hue_max_edit_editingFinished",
        "hue_min_slider_changed",
        "hue_max_slider_changed",
        "on_saturation_min_edit_editingFinished",
        "on_saturation_max_edit_editingFinished",
        "saturation_min_slider_changed",
        "saturation_max_slider_changed",
        "on_value_min_edit_editingFinished",
        "on_value_max_edit_editingFinished",
        "value_min_slider_changed",
        "value_max_slider_changed",
        "on_median_filter_checkbox_stateChanged",
        "state",
        "on_median_filter_slider_valueChanged",
        "on_median_filter_size_edit_editingFinished",
        "on_gaussian_filter_checkbox_stateChanged",
        "on_gaussian_filter_slider_valueChanged",
        "on_gaussian_filter_size_edit_editingFinished",
        "on_opening_checkbox_stateChanged",
        "on_opening_slider_valueChanged",
        "on_opening_size_edit_editingFinished",
        "on_closing_checkbox_stateChanged",
        "on_closing_slider_valueChanged",
        "on_closing_size_edit_editingFinished",
        "on_size_checkbox_stateChanged",
        "on_size_height_edit_editingFinished",
        "on_size_width_edit_editingFinished",
        "on_size_tolerance_slider_valueChanged",
        "on_size_tolerance_edit_editingFinished",
        "on_video_slider_sliderReleased",
        "on_background_image_edit_editingFinished",
        "on_background_frame_edit_editingFinished",
        "on_pipette_button_clicked",
        "on_hsv_reset_button_clicked",
        "on_rectangle_button_clicked",
        "on_background_browse_button_clicked",
        "on_no_background_radio_button_clicked",
        "on_image_background_radio_button_clicked",
        "on_frame_background_radio_button_clicked",
        "on_ok_button_clicked",
        "on_reset_settings_button_clicked",
        "on_current_frame_changed",
        "on_total_frames_changed",
        "on_mask_settings_requested"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'hue_min_changed'
        QtMocHelpers::SignalData<void(int)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'hue_max_changed'
        QtMocHelpers::SignalData<void(int)>(4, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'saturation_min_changed'
        QtMocHelpers::SignalData<void(int)>(5, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'saturation_max_changed'
        QtMocHelpers::SignalData<void(int)>(6, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'value_min_changed'
        QtMocHelpers::SignalData<void(int)>(7, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'value_max_changed'
        QtMocHelpers::SignalData<void(int)>(8, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'median_filter_selected_changed'
        QtMocHelpers::SignalData<void(bool)>(9, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 3 },
        }}),
        // Signal 'median_filter_value_changed'
        QtMocHelpers::SignalData<void(int)>(10, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'gaussian_filter_selected_changed'
        QtMocHelpers::SignalData<void(bool)>(11, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 3 },
        }}),
        // Signal 'gaussian_filter_value_changed'
        QtMocHelpers::SignalData<void(int)>(12, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'opening_selected_changed'
        QtMocHelpers::SignalData<void(bool)>(13, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 3 },
        }}),
        // Signal 'opening_value_changed'
        QtMocHelpers::SignalData<void(int)>(14, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'closing_selected_changed'
        QtMocHelpers::SignalData<void(bool)>(15, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 3 },
        }}),
        // Signal 'closing_value_changed'
        QtMocHelpers::SignalData<void(int)>(16, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'size_selected_changed'
        QtMocHelpers::SignalData<void(bool)>(17, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 3 },
        }}),
        // Signal 'size_height_value_changed'
        QtMocHelpers::SignalData<void(int)>(18, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'size_width_value_changed'
        QtMocHelpers::SignalData<void(int)>(19, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'size_tolerance_value_changed'
        QtMocHelpers::SignalData<void(int)>(20, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'background_mode_changed'
        QtMocHelpers::SignalData<void(int)>(21, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 22 },
        }}),
        // Signal 'background_image_value_changed'
        QtMocHelpers::SignalData<void(const std::string &)>(23, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 24, 3 },
        }}),
        // Signal 'background_frame_value_changed'
        QtMocHelpers::SignalData<void(int)>(25, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'pipette_button_clicked'
        QtMocHelpers::SignalData<void()>(26, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'rectangle_button_clicked'
        QtMocHelpers::SignalData<void()>(27, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'seek_frame'
        QtMocHelpers::SignalData<void(int)>(28, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Slot 'on_hue_min_edit_editingFinished'
        QtMocHelpers::SlotData<void()>(29, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_hue_max_edit_editingFinished'
        QtMocHelpers::SlotData<void()>(30, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'hue_min_slider_changed'
        QtMocHelpers::SlotData<void(int)>(31, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Slot 'hue_max_slider_changed'
        QtMocHelpers::SlotData<void(int)>(32, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Slot 'on_saturation_min_edit_editingFinished'
        QtMocHelpers::SlotData<void()>(33, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_saturation_max_edit_editingFinished'
        QtMocHelpers::SlotData<void()>(34, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'saturation_min_slider_changed'
        QtMocHelpers::SlotData<void(int)>(35, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Slot 'saturation_max_slider_changed'
        QtMocHelpers::SlotData<void(int)>(36, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Slot 'on_value_min_edit_editingFinished'
        QtMocHelpers::SlotData<void()>(37, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_value_max_edit_editingFinished'
        QtMocHelpers::SlotData<void()>(38, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'value_min_slider_changed'
        QtMocHelpers::SlotData<void(int)>(39, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Slot 'value_max_slider_changed'
        QtMocHelpers::SlotData<void(int)>(40, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Slot 'on_median_filter_checkbox_stateChanged'
        QtMocHelpers::SlotData<void(int)>(41, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 42 },
        }}),
        // Slot 'on_median_filter_slider_valueChanged'
        QtMocHelpers::SlotData<void(int)>(43, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Slot 'on_median_filter_size_edit_editingFinished'
        QtMocHelpers::SlotData<void()>(44, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_gaussian_filter_checkbox_stateChanged'
        QtMocHelpers::SlotData<void(int)>(45, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 42 },
        }}),
        // Slot 'on_gaussian_filter_slider_valueChanged'
        QtMocHelpers::SlotData<void(int)>(46, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Slot 'on_gaussian_filter_size_edit_editingFinished'
        QtMocHelpers::SlotData<void()>(47, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_opening_checkbox_stateChanged'
        QtMocHelpers::SlotData<void(int)>(48, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 42 },
        }}),
        // Slot 'on_opening_slider_valueChanged'
        QtMocHelpers::SlotData<void(int)>(49, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Slot 'on_opening_size_edit_editingFinished'
        QtMocHelpers::SlotData<void()>(50, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_closing_checkbox_stateChanged'
        QtMocHelpers::SlotData<void(int)>(51, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 42 },
        }}),
        // Slot 'on_closing_slider_valueChanged'
        QtMocHelpers::SlotData<void(int)>(52, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Slot 'on_closing_size_edit_editingFinished'
        QtMocHelpers::SlotData<void()>(53, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_size_checkbox_stateChanged'
        QtMocHelpers::SlotData<void(int)>(54, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 42 },
        }}),
        // Slot 'on_size_height_edit_editingFinished'
        QtMocHelpers::SlotData<void()>(55, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_size_width_edit_editingFinished'
        QtMocHelpers::SlotData<void()>(56, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_size_tolerance_slider_valueChanged'
        QtMocHelpers::SlotData<void(int)>(57, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Slot 'on_size_tolerance_edit_editingFinished'
        QtMocHelpers::SlotData<void()>(58, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_video_slider_sliderReleased'
        QtMocHelpers::SlotData<void()>(59, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_background_image_edit_editingFinished'
        QtMocHelpers::SlotData<void()>(60, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_background_frame_edit_editingFinished'
        QtMocHelpers::SlotData<void()>(61, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_pipette_button_clicked'
        QtMocHelpers::SlotData<void()>(62, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_hsv_reset_button_clicked'
        QtMocHelpers::SlotData<void()>(63, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_rectangle_button_clicked'
        QtMocHelpers::SlotData<void()>(64, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_background_browse_button_clicked'
        QtMocHelpers::SlotData<void()>(65, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_no_background_radio_button_clicked'
        QtMocHelpers::SlotData<void()>(66, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_image_background_radio_button_clicked'
        QtMocHelpers::SlotData<void()>(67, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_frame_background_radio_button_clicked'
        QtMocHelpers::SlotData<void()>(68, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_ok_button_clicked'
        QtMocHelpers::SlotData<void()>(69, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_reset_settings_button_clicked'
        QtMocHelpers::SlotData<void()>(70, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_current_frame_changed'
        QtMocHelpers::SlotData<void(int)>(71, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Slot 'on_total_frames_changed'
        QtMocHelpers::SlotData<void(int)>(72, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Slot 'on_mask_settings_requested'
        QtMocHelpers::SlotData<void()>(73, 2, QMC::AccessPublic, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<GuiMask, qt_meta_tag_ZN7GuiMaskE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject GuiMask::staticMetaObject = { {
    QMetaObject::SuperData::link<QDialog::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN7GuiMaskE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN7GuiMaskE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN7GuiMaskE_t>.metaTypes,
    nullptr
} };

void GuiMask::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<GuiMask *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->hue_min_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 1: _t->hue_max_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 2: _t->saturation_min_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 3: _t->saturation_max_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 4: _t->value_min_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 5: _t->value_max_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 6: _t->median_filter_selected_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 7: _t->median_filter_value_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 8: _t->gaussian_filter_selected_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 9: _t->gaussian_filter_value_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 10: _t->opening_selected_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 11: _t->opening_value_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 12: _t->closing_selected_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 13: _t->closing_value_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 14: _t->size_selected_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 15: _t->size_height_value_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 16: _t->size_width_value_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 17: _t->size_tolerance_value_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 18: _t->background_mode_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 19: _t->background_image_value_changed((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1]))); break;
        case 20: _t->background_frame_value_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 21: _t->pipette_button_clicked(); break;
        case 22: _t->rectangle_button_clicked(); break;
        case 23: _t->seek_frame((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 24: _t->on_hue_min_edit_editingFinished(); break;
        case 25: _t->on_hue_max_edit_editingFinished(); break;
        case 26: _t->hue_min_slider_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 27: _t->hue_max_slider_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 28: _t->on_saturation_min_edit_editingFinished(); break;
        case 29: _t->on_saturation_max_edit_editingFinished(); break;
        case 30: _t->saturation_min_slider_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 31: _t->saturation_max_slider_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 32: _t->on_value_min_edit_editingFinished(); break;
        case 33: _t->on_value_max_edit_editingFinished(); break;
        case 34: _t->value_min_slider_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 35: _t->value_max_slider_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 36: _t->on_median_filter_checkbox_stateChanged((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 37: _t->on_median_filter_slider_valueChanged((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 38: _t->on_median_filter_size_edit_editingFinished(); break;
        case 39: _t->on_gaussian_filter_checkbox_stateChanged((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 40: _t->on_gaussian_filter_slider_valueChanged((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 41: _t->on_gaussian_filter_size_edit_editingFinished(); break;
        case 42: _t->on_opening_checkbox_stateChanged((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 43: _t->on_opening_slider_valueChanged((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 44: _t->on_opening_size_edit_editingFinished(); break;
        case 45: _t->on_closing_checkbox_stateChanged((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 46: _t->on_closing_slider_valueChanged((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 47: _t->on_closing_size_edit_editingFinished(); break;
        case 48: _t->on_size_checkbox_stateChanged((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 49: _t->on_size_height_edit_editingFinished(); break;
        case 50: _t->on_size_width_edit_editingFinished(); break;
        case 51: _t->on_size_tolerance_slider_valueChanged((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 52: _t->on_size_tolerance_edit_editingFinished(); break;
        case 53: _t->on_video_slider_sliderReleased(); break;
        case 54: _t->on_background_image_edit_editingFinished(); break;
        case 55: _t->on_background_frame_edit_editingFinished(); break;
        case 56: _t->on_pipette_button_clicked(); break;
        case 57: _t->on_hsv_reset_button_clicked(); break;
        case 58: _t->on_rectangle_button_clicked(); break;
        case 59: _t->on_background_browse_button_clicked(); break;
        case 60: _t->on_no_background_radio_button_clicked(); break;
        case 61: _t->on_image_background_radio_button_clicked(); break;
        case 62: _t->on_frame_background_radio_button_clicked(); break;
        case 63: _t->on_ok_button_clicked(); break;
        case 64: _t->on_reset_settings_button_clicked(); break;
        case 65: _t->on_current_frame_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 66: _t->on_total_frames_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 67: _t->on_mask_settings_requested(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (GuiMask::*)(int )>(_a, &GuiMask::hue_min_changed, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMask::*)(int )>(_a, &GuiMask::hue_max_changed, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMask::*)(int )>(_a, &GuiMask::saturation_min_changed, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMask::*)(int )>(_a, &GuiMask::saturation_max_changed, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMask::*)(int )>(_a, &GuiMask::value_min_changed, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMask::*)(int )>(_a, &GuiMask::value_max_changed, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMask::*)(bool )>(_a, &GuiMask::median_filter_selected_changed, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMask::*)(int )>(_a, &GuiMask::median_filter_value_changed, 7))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMask::*)(bool )>(_a, &GuiMask::gaussian_filter_selected_changed, 8))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMask::*)(int )>(_a, &GuiMask::gaussian_filter_value_changed, 9))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMask::*)(bool )>(_a, &GuiMask::opening_selected_changed, 10))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMask::*)(int )>(_a, &GuiMask::opening_value_changed, 11))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMask::*)(bool )>(_a, &GuiMask::closing_selected_changed, 12))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMask::*)(int )>(_a, &GuiMask::closing_value_changed, 13))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMask::*)(bool )>(_a, &GuiMask::size_selected_changed, 14))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMask::*)(int )>(_a, &GuiMask::size_height_value_changed, 15))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMask::*)(int )>(_a, &GuiMask::size_width_value_changed, 16))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMask::*)(int )>(_a, &GuiMask::size_tolerance_value_changed, 17))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMask::*)(int )>(_a, &GuiMask::background_mode_changed, 18))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMask::*)(const std::string & )>(_a, &GuiMask::background_image_value_changed, 19))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMask::*)(int )>(_a, &GuiMask::background_frame_value_changed, 20))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMask::*)()>(_a, &GuiMask::pipette_button_clicked, 21))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMask::*)()>(_a, &GuiMask::rectangle_button_clicked, 22))
            return;
        if (QtMocHelpers::indexOfMethod<void (GuiMask::*)(int )>(_a, &GuiMask::seek_frame, 23))
            return;
    }
}

const QMetaObject *GuiMask::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *GuiMask::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN7GuiMaskE_t>.strings))
        return static_cast<void*>(this);
    return QDialog::qt_metacast(_clname);
}

int GuiMask::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 68)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 68;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 68)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 68;
    }
    return _id;
}

// SIGNAL 0
void GuiMask::hue_min_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1);
}

// SIGNAL 1
void GuiMask::hue_max_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1);
}

// SIGNAL 2
void GuiMask::saturation_min_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 2, nullptr, _t1);
}

// SIGNAL 3
void GuiMask::saturation_max_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 3, nullptr, _t1);
}

// SIGNAL 4
void GuiMask::value_min_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 4, nullptr, _t1);
}

// SIGNAL 5
void GuiMask::value_max_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 5, nullptr, _t1);
}

// SIGNAL 6
void GuiMask::median_filter_selected_changed(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 6, nullptr, _t1);
}

// SIGNAL 7
void GuiMask::median_filter_value_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 7, nullptr, _t1);
}

// SIGNAL 8
void GuiMask::gaussian_filter_selected_changed(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 8, nullptr, _t1);
}

// SIGNAL 9
void GuiMask::gaussian_filter_value_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 9, nullptr, _t1);
}

// SIGNAL 10
void GuiMask::opening_selected_changed(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 10, nullptr, _t1);
}

// SIGNAL 11
void GuiMask::opening_value_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 11, nullptr, _t1);
}

// SIGNAL 12
void GuiMask::closing_selected_changed(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 12, nullptr, _t1);
}

// SIGNAL 13
void GuiMask::closing_value_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 13, nullptr, _t1);
}

// SIGNAL 14
void GuiMask::size_selected_changed(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 14, nullptr, _t1);
}

// SIGNAL 15
void GuiMask::size_height_value_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 15, nullptr, _t1);
}

// SIGNAL 16
void GuiMask::size_width_value_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 16, nullptr, _t1);
}

// SIGNAL 17
void GuiMask::size_tolerance_value_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 17, nullptr, _t1);
}

// SIGNAL 18
void GuiMask::background_mode_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 18, nullptr, _t1);
}

// SIGNAL 19
void GuiMask::background_image_value_changed(const std::string & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 19, nullptr, _t1);
}

// SIGNAL 20
void GuiMask::background_frame_value_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 20, nullptr, _t1);
}

// SIGNAL 21
void GuiMask::pipette_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 21, nullptr);
}

// SIGNAL 22
void GuiMask::rectangle_button_clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 22, nullptr);
}

// SIGNAL 23
void GuiMask::seek_frame(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 23, nullptr, _t1);
}
QT_WARNING_POP
