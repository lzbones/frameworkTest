#include "../include/func2.hpp"

namespace control {

// --- Func2 Implementation ---

Func2::Func2(const Param &param) : param_(param) {}

void Func2::run(const Input &input, Output &output) {
  // 使用新的参数名: in1, in2, s, m 等等
  output.out1 = (input.in1 + input.in2 + state_.s) * param_.m;
  // 给 out2 随便安排一个演示算法
  output.out2 = input.in1 - input.in2;
}

void Func2::setParam(const Param &param) { param_ = param; }

void Func2::resetParam() { param_ = Param{}; }

void Func2::setState(const State &state) { state_ = state; }

void Func2::resetState() { state_ = State{}; }

// --- Func2Builder Implementation ---

Func2Builder &Func2Builder::withMultiplier(Real multiplier) {
  param_.m = multiplier;
  return *this;
}

Func2 Func2Builder::build() const { return Func2(param_); }

} // namespace control
