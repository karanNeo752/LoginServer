#ifndef LOGINSERVER_H
#define LOGINSERVER_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class LoginServer;
}
QT_END_NAMESPACE

class LoginServer : public QMainWindow
{
    Q_OBJECT

public:
    LoginServer(QWidget *parent = nullptr);
    ~LoginServer();

private:
    Ui::LoginServer *ui;
};
#endif // LOGINSERVER_H
