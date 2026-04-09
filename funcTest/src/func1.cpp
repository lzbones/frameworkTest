#include "../include/Func1.hpp"

namespace control {

// --- Func1 Implementation ---

void Func1::run(const Input &input, Output &output) {
  output.result = (input.value + state_.offset) * param_.multiplier;
}

} // namespace control
