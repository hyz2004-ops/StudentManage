#include "Student.h"

StudentManage::StudentManage()
{
    stuCount = 0;
    totalAverage = 0;

    for(int i = 0; i < 100; i++)
    {
        strcpy(stu[i].school, "重庆工商大学");
    }

    //初始化,并自动从文件中读取数据
    loadChangeFromFile();

}

StudentManage::~StudentManage()
{
    //将数据写入文件
    saveChangeToFile();
}



// Admin 类实现
Admin::Admin()
{
    strcpy(username, "admin");
    strcpy(password, "123456");
}

bool Admin::login(const char* user, const char* pwd) const
{
    return (strcmp(username, user) == 0 && strcmp(password, pwd) == 0);
}

void Admin::changePassword(const char* oldPwd, const char* newPwd)
{
    if (strcmp(password, oldPwd) != 0)
    {
        cout << "原密码错误，修改失败" << endl;
        return;
    }
    strcpy(password, newPwd);
    cout << "密码修改成功" << endl;
}

const char* Admin::getUsername() const
{
    return username;
}


// 学生管理系统新增：修改管理员密码接口
void StudentManage::changeAdminPassword(Admin &admin)
{
    char oldPwd[20], newPwd[20];
    cout << "请输入原密码: ";
    cin >> oldPwd;
    cout << "请输入新密码: ";
    cin >> newPwd;
    admin.changePassword(oldPwd, newPwd);
}

//功能显示菜单
void StudentManage::showMenu()
{
	cout << "----学生成绩管理系统---" << endl;
	cout << "1.添加学生信息" << endl;
	cout << "2.显示学生信息" << endl;
	cout << "3.删除学生信息" << endl;
	cout << "4.修改学生信息" << endl;
    cout << "5.查找学生信息" << endl;
	cout << "6.读取sudent.txt文件" << endl;
    cout << "7.读取delete.txt文件" << endl;
    cout << "8.清空delete.txt和delete.txt文件" << endl;
    cout << "9.初始化学生成绩" << endl;
    cout << "10.修改管理员密码" << endl;
    cout << "11.打印不及格学生信息" << endl;
    cout << "0.退出系统 " << endl;
    cout << endl;
}



//初始化学生信息,并将信息写入文件student.txt
void StudentManage::initStuInfo(){
    // 学生1
    strcpy(stu[0].name, "张三");
    strcpy(stu[0].id, "1001");
    stu[0].score[0] = 85;
    stu[0].score[1] = 90;
    stu[0].score[2] = 88;
    strcpy(stu[0].school, "重庆工商大学");
    calcAverage(0);
    
    // 学生2
    strcpy(stu[1].name, "李四");
    strcpy(stu[1].id, "1002");
    stu[1].score[0] = 78;
    stu[1].score[1] = 82;
    stu[1].score[2] = 80;
    strcpy(stu[1].school, "重庆工商大学");
    calcAverage(1);
    
    // 学生3
    strcpy(stu[2].name, "王五");
    strcpy(stu[2].id, "1003");
    stu[2].score[0] = 92;
    stu[2].score[1] = 88;
    stu[2].score[2] = 95;
    strcpy(stu[2].school, "重庆工商大学");
    calcAverage(2);

    
    stuCount = 3;
    calcTotalAverage();

    cout << "初始化成功!" << endl;
    //displayAll();
    saveChangeToFile();  // 自动持久化，下次启动直接加载
}


//计算第index个学生的平均成绩
void StudentManage::calcAverage(int index)
{
    stu[index].average = (stu[index].score[0] + stu[index].score[1] + stu[index].score[2]) / 3.0;
}

//计算所有学生的平均成绩
void StudentManage::calcTotalAverage()
{
    if(stuCount == 0)
    {
        totalAverage = 0;
        return;
    }
    double sum = 0;
    for(int i = 0; i < stuCount; i++)
    {
        sum += stu[i].average;
    }
    totalAverage = sum / stuCount;
               
}

//根据学号查找学生
int StudentManage::findStuById(const char *id)
{
    for(int i = 0; i < stuCount; i++)
    {
        if(strcmp(stu[i].id, id) == 0)
        {
            return i;
        }
    }
    return -1;//没找到
}

