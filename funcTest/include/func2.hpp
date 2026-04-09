#pragma once

#include "FuncModule.hpp"

namespace control {

using Real = double;

// 将功能独立的数据类型聚合到一个 Traits 类中整合管理
struct Func2Traits {
  struct Input {
    Real in1 = 0.0;
    Real in2 = 0.0;
  };

  struct Output {
    Real out1 = 0.0;
    Real out2 = 0.0;
  };

  struct Param {
    Real m = 1.0;
  };

  struct State {
    Real s = 0.0;
  };

  struct Sub {
      // 底部节点，不调子节点
  };
};

// 核心组件 Func2 声明
class Func2 : public FuncModule<Func2Traits> {
public:
  using FuncModule::FuncModule;

  void run(const Input &input, Output &output) override;
};

} // namespace control
