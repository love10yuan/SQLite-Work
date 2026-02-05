#ifndef STUDENT_H
#define STUDENT_H
#include <string>
using namespace std;

class Student {
private:
    int id;         
    string name;    
    int age;        
    float score;    
public:
    
    Student();
    
    Student(string name, int age, float score);

    int getId() const { return id; }
    string getName() const { return name; }
    int getAge() const { return age; }
    float getScore() const { return score; }

    
    void setId(int id) { this->id = id; }
    void setName(string name) { this->name = name; }
    void setAge(int age) { this->age = age; }
    void setScore(float score) { this->score = score; }
};

#endif // STUDENT_H

