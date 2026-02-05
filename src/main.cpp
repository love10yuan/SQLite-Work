#include <iostream>
#include <string>
using namespace std;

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

int main() {
    int choice;
    while (true) {
        showMenu();
        cin >> choice;
        switch (choice) {
            case 0:
                cout << "Exiting..." << endl;
                return 0;
            case 1: case 2: case 3: case 4:
                cout << "Function to be implemented..." << endl;
                break;
            default:
                cout << "Invalid choice! Please enter 0-4." << endl;
        }
    }
    return 0;
}
