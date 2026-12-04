#include "linklist.h"

#include <iostream>
#include <cstring>
#include <cstdlib>
using namespace std;

//初始化一个空的删除记录链表
void initDelList(DelList *list)
{
    if (list == NULL)
    {
        return;
    }
    list->head  = NULL;
    list->count = 0;
}


 //头插法, 把被删除的学生信息挂到链表最前面
int pushDeleted(DelList *list, const StuInfo *stu)
{
    DelNode *node;

    if (list == NULL || stu == NULL)
    {
        return 0;
    }

    node = (DelNode *)malloc(sizeof(DelNode));
    if (node == NULL)
    {
        cout << "内存分配失败, 删除记录未能入链表" << endl;
        return 0;
    }

    node->data = *stu;          //数据域整体拷贝 
    node->next = list->head;    //新结点指向原头结点
    list->head = node;          //头指针指向新结点
    list->count++;
    return 1;
}



//按学号在链表中查找并摘除结点(用于"撤销删除"), 使用 prev/cur 双指针完成链表结点的摘除,被摘除的学生信息通过 out 带回
int popDeletedById(DelList *list, const char *id, StuInfo *out)
{
    DelNode *prev = NULL;
    DelNode *cur;

    if (list == NULL || id == NULL)
    {
        return 0;
    }

    cur = list->head;
    while (cur != NULL)
    {
        if (strcmp(cur->data.id, id) == 0)
        {
            /* 摘除结点: 区分头结点与非头结点 */
            if (prev == NULL)
            {
                list->head = cur->next;
            }
            else
            {
                prev->next = cur->next;
            }
            if (out != NULL)
            {
                *out = cur->data;
            }
            free(cur);          /* 释放结点内存 */
            list->count--;
            return 1;
        }
        prev = cur;
        cur  = cur->next;
    }
    return 0;
}


//遍历链表, 打印本次会话中全部被删除的学生记录
void displayDelList(const DelList *list)
{
    const DelNode *p;

    if (list == NULL || list->head == NULL)
    {
        cout << "本次会话暂无删除记录" << endl;
        return;
    }

    cout << "本次会话被删除的学生如下:" << endl;
    printHeader();
    for (p = list->head; p != NULL; p = p->next)
    {
        printStudent(&p->data);
    }
    cout << "共 " << list->count << " 条删除记录" << endl;
}


//逐个释放链表结点, 销毁整条链表
void clearDelList(DelList *list)
{
    DelNode *p;
    DelNode *next;

    if (list == NULL)
    {
        return;
    }

    p = list->head;
    while (p != NULL)
    {
        next = p->next;         /* 先保存后继再释放当前结点 */
        free(p);
        p = next;
    }
    list->head  = NULL;
    list->count = 0;
}
