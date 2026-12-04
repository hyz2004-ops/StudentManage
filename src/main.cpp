#include <iostream>
#include <cstring>
#include <cstdlib>
#include <cstdio>
#include <iomanip>
using namespace std;

#include "student.h"    
#include "linklist.h"   
#include "sort.h"       
#include "search.h"     
#include "fileio.h"     
#include "admin.h"     

#define STUDENT_FILE "student.txt"     
#define DELETE_FILE  "delete.txt"       
#define ADMIN_FILE   "admin.txt"       
#define MAX_LOGIN    3               
#define INPUT_BUF    256           


//把字符串严格解析为整数, 含非法字符则失败
static int parseIntToken(const char *s, int *value)
{
    char *end = NULL;
    long  v;

    if (s == NULL || *s == '\0')
    {
        return 0;
    }
    v = strtol(s, &end, 10);
    if (end == s || *end != '\0')
    {
        return 0;                   /* 含非数字字符 */
    }
    *value = (int)v;
    return 1;
}

//输入一个 [minVal, maxVal] 范围内的整数,输入字母或越界时提示重新输入
static void inputInt(const char *prompt, int minVal, int maxVal, int *value)
{
    char buf[INPUT_BUF];
    int  v;

    for (;;)
    {
        cout << prompt;
        cin >> setw(INPUT_BUF) >> buf;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "输入有误, 请输入数字" << endl;
            continue;
        }
        if (!parseIntToken(buf, &v) || v < minVal || v > maxVal)
        {
            cout << "输入有误, 请输入 " << minVal << "-"
                 << maxVal << " 之间的整数" << endl;
            continue;
        }
        *value = v;
        return;
    }
}


//输入一个不含空格的字符串, 超长自动拒绝
static void inputString(const char *prompt, char *buf, int bufSize)
{
    char tmp[INPUT_BUF];

    for (;;)
    {
        cout << prompt;
        cin >> setw(INPUT_BUF) >> tmp;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        if ((int)strlen(tmp) >= bufSize)
        {
            cout << "输入过长, 请不超过 " << bufSize - 1
                 << " 个字符" << endl;
            continue;
        }
        strcpy(buf, tmp);
        return;
    }
}


//输入 y/Y 确认
static int inputConfirm(const char *prompt)
{
    char buf[8];

    inputString(prompt, buf, (int)sizeof(buf));
    return (buf[0] == 'y' || buf[0] == 'Y') ? 1 : 0;
}


static void showMenu(void)
{
    cout << "-------- 学生成绩管理系统 --------" << endl;
    cout << " 1. 添加学生信息" << endl;
    cout << " 2. 显示全部学生" << endl;
    cout << " 3. 删除学生信息" << endl;
    cout << " 4. 撤销删除" << endl;
    cout << " 5. 修改学生信息" << endl;
    cout << " 6. 查找学生(顺序/二分/模糊)" << endl;
    cout << " 7. 排序(插入/选择/冒泡)" << endl;
    cout << " 8. 统计不及格学生" << endl;
    cout << " 9. 重新读取student.txt" << endl;
    cout << "10. 查看delete.txt" << endl;
    cout << "11. 初始化数据" << endl;
    cout << "12. 清空student.txt和delete.txt" << endl;
    cout << "13. 修改管理员密码" << endl;
    cout << " 0. 退出系统" << endl;
}

/*------------------------- 功能处理函数 -------------------------*/


//添加一名学生:学号唯一, 录入三科成绩,追加到顺序表并保存到文件
static void handleAdd(SeqList *list)
{
    StuInfo stu;
    int     i;

    inputString("请输入学生学号: ", stu.id, MAX_ID_LEN);
    if (seqSearchById(list, stu.id) != -1)
    {
        cout << "该学号已存在, 添加失败" << endl;
        return;
    }

    inputString("请输入学生姓名: ", stu.name, MAX_NAME_LEN);
    inputString("请输入学校: ", stu.school, MAX_SCHOOL_LEN);
    for (i = 0; i < SUBJECT_COUNT; i++)
    {
        char prompt[64];
        sprintf(prompt, "请输入%s成绩(0-%d): ",
                SUBJECT_NAMES[i], FULL_SCORE);
        inputInt(prompt, 0, FULL_SCORE, &stu.score[i]);
    }

    if (appendStudent(list, &stu))
    {
        saveStudentsToFile(list, STUDENT_FILE);
        cout << "添加成功, 已保存到 " << STUDENT_FILE << endl;
    }
}


