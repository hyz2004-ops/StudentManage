#ifndef ADMIN_H
#define ADMIN_H

#define ADMIN_NAME_LEN 20
#define ADMIN_PWD_LEN  20

/* 管理员账号信息 */
typedef struct
{
    char username[ADMIN_NAME_LEN];
    char password[ADMIN_PWD_LEN];
} Admin;

//初始化为默认账号 admin / 123456 
void initAdmin(Admin *admin);

//从文件加载账号密码, 文件不存在时保留默认值
void loadAdmin(Admin *admin, const char *filename);

//把账号密码保存到文件
void saveAdmin(const Admin *admin, const char *filename);

//登录验证
int  adminLogin(const Admin *admin, const char *user, const char *pwd);

//修改密码
int  adminChangePassword(Admin *admin, const char *oldPwd, const char *newPwd);

#endif
