# ============================================
# 学生成绩管理系统 Makefile
# ============================================

# 编译器设置
CXX      = g++
CXXFLAGS = -Wall -Wextra -std=c++11 -g

# 目标可执行文件名
TARGET   = student_manage

# 源文件与目标文件
SRCS     = main.cpp Student.cpp
OBJS     = $(SRCS:.cpp=.o)

# ============================================
# 默认目标：编译生成可执行文件
# ============================================
all: $(TARGET)

# 链接：将所有 .o 文件链接成可执行文件
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# 编译规则：.cpp -> .o
# Student.o 同时依赖 Student.h（头文件改动时自动重编译）
main.o: main.cpp Student.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

Student.o: Student.cpp Student.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

# ============================================
# 实用目标
# ============================================

# 运行程序
run: $(TARGET)
	./$(TARGET)

# 清理编译产物
clean:
	rm -f $(OBJS) $(TARGET)

# 彻底清理（包括数据文件）
distclean: clean
	rm -f student.txt delete.txt

# 伪目标（不生成同名文件）
.PHONY: all run clean distclean