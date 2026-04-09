#include "../include/Func3.hpp"
#include <iostream>

int main() {
  using namespace control;
  std::cout << "--- Func3 Topology Demo ---\n\n";

  // 使用组合建造者，将所有零散的配置整合在一起
  Func3 f3 = Func3Builder()
                 .withF1Multiplier(2.0)
                 .withF2Multiplier(3.0)
                 .withIn2Const(2.0)
                 .build();

  // Func3 的输入输出格式已经与子组件做好了特性隔离
  Func3::Input input = {.value = 5.0};
  Func3::Output output;

  // 结构化聚合所有组件的状态
  Func3::State state = {
      .s1 = {.offset = 1.0},
      .s2 = {.s = 0.5}
  };
  
  f3.setState(state);
  
  // 仅对外暴漏最顶层的单次运行函数
  f3.run(input, output);

  std::cout << "[Func3 Integrated Pipeline Test]\n";
  std::cout << "  Input:  value=" << input.value << "\n";
  std::cout << "  State:  f1.offset=" << state.s1.offset
            << ", f2.s=" << state.s2.s << "\n";
  std::cout << "  Param:  f1.multiplier=2.0, f2.m=3.0, in2_const=2.0\n\n";

  std::cout << "  Output Pipeline Results:\n";
  std::cout << "   - Out1_final: " << output.out1 << "\n";
  std::cout << "   - Out2_final: " << output.out2 << "\n\n";

  std::cout << "--- End of Demo ---\n";
  return 0;
}
