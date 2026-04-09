#include "../include/Func2.hpp"

namespace control {

// --- Func2 Implementation ---

void Func2::run(const Input &input, Output &output) {
  // 使用新的参数名: in1, in2, s, m 等等
  output.out1 = (input.in1 + input.in2 + state_.s) * param_.m;
  // 给 out2 随便安排一个演示算法
  output.out2 = input.in1 - input.in2;
}

} // namespace control
