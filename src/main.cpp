#include <QApplication>
#include "MainWindow.h"
#include "AppStyle.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setStyleSheet(globalStyleSheet());
    MainWindow w;
    w.show();
    return app.exec();
}