//根据姓名查找学生
int StudentManage::findStuByName(const char *name)
{
    for(int i = 0; i < stuCount; i++)
    {
        if(strcmp(stu[i].name, name) == 0)
        {
            return i;
        }
    }
    return -1;//没找到
}


//保存所有学生信息到文件student.txt
void StudentManage::saveChangeToFile()
{
    ofstream fout("student.txt");
    if(!fout)
    {
        cout << "保存文件student.txt失败" << endl;
        return;
    }

    fout << stuCount << endl;
    for(int i = 0; i < stuCount; i++)
    {
        fout << stu[i].name << " " << stu[i].id << " " << stu[i].score[0] << " " << stu[i].score[1] << " " << stu[i].score[2] << " " << stu[i].average << endl;
    }
    fout.close();
}

//将被删除的学生信息保存到文件delete.txt
void StudentManage::saveDeleteToFile(const StuInfo &s)
{
    ofstream fout("delete.txt", ios::app);//追加模式
    if(!fout)
    {
        cout << "保存文件delete.txt失败" << endl;
        return;
    }
    fout << s.name << " " << s.id << " " << s.score[0] << " " << s.score[1] << " " << s.score[2] << " " << s.average << endl;
    fout.close();
}

//6.从文件student.txt中读取学生信息
void StudentManage::loadChangeFromFile()
{
    ifstream fin("student.txt");
    if(!fin)
    {
        stuCount = 0;
        totalAverage = 0;
        cout << "文件student.txt不存在" << endl;
        return;
    }
    
    //检测文件是否为空
    fin.seekg(0, ios::end);//移动文件指针到文件末尾
    if(fin.tellg() == 0)
    {
        stuCount = 0;
        totalAverage = 0;
        cout << "文件student.txt为空" << endl;
        fin.close();
        return;
    }
    fin.seekg(0, ios::beg);//移动文件指针到文件开头,缺少会导致无法读取student.txt文件数据

    fin >> stuCount;
    if(stuCount < 0) {
        stuCount = 0;
    }
    if(stuCount > 100) {
        stuCount = 100;
    }
    for(int i = 0; i < stuCount; i++)
    {
        fin >> stu[i].name >> stu[i].id >> stu[i].score[0] >> stu[i].score[1] >> stu[i].score[2] >> stu[i].average;
        strcpy(stu[i].school, "重庆工商大学");
    }
    fin.close();
    calcTotalAverage();

    cout << "已从文件student.txt中读取学生信息" << endl;
    displayAll();
}

//7.从文件delete.txt中读取被删除的学生信息
void StudentManage::loadDeleteFromFile()
{
    ifstream fin("delete.txt");
    if(!fin)
    {
        cout << "文件delete.txt不存在或暂时无删除记录" << endl;
        return;
    }
    cout << "被删除的学生信息如下:" << endl;
    cout << "姓名\t学号\t语文\t数学\t英语\t平均成绩\t学校" << endl;
    StuInfo temp;
    bool hasData = false;
    while(fin >> temp.name >> temp.id >> temp.score[0] >> temp.score[1] >> temp.score[2] >> temp.average)
    {
        hasData = true;//有数据
        strcpy(temp.school, "重庆工商大学");
        cout << temp.school << "\t" <<temp.name << "\t" << temp.id << "\t" << temp.score[0] << "\t" << temp.score[1] << "\t" << temp.score[2] << "\t" << temp.average << endl;
    }
    if(!hasData)
    {
        cout << "暂时无删除记录" << endl;
    }
    cout << endl;
    fin.close();
}


//核心功能实现

//1.添加学生信息(添加后保存到文件sudent.txt)
void StudentManage::addStudent(){
    if(stuCount >= 100)
    {
        cout << "学生人数已满,无法添加" << endl;
        return;
    }

    char id[20];
    char name[20];
    cout << "请输入学生学号:" ;
    cin >> id;
    cout << "请输入学生姓名:" ;
    cin >> name;

    //判断学号是否已经存在
    int index = findStuById(id);
    if(index != -1)
    {
        cout << "该学号已经存在,无法添加" << endl;
        return;
    }

    //判断姓名是否已经存在
    if(findStuByName(name) != -1)
    {
        cout << "该姓名已经存在,无法添加" << endl;
        return;
    }

    strcpy(stu[stuCount].id, id);
    strcpy(stu[stuCount].name, name);
    strcpy(stu[stuCount].school, "重庆工商大学");

    do {
    cout << "请输入语文成绩(0-100):";
    cin >> stu[stuCount].score[0];
    } while(stu[stuCount].score[0] < 0 || stu[stuCount].score[0] > 100);
    do {
    cout << "请输入数学成绩(0-100):";
    cin >> stu[stuCount].score[1];
    } while(stu[stuCount].score[1] < 0 || stu[stuCount].score[1] > 100);
    do {
    cout << "请输入英语成绩(0-100):";
    cin >> stu[stuCount].score[2];
    } while(stu[stuCount].score[2] < 0 || stu[stuCount].score[2] > 100);

    calcAverage(stuCount);
    stuCount++;
    calcTotalAverage();

    saveChangeToFile();//保存到文件
    cout << "添加成功,已将学生信息保存到student.txt" << endl;
}


