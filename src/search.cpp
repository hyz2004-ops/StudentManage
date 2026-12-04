#include "search.h"

#include <iostream>
#include <cstring>
using namespace std;

//顺序查找：从表头开始逐个比较学号, 不需要数据有序
int seqSearchById(const SeqList *list, const char *id)
{
    int i;

    if (list == NULL || id == NULL)
    {
        return -1;
    }
    for (i = 0; i < list->length; i++)
    {
        if (strcmp(list->data[i].id, id) == 0)
        {
            return i;
        }
    }
    return -1;
}


//二分查找：每次取区间中间元素比较, 将查找范围缩小一半
//前提条件: 顺序表必须已按学号升序排列(可先调用insertSortById)

int binarySearchById(const SeqList *list, const char *id)
{
    int low;
    int high;
    int mid;
    int cmp;

    if (list == NULL || id == NULL)
    {
        return -1;
    }

    low  = 0;
    high = list->length - 1;
    while (low <= high)
    {
        mid = (low + high) / 2;
        cmp = strcmp(id, list->data[mid].id);
        if (cmp == 0)
        {
            return mid;             /* 命中 */
        }
        else if (cmp < 0)
        {
            high = mid - 1;         /* 目标在左半区 */
        }
        else
        {
            low = mid + 1;          /* 目标在右半区 */
        }
    }
    return -1;
}


//模糊查询：利用 strstr 判断姓名中是否包含关键字子串
//例如输入 "张" 可以查出 "张三""张小明" 等

int fuzzySearchByName(const SeqList *list, const char *keyword)
{
    int i;
    int found = 0;

    if (list == NULL || keyword == NULL)
    {
        return 0;
    }

    for (i = 0; i < list->length; i++)
    {
        if (strstr(list->data[i].name, keyword) != NULL)
        {
            if (found == 0)
            {
                printHeader();      /* 第一条命中前打印表头 */
            }
            printStudent(&list->data[i]);
            found++;
        }
    }
    return found;
}
