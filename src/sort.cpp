#include "sort.h"

#include <cstring>


//通过指针交换两个学生记录的全部内容
void swapStudent(StuInfo *a, StuInfo *b)
{
    StuInfo tmp;

    if (a == NULL || b == NULL)
    {
        return;
    }
    tmp = *a;
    *a  = *b;
    *b  = tmp;
}


//直接插入排序：将无序区第一个元素取出, 在有序区中从后向前寻找插入位置, 大于它的元素依次后移
void insertSortById(SeqList *list)
{
    int i;
    int j;

    if (list == NULL || list->length < 2)
    {
        return;
    }

    for (i = 1; i < list->length; i++)
    {
        StuInfo key = list->data[i];    /* 待插入元素 */
        j = i - 1;
        /* 有序区中比 key 大的元素整体后移一位 */
        while (j >= 0 && strcmp(list->data[j].id, key.id) > 0)
        {
            list->data[j + 1] = list->data[j];
            j--;
        }
        list->data[j + 1] = key;        /* 插入到空出的位置 */
    }
}


//直接选择排序：每趟从无序区中选出平均分最高的记录, 与无序区第一个位置交换
void selectSortByAverage(SeqList *list)
{
    int i;
    int j;
    int maxIndex;

    if (list == NULL || list->length < 2)
    {
        return;
    }

    for (i = 0; i < list->length - 1; i++)
    {
        maxIndex = i;
        for (j = i + 1; j < list->length; j++)
        {
            if (list->data[j].average > list->data[maxIndex].average)
            {
                maxIndex = j;
            }
        }
        if (maxIndex != i)
        {
            swapStudent(&list->data[i], &list->data[maxIndex]);
        }
    }
}


//冒泡排序相邻元素两两比较, 逆序则交换; 每趟把当前 最高"冒泡"到末尾;

void bubbleSortBySubject(SeqList *list, int subjectIndex)
{
    int i;
    int j;
    int swapped;

    if (list == NULL || list->length < 2)
    {
        return;
    }
    if (subjectIndex < 0 || subjectIndex >= SUBJECT_COUNT)
    {
        return;
    }

    for (i = 0; i < list->length - 1; i++)
    {
        swapped = 0;
        for (j = 0; j < list->length - 1 - i; j++)
        {
            if (list->data[j].score[subjectIndex]
                < list->data[j + 1].score[subjectIndex])
            {
                swapStudent(&list->data[j], &list->data[j + 1]);
                swapped = 1;
            }
        }
        if (!swapped)
        {
            break;      /* 本趟无交换, 说明已经有序, 提前结束 */
        }
    }
}
