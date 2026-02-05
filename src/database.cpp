#include "database.h"
#include <iostream>
using namespace std;

// 构造函数：打开数据库
Database::Database(const string& dbPath) : db(nullptr), errMsg(nullptr) {
    // 打开数据库：SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE（读写+不存在则创建）
    int result = sqlite3_open(dbPath.c_str(), &db);
    if (!checkResult(result)) {
        cerr << "Failed to open database: " << errMsg << endl;
    } else {
        cout << "Database opened successfully." << endl;
        // 初始化表（若不存在则创建，避免表缺失错误）
        string createTableSql = "CREATE TABLE IF NOT EXISTS student ("
                                "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                                "name TEXT NOT NULL,"
                                "age INTEGER,"
                                "score REAL);";
        execute(createTableSql);
    }
}

// 析构函数：关闭数据库
Database::~Database() {
    sqlite3_close(db);    // 关闭数据库
    sqlite3_free(errMsg); // 释放错误信息内存
    cout << "Database closed." << endl;
}

// 辅助函数：检查SQL操作结果
bool Database::checkResult(int result) {
    if (result != SQLITE_OK) {
        return false;
    }
    sqlite3_free(errMsg); // 释放之前的错误信息
    errMsg = nullptr;
    return true;
}

// 执行无返回结果的SQL
bool Database::execute(const string& sql) {
    int result = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg);
    if (!checkResult(result)) {
        cerr << "SQL execute failed: " << errMsg << endl;
        return false;
    }
    return true;
}

// 执行有返回结果的SQL（需回调函数）
bool Database::executeQuery(const string& sql, int (*callback)(void*, int, char**, char**), void* data) {
    int result = sqlite3_exec(db, sql.c_str(), callback, data, &errMsg);
    if (!checkResult(result)) {
        cerr << "SQL query failed: " << errMsg << endl;
        return false;
    }
    return true;
}

