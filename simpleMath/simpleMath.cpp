#include "simpleMath.hpp"

namespace control {

// --- SimpleMath Implementation ---

SimpleMath::SimpleMath(const Param& param)
    : param_(param) {
}

void SimpleMath::run(const Input& input, Output& output) {
    // 核心公式实现： 输出 = (输入 + 状态) * 参数
    output.result = (input.value + state_.offset) * param_.multiplier;
}

void SimpleMath::setParam(const Param& param) {
    param_ = param;
}

void SimpleMath::resetParam() {
    param_ = Param{};
}

void SimpleMath::setState(const State& state) {
    state_ = state;
}

void SimpleMath::resetState() {
    state_ = State{};
}


// --- SimpleMathBuilder Implementation ---

SimpleMathBuilder& SimpleMathBuilder::withMultiplier(Real multiplier) {
    param_.multiplier = multiplier;
    return *this;
}

SimpleMath SimpleMathBuilder::build() const {
    return SimpleMath(param_);
}

} // namespace control
