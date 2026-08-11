#include "Student.h"

int main() {
    Admin admin;
    char username[20], password[20];
    int loginCount = 0;
    const int MAX_LOGIN = 3;

    cout << "======== 学生成绩管理系统 ========" << endl;
    cout << "        请先登录" << endl;

    // 登录验证循环
    while (loginCount < MAX_LOGIN)
    {
        cout << "\n请输入用户名: ";
        cin >> username;
        cout << "请输入密码: ";
        cin >> password;

        if (admin.login(username, password))
        {
            cout << "\n登录成功,欢迎 [" << admin.getUsername() << "] !" << endl;
            break;
        }
        else
        {
            loginCount++;
            cout << "用户名或密码错误，还剩 " << (MAX_LOGIN - loginCount) << " 次机会" << endl;
        }
    }

    if (loginCount >= MAX_LOGIN)
    {
        cout << "\n登录失败次数过多,系统退出" << endl;
        return 0;
    }

    // 登录成功，进入主系统
    StudentManage stu;
    stu.showMenu();
    int choice;
    while (1) 
    { 
        cout << "请输入你的选择:" << endl;
        cin >> choice;

        if(cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "输入有误，请输入数字选项" << endl;
            continue;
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
            case 10:                             
                stu.changeAdminPassword(admin);
                break;
            case 11:
                stu.displayFailStudents();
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