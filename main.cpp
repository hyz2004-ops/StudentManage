#include "Student.h"

int main() {
    StudentManage stu;
    stu.showMenu();
    int choice;
    while (1) 
    { 
        cout << "请输入你的选择:" << endl;
        cin >> choice;
        switch (choice) 
        {
            case 1:
                stu.addStudent();
                break;
            case 2:
                stu.displayAll();
                break;
            case 3:
                stu.deleteStudent();
                break;
            case 4:
                stu.modifyStudent();
                break;
            case 5:
                stu.searchStudent();
                break;
            case 6:
                stu.loadChangeFromFile();
                break;
            case 7:
                stu.loadDeleteFromFile();
                break;
            case 8:
                stu.clearFile();
                break;
            case 0:
                stu.exitSystem();
                return 0;
            default:
                cout << "输入有误，请重新输入" << endl;
                break;
        }
        cout << endl;
    }

    return 0;
}