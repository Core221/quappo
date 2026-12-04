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
    QAction *blue_steel_action;
    QAction *light_action;
    QAction *dark_action;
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
    QAction *midnight_purple_action;
    QAction *emerald_noir_action;
    QAction *graphite_orange_action;
    QAction *arctic_silver_action;
    QAction *crimson_obsidian_action;
    QAction *obsidian_violet_action;
    QAction *midnight_ocean_action;
    QAction *graphite_pro_action;
    QAction *rosewood_action;
    QAction *amber_noir_action;
    QAction *cyberpunk_neon_action;
    QAction *sage_stone_action;
    QAction *nordic_frost_action;
    QAction *ruby_dark_action;
    QAction *sapphire_action;
    QAction *copper_luxe_action;
    QAction *monochrome_action;
    QAction *lavender_mist_action;
    QAction *midnight_teal_action;
    QAction *sunset_ember_action;
    QAction *amethyst_night_action;
    QAction *alpine_mint_action;
    QAction *champagne_noir_action;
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
        blue_steel_action = new QAction(GuiMain);
        blue_steel_action->setObjectName("blue_steel_action");
        light_action = new QAction(GuiMain);
        light_action->setObjectName("light_action");
        dark_action = new QAction(GuiMain);
        dark_action->setObjectName("dark_action");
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
        midnight_purple_action = new QAction(GuiMain);
        midnight_purple_action->setObjectName("midnight_purple_action");
        emerald_noir_action = new QAction(GuiMain);
        emerald_noir_action->setObjectName("emerald_noir_action");
        graphite_orange_action = new QAction(GuiMain);
        graphite_orange_action->setObjectName("graphite_orange_action");
        arctic_silver_action = new QAction(GuiMain);
        arctic_silver_action->setObjectName("arctic_silver_action");
        crimson_obsidian_action = new QAction(GuiMain);
        crimson_obsidian_action->setObjectName("crimson_obsidian_action");
        obsidian_violet_action = new QAction(GuiMain);
        obsidian_violet_action->setObjectName("obsidian_violet_action");
        midnight_ocean_action = new QAction(GuiMain);
        midnight_ocean_action->setObjectName("midnight_ocean_action");
        graphite_pro_action = new QAction(GuiMain);
        graphite_pro_action->setObjectName("graphite_pro_action");
        rosewood_action = new QAction(GuiMain);
        rosewood_action->setObjectName("rosewood_action");
        amber_noir_action = new QAction(GuiMain);
        amber_noir_action->setObjectName("amber_noir_action");
        cyberpunk_neon_action = new QAction(GuiMain);
        cyberpunk_neon_action->setObjectName("cyberpunk_neon_action");
        sage_stone_action = new QAction(GuiMain);
        sage_stone_action->setObjectName("sage_stone_action");
        nordic_frost_action = new QAction(GuiMain);
        nordic_frost_action->setObjectName("nordic_frost_action");
        ruby_dark_action = new QAction(GuiMain);
        ruby_dark_action->setObjectName("ruby_dark_action");
        sapphire_action = new QAction(GuiMain);
        sapphire_action->setObjectName("sapphire_action");
        copper_luxe_action = new QAction(GuiMain);
        copper_luxe_action->setObjectName("copper_luxe_action");
        monochrome_action = new QAction(GuiMain);
        monochrome_action->setObjectName("monochrome_action");
        lavender_mist_action = new QAction(GuiMain);
        lavender_mist_action->setObjectName("lavender_mist_action");
        midnight_teal_action = new QAction(GuiMain);
        midnight_teal_action->setObjectName("midnight_teal_action");
        sunset_ember_action = new QAction(GuiMain);
        sunset_ember_action->setObjectName("sunset_ember_action");
        amethyst_night_action = new QAction(GuiMain);
        amethyst_night_action->setObjectName("amethyst_night_action");
        alpine_mint_action = new QAction(GuiMain);
        alpine_mint_action->setObjectName("alpine_mint_action");
        champagne_noir_action = new QAction(GuiMain);
        champagne_noir_action->setObjectName("champagne_noir_action");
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
        position_slider->setOrientation(Qt::Orientation::Horizontal);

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
        analysis_panel_layout->setStretch(2, 11);
        analysis_panel_layout->setStretch(3, 1);

        main_layout->addLayout(analysis_panel_layout, 0, 1, 1, 1);

        main_layout->setColumnStretch(0, 8);
        main_layout->setColumnStretch(1, 4);
        GuiMain->setCentralWidget(central_widget);
        menu_bar = new QMenuBar(GuiMain);
        menu_bar->setObjectName("menu_bar");
        menu_bar->setGeometry(QRect(0, 0, 1034, 22));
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
        menuAppearance->addAction(alpine_mint_action);
        menuAppearance->addAction(amber_noir_action);
        menuAppearance->addAction(amethyst_night_action);
        menuAppearance->addAction(arctic_silver_action);
        menuAppearance->addAction(champagne_noir_action);
        menuAppearance->addAction(copper_luxe_action);
        menuAppearance->addAction(crimson_obsidian_action);
        menuAppearance->addAction(cyberpunk_neon_action);
        menuAppearance->addAction(emerald_noir_action);
        menuAppearance->addAction(graphite_orange_action);
        menuAppearance->addAction(graphite_pro_action);
        menuAppearance->addAction(lavender_mist_action);
        menuAppearance->addAction(midnight_ocean_action);
        menuAppearance->addAction(midnight_purple_action);
        menuAppearance->addAction(midnight_teal_action);
        menuAppearance->addAction(monochrome_action);
        menuAppearance->addAction(nordic_frost_action);
        menuAppearance->addAction(obsidian_violet_action);
        menuAppearance->addAction(rosewood_action);
        menuAppearance->addAction(ruby_dark_action);
        menuAppearance->addAction(sage_stone_action);
        menuAppearance->addAction(sapphire_action);
        menuAppearance->addAction(sunset_ember_action);
        help_menu->addAction(actionPlay_Intro_again);

        retranslateUi(GuiMain);

        playback_speed_combo_box->setCurrentIndex(3);


        QMetaObject::connectSlotsByName(GuiMain);
    } // setupUi

    void retranslateUi(QMainWindow *GuiMain)
    {
        GuiMain->setWindowTitle(QCoreApplication::translate("GuiMain", "Quappo", nullptr));
        blue_steel_action->setText(QCoreApplication::translate("GuiMain", "Blue Steel", nullptr));
        light_action->setText(QCoreApplication::translate("GuiMain", "Light", nullptr));
        dark_action->setText(QCoreApplication::translate("GuiMain", "Dark", nullptr));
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
        midnight_purple_action->setText(QCoreApplication::translate("GuiMain", "Midnight Purple", nullptr));
        emerald_noir_action->setText(QCoreApplication::translate("GuiMain", "Emerald Noir", nullptr));
        graphite_orange_action->setText(QCoreApplication::translate("GuiMain", "Graphite Orange", nullptr));
        arctic_silver_action->setText(QCoreApplication::translate("GuiMain", "Arctic Silver", nullptr));
        crimson_obsidian_action->setText(QCoreApplication::translate("GuiMain", "Crimson Obsidian", nullptr));
        obsidian_violet_action->setText(QCoreApplication::translate("GuiMain", "Obsidian Violet", nullptr));
        midnight_ocean_action->setText(QCoreApplication::translate("GuiMain", "Midnight Ocean", nullptr));
        graphite_pro_action->setText(QCoreApplication::translate("GuiMain", "Graphite Pro", nullptr));
        rosewood_action->setText(QCoreApplication::translate("GuiMain", "Rosewood", nullptr));
        amber_noir_action->setText(QCoreApplication::translate("GuiMain", "Amber Noir", nullptr));
        cyberpunk_neon_action->setText(QCoreApplication::translate("GuiMain", "Cyberpunk Neon", nullptr));
        sage_stone_action->setText(QCoreApplication::translate("GuiMain", "Sage Stone", nullptr));
        nordic_frost_action->setText(QCoreApplication::translate("GuiMain", "Nordic Frost", nullptr));
        ruby_dark_action->setText(QCoreApplication::translate("GuiMain", "Ruby Dark", nullptr));
        sapphire_action->setText(QCoreApplication::translate("GuiMain", "Sapphire", nullptr));
        copper_luxe_action->setText(QCoreApplication::translate("GuiMain", "Copper Luxe", nullptr));
        monochrome_action->setText(QCoreApplication::translate("GuiMain", "Monochrome", nullptr));
        lavender_mist_action->setText(QCoreApplication::translate("GuiMain", "Lavender Mist", nullptr));
        midnight_teal_action->setText(QCoreApplication::translate("GuiMain", "Midnight Teal", nullptr));
        sunset_ember_action->setText(QCoreApplication::translate("GuiMain", "Sunset Ember", nullptr));
        amethyst_night_action->setText(QCoreApplication::translate("GuiMain", "Amethyst Night", nullptr));
        alpine_mint_action->setText(QCoreApplication::translate("GuiMain", "Alpine Mint", nullptr));
        champagne_noir_action->setText(QCoreApplication::translate("GuiMain", "Champagne Noir", nullptr));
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
