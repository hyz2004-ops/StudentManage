#include "fileio.h"

#include <iostream>
#include <cstdio>
#include <cstring>
#include <cstdlib>
using namespace std;

//单行最大长度
#define MAX_LINE_LEN 512

//把顺序表中的全部学生信息写入student.txt(覆盖写)
int saveStudentsToFile(const SeqList *list, const char *filename)
{
    FILE *fp;
    int   i;

    if (list == NULL || filename == NULL)
    {
        return 0;
    }

    fp = fopen(filename, "w");
    if (fp == NULL)
    {
        cout << "保存文件 " << filename << " 失败" << endl;
        return 0;
    }

    fprintf(fp, "%d\n", list->length);
    for (i = 0; i < list->length; i++)
    {
        const StuInfo *s = &list->data[i];
        fprintf(fp, "%s %s %d %d %d %.2f %s\n",
                s->name, s->id,
                s->score[0], s->score[1], s->score[2],
                s->average, s->school);
    }
    fclose(fp);
    return 1;
}

 
//从student.txt中读取学生信息，并加载到顺序表中
int loadStudentsFromFile(SeqList *list, const char *filename)
{
    FILE *fp;
    char  line[MAX_LINE_LEN];
    int   count  = 0;
    int   loaded = 0;
    int   i;

    if (list == NULL || filename == NULL)
    {
        return 0;
    }

    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        cout << "文件 " << filename << " 不存在, 从空数据开始" << endl;
        return 0;
    }

    list->length = 0;               /* 加载前清空内存中的旧数据 */

    /* 第一行为记录条数 */
    if (fgets(line, sizeof(line), fp) != NULL)
    {
        count = atoi(line);
    }
    if (count <= 0)
    {
        cout << "文件 " << filename << " 为空" << endl;
        fclose(fp);
        calcTotalAverage(list);
        return 0;
    }

    for (i = 0; i < count; i++)
    {
        StuInfo stu;
        int fields;

        if (fgets(line, sizeof(line), fp) == NULL)
        {
            break;                  /* 文件实际行数不足, 提前结束 */
        }

        /* 限制 %s 宽度, 防止越界写入 */
        fields = sscanf(line, "%19s %19s %d %d %d %lf %29s",
                        stu.name, stu.id,
                        &stu.score[0], &stu.score[1], &stu.score[2],
                        &stu.average, stu.school);
        if (fields == 6)
        {
            /* 兼容旧格式: 无学校字段, 补默认学校 */
            strcpy(stu.school, DEFAULT_SCHOOL);
        }
        else if (fields != 7)
        {
            continue;               /* 格式错误行, 跳过 */
        }

        /* appendStudent 内部会按三科成绩重算平均分 */
        if (appendStudent(list, &stu))
        {
            loaded++;
        }
    }
    fclose(fp);

    cout << "已从文件 " << filename << " 加载 "
         << loaded << " 条学生记录" << endl;
    return loaded;
}



//把被删除的学生记录追加写入delete.txt
int appendDeletedToFile(const StuInfo *stu, const char *filename)
{
    FILE *fp;

    if (stu == NULL || filename == NULL)
    {
        return 0;
    }

    fp = fopen(filename, "a");      /* 追加模式 */
    if (fp == NULL)
    {
        cout << "写入文件 " << filename << " 失败" << endl;
        return 0;
    }
    fprintf(fp, "%s %s %d %d %d %.2f %s\n",
            stu->name, stu->id,
            stu->score[0], stu->score[1], stu->score[2],
            stu->average, stu->school);
    fclose(fp);
    return 1;
}


//从delete.txt中读取历史删除记录，并显示
void showDeleteFile(const char *filename)
{
    FILE *fp;
    char  line[MAX_LINE_LEN];
    int   rows = 0;

    if (filename == NULL)
    {
        return;
    }

    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        cout << "文件 " << filename << " 不存在或暂无删除记录" << endl;
        return;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        StuInfo stu;
        int fields = sscanf(line, "%19s %19s %d %d %d %lf %29s",
                            stu.name, stu.id,
                            &stu.score[0], &stu.score[1], &stu.score[2],
                            &stu.average, stu.school);
        if (fields == 6)
        {
            strcpy(stu.school, DEFAULT_SCHOOL);
        }
        else if (fields != 7)
        {
            continue;
        }
        if (rows == 0)
        {
            cout << "历史删除记录如下:" << endl;
            printHeader();
        }
        printStudent(&stu);
        rows++;
    }
    fclose(fp);

    if (rows == 0)
    {
        cout << "暂无删除记录" << endl;
    }
    else
    {
        cout << "共 " << rows << " 条历史删除记录" << endl;
    }
}



//清空student.txt和delete.txt
int clearFiles(const char *studentFile, const char *deleteFile)
{
    FILE *fp1;
    FILE *fp2;

    if (studentFile == NULL || deleteFile == NULL)
    {
        return 0;
    }

    fp1 = fopen(studentFile, "w"); //以写模式打开文件，清空文件内容
    fp2 = fopen(deleteFile, "w");
    if (fp1 == NULL || fp2 == NULL)
    {
        cout << "清空文件失败" << endl;
        if (fp1 != NULL)
        {
            fclose(fp1);
        }
        if (fp2 != NULL)
        {
            fclose(fp2);
        }
        return 0;
    }
    fclose(fp1);
    fclose(fp2);
    return 1;
}
