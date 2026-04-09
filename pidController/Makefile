CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -O2

# 目标可执行文件
TARGET = test_pid

# 源文件和对应的目标文件
SRCS = main.cpp pidController.cpp
OBJS = $(SRCS:.cpp=.o)

# 默认编译目标
all: $(TARGET)

# 链接目标文件生成可执行文件
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# 编译每个 cpp 文件到 o 文件。添加了对头文件的依赖
%.o: %.cpp pidController.hpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# 清除编译产物
clean:
	rm -f $(OBJS) $(TARGET)

# 伪目标，防止和目录下同名文件冲突
.PHONY: all clean
