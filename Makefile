# 编译器设置（-Iinclude 让源文件中的 #include "xxx.h" 直接可用）
CXX      = g++
INCDIR   = include
CXXFLAGS = -Wall -Wextra -std=c++11 -g -I$(INCDIR)

# 目录设置
SRCDIR   = src
OBJDIR   = build
BINDIR   = bin

# 目标可执行文件名
TARGET   = $(BINDIR)/Mystu

# 自动收集源文件与头文件
SRCS     = $(wildcard $(SRCDIR)/*.cpp)
OBJS     = $(patsubst $(SRCDIR)/%.cpp,$(OBJDIR)/%.o,$(SRCS))
HEADS    = $(wildcard $(INCDIR)/*.h)


# 默认目标：编译生成可执行文件
all: $(TARGET)

# 链接：将所有 .o 文件链接成可执行文件
$(TARGET): $(OBJS) | $(BINDIR)
	$(CXX) $(CXXFLAGS) -o $@ $^

# 编译规则：src/xxx.cpp -> build/xxx.o（任一头文件改动时全部重编译）
$(OBJDIR)/%.o: $(SRCDIR)/%.cpp $(HEADS) | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# 自动创建输出目录
$(BINDIR) $(OBJDIR):
	mkdir -p $@



# 运行程序
run: $(TARGET)
	./$(TARGET)

# 清理编译产物
clean:
	rm -rf $(OBJDIR) $(TARGET)

# 彻底清理（包括数据文件）
distclean: clean
	rm -f student.txt delete.txt admin.txt

# 伪目标
.PHONY: all run clean distclean
