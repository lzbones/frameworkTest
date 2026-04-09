CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -O2 -I./include -MMD -MP

# 目标路径分离
BUILD_DIR = build
SRC_DIR = src

# 最终大一统入口
TARGET = $(BUILD_DIR)/test_funcs

# 模型驱动自动生成 (MBD Code Generation)
MODELS = $(wildcard models/*.json)
GEN_SRCS = $(patsubst models/%.json, $(SRC_DIR)/%.cpp, $(MODELS))

# 物料文件全自动通配符搜索
SRCS = $(wildcard $(SRC_DIR)/*.cpp)
OBJS = $(patsubst $(SRC_DIR)/%.cpp, $(BUILD_DIR)/%.o, $(SRCS))
DEPS = $(OBJS:.o=.d)
# 默认生成最终可执行文件
all: $(TARGET)

.PHONY: all clean generate

generate:
	@if [ -n "$(MODELS)" ]; then \
		python3 scripts/codegen.py $(MODELS); \
	fi

# MBD 生成规则 (使得Make能在文件不存在时自动推导)
# 注意：我们现在使用运行时代码覆盖替换注入机制
$(TARGET): generate $(OBJS)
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
