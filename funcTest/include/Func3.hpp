#pragma once

#include "Func1.hpp"
#include "Func2.hpp"
#include "FuncModule.hpp"

namespace control {

struct Func3Traits {
  // 复用 Func1 和 Func2 的核心输入/输出类型
  using Input = Func1Traits::Input;
  using Output = Func2Traits::Output;

  struct Param {
    Func1Traits::Param p1;
    Func2Traits::Param p2;
    Real in2_const = 0.0;
  };

  struct State {
    Func1Traits::State s1;
    Func2Traits::State s2;
  };
};

class Func3 : public FuncModule<Func3Traits> {
public:
  explicit Func3(const Param &param);

  void run(const Input &input, Output &output) override;

private:
  // Func3 扮演“控制器容器”或组合模块，内含 Func1 与 Func2 原型
  Func1 f1_;
  Func2 f2_;
};

class Func3Builder {
public:
  Func3Builder() = default;

  Func3Builder &withF1Multiplier(Real multiplier);
  Func3Builder &withF2Multiplier(Real multiplier);
  Func3Builder &withIn2Const(Real in2Const);

  [[nodiscard]] Func3 build() const;

private:
  Func3::Param param_;
};

} // namespace control
