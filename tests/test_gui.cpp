#include <QApplication>
#include <QPushButton>
#include <QSignalSpy>
#include <QTemporaryFile>
#include <QtTest>

#include "quappo/gui/gui.hpp"

Q_DECLARE_METATYPE(MaskConfig)

class TestGui : public QObject {
    Q_OBJECT

  private:
    static GuiMain *find_main_window() {
        for (QWidget *w : QApplication::topLevelWidgets()) {
            if (auto *main_win = qobject_cast<GuiMain *>(w)) {
                return main_win;
            }
        }
        return nullptr;
    }

  private slots:
    void initTestCase() {
        qRegisterMetaType<MaskConfig>("MaskConfig");
    }

    void test_subdialogs_open_on_button_click() {
        Gui gui;
        auto *main_win = find_main_window();
        QVERIFY(main_win != nullptr);

        auto *mask_dlg = main_win->findChild<GuiMask *>();
        auto *tracker_dlg = main_win->findChild<GuiTracker *>();

        QVERIFY(mask_dlg != nullptr);
        QVERIFY(tracker_dlg != nullptr);

        QVERIFY(!mask_dlg->isVisible());
        emit main_win->mask_settings_button_clicked();
        QVERIFY(mask_dlg->isVisible());

        QVERIFY(!tracker_dlg->isVisible());
        emit main_win->tracker_settings_button_clicked();
        QVERIFY(tracker_dlg->isVisible());
    }

    void test_mask_settings_forwarding() {
        Gui gui;
        auto *main_win = find_main_window();
        QVERIFY(main_win != nullptr);

        auto *mask_dlg = main_win->findChild<GuiMask *>();
        QVERIFY(mask_dlg != nullptr);

        QSignalSpy spy(&gui, &Gui::mask_settings_changed);

        emit gui.mask_settings_requested();
        QCOMPARE(spy.count(), 1);

        MaskConfig custom;
        custom.hue_min_ = 42;
        emit mask_dlg->settings_changed(custom);

        QCOMPARE(spy.count(), 2);
        const auto forwarded = spy.takeLast().at(0).value<MaskConfig>();
        QCOMPARE(forwarded.hue_min_, 42);
    }

    void test_theme_loading_valid_and_invalid() {
        Gui gui;
        const QString initial_style = qApp->styleSheet();

        // 1. Nicht existierende Theme-Datei darf Stylesheet nicht kaputt machen
        gui.on_window_appearance_style_changed("/pfad/existiert/nicht.theme");
        QCOMPARE(qApp->styleSheet(), initial_style);

        // 2. Temporäre Theme-Datei mit fehlenden Farben darf nichts halbfertig anwenden
        QTemporaryFile broken_theme;
        QVERIFY(broken_theme.open());
        broken_theme.write("// Kommentar\nSELECTION_BG = #112233\n");
        broken_theme.close();

        gui.on_window_appearance_style_changed(broken_theme.fileName().toStdString());
        QVERIFY(!qApp->styleSheet().contains("{{"));
    }
};

QTEST_MAIN(TestGui)
#include "test_gui.moc"
