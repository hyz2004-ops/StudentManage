#ifndef STUDENT_H
#define STUDENT_H

#include<iostream>
#include<cstring>
#include<fstream>
using namespace std;


#define MAX_STU 100

//管理员类
class Admin
{
private:
    char username[20];
    char password[20];
public:
    Admin();  // 默认构造：初始化账号密码
    
    bool login(const char* user, const char* pwd) const;  // 登录验证
    void changePassword(const char* oldPwd, const char* newPwd);  // 修改密码
    const char* getUsername() const;
};
//单个学生信息类
class StuInfo
{
public:
    char name[20];
    char id[20];
    char school[20];
    //3门学科
    int score[3];
    //单个学生平均分
    double average;
};

//学生成绩管理系统类
class StudentManage
{
public:
    StuInfo stu[MAX_STU];
    int stuCount;
    double totalAverage;
    
    //内部工具函数
    void calcAverage(int index);//计算第index个学生平均分
    void calcTotalAverage();//计算所有学生平均分
    int findStuById(const char *id);//根据学号查找学生信息
    int findStuByName(const char *name);//根据姓名查找学生信息
    void saveChangeToFile();//将学生信息保存到文件sudent.txt中
    // void loadChangeFromFile();//从文件student.txt中读取学生信息
    void saveDeleteToFile(const StuInfo &s);//将删除的学生信息保存到文件delete.txt中
    // void loadDeleteFromFile();//从文件delete.txt中读取删除的学生信息

    StudentManage();
    ~StudentManage();

    //显示菜单
    void showMenu();
    // 10.新增：修改管理员密码（封装在系统类中，方便统一管理）
    void changeAdminPassword(Admin &admin);
    //初始化学生信息
    void initStuInfo();

    //核心功能接口
    void addStudent();      // 1.添加学生
    void displayAll();      // 2.显示所有学生
    void deleteStudent();   // 3.删除学生
    void modifyStudent();   // 4.修改学生
    void searchStudent();   // 5.查找学生
    
    // 文件读取接口
    void loadChangeFromFile();  // 6.从student.txt重新加载
    void loadDeleteFromFile();  // 7.显示delete.txt中的删除记录

    void clearFile();//8.清空student.txt和delete.txt

    void displayFailStudents();  // 11.打印不及格学生人数及学科分数

    void exitSystem(); //0.退出系统


};

#endif // STUDENT_H