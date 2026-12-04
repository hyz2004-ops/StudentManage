#include "student.h"

#include <iostream>
#include <cstring>
#include <cstdlib>
using namespace std;

/* 科目名称表 */
const char *const SUBJECT_NAMES[SUBJECT_COUNT] = {"语文", "数学", "英语"};


//初始化顺序表, 为数据区申请动态内存
int initSeqList(SeqList *list, int capacity)
{
    if (list == NULL)
    {
        return 0;
    }
    if (capacity <= 0)
    {
        capacity = INIT_CAPACITY;
    }

    list->data = (StuInfo *)malloc(sizeof(StuInfo) * capacity);
    if (list->data == NULL)
    {
        cout << "内存分配失败, 顺序表初始化失败" << endl;
        list->length   = 0;
        list->capacity = 0;
        list->totalAverage = 0;
        return 0;
    }

    list->length   = 0;
    list->capacity = capacity;
    list->totalAverage = 0;
    return 1;
}


//销毁顺序表, 释放动态申请的内存, 防止内存泄漏
void destroySeqList(SeqList *list)
{
    if (list == NULL)
    {
        return;
    }
    if (list->data != NULL)
    {
        free(list->data);
        list->data = NULL;
    }
    list->length   = 0;
    list->capacity = 0;
    list->totalAverage = 0;
}


//顺序表容量不足时, 使用 realloc 将容量扩大一倍
static int expandSeqList(SeqList *list)
{
    int newCapacity = list->capacity * 2;
    /* realloc 失败时原内存块仍然有效, 先用临时指针接收 */
    StuInfo *newData = (StuInfo *)realloc(list->data,
                                          sizeof(StuInfo) * newCapacity);
    if (newData == NULL)
    {
        return 0;
    }
    list->data     = newData;
    list->capacity = newCapacity;
    return 1;
}

//在顺序表尾部追加一名学生, 自动扩容,并重新计算该生与全体的平均分
int appendStudent(SeqList *list, const StuInfo *stu)
{
    if (list == NULL || stu == NULL)
    {
        return 0;
    }
    if (list->length >= list->capacity)
    {
        if (!expandSeqList(list))
        {
            cout << "内存扩容失败, 无法添加学生" << endl;
            return 0;
        }
    }

    list->data[list->length] = *stu;        /* 结构体整体赋值 */
    calcAverage(&list->data[list->length]); /* 以三科成绩为准重算平均分 */
    list->length++;
    calcTotalAverage(list);
    return 1;
}


//删除顺序表中下标为 index 的学生, 后续元素前移, 被删除的学生信息通过 removed 指针带回给调用者
int removeStudentAt(SeqList *list, int index, StuInfo *removed)
{
    int i;

    if (list == NULL || index < 0 || index >= list->length)
    {
        return 0;
    }
    if (removed != NULL)
    {
        *removed = list->data[index];
    }

    /* 后续元素依次前移, 覆盖被删位置 */
    for (i = index; i < list->length - 1; i++)
    {
        list->data[i] = list->data[i + 1];
    }
    list->length--;
    calcTotalAverage(list);
    return 1;
}

//计算单个学生三门课程的平均分
void calcAverage(StuInfo *stu)
{
    int i;
    int sum = 0;

    if (stu == NULL)
    {
        return;
    }
    for (i = 0; i < SUBJECT_COUNT; i++)
    {
        sum += stu->score[i];
    }
    stu->average = (double)sum / SUBJECT_COUNT;
}


//计算顺序表中全体学生的平均分
void calcTotalAverage(SeqList *list)
{
    int i;
    double sum = 0.0;

    if (list == NULL)
    {
        return;
    }
    if (list->length == 0)
    {
        list->totalAverage = 0.0;
        return;
    }
    for (i = 0; i < list->length; i++)
    {
        sum += list->data[i].average;
    }
    list->totalAverage = sum / list->length;
}


//打印学生信息表的表头
void printHeader(void)
{
    cout << "学校\t\t姓名\t学号\t语文\t数学\t英语\t平均成绩" << endl;
}


//按表格形式打印单个学生的信息
void printStudent(const StuInfo *stu)
{
    if (stu == NULL)
    {
        return;
    }
    cout << stu->school << "\t" << stu->name << "\t" << stu->id << "\t"
         << stu->score[0] << "\t" << stu->score[1] << "\t"
         << stu->score[2] << "\t" << stu->average << endl;
}


//打印顺序表中全部学生信息及总平均分
void displayAll(const SeqList *list)
{
    int i;

    if (list == NULL || list->length == 0)
    {
        cout << "暂无学生信息" << endl;
        return;
    }

    cout << "学生信息如下:" << endl;
    printHeader();
    for (i = 0; i < list->length; i++)
    {
        printStudent(&list->data[i]);
    }
    cout << "总人数: " << list->length
         << "\t总平均成绩: " << list->totalAverage << endl;
}
