#include "Student.h"

int main() {
    StudentManage stu;
    stu.showMenu();
    int choice;
    while (1) 
    { 
        cout << "请输入你的选择:" << endl;
        cin >> choice;

        //读取失败(输入了字母或其他非数字字符)
        if(cin.fail())
        {
            cin.clear();              // 1.清除错误标志,恢复cin可用状态
            cin.ignore(1000, '\n');   // 2.丢弃缓冲区中的错误输入
            cout << "输入有误，请输入数字选项" << endl;
            continue;                 // 3.跳过本次循环,重新输入
        }

        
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
            case 9:
                stu.initStuInfo();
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