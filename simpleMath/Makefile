CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -O2

# 最终生成的可执行文件
TARGET = test_simple

# 依赖的目标文件集合
OBJS = simpleMathMain.o simpleMath.o

# 默认规则
all: $(TARGET)

# 链接生成可执行文件
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

# 独立编译 main 源文件 
simpleMathMain.o: simpleMathMain.cpp simpleMath.hpp
	$(CXX) $(CXXFLAGS) -c simpleMathMain.cpp -o simpleMathMain.o

# 独立编译核心算子源文件
simpleMath.o: simpleMath.cpp simpleMath.hpp
	$(CXX) $(CXXFLAGS) -c simpleMath.cpp -o simpleMath.o

# 清理构建产物
clean:
	rm -f $(OBJS) $(TARGET)
