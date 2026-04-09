#include "../include/Func1.hpp"

namespace control {

// --- Func1 Implementation ---

Func1::Func1(const Param &param) : FuncModule(param) {}

void Func1::run(const Input &input, Output &output) {
  output.result = (input.value + state_.offset) * param_.multiplier;
}

// --- Func1Builder Implementation ---

Func1Builder &Func1Builder::withMultiplier(Real multiplier) {
  param_.multiplier = multiplier;
  return *this;
}

Func1 Func1Builder::build() const { return Func1(param_); }

} // namespace control
