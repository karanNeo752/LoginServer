#include "DatabaseManager.h"

// Singleton pattern for DB manager
DatabaseManager::DatabaseManager() {
    db = QSqlDatabase::addDatabase("QPSQL");
    qDebug() << "Available drivers:" << QSqlDatabase::drivers();
    qDebug() << "Driver valid:" << db.isValid();
    db.setHostName("10.180.2.18");
    db.setPort(5432);
    db.setDatabaseName("neotraders");
    db.setUserName("postgres");
    db.setPassword("Neo@123");
}

DatabaseManager& DatabaseManager::instance() {
    static DatabaseManager instance;
    return instance;
}

bool DatabaseManager::connect() {
    if (!db.isOpen()) {
        if (!db.open()) {
            qDebug()<<"Database is not opening\n";
            qDebug()<<db.lastError().text()<<"\n";
            qCritical() << "Failed to connect to database:" << db.lastError().text();
            return false;
        }
    }
    return true;
}

QSqlDatabase DatabaseManager::getDatabase() const {
    return db;
}
