#ifndef DATABASE_H
#define DATABASE_H
#include <string>
#include <sqlite3.h>  // 引入SQLite头文件
using namespace std;

class Database {
private:
    sqlite3* db;  // SQLite数据库句柄
    char* errMsg; // 错误信息缓冲区
    // 私有辅助函数：检查SQL操作结果，释放错误信息
    bool checkResult(int result);
public:
    // 构造函数：打开数据库，若不存在则创建
    Database(const string& dbPath);
    // 析构函数：关闭数据库，释放资源
    ~Database();

    // 执行SQL语句（无返回结果，如CREATE/INSERT/DELETE/UPDATE）
    bool execute(const string& sql);
    // 执行查询SQL（有返回结果，如SELECT，需回调函数）
    bool executeQuery(const string& sql, int (*callback)(void*, int, char**, char**), void* data);
};

#endif
