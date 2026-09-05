//
// Author  : Sylvain Deguire (VA2OPS)
// Date    : May 2026
// Purpose : QtMercury — Mercury TX audio level calibration tool
//

#include <QApplication>
#include "MainWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("QtMercury");
    app.setOrganizationName("LiaisonOS");

    MainWindow w;
    w.show();

    return app.exec();
}