//2.显示所有学生信息
void StudentManage::displayAll()
{
    if(stuCount == 0)
    {
        cout << "暂无学生信息" << endl;
        cout << endl;
        return;
    }
    cout << "学生信息如下:" << endl;
    cout << "学校\t\t姓名\t学号\t语文\t数学\t英语\t平均成绩" << endl;
    for(int i = 0; i < stuCount; i++)
    {
        cout << stu[i].school << "\t" << stu[i].name << "\t" << stu[i].id << "\t" << stu[i].score[0] << "\t" << stu[i].score[1] << "\t" << stu[i].score[2] << "\t" << stu[i].average << endl;
    }
    cout << endl;
    cout << "总平均成绩:" << totalAverage << endl;
}

//3.删除学生信息(先将删除信息写入delete.txt，在更新student.txt)
void StudentManage::deleteStudent()
{
    if(stuCount == 0)
    {
        cout << "暂无学生信息" << endl;
        return;
    }

    char id[20];
    cout << "请输入要删除的学生学号:" ;
    cin >> id;

    int index = findStuById(id);
    if(index == -1)
    {
        cout << "该学号不存在,无法删除" << endl;
        return;
    }
     
    
    saveDeleteToFile(stu[index]);//先保存到文件delete.txt，在后移，不然写入 delete.txt 的是下一个学生的信息
   
    //数组中删除，后面的元素前移
    for(int i = index; i < stuCount - 1; i++)
    {
        stu[i] = stu[i + 1];
    }
    
    stuCount--;
    calcTotalAverage();
    
    cout << "删除成功,已将删除信息保存到delete.txt" << endl;
    saveChangeToFile();//保存到文件student.txt
}

//4.修改学生信息(修改后保存到文件sudent.txt)
void StudentManage::modifyStudent()
{
    if(stuCount == 0)
    {
        cout << "暂无学生信息" << endl;
        return;
    }

    char id[20];
    cout << "请输入要修改的学生学号:" ;
    cin >> id;

    int index = findStuById(id);//查找学生
    if(index == -1)
    {
        cout << "该学号不存在,无法修改" << endl;
        return;
    }

    cout << "当前学生信息如下:"<< endl;
    cout << "学校\t\t姓名\t学号\t语文\t数学\t英语\t平均成绩" << endl;
    cout << stu[index].school << "\t" << stu[index].name << "\t" << stu[index].id << "\t" << stu[index].score[0] << "\t" << stu[index].score[1] << "\t" << stu[index].score[2] << "\t" << stu[index].average << endl;
    
    int choice;
    while(1)
    {
        cout << "请选择要修改的信息(1.姓名 2.学号 3.语文成绩 4.数学成绩 5.英语成绩 0.结束修改):";
        cin >> choice;
        switch(choice)
       {
            case 1:
                cout << "请输入新的姓名:" ;
                cin >> stu[index].name;
                break;
            case 2:
                char newId[20];
                cout << "请输入新的学号:" ;
                cin >> newId;
                if(strcmp(newId, stu[index].id) != 0  && findStuById(newId) != -1)
                {
                    cout << "该学号已经存在,无法修改" << endl;
                }
                else
                {
                    strcpy(stu[index].id, newId);
                    cout << "学号修改成功" << endl;
                }
                break;
            case 3:
                do {
                    cout << "请输入新的语文成绩(0-100):";
                    cin >> stu[index].score[0];
                } while(stu[index].score[0] < 0 || stu[index].score[0] > 100);
                break;
            case 4:
                do {
                    cout << "请输入新的数学成绩(0-100):";
                    cin >> stu[index].score[1];
                } while(stu[index].score[1] < 0 || stu[index].score[1] > 100);
                break;
            case 5:
                do {
                    cout << "请输入新的英语成绩(0-100):";
                    cin >> stu[index].score[2];
                } while(stu[index].score[2] < 0 || stu[index].score[2] > 100);
                break;
            case 0:
                calcAverage(index);
                calcTotalAverage();
                saveChangeToFile();//保存到文件student.txt
                cout << "结束修改,已将修改信息保存到student.txt" << endl;
                return;
            default:
                cout << "输入有误,请重新输入" << endl;
                break;
        }
    }
}

