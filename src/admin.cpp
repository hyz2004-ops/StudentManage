#include "admin.h"

#include <iostream>
#include <cstring>
#include <cstdio>
using namespace std;

//默认账号密码 
#define DEFAULT_ADMIN_NAME "admin"
#define DEFAULT_ADMIN_PWD  "123456"



//初始化管理员账号密码
void initAdmin(Admin *admin)
{
    if (admin == NULL)
    {
        return;
    }
    strcpy(admin->username, DEFAULT_ADMIN_NAME);
    strcpy(admin->password, DEFAULT_ADMIN_PWD);
}



//从文件读取管理员账号密码，若文件不存在则使用默认账号密码
void loadAdmin(Admin *admin, const char *filename)
{
    FILE *fp;
    char  user[ADMIN_NAME_LEN];
    char  pwd[ADMIN_PWD_LEN];

    if (admin == NULL || filename == NULL)
    {
        return;
    }

    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        return;                     /* 首次运行, 使用默认账号 */
    }
    if (fscanf(fp, "%19s %19s", user, pwd) == 2)
    {
        strcpy(admin->username, user);
        strcpy(admin->password, pwd);
    }
    fclose(fp);
}



//把管理员账号密码写入文件
void saveAdmin(const Admin *admin, const char *filename)
{
    FILE *fp;

    if (admin == NULL || filename == NULL)
    {
        return;
    }

    fp = fopen(filename, "w");
    if (fp == NULL)
    {
        cout << "保存账号文件 " << filename << " 失败" << endl;
        return;
    }
    fprintf(fp, "%s %s\n", admin->username, admin->password);
    fclose(fp);
}


//校验输入的用户名和密码是否与管理员一致
int adminLogin(const Admin *admin, const char *user, const char *pwd)
{
    if (admin == NULL || user == NULL || pwd == NULL)
    {
        return 0;
    }
    return (strcmp(admin->username, user) == 0
            && strcmp(admin->password, pwd) == 0) ? 1 : 0;
}


//校验原密码, 正确则更新为新密码
int adminChangePassword(Admin *admin, const char *oldPwd, const char *newPwd)
{
    if (admin == NULL || oldPwd == NULL || newPwd == NULL)
    {
        return 0;
    }
    if (strcmp(admin->password, oldPwd) != 0)
    {
        return 0;
    }
    if (strlen(newPwd) >= ADMIN_PWD_LEN)
    {
        return 0;
    }
    strcpy(admin->password, newPwd);
    return 1;
}
