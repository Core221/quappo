#include <QApplication>
#include <iostream>


#include "quappo_gui/main_window.hpp"

int main(int argc, char *argv[]){
    rclcpp::init(argc, argv);
    QApplication app(argc, argv);
    
    std::cout << "Start Quappo..." << std::endl;


    MainWindow window;
    window.show();

    int result = app.exec();


    rclcpp::shutdown();
    std::cout << "Program finished with exit code: " << result << std::endl;
    return result;
}
