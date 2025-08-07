#include "loginserver.h"
#include "ui_loginserver.h"

LoginServer::LoginServer(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::LoginServer)
{
    ui->setupUi(this);
}

LoginServer::~LoginServer()
{
    delete ui;
}
