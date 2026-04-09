CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -O2 -I./include -MMD -MP

# 目标路径分离
BUILD_DIR = build
SRC_DIR = src

# 最终大一统入口
TARGET = $(BUILD_DIR)/test_funcs

# 物料文件全自动通配符搜索
SRCS = $(wildcard $(SRC_DIR)/*.cpp)
OBJS = $(patsubst $(SRC_DIR)/%.cpp, $(BUILD_DIR)/%.o, $(SRCS))
DEPS = $(OBJS:.o=.d)

# 默认生成最终可执行文件
all: $(TARGET)

# 链接目标文件
$(TARGET): $(OBJS)
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

# 规则: 编译src目录下的.cpp至build目录下
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# 清理目标与生成的二进制
clean:
	rm -rf $(BUILD_DIR)

# 包含自动生成的头文件依赖项
-include $(DEPS)
