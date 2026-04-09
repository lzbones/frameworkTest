#pragma once

#include "FuncModule.hpp"

namespace control {

using Real = double;

// 将原本散落的结构体聚合进一个 Traits (特性) 容器中
struct Func1Traits {
  struct Input {
    Real value = 0.0;
  };

  struct Output {
    Real result = 0.0;
  };

  struct Param {
    Real multiplier = 1.0;
  };

  struct State {
    Real offset = 0.0;
  };
};

// 核心组件 Func1 声明
class Func1 : public FuncModule<Func1Traits> {
public:
  explicit Func1(const Param &param);

  void run(const Input &input, Output &output) override;
};

class Func1Builder {
public:
  Func1Builder() = default;

  Func1Builder &withMultiplier(Real multiplier);

  [[nodiscard]] Func1 build() const;

private:
  Func1::Param param_;
};

} // namespace control
