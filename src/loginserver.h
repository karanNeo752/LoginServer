#ifndef LOGINSERVER_H
#define LOGINSERVER_H

#include <QTcpServer>
#include <QTcpSocket>
#include <QSqlDatabase>
#include <QtSql/QSqlQuery>
#include "DatabaseManager.h"
#include "cryptoKeys.h"  // Include your key/iv header
#include "qaesencryption.h"

class LoginServer : public QTcpServer
{
    Q_OBJECT

public:
    explicit LoginServer(QObject *parent = nullptr);
    void start(quint16 port);

protected:
    void incomingConnection(qintptr socketDescriptor) override;

private:
    struct LoginResponse {
        QString user_id;
        QString message;
        QString messageType;
    };

    QSqlDatabase db;
    LoginResponse checkLogin(const QString &uid, const QString &pwd);
};

#endif // LOGINSERVER_H
