#ifndef SORT_H
#define SORT_H

#include "student.h"

//交换两个学生记录(通过指针原地交换)
void swapStudent(StuInfo *a, StuInfo *b);

//直接插入排序: 按学号升序
void insertSortById(SeqList *list);

//直接选择排序: 按平均分降序
void selectSortByAverage(SeqList *list);

//冒泡排序: 按单科成绩降序
void bubbleSortBySubject(SeqList *list, int subjectIndex);

#endif /* SORT_H */
