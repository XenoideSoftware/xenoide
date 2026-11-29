
#include <QApplication>

#include "MainWindowQt.h"
#include <filesystem>

int main(int argc, char **argv) {

    QApplication app(argc, argv);

    xenoide::MainWindowQt view;
    view.show();

    return app.exec();
}
