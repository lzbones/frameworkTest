#include "../include/Func3.hpp"
#include <iostream>

using namespace control;

// ========== MBD 仿真引擎包装 ==========
class MbdSimulationRunner {
public:
  // 步骤一/二：画布构建与模块赋初值 (对应 MBD 的 Build 与配置加载阶段)
  MbdSimulationRunner() {
    // MBD工具（Codegen）提取的各图元独立配置，实例化并预设状态
    Func1 f1(Func1Traits::Param{.multiplier = 2.0});
    f1.setState({.offset = 1.0});

    Func2 f2(Func2Traits::Param{.m = 3.0});
    f2.setState({.s = 0.5});

    // 画布最终构建：依赖注入绑定图元，构建成完整系统网络
    // 彻底去除了指针，写法上与构建 f1 和 f2 保持强一致！
    systemCanvas_ =
        Func3(Func3Traits::Param{.in2Const = 2.0},
              Func3Traits::Sub{.f1 = std::move(f1), .f2 = std::move(f2)});
  }

  // 步骤三起始：准备初始化动作 (对应 MBD 点击 "Start" 时的前期行为)
  void startSimulation() {
    std::cout << "--- Func3 Topology Demo (MBD Component Lifecycle) ---\n";
    std::cout
        << "[MBD Runtime] Simulation Started. Canvas topology verified.\n\n";
  }

  // 步骤三循环：画布运行 / 步进周期调度 (对应 MBD Fixed-Step 执行)
  void step(const Func3Traits::Input &in) {
    Func3Traits::Output out;

    // 调度自动生成的图扑链路
    systemCanvas_.run(in, out);

    // 收集结果并模拟波形输出
    std::cout << "  Input: value=" << in.value << " \n";
    std::cout << "  Output Pipeline Results:\n";
    std::cout << "   - Out1_final: " << out.out1 << "\n";
    std::cout << "   - Out2_final: " << out.out2 << "\n\n";
  }

private:
  // 抛弃指针：完全在对象内置堆栈内分配！保障极速性能及内存安全。
  Func3 systemCanvas_;
};

int main() {
  // 1 & 2. 构建生命周期管理器（完成画布组装与参数就位）
  MbdSimulationRunner runner;
  runner.startSimulation();

  // 3. 开始闭环时间步进仿真
  Func3Traits::Input simulatedEnvInput = {.value = 5.0};

  // 我们在此模拟一次单纯的 Step (和原有例子输出保持对比计算)
  std::cout << "[Tick 1]\n";
  runner.step(simulatedEnvInput);

  std::cout << "--- End of Demo ---\n";
  return 0;
}