//按学号删除学生: 从顺序表移除, 同时把记录头插入删除链表并追加到删除日志文件
static void handleDelete(SeqList *list, DelList *delList)
{
    char    id[MAX_ID_LEN];
    int     index;
    StuInfo removed;

    if (list->length == 0)
    {
        cout << "暂无学生信息" << endl;
        return;
    }

    inputString("请输入要删除的学生学号: ", id, MAX_ID_LEN);
    index = seqSearchById(list, id);
    if (index == -1)
    {
        cout << "该学号不存在, 无法删除" << endl;
        return;
    }

    /* 先备份被删记录, 再从顺序表移除 */
    if (removeStudentAt(list, index, &removed))
    {
        pushDeleted(delList, &removed);
        appendDeletedToFile(&removed, DELETE_FILE);
        saveStudentsToFile(list, STUDENT_FILE);
        cout << "删除成功, 已记录到 " << DELETE_FILE
             << ", 可通过菜单 4 撤销删除" << endl;
    }
}



//撤销删除: 按学号从删除链表中摘除结点, 把学生信息恢复到顺序表中
static void handleUndoDelete(SeqList *list, DelList *delList)
{
    char    id[MAX_ID_LEN];
    StuInfo restored;

    if (delList->count == 0)
    {
        cout << "本次会话暂无删除记录, 无法撤销" << endl;
        return;
    }

    displayDelList(delList);
    inputString("请输入要恢复的学生学号: ", id, MAX_ID_LEN);

    if (!popDeletedById(delList, id, &restored))
    {
        cout << "删除记录中不存在该学号" << endl;
        return;
    }
    if (seqSearchById(list, id) != -1)
    {
        //同号学生已经被添加回来了
        pushDeleted(delList, &restored);
        cout << "该学号已存在于学生表中, 恢复失败" << endl;
        return;
    }

    appendStudent(list, &restored);
    saveStudentsToFile(list, STUDENT_FILE);
    cout << "撤销成功, 学生 [" << restored.name
         << "] 已恢复到学生表" << endl;
}


//按学号查找学生后进入修改子菜单,可修改姓名/学号/学校/单科成绩
static void handleModify(SeqList *list)
{
    char  id[MAX_ID_LEN];
    int   index;
    int   choice = -1;

    if (list->length == 0)
    {
        cout << "暂无学生信息" << endl;
        return;
    }

    inputString("请输入要修改的学生学号: ", id, MAX_ID_LEN);
    index = seqSearchById(list, id);
    if (index == -1)
    {
        cout << "该学号不存在, 无法修改" << endl;
        return;
    }

    cout << "当前学生信息:" << endl;
    printHeader();
    printStudent(&list->data[index]);

    while (1)
    {
        cout << "请选择要修改的项(1姓名 2学号 3语文 4数学 "
                "5英语 6学校 0结束): ";
        inputInt("", 0, 6, &choice);

        switch (choice)
        {
            case 1:
            {
                inputString("请输入新的姓名: ",
                            list->data[index].name, MAX_NAME_LEN);
                cout << "姓名修改成功" << endl;
                break;
            }
            case 2:
            {
                cout << "学号唯一不可修改" << endl;
                break;
            }
            case 3:
            case 4:
            case 5:
            {
                int subject = choice - 3;
                char prompt[64];
                sprintf(prompt, "请输入新的%s成绩(0-%d): ",
                        SUBJECT_NAMES[subject], FULL_SCORE);
                inputInt(prompt, 0, FULL_SCORE,
                         &list->data[index].score[subject]);
                calcAverage(&list->data[index]);
                calcTotalAverage(list);
                cout << "成绩修改成功, 平均分已更新" << endl;
                break;
            }
            case 6:
            {
                inputString("请输入新的学校: ",
                            list->data[index].school, MAX_SCHOOL_LEN);
                cout << "学校修改成功" << endl;
                break;
            }
            case 0:
            {
                saveStudentsToFile(list, STUDENT_FILE);
                cout << "结束修改, 已保存到 " << STUDENT_FILE << endl;
                return;
            }
            default:
            {
                break;
            }
        }
    }
}