//5.查找学生(按学号或姓名查找)
void StudentManage::searchStudent()
{
    if(stuCount == 0)
    {
        cout << "暂无学生信息" << endl;
        return;
    }
    
    int choice;
    while(1)
    {
        cout << "请选择查找方式(1.按学号查找 2.按姓名查找 0.结束查找):";
        cin >> choice;
        switch(choice)
        {
            case 1:
            {
                char id[20];
                cout << "请输入要查找的学生学号:" ;
                cin >> id;
                int index = findStuById(id);
                if(index != -1)
                {
                    cout << "学校\t\t姓名\t学号\t语文\t数学\t英语\t平均成绩" << endl;
                    cout << stu[index].school << "\t" << stu[index].name << "\t" << stu[index].id << "\t" << stu[index].score[0] << "\t" << stu[index].score[1] << "\t" << stu[index].score[2] << "\t" << stu[index].average << endl;
                }
                else
                {
                    cout << "该学号不存在" << endl;
                }
                break;
            }
            case 2:
            {
                char name[20];
                cout << "请输入要查找的学生姓名:" ;
                cin >> name;
                int index = findStuByName(name);
                if(index != -1)
                {
                    cout << "姓名\t学号\t语文\t数学\t英语\t平均成绩" << endl;
                    cout << stu[index].name << "\t" << stu[index].id << "\t" << stu[index].score[0] << "\t" << stu[index].score[1] << "\t" << stu[index].score[2] << "\t" << stu[index].average << endl;
                }
                else
                {
                    cout << "该姓名不存在" << endl;
                }
                break;
            }
            case 0:
                return;
            default:
                cout << "输入有误,请重新输入" << endl;
                break;
        }
    }
  
}


//8.清空student.txt和delete.txt
void StudentManage::clearFile()
{
    ofstream fout("student.txt", ios::trunc);
    fout.close();
    ofstream fout2("delete.txt", ios::trunc);
    fout2.close();
     
    //清空内存
    stuCount = 0;
    totalAverage = 0;

    cout << "已清空文件" << endl;
}

//11.打印不及格学生人数及不及格学科分数
void StudentManage::displayFailStudents()
{
    if(stuCount == 0)
    {
        cout << "暂无学生信息" << endl;
        return;
    }

    int failCount = 0;
    const char* subjects[] = {"语文", "数学", "英语"};

    // 第一遍遍历：统计不及格人数
    for(int i = 0; i < stuCount; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            if(stu[i].score[j] < 60)
            {
                failCount++;
                break;  // 该学生已计入，跳出内层循环
            }
        }
    }

    if(failCount == 0)
    {
        cout << "所有学生成绩均合格，无不及格学生" << endl;
        return;
    }

    cout << "======================================" << endl;
    cout << "不及格学生人数: " << failCount << " 人 "  << endl;
    cout << "--------------------------------------" << endl;

    // 第二遍遍历：打印详细信息
    for(int i = 0; i < stuCount; i++)
    {
        bool hasFail = false;
        for(int j = 0; j < 3; j++)
        {
            if(stu[i].score[j] < 60)
            {
                hasFail = true;
                break;
            }
        }

        if(hasFail)
        {
            cout << "姓名: " << stu[i].name << "\t学号: " << stu[i].id << endl;
            cout << "不及格学科: ";
            for(int j = 0; j < 3; j++)
            {
                if(stu[i].score[j] < 60)
                {
                    cout << subjects[j] << "(" << stu[i].score[j] << "分) ";
                }
            }
            cout << endl;
        }
    }
    cout << "======================================" << endl;
}

//0.退出系统
void StudentManage::exitSystem()
{
    cout << "已退出系统" << endl;
}