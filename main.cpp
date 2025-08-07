#include "src/loginserver.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    LoginServer server;
    server.start(5000);

    return a.exec();
}