//顺序查找(学号)、二分查找(学号,自动先排序)、姓名模糊查询
static void searchMenu(SeqList *list)
{
    int choice = -1;

    if (list->length == 0)
    {
        cout << "暂无学生信息" << endl;
        return;
    }

    while (1)
    {
        cout << "查找方式(1顺序查找-学号 2二分查找-学号 "
                "3姓名模糊查询 0返回): ";
        inputInt("", 0, 3, &choice);

        switch (choice)
        {
            case 1:
            {
                char id[MAX_ID_LEN];
                int  index;
                inputString("请输入学号: ", id, MAX_ID_LEN);
                index = seqSearchById(list, id);
                if (index != -1)
                {
                    printHeader();
                    printStudent(&list->data[index]);
                }
                else
                {
                    cout << "未找到该学号的学生" << endl;
                }
                break;
            }
            case 2:
            {
                char id[MAX_ID_LEN];
                int  index;
                //二分查找的前提: 序列有序, 先按学号插入排序
                insertSortById(list);
                cout << "(已自动按学号排序, 满足二分查找的有序前提)"
                     << endl;
                inputString("请输入学号: ", id, MAX_ID_LEN);
                index = binarySearchById(list, id);
                if (index != -1)
                {
                    printHeader();
                    printStudent(&list->data[index]);
                }
                else
                {
                    cout << "未找到该学号的学生" << endl;
                }
                break;
            }
            case 3:
            {
                char keyword[MAX_NAME_LEN];
                int  found;
                inputString("请输入姓名关键字: ", keyword, MAX_NAME_LEN);
                found = fuzzySearchByName(list, keyword);
                if (found == 0)
                {
                    cout << "没有姓名包含 \"" << keyword
                         << "\" 的学生" << endl;
                }
                else
                {
                    cout << "共查到 " << found << " 条记录" << endl;
                }
                break;
            }
            case 0:
            {
                return;
            }
            default:
            {
                break;
            }
        }
    }
}


//直接插入排序(学号)、直接选择排序(平均分)、冒泡排序(指定单科)
static void sortMenu(SeqList *list)
{
    int choice = -1;

    if (list->length == 0)
    {
        cout << "暂无学生信息" << endl;
        return;
    }

    while (1)
    {
        cout << "-- 排序方式(1插入排序-按学号 2选择排序-按平均分 "
                "3冒泡排序-按单科 0返回): ";
        inputInt("", 0, 3, &choice);

        switch (choice)
        {
            case 1:
            {
                insertSortById(list);
                cout << "直接插入排序完成(按学号升序):" << endl;
                displayAll(list);
                break;
            }
            case 2:
            {
                selectSortByAverage(list);
                cout << "直接选择排序完成(按平均分降序):" << endl;
                displayAll(list);
                break;
            }
            case 3:
            {
                int subject = 0;
                cout << "请选择科目(1语文 2数学 3英语): ";
                inputInt("", 1, SUBJECT_COUNT, &subject);
                bubbleSortBySubject(list, subject - 1);
                cout << "冒泡排序完成(按" << SUBJECT_NAMES[subject - 1]
                     << "成绩降序):" << endl;
                displayAll(list);
                break;
            }
            case 0:
            {
                saveStudentsToFile(list, STUDENT_FILE);
                return;
            }
            default:
            {
                break;
            }
        }
    }
}


//统计并打印有不及格科目的学生名单
static void handleFailStudents(const SeqList *list)
{
    int i;
    int j;
    int failCount = 0;

    if (list->length == 0)
    {
        cout << "暂无学生信息" << endl;
        return;
    }

    for (i = 0; i < list->length; i++)
    {
        int hasFail = 0;
        for (j = 0; j < SUBJECT_COUNT; j++)
        {
            if (list->data[i].score[j] < PASS_SCORE)
            {
                hasFail = 1;
                break;
            }
        }
        if (hasFail)
        {
            failCount++;
            cout << "姓名: " << list->data[i].name
                 << "\t学号: " << list->data[i].id << "\t不及格科目: ";
            for (j = 0; j < SUBJECT_COUNT; j++)
            {
                if (list->data[i].score[j] < PASS_SCORE)
                {
                    cout << SUBJECT_NAMES[j] << "("
                         << list->data[i].score[j] << "分) ";
                }
            }
            cout << endl;
        }
    }

    if (failCount == 0)
    {
        cout << "所有学生成绩均合格, 无不及格学生" << endl;
    }
    else
    {
        cout << "不及格学生共 " << failCount << " 人" << endl;
    }
}


//覆盖写入 3 条示例学生数据
static void handleInitSample(SeqList *list)
{
    static const char *names[]   = {"张三", "李四", "王五"};
    static const char *ids[]     = {"1001", "1002", "1003"};
    static const int   scores[][SUBJECT_COUNT] = {
        {85, 90, 88}, {78, 82, 80}, {92, 88, 95}
    };
    int i;
    int j;

    if (list->length > 0
        && !inputConfirm("初始化将覆盖现有数据, 确认继续(y/n)? "))
    {
        cout << "已取消初始化" << endl;
        return;
    }

    list->length = 0;               /* 清空旧数据, 保留已分配内存 */
    for (i = 0; i < 3; i++)
    {
        StuInfo stu;
        strcpy(stu.name, names[i]);
        strcpy(stu.id, ids[i]);
        strcpy(stu.school, DEFAULT_SCHOOL);
        for (j = 0; j < SUBJECT_COUNT; j++)
        {
            stu.score[j] = scores[i][j];
        }
        appendStudent(list, &stu);
    }

    saveStudentsToFile(list, STUDENT_FILE);
    cout << "示例数据初始化成功" << endl;
}


