#pragma once
#include "db_connection.h"

class ClassThatUsesDB {
    DBConnection* db;
public:
    explicit ClassThatUsesDB(DBConnection* connection) : db(connection) {}

    bool openConnection() {
        return db->open();
    }

    std::string useConnection(const std::string& query) {
        return db->execQuery(query);
    }

    bool closeConnection() {
        return db->close();
    }
};