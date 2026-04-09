#include "../include/Func3.hpp"
#include <iostream>

namespace control {

void Func3::run(const Input &input, Output &output) {
  // 可以在前后写您自由发挥的框架级业务逻辑
  // std::cout << "[Func3] execution started" << std::endl;

  // === MBD_AUTO_GEN_BEGIN [Func3] ===
  // Execution for f1
  Func1Traits::Input f1_in;
  f1_in.value = input.value;
  Func1Traits::Output f1_out;
  sub_.f1.run(f1_in, f1_out);

  // Execution for f2
  Func2Traits::Input f2_in;
  f2_in.in1 = f1_out.result;
  f2_in.in2 = param_.in2_const;
  Func2Traits::Output f2_out;
  sub_.f2.run(f2_in, f2_out);

  // Output mapping
  output.out1 = f2_out.out1;
  output.out2 = f2_out.out2;
  // === MBD_AUTO_GEN_END [Func3] ===

  // 比如这里可以截获异常或统计计算时间
}

} // namespace control