//清空数据文件与内存中的全部数据
static void handleClear(SeqList *list, DelList *delList)
{
    if (!inputConfirm("确认清空全部数据? 该操作不可恢复(y/n): "))
    {
        cout << "已取消清空" << endl;
        return;
    }

    if (clearFiles(STUDENT_FILE, DELETE_FILE))
    {
        list->length = 0;
        calcTotalAverage(list);
        clearDelList(delList);
        cout << "已清空数据文件和内存数据" << endl;
    }
}


//修改管理员密码, 成功后保存到账号文件
static void handleChangePassword(Admin *admin)
{
    char oldPwd[ADMIN_PWD_LEN];
    char newPwd[ADMIN_PWD_LEN];

    inputString("请输入原密码: ", oldPwd, ADMIN_PWD_LEN);
    inputString("请输入新密码: ", newPwd, ADMIN_PWD_LEN);

    if (adminChangePassword(admin, oldPwd, newPwd))
    {
        saveAdmin(admin, ADMIN_FILE);
        cout << "密码修改成功, 下次登录请使用新密码" << endl;
    }
    else
    {
        cout << "原密码错误, 修改失败" << endl;
    }
}


//管理员登录, 最多尝试 MAX_LOGIN 次
static int login(const Admin *admin)
{
    char user[ADMIN_NAME_LEN];
    char pwd[ADMIN_PWD_LEN];
    int  tried;

    for (tried = 0; tried < MAX_LOGIN; tried++)
    {
        inputString("请输入用户名: ", user, ADMIN_NAME_LEN);
        inputString("请输入密码: ", pwd, ADMIN_PWD_LEN);

        if (adminLogin(admin, user, pwd))
        {
            return 1;
        }
        cout << "用户名或密码错误, 还剩 "
             << (MAX_LOGIN - tried - 1) << " 次机会" << endl;
    }
    return 0;
}


int main(void)
{
    Admin   admin;
    SeqList list;
    DelList delList;
    int     choice = -1;

#ifdef _WIN32
    system("chcp 65001 > nul");     //Windows 控制台切换 UTF-8 
#endif

    initAdmin(&admin);
    loadAdmin(&admin, ADMIN_FILE);

    cout << "======== 学生成绩管理系统 ========" << endl;
    cout << "            请先登录" << endl;
    if (!login(&admin))
    {
        cout << "登录失败次数过多, 系统退出" << endl;
        return 0;
    }
    cout << "登录成功, 欢迎 [" << admin.username << "] !" << endl;

    //初始化顺序表与删除链表, 并自动加载历史数据
    if (!initSeqList(&list, INIT_CAPACITY))
    {
        return 1;
    }
    initDelList(&delList);
    loadStudentsFromFile(&list, STUDENT_FILE);

    
    while (1)
    {
        cout << endl;
        showMenu();
        inputInt("请输入你的选择: ", 0, 13, &choice);

        switch (choice)
        {
            case 1:  handleAdd(&list);                     break;
            case 2:  displayAll(&list);                    break;
            case 3:  handleDelete(&list, &delList);        break;
            case 4:  handleUndoDelete(&list, &delList);    break;
            case 5:  handleModify(&list);                  break;
            case 6:  searchMenu(&list);                    break;
            case 7:  sortMenu(&list);                      break;
            case 8:  handleFailStudents(&list);            break;
            case 9:
            {
                //重新加载后顺便列出学生信息, 方便核对 
                loadStudentsFromFile(&list, STUDENT_FILE);
                displayAll(&list);
                break;
            }
            case 10: showDeleteFile(DELETE_FILE);          break;
            case 11: handleInitSample(&list);              break;
            case 12: handleClear(&list, &delList);         break;
            case 13: handleChangePassword(&admin);         break;
            case 0:
            {
                saveStudentsToFile(&list, STUDENT_FILE);
                clearDelList(&delList);     /* 释放链表内存 */
                destroySeqList(&list);      /* 释放顺序表内存 */
                cout << "数据已保存, 感谢使用, 再见!" << endl;
                return 0;
            }
            default:
            {
                break;
            }
        }
    }
}
