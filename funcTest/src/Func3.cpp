#include "../include/Func3.hpp"
#include <iostream>

namespace control {

void Func3::run(const Input &input, Output &output) {
  // 可以在前后写您自由发挥的框架级业务逻辑
  // std::cout << "[Func3] execution started" << std::endl;

  // === MBD_AUTO_GEN_BEGIN [Func3] ===
  Func1Traits::Output f1Out;
  Func2Traits::Output f2Out;

  // Execution for f1
  Func1Traits::Input f1In;
  f1In.value = input.value;
  sub_.f1.run(f1In, f1Out);

  for (int i = 0; i < 3; i += 1) {
    if (f1Out.result > 10.0 + i) {
      // Execution for f2
      Func2Traits::Input f2In;
      f2In.in1 = f1Out.result;
      f2In.in2 = param_.in2Const;
      sub_.f2.run(f2In, f2Out);
    }
  }

  // Output mapping
  output.out1 = f2Out.out1;
  output.out2 = f2Out.out2;
  // === MBD_AUTO_GEN_END [Func3] ===

  // 比如这里可以截获异常或统计计算时间
}

} // namespace control
