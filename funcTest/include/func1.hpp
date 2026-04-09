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
  
  struct Sub {
      // 底部节点，不调子节点
  };
};

// 核心组件 Func1 声明
class Func1 : public FuncModule<Func1Traits> {
public:
  using FuncModule::FuncModule; // 零样板代码：引入全套基类实例化方法，再也不用改构造

  void run(const Input &input, Output &output) override;
};

} // namespace control
