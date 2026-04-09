#include "../include/Func1.hpp"
#include "../include/Func2.hpp"
#include "../include/Func3.hpp"
#include <iostream>

int main() {
  using namespace control;
  std::cout << "--- Func3 Topology Demo (DI with SubFunc) ---\n\n";

  // 1. 外部独立实例化并配置 Func1
  Func1 f1(Func1Traits::Param{.multiplier = 2.0});
  f1.setState({.offset = 1.0});

  // 2. 外部独立实例化并配置 Func2
  Func2 f2(Func2Traits::Param{.m = 3.0});
  f2.setState({.s = 0.5});

  // 3. 将组装好的实体依赖注入给 Func3 的专属托盘 (Sub)
  Func3 f3(
      Func3Traits::Param{.in2_const = 2.0},
      Func3Traits::Sub{
          .f1 = std::move(f1),
          .f2 = std::move(f2)
      }
  );

  // Func3 闭环输入
  Func3::Input input = {.value = 5.0};
  Func3::Output output;

  // 验证拓扑
  f3.run(input, output);

  std::cout << "[Func3 Integrated Pipeline Test]\n";
  std::cout << "  Input:  value=" << input.value << "\n";
  std::cout << "  Param:  in2_const=2.0 (inner parameters natively carried by f1/f2)\n\n";

  std::cout << "  Output Pipeline Results:\n";
  std::cout << "   - Out1_final: " << output.out1 << "\n";
  std::cout << "   - Out2_final: " << output.out2 << "\n\n";

  std::cout << "--- End of Demo ---\n";
  return 0;
}
