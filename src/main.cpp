#include <iostream>
#include <string>
#include "student.h"
#include "database.h"
using namespace std;

// 菜单显示函数（复用之前的）
void showMenu();

// 回调函数：查询学生时显示结果（用于SELECT）
int studentCallback(void* data, int argc, char** argv, char** colName) {
    // 打印表头（仅第一次调用时打印）
    static bool printHeader = true;
    if (printHeader) {
        for (int i = 0; i < argc; i++) {
            cout << colName[i] << "\t";
        }
        cout << endl;
        printHeader = false;
    }
    // 打印每行数据
    for (int i = 0; i < argc; i++) {
        cout << (argv[i] ? argv[i] : "NULL") << "\t";
    }
    cout << endl;
    return 0;
}

// 1. 添加学生
void addStudent(Database& db) {
    string name;
    int age;
    float score;
    cout << "\nEnter student name: ";
    cin >> name;
    cout << "Enter student age: ";
    cin >> age;
    cout << "Enter student score: ";
    cin >> score;
    // 拼接SQL（避免用户直接输入SQL）
    string sql = "INSERT INTO student (name, age, score) VALUES ('"
                  + name + "', " + to_string(age) + ", " + to_string(score) + ");";
    if (db.execute(sql)) {
        cout << "Student added successfully!" << endl;
    }
}

// 2. 删除学生（按ID）
void deleteStudent(Database& db) {
    int id;
    cout << "\nEnter student ID to delete: ";
    cin >> id;
    string sql = "DELETE FROM student WHERE id = " + to_string(id) + ";";
    if (db.execute(sql)) {
        cout << "Student deleted successfully!" << endl;
    }
}

// 3. 更新学生分数（按ID）
void updateStudent(Database& db) {
    int id;
    float newScore;
    cout << "\nEnter student ID to update: ";
    cin >> id;
    cout << "Enter new score: ";
    cin >> newScore;
    string sql = "UPDATE student SET score = " + to_string(newScore) + " WHERE id = " + to_string(id) + ";";
    if (db.execute(sql)) {
        cout << "Student score updated successfully!" << endl;
    }
}

// 4. 列出所有学生
void listStudents(Database& db) {
    cout << "\n===== Student List =====" << endl;
    string sql = "SELECT * FROM student;";
    // 调用带回调的查询函数，显示结果
    db.executeQuery(sql, studentCallback, nullptr);
}

int main() {
    // 初始化数据库（路径：data/student.db，与之前Shell操作的数据库一致）
    Database db("data/student.db");
    int choice;
    while (true) {
        showMenu();
        cin >> choice;
        switch (choice) {
            case 1: addStudent(db); break;
            case 2: deleteStudent(db); break;
            case 3: updateStudent(db); break;
            case 4: listStudents(db); break;
            case 0:
                cout << "Exiting..." << endl;
                return 0;
            default:
                cout << "Invalid choice! Please enter 0-4." << endl;
        }
    }
    return 0;
}

// 菜单函数实现
void showMenu() {
    cout << "\n===== Student DB =====" << endl;
    cout << "1. Add student" << endl;
    cout << "2. Delete student" << endl;
    cout << "3. Update student" << endl;
    cout << "4. List students" << endl;
    cout << "0. Exit" << endl;
    cout << "======================" << endl;
    cout << "Please enter your choice: ";
}
