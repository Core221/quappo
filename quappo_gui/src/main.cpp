#include <QApplication>
#include <iostream>

#include "quappo_gui/main_window.hpp"

int main(int argc, char *argv[])
{
    std::cout << "Start Quappo..." << std::endl;
    QApplication app(argc, argv);
    MainWindow window;
    window.show();
    
    int result = app.exec();
    std::cout << "Program finished with exit code: " << result << std::endl;
    return result;
}
