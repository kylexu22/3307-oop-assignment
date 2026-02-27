#include <QApplication>
#include "ui/InterfaceManager.h"
#include "ui/loginpage.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    auto *iface = new InterfaceManager();
    auto *login = new LoginPage(iface);
    login->resize(800, 500);
    login->show();

    int r = app.exec();
    delete iface;
    return r;
}
