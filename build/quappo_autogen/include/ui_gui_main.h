/********************************************************************************
** Form generated from reading UI file 'gui_main.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_GUI_MAIN_H
#define UI_GUI_MAIN_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTableView>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "quappo/gui/clickable_slider.hpp"
#include "quappo/gui/video_label.hpp"
#include "quappo/gui/zoom_label.hpp"

QT_BEGIN_NAMESPACE

class Ui_GuiMain
{
public:
    QAction *actionDark_Mode;
    QAction *actionDark_Mode_2;
    QAction *actionDark_Mode_3;
    QAction *actionPlay_Intro_again;
    QAction *actionNew;
    QAction *actionOpen_Video;
    QAction *actionSave_As;
    QAction *actionExit;
    QAction *actionUndo;
    QAction *actionRedo;
    QAction *actionCut;
    QAction *actionSave_CSV_As;
    QAction *actionRecent_Files;
    QAction *actionExit_2;
    QAction *actionSelect_All;
    QAction *actionAdd_Sample;
    QAction *actionRemove_Sample;
    QAction *actionPoint;
    QAction *actionRectangle;
    QAction *actionPipette;
    QWidget *central_widget;
    QGridLayout *main_layout;
    QGridLayout *tracker_layout;
    QLineEdit *tail_edit;
    QLabel *tail_label;
    QProgressBar *tracker_progress_bar;
    QLabel *tracker_label;
    QComboBox *tracker_combo_box;
    QPushButton *show_all_button;
    QPushButton *start_stop_tracker_button;
    QLineEdit *start_tracking_at_frame_edit;
    QLabel *start_tracking_at_frame_label;
    QVBoxLayout *video_panel_layout;
    QGridLayout *video_selection_layout;
    QLabel *video_label;
    QLabel *video_folder_label;
    QLineEdit *video_folder_edit;
    QPushButton *browse_button;
    QComboBox *video_combo_box;
    QCheckBox *all_videos_checkbox;
    ZoomLabel *video_display_label;
    QGridLayout *video_controls_layout;
    QPushButton *skip_backward_button;
    QPushButton *play_pause_button;
    QPushButton *next_frame_button;
    QPushButton *previous_frame_button;
    QPushButton *skip_forward_button;
    QPushButton *reset_button;
    QLabel *playback_speed_label;
    QComboBox *playback_speed_combo_box;
    ClickableSlider *position_slider;
    QLabel *frame_label;
    QLabel *time_label;
    QLabel *fps_label;
    QVBoxLayout *analysis_panel_layout;
    QHBoxLayout *mask_header_layout;
    QLabel *mask_label;
    QPushButton *mask_settings_button;
    VideoLabel *mask_display_label;
    QHBoxLayout *horizontalLayout;
    QPushButton *add_sample_button;
    QPushButton *remove_sample_button;
    QTableView *table_view;
    QGridLayout *table_controls_layout;
    QPushButton *clear_csv_button;
    QPushButton *save_csv_button;
    QPushButton *load_csv_button;
    QPushButton *skip_to_missing_frame_button;
    QMenuBar *menu_bar;
    QMenu *file_menu;
    QMenu *edit_menu;
    QMenu *form_menu;
    QMenu *view_menu;
    QMenu *menuAppearance;
    QMenu *settings_menu;
    QMenu *window_menu;
    QMenu *help_menu;
    QStatusBar *status_bar;

    void setupUi(QMainWindow *GuiMain)
    {
        if (GuiMain->objectName().isEmpty())
            GuiMain->setObjectName("GuiMain");
        GuiMain->resize(1034, 600);
        QIcon icon;
        icon.addFile(QString::fromUtf8("../assets/quappo_icon.ico"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        GuiMain->setWindowIcon(icon);
        actionDark_Mode = new QAction(GuiMain);
        actionDark_Mode->setObjectName("actionDark_Mode");
        actionDark_Mode_2 = new QAction(GuiMain);
        actionDark_Mode_2->setObjectName("actionDark_Mode_2");
        actionDark_Mode_3 = new QAction(GuiMain);
        actionDark_Mode_3->setObjectName("actionDark_Mode_3");
        actionPlay_Intro_again = new QAction(GuiMain);
        actionPlay_Intro_again->setObjectName("actionPlay_Intro_again");
        actionNew = new QAction(GuiMain);
        actionNew->setObjectName("actionNew");
        actionOpen_Video = new QAction(GuiMain);
        actionOpen_Video->setObjectName("actionOpen_Video");
        actionSave_As = new QAction(GuiMain);
        actionSave_As->setObjectName("actionSave_As");
        actionExit = new QAction(GuiMain);
        actionExit->setObjectName("actionExit");
        actionUndo = new QAction(GuiMain);
        actionUndo->setObjectName("actionUndo");
        actionRedo = new QAction(GuiMain);
        actionRedo->setObjectName("actionRedo");
        actionCut = new QAction(GuiMain);
        actionCut->setObjectName("actionCut");
        actionSave_CSV_As = new QAction(GuiMain);
        actionSave_CSV_As->setObjectName("actionSave_CSV_As");
        actionRecent_Files = new QAction(GuiMain);
        actionRecent_Files->setObjectName("actionRecent_Files");
        actionExit_2 = new QAction(GuiMain);
        actionExit_2->setObjectName("actionExit_2");
        actionSelect_All = new QAction(GuiMain);
        actionSelect_All->setObjectName("actionSelect_All");
        actionAdd_Sample = new QAction(GuiMain);
        actionAdd_Sample->setObjectName("actionAdd_Sample");
        actionRemove_Sample = new QAction(GuiMain);
        actionRemove_Sample->setObjectName("actionRemove_Sample");
        actionPoint = new QAction(GuiMain);
        actionPoint->setObjectName("actionPoint");
        actionRectangle = new QAction(GuiMain);
        actionRectangle->setObjectName("actionRectangle");
        actionPipette = new QAction(GuiMain);
        actionPipette->setObjectName("actionPipette");
        central_widget = new QWidget(GuiMain);
        central_widget->setObjectName("central_widget");
        main_layout = new QGridLayout(central_widget);
        main_layout->setObjectName("main_layout");
        tracker_layout = new QGridLayout();
        tracker_layout->setObjectName("tracker_layout");
        tail_edit = new QLineEdit(central_widget);
        tail_edit->setObjectName("tail_edit");

        tracker_layout->addWidget(tail_edit, 1, 7, 1, 1);

        tail_label = new QLabel(central_widget);
        tail_label->setObjectName("tail_label");

        tracker_layout->addWidget(tail_label, 1, 6, 1, 1);

        tracker_progress_bar = new QProgressBar(central_widget);
        tracker_progress_bar->setObjectName("tracker_progress_bar");
        tracker_progress_bar->setValue(0);

        tracker_layout->addWidget(tracker_progress_bar, 1, 5, 1, 1);

        tracker_label = new QLabel(central_widget);
        tracker_label->setObjectName("tracker_label");

        tracker_layout->addWidget(tracker_label, 1, 0, 1, 1);

        tracker_combo_box = new QComboBox(central_widget);
        tracker_combo_box->addItem(QString());
        tracker_combo_box->addItem(QString());
        tracker_combo_box->setObjectName("tracker_combo_box");

        tracker_layout->addWidget(tracker_combo_box, 1, 1, 1, 1);

        show_all_button = new QPushButton(central_widget);
        show_all_button->setObjectName("show_all_button");

        tracker_layout->addWidget(show_all_button, 1, 8, 1, 1);

        start_stop_tracker_button = new QPushButton(central_widget);
        start_stop_tracker_button->setObjectName("start_stop_tracker_button");

        tracker_layout->addWidget(start_stop_tracker_button, 1, 4, 1, 1);

        start_tracking_at_frame_edit = new QLineEdit(central_widget);
        start_tracking_at_frame_edit->setObjectName("start_tracking_at_frame_edit");

        tracker_layout->addWidget(start_tracking_at_frame_edit, 1, 3, 1, 1);

        start_tracking_at_frame_label = new QLabel(central_widget);
        start_tracking_at_frame_label->setObjectName("start_tracking_at_frame_label");

        tracker_layout->addWidget(start_tracking_at_frame_label, 1, 2, 1, 1);

        tracker_layout->setColumnStretch(0, 1);
        tracker_layout->setColumnStretch(1, 4);
        tracker_layout->setColumnStretch(2, 1);
        tracker_layout->setColumnStretch(3, 3);
        tracker_layout->setColumnStretch(4, 1);
        tracker_layout->setColumnStretch(5, 6);
        tracker_layout->setColumnStretch(6, 1);
        tracker_layout->setColumnStretch(7, 3);
        tracker_layout->setColumnStretch(8, 1);

        main_layout->addLayout(tracker_layout, 1, 0, 1, 2);

        video_panel_layout = new QVBoxLayout();
        video_panel_layout->setSpacing(6);
        video_panel_layout->setObjectName("video_panel_layout");
        video_selection_layout = new QGridLayout();
        video_selection_layout->setObjectName("video_selection_layout");
        video_label = new QLabel(central_widget);
        video_label->setObjectName("video_label");

        video_selection_layout->addWidget(video_label, 1, 0, 1, 1);

        video_folder_label = new QLabel(central_widget);
        video_folder_label->setObjectName("video_folder_label");

        video_selection_layout->addWidget(video_folder_label, 0, 0, 1, 1);

        video_folder_edit = new QLineEdit(central_widget);
        video_folder_edit->setObjectName("video_folder_edit");

        video_selection_layout->addWidget(video_folder_edit, 0, 1, 1, 1);

        browse_button = new QPushButton(central_widget);
        browse_button->setObjectName("browse_button");

        video_selection_layout->addWidget(browse_button, 0, 2, 1, 1);

        video_combo_box = new QComboBox(central_widget);
        video_combo_box->setObjectName("video_combo_box");

        video_selection_layout->addWidget(video_combo_box, 1, 1, 1, 1);

        all_videos_checkbox = new QCheckBox(central_widget);
        all_videos_checkbox->setObjectName("all_videos_checkbox");

        video_selection_layout->addWidget(all_videos_checkbox, 1, 2, 1, 1);

        video_selection_layout->setRowStretch(1, 3);

        video_panel_layout->addLayout(video_selection_layout);

        video_display_label = new ZoomLabel(central_widget);
        video_display_label->setObjectName("video_display_label");

        video_panel_layout->addWidget(video_display_label);

        video_controls_layout = new QGridLayout();
        video_controls_layout->setObjectName("video_controls_layout");
        skip_backward_button = new QPushButton(central_widget);
        skip_backward_button->setObjectName("skip_backward_button");

        video_controls_layout->addWidget(skip_backward_button, 2, 2, 1, 1);

        play_pause_button = new QPushButton(central_widget);
        play_pause_button->setObjectName("play_pause_button");

        video_controls_layout->addWidget(play_pause_button, 2, 4, 1, 1);

        next_frame_button = new QPushButton(central_widget);
        next_frame_button->setObjectName("next_frame_button");

        video_controls_layout->addWidget(next_frame_button, 2, 5, 1, 1);

        previous_frame_button = new QPushButton(central_widget);
        previous_frame_button->setObjectName("previous_frame_button");

        video_controls_layout->addWidget(previous_frame_button, 2, 3, 1, 1);

        skip_forward_button = new QPushButton(central_widget);
        skip_forward_button->setObjectName("skip_forward_button");

        video_controls_layout->addWidget(skip_forward_button, 2, 6, 1, 1);

        reset_button = new QPushButton(central_widget);
        reset_button->setObjectName("reset_button");

        video_controls_layout->addWidget(reset_button, 2, 1, 1, 1);

        playback_speed_label = new QLabel(central_widget);
        playback_speed_label->setObjectName("playback_speed_label");

        video_controls_layout->addWidget(playback_speed_label, 2, 7, 1, 1);

        playback_speed_combo_box = new QComboBox(central_widget);
        playback_speed_combo_box->addItem(QString());
        playback_speed_combo_box->addItem(QString());
        playback_speed_combo_box->addItem(QString());
        playback_speed_combo_box->addItem(QString());
        playback_speed_combo_box->addItem(QString());
        playback_speed_combo_box->addItem(QString());
        playback_speed_combo_box->addItem(QString());
        playback_speed_combo_box->addItem(QString());
        playback_speed_combo_box->addItem(QString());
        playback_speed_combo_box->addItem(QString());
        playback_speed_combo_box->setObjectName("playback_speed_combo_box");

        video_controls_layout->addWidget(playback_speed_combo_box, 2, 8, 1, 1);

        position_slider = new ClickableSlider(central_widget);
        position_slider->setObjectName("position_slider");
        position_slider->setOrientation(Qt::Horizontal);

        video_controls_layout->addWidget(position_slider, 1, 1, 1, 8);

        frame_label = new QLabel(central_widget);
        frame_label->setObjectName("frame_label");

        video_controls_layout->addWidget(frame_label, 0, 1, 1, 2);

        time_label = new QLabel(central_widget);
        time_label->setObjectName("time_label");

        video_controls_layout->addWidget(time_label, 0, 6, 1, 2);

        fps_label = new QLabel(central_widget);
        fps_label->setObjectName("fps_label");

        video_controls_layout->addWidget(fps_label, 0, 4, 1, 1);


        video_panel_layout->addLayout(video_controls_layout);

        video_panel_layout->setStretch(0, 1);
        video_panel_layout->setStretch(1, 7);
        video_panel_layout->setStretch(2, 1);

        main_layout->addLayout(video_panel_layout, 0, 0, 1, 1);

        analysis_panel_layout = new QVBoxLayout();
        analysis_panel_layout->setObjectName("analysis_panel_layout");
        mask_header_layout = new QHBoxLayout();
        mask_header_layout->setObjectName("mask_header_layout");
        mask_label = new QLabel(central_widget);
        mask_label->setObjectName("mask_label");

        mask_header_layout->addWidget(mask_label);

        mask_settings_button = new QPushButton(central_widget);
        mask_settings_button->setObjectName("mask_settings_button");

        mask_header_layout->addWidget(mask_settings_button);


        analysis_panel_layout->addLayout(mask_header_layout);

        mask_display_label = new VideoLabel(central_widget);
        mask_display_label->setObjectName("mask_display_label");

        analysis_panel_layout->addWidget(mask_display_label);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(76);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(-1, 0, 0, -1);
        add_sample_button = new QPushButton(central_widget);
        add_sample_button->setObjectName("add_sample_button");

        horizontalLayout->addWidget(add_sample_button);

        remove_sample_button = new QPushButton(central_widget);
        remove_sample_button->setObjectName("remove_sample_button");

        horizontalLayout->addWidget(remove_sample_button);


        analysis_panel_layout->addLayout(horizontalLayout);

        table_view = new QTableView(central_widget);
        table_view->setObjectName("table_view");

        analysis_panel_layout->addWidget(table_view);

        table_controls_layout = new QGridLayout();
        table_controls_layout->setObjectName("table_controls_layout");
        clear_csv_button = new QPushButton(central_widget);
        clear_csv_button->setObjectName("clear_csv_button");

        table_controls_layout->addWidget(clear_csv_button, 1, 1, 1, 1);

        save_csv_button = new QPushButton(central_widget);
        save_csv_button->setObjectName("save_csv_button");

        table_controls_layout->addWidget(save_csv_button, 1, 3, 1, 1);

        load_csv_button = new QPushButton(central_widget);
        load_csv_button->setObjectName("load_csv_button");

        table_controls_layout->addWidget(load_csv_button, 1, 2, 1, 1);

        skip_to_missing_frame_button = new QPushButton(central_widget);
        skip_to_missing_frame_button->setObjectName("skip_to_missing_frame_button");

        table_controls_layout->addWidget(skip_to_missing_frame_button, 0, 1, 1, 3);


        analysis_panel_layout->addLayout(table_controls_layout);

        analysis_panel_layout->setStretch(0, 1);
        analysis_panel_layout->setStretch(1, 8);
        analysis_panel_layout->setStretch(3, 11);
        analysis_panel_layout->setStretch(4, 1);

        main_layout->addLayout(analysis_panel_layout, 0, 1, 1, 1);

        main_layout->setColumnStretch(0, 8);
        main_layout->setColumnStretch(1, 4);
        GuiMain->setCentralWidget(central_widget);
        menu_bar = new QMenuBar(GuiMain);
        menu_bar->setObjectName("menu_bar");
        menu_bar->setGeometry(QRect(0, 0, 1034, 24));
        file_menu = new QMenu(menu_bar);
        file_menu->setObjectName("file_menu");
        edit_menu = new QMenu(menu_bar);
        edit_menu->setObjectName("edit_menu");
        form_menu = new QMenu(menu_bar);
        form_menu->setObjectName("form_menu");
        view_menu = new QMenu(menu_bar);
        view_menu->setObjectName("view_menu");
        menuAppearance = new QMenu(view_menu);
        menuAppearance->setObjectName("menuAppearance");
        settings_menu = new QMenu(menu_bar);
        settings_menu->setObjectName("settings_menu");
        window_menu = new QMenu(menu_bar);
        window_menu->setObjectName("window_menu");
        help_menu = new QMenu(menu_bar);
        help_menu->setObjectName("help_menu");
        GuiMain->setMenuBar(menu_bar);
        status_bar = new QStatusBar(GuiMain);
        status_bar->setObjectName("status_bar");
        GuiMain->setStatusBar(status_bar);

        menu_bar->addAction(file_menu->menuAction());
        menu_bar->addAction(edit_menu->menuAction());
        menu_bar->addAction(form_menu->menuAction());
        menu_bar->addAction(view_menu->menuAction());
        menu_bar->addAction(settings_menu->menuAction());
        menu_bar->addAction(window_menu->menuAction());
        menu_bar->addAction(help_menu->menuAction());
        file_menu->addAction(actionNew);
        view_menu->addAction(menuAppearance->menuAction());
        menuAppearance->addAction(actionDark_Mode);
        menuAppearance->addAction(actionDark_Mode_2);
        menuAppearance->addAction(actionDark_Mode_3);
        help_menu->addAction(actionPlay_Intro_again);

        retranslateUi(GuiMain);

        playback_speed_combo_box->setCurrentIndex(3);


        QMetaObject::connectSlotsByName(GuiMain);
    } // setupUi

    void retranslateUi(QMainWindow *GuiMain)
    {
        GuiMain->setWindowTitle(QCoreApplication::translate("GuiMain", "Quappo", nullptr));
        actionDark_Mode->setText(QCoreApplication::translate("GuiMain", "Quappo Mode", nullptr));
        actionDark_Mode_2->setText(QCoreApplication::translate("GuiMain", "Light Mode", nullptr));
        actionDark_Mode_3->setText(QCoreApplication::translate("GuiMain", "Dark Mode", nullptr));
        actionPlay_Intro_again->setText(QCoreApplication::translate("GuiMain", "Play Intro again!", nullptr));
        actionNew->setText(QCoreApplication::translate("GuiMain", "New Project", nullptr));
        actionOpen_Video->setText(QCoreApplication::translate("GuiMain", "Open Video Folder", nullptr));
        actionSave_As->setText(QCoreApplication::translate("GuiMain", "Open CSV", nullptr));
        actionExit->setText(QCoreApplication::translate("GuiMain", "Save CSV", nullptr));
        actionUndo->setText(QCoreApplication::translate("GuiMain", "Undo", nullptr));
        actionRedo->setText(QCoreApplication::translate("GuiMain", "Redo", nullptr));
        actionCut->setText(QCoreApplication::translate("GuiMain", "Delete Selected Cells", nullptr));
        actionSave_CSV_As->setText(QCoreApplication::translate("GuiMain", "Save CSV As...", nullptr));
        actionRecent_Files->setText(QCoreApplication::translate("GuiMain", "Recent Files", nullptr));
        actionExit_2->setText(QCoreApplication::translate("GuiMain", "Exit", nullptr));
        actionSelect_All->setText(QCoreApplication::translate("GuiMain", "Select All", nullptr));
        actionAdd_Sample->setText(QCoreApplication::translate("GuiMain", "Add Sample", nullptr));
        actionRemove_Sample->setText(QCoreApplication::translate("GuiMain", "Remove Sample", nullptr));
        actionPoint->setText(QCoreApplication::translate("GuiMain", "Point", nullptr));
        actionRectangle->setText(QCoreApplication::translate("GuiMain", "Rectangle", nullptr));
        actionPipette->setText(QCoreApplication::translate("GuiMain", "Pipette", nullptr));
        tail_label->setText(QCoreApplication::translate("GuiMain", "Tail:", nullptr));
        tracker_label->setText(QCoreApplication::translate("GuiMain", "Tracker:", nullptr));
        tracker_combo_box->setItemText(0, QCoreApplication::translate("GuiMain", "Simple Tracker", nullptr));
        tracker_combo_box->setItemText(1, QCoreApplication::translate("GuiMain", "ML Tracker", nullptr));

        show_all_button->setText(QCoreApplication::translate("GuiMain", "Show all", nullptr));
        start_stop_tracker_button->setText(QCoreApplication::translate("GuiMain", "Start Tracking", nullptr));
        start_tracking_at_frame_label->setText(QCoreApplication::translate("GuiMain", "Start tracking at frame: ", nullptr));
        video_label->setText(QCoreApplication::translate("GuiMain", "Video:", nullptr));
        video_folder_label->setText(QCoreApplication::translate("GuiMain", "Video-Ordner:", nullptr));
        browse_button->setText(QCoreApplication::translate("GuiMain", "Browse", nullptr));
        all_videos_checkbox->setText(QCoreApplication::translate("GuiMain", "Track all videos", nullptr));
        video_display_label->setText(QString());
        skip_backward_button->setText(QCoreApplication::translate("GuiMain", "<<", nullptr));
        play_pause_button->setText(QCoreApplication::translate("GuiMain", "Play", nullptr));
        next_frame_button->setText(QCoreApplication::translate("GuiMain", ">", nullptr));
        previous_frame_button->setText(QCoreApplication::translate("GuiMain", "<", nullptr));
        skip_forward_button->setText(QCoreApplication::translate("GuiMain", ">>", nullptr));
        reset_button->setText(QCoreApplication::translate("GuiMain", "Stop", nullptr));
        playback_speed_label->setText(QCoreApplication::translate("GuiMain", "Speed:", nullptr));
        playback_speed_combo_box->setItemText(0, QCoreApplication::translate("GuiMain", "0.25x", nullptr));
        playback_speed_combo_box->setItemText(1, QCoreApplication::translate("GuiMain", "0.5x", nullptr));
        playback_speed_combo_box->setItemText(2, QCoreApplication::translate("GuiMain", "0.75x", nullptr));
        playback_speed_combo_box->setItemText(3, QCoreApplication::translate("GuiMain", "1x", nullptr));
        playback_speed_combo_box->setItemText(4, QCoreApplication::translate("GuiMain", "2x", nullptr));
        playback_speed_combo_box->setItemText(5, QCoreApplication::translate("GuiMain", "4x", nullptr));
        playback_speed_combo_box->setItemText(6, QCoreApplication::translate("GuiMain", "6x", nullptr));
        playback_speed_combo_box->setItemText(7, QCoreApplication::translate("GuiMain", "8x", nullptr));
        playback_speed_combo_box->setItemText(8, QCoreApplication::translate("GuiMain", "10x", nullptr));
        playback_speed_combo_box->setItemText(9, QCoreApplication::translate("GuiMain", "12x", nullptr));

        playback_speed_combo_box->setCurrentText(QCoreApplication::translate("GuiMain", "1x", nullptr));
        frame_label->setText(QCoreApplication::translate("GuiMain", "Frame:  -- / --", nullptr));
        time_label->setText(QCoreApplication::translate("GuiMain", "Time: 00:00 / 00:00", nullptr));
        fps_label->setText(QCoreApplication::translate("GuiMain", "FPS: --", nullptr));
        mask_label->setText(QCoreApplication::translate("GuiMain", "Binary Mask", nullptr));
        mask_settings_button->setText(QCoreApplication::translate("GuiMain", "\342\232\231", nullptr));
        mask_display_label->setText(QString());
        add_sample_button->setText(QCoreApplication::translate("GuiMain", "Add Sample", nullptr));
        remove_sample_button->setText(QCoreApplication::translate("GuiMain", "Remove Sample", nullptr));
        clear_csv_button->setText(QCoreApplication::translate("GuiMain", "Clear CSV", nullptr));
        save_csv_button->setText(QCoreApplication::translate("GuiMain", "Save CSV", nullptr));
        load_csv_button->setText(QCoreApplication::translate("GuiMain", "Load CSV", nullptr));
        skip_to_missing_frame_button->setText(QCoreApplication::translate("GuiMain", "Skip to missing frame", nullptr));
        file_menu->setTitle(QCoreApplication::translate("GuiMain", "File", nullptr));
        edit_menu->setTitle(QCoreApplication::translate("GuiMain", "Edit", nullptr));
        form_menu->setTitle(QCoreApplication::translate("GuiMain", "Form", nullptr));
        view_menu->setTitle(QCoreApplication::translate("GuiMain", "View", nullptr));
        menuAppearance->setTitle(QCoreApplication::translate("GuiMain", "Appearance", nullptr));
        settings_menu->setTitle(QCoreApplication::translate("GuiMain", "Settings", nullptr));
        window_menu->setTitle(QCoreApplication::translate("GuiMain", "Window", nullptr));
        help_menu->setTitle(QCoreApplication::translate("GuiMain", "Help", nullptr));
    } // retranslateUi

};

namespace Ui {
    class GuiMain: public Ui_GuiMain {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_GUI_MAIN_H
