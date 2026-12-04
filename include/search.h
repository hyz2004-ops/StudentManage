#ifndef SEARCH_H
#define SEARCH_H

#include "student.h"

//顺序查找: 按学号匹配
int seqSearchById(const SeqList *list, const char *id);

//二分查找: 按学号匹配(要求顺序表已按学号升序排列)
int binarySearchById(const SeqList *list, const char *id);

//模糊查询: 按姓名子串匹配(strstr)
int fuzzySearchByName(const SeqList *list, const char *keyword);

#endif
