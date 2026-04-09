#include "../include/Func3.hpp"

namespace control {

// --- Func3 Implementation ---

void Func3::run(const Input &input, Output &output) {
  // 1. 端口解耦映射：顶层 Input 转换至 Func1 Input
  Func1Traits::Input in1 = {.value = input.value};
  Func1Traits::Output out1;
  sub_.f1.run(in1, out1);

  // 2. 级联数据流：Func1 Output 转换至 Func2 Input
  Func2Traits::Input in2 = {.in1 = out1.result, .in2 = param_.in2_const};

  // 3. 运行后级模块 Func2
  Func2Traits::Output out2;
  sub_.f2.run(in2, out2);

  // 4. 端口解耦映射：Func2 Output 提取至顶层 Output
  output.out1 = out2.out1;
  output.out2 = out2.out2;
}

} // namespace control
