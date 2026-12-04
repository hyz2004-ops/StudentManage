#ifndef LINKLIST_H
#define LINKLIST_H

#include "student.h"

//单链表结点
typedef struct DelNode
{
    StuInfo         data;   //被删除学生信息 
    struct DelNode *next;   
} DelNode;

//单链表头结构
typedef struct
{
    DelNode *head;          //不带头结点
    int      count;       
} DelList;


//初始化空链表 
void initDelList(DelList *list);

//头插法插入一条删除记录
int  pushDeleted(DelList *list, const StuInfo *stu);

//按学号摘除结点(撤销删除)
int  popDeletedById(DelList *list, const char *id, StuInfo *out);

//遍历打印链表中全部删除记录
void displayDelList(const DelList *list);

//销毁链表, 释放全部结点内存
void clearDelList(DelList *list);

#endif
