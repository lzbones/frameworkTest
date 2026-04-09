// [AUTO-GENERATED] by MBD Codegen. Do not edit manually.
#pragma once

#include "Func1.hpp"
#include "Func2.hpp"
#include "FuncModule.hpp"

namespace control {

struct Func3Traits {
  struct Input {
    Real value = 0.0;
  };

  struct Output {
    Real out1 = 0.0;
    Real out2 = 0.0;
  };

  struct Param {
    Real in2_const = 0.0;
  };

  struct State {
  };

  struct Sub {
    Func1 f1;
    Func2 f2;
  };

};

class Func3 : public FuncModule<Func3Traits> {
public:
  using FuncModule::FuncModule;

  void run(const Input &input, Output &output) override;
};

} // namespace control
