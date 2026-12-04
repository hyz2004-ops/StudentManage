# 学生成绩管理系统

结构化程序设计课程设计：C/C++ 多文件实现，覆盖顺序表、单链表、动态内存分配、文件读写、两种查找与三种排序。

## 目录结构

```
├── src/          源文件（.cpp）
│   ├── main.cpp        主控：登录、菜单调度、交互界面
│   ├── student.cpp     学生结构体 + 顺序表（动态数组，自动扩容）
│   ├── linklist.cpp    单链表：删除记录、撤销删除
│   ├── sort.cpp        直接插入 / 直接选择 / 冒泡排序
│   ├── search.cpp      顺序查找 / 二分查找 / 姓名模糊查询
│   ├── fileio.cpp      student.txt / delete.txt 文件读写
│   └── admin.cpp       管理员登录与密码修改
├── include/      头文件（.h，与 src 中模块一一对应）
├── lib/          预留：第三方 / 静态库目录
├── build/        编译中间文件（.o，由 make 自动生成，已 gitignore）
├── bin/          可执行文件 Mystu（由 make 自动生成，已 gitignore）
├── Makefile      工程构建脚本
└── README.md     本说明
```

## 编译运行

在项目根目录执行：

```bash
make        # 编译，生成 bin/Mystu
make run    # 编译并运行（在根目录运行，保证数据文件路径正确）
make clean  # 清理编译产物（build/ 与 bin/Mystu）
```

新增模块时只需把 `.cpp` 放入 `src/`、`.h` 放入 `include/`，
Makefile 会自动收集，无需修改。

默认账号：`admin`，密码：`123456`（可用菜单 13 修改）。

## 数据文件

程序在**项目根目录**读写 `student.txt`（学生数据）、
`delete.txt`（删除日志）、`admin.txt`（账号），
均由程序自动生成，已加入 `.gitignore`。

## 编码说明

源文件为 UTF-8 编码。Windows 下程序启动时会自动执行 `chcp 65001`；
使用 Visual Studio 编译时，请将源文件保存为「UTF-8 带签名(BOM)」
或添加编译选项 `/utf-8`，否则中文提示会乱码。
