#ifndef FILEIO_H
#define FILEIO_H

#include "student.h"

//把顺序表中全部学生信息保存到student.txt(覆盖写)
int  saveStudentsToFile(const SeqList *list, const char *filename);

//从student.txt加载学生到顺序表
int  loadStudentsFromFile(SeqList *list, const char *filename);

//把被删除的学生记录追加到delete.txt
int  appendDeletedToFile(const StuInfo *stu, const char *filename);

//读取并打印delete.txt中的所有记录
void showDeleteFile(const char *filename);

//清空两个数据文件
int  clearFiles(const char *studentFile, const char *deleteFile);

#endif 
