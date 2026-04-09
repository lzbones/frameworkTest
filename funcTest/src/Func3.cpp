#include "../include/Func3.hpp"

namespace control {

// --- Func3 Implementation ---

// 必须在初始化列表中将组合参数向下分发给组件
Func3::Func3(const Param &param)
    : FuncModule(param), f1_(param.p1), f2_(param.p2) {}

void Func3::run(const Input &input, Output &output) {
  // 1. 同步组件状态：以应对实时跑环中 state_ 发生变动的情况
  f1_.setState(state_.s1);
  f2_.setState(state_.s2);

  // 2. 内部也可以同步参数，如果框架支持运行时动态更新参的话
  f1_.setParam(param_.p1);
  f2_.setParam(param_.p2);

  // 3. 执行前级模块 Func1
  Func1Traits::Output out1;
  f1_.run(input, out1);

  // 4. 将 Func1 结果转移构造给 Func2 的专属输入 (模拟链路)
  Func2Traits::Input in2 = {.in1 = out1.result, .in2 = param_.in2_const};

  // 5. 执行后级模块 Func2，直接用外部传入的 Output 接收指针或者引用
  f2_.run(in2, output);
}

// --- Func3Builder Implementation ---

Func3Builder &Func3Builder::withF1Multiplier(Real multiplier) {
  param_.p1.multiplier = multiplier;
  return *this;
}

Func3Builder &Func3Builder::withF2Multiplier(Real multiplier) {
  param_.p2.m = multiplier;
  return *this;
}

Func3Builder &Func3Builder::withIn2Const(Real in2Const) {
  param_.in2_const = in2Const;
  return *this;
}

Func3 Func3Builder::build() const { return Func3(param_); }

} // namespace control
