#include "loginserver.h"
#include <QDataStream>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QDate>
#include <QDebug>
#include <QString>
#include <QByteArray>

static QString aesEncrypt(const QString &plainText);

static QString aesDecrypt(const QString &cipherText);

LoginServer::LoginServer(QObject *parent) : QTcpServer(parent) {
    if (!DatabaseManager::instance().connect()) {
        qDebug()<<"Database Error: Unable to connect to the database.";
        return;
    }
}

void LoginServer::start(quint16 port)
{
    if (!listen(QHostAddress::Any, port)) {
        qCritical() << "Server failed to start:" << errorString();
    } else {
        qDebug() << "Login server started on port" << port;
    }
}

void LoginServer::incomingConnection(qintptr socketDescriptor)
{
    auto *socket = new QTcpSocket(this);
    socket->setSocketDescriptor(socketDescriptor);

    connect(socket, &QTcpSocket::readyRead, this, [this, socket]() {
        QDataStream in(socket);
        in.setVersion(QDataStream::Qt_6_0);

        QString user_id, password;
        in >> user_id >> password;

        qDebug() << "Login request from user:" << user_id;

        LoginResponse response = checkLogin(user_id, password);

        QDataStream out(socket);
        out.setVersion(QDataStream::Qt_6_0);
        out << response.user_id << response.message<<response.messageType;

        socket->disconnectFromHost();
    });
}

LoginServer::LoginResponse LoginServer::checkLogin(const QString &userid, const QString &password)
{
    LoginResponse res;
    if (!DatabaseManager::instance().connect()) {
        qDebug()<<"Database Error: Unable to connect to the database.";
    }
    QSqlQuery query(DatabaseManager::instance().getDatabase());
    query.prepare("SELECT password, active_user, exp_date FROM users WHERE user_id = :userid");
    query.bindValue(":userid", userid);

    qDebug()<<"Query executing\n";
    if (!query.exec()) {
        res.messageType="Database Error"; 
        res.message=query.lastError().text();
        res.user_id="-1";
        return res;
    }

    qDebug()<<"Query executed\n";
    if (!query.next()) {
        // No user found
        res.messageType="Login Failed";
        res.message="Invalid User ID or Password.";
        res.user_id="-1";
        return res;
    }
    qDebug()<<"logged in\n";
    QString encryptedPassword = query.value("password").toString();
    bool activeUser = query.value("active_user").toBool();
    QDate expiryDate = query.value("exp_date").toDate();

    // Decrypt password from DB before comparison
    QString decryptedPassword = aesDecrypt(encryptedPassword);
    qDebug()<<"Enc: {"<<encryptedPassword<<"}\n";
    qDebug()<<"dec: {"<<decryptedPassword<<"}\n";
    qDebug()<<"pass: {"<<password<<"}\n";
    if (decryptedPassword != password) {
        res.messageType="Login Failed";
        res.message="Invalid User ID or Password.";
        res.user_id="-1";
        return res;
    }

    if (!activeUser) {
        res.messageType="Access Denied";
        res.message="You are blocked. Please contact the admin.";
        res.user_id="-1";
        return res;
    }

    if (QDate::currentDate() > expiryDate) {
        res.messageType="Password Expired";
        res.message="Your password has expired. Please contact admin to reset it.";
        res.user_id="-1";
        return res;
    }

    return res;
}

static QString aesEncrypt(const QString &plainText)
{
    // Create AES encryption object (AES-128-CBC with PKCS7 padding)
    QAESEncryption encryption(QAESEncryption::AES_128, 
                             QAESEncryption::CBC, 
                             QAESEncryption::PKCS7);
    
    // Convert input to QByteArray
    QByteArray inputData = plainText.toUtf8();
    
    // Encrypt the data
    QByteArray encryptedData = encryption.encode(inputData, AES_KEY, AES_IV);
    
    if (encryptedData.isEmpty()) {
        qWarning() << "Encryption failed";
        return QString();
    }
    
    // Return as base64 encoded string for easy storage/transmission
    return QString::fromUtf8(encryptedData.toBase64());
}

static QString aesDecrypt(const QString &cipherText)
{
    // return cipherText;
    // Create AES decryption object (AES-128-CBC with PKCS7 padding)
    QAESEncryption encryption(QAESEncryption::AES_128, 
                             QAESEncryption::CBC, 
                             QAESEncryption::PKCS7);
    
    // Convert input from base64
    QByteArray encryptedData = QByteArray::fromBase64(cipherText.toUtf8());
    
    // Decrypt the data
    QByteArray decryptedData = encryption.decode(encryptedData, AES_KEY, AES_IV);
    
    if (decryptedData.isEmpty()) {
        qWarning() << "Decryption failed";
        return QString();
    }
    
    // FIX: Remove any padding characters and null terminators
    // Remove trailing null bytes, spaces, tabs, and other padding
    while (!decryptedData.isEmpty() && 
           (decryptedData.at(decryptedData.size() - 1) == '\0' ||
            decryptedData.at(decryptedData.size() - 1) == '\t' ||
            decryptedData.at(decryptedData.size() - 1) == ' ' ||
            decryptedData.at(decryptedData.size() - 1) < 32)) {
        decryptedData.chop(1);
    }
    
    // Convert back to QString
    QString result = QString::fromUtf8(decryptedData);
    
    // Additional cleanup: trim any remaining whitespace
    result = result.trimmed();
    
    qDebug() << "Raw decrypted data length:" << decryptedData.length();
    qDebug() << "Raw decrypted data (hex):" << decryptedData.toHex();
    qDebug() << "Cleaned result:" << result;
    qDebug() << "Cleaned result length:" << result.length();
    
    return result;
}