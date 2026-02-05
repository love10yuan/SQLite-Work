# 编译器和编译选项
CXX = g++
CXXFLAGS = -std=c++11 -Wall  # C++11标准，显示警告
LIBS = -lsqlite3  # 链接SQLite3库（必须加，否则编译失败）

# 目标可执行文件名
TARGET = studentdb

# 源代码文件（src目录下所有.cpp）
SRCS = $(wildcard src/*.cpp)

# 编译规则：生成可执行文件
$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LIBS)

# 清理规则：删除可执行文件
clean:
	rm -f $(TARGET)
