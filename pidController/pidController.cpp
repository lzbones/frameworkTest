#include "pidController.hpp"
#include <algorithm>

namespace control {

// --- PidController Implementation ---

PidController::PidController(const PidControllerStepParam &param)
    : param_(param) {}

void PidController::step(const PidControllerStepInput &input,
                         PidControllerStepOutput &output) {
  // step 1: 计算误差 e(k) = r(k) - y(k)
  const Real e = input.r - input.y;

  // step 2: 积分与微分项预计算
  const Real iCandidate = state_.iSum + e * param_.ts;
  const Real de = (e - state_.ePrev) / param_.ts;

  // step 3: 计算无限制情况下的原始控制量 u_raw，再经过饱和限幅算得真实控制量 u
  const Real uRaw = param_.kp * e + param_.ki * iCandidate + param_.kd * de;
  const Real upperClamped = std::min(uRaw, param_.uMax);
  const Real u = std::max(upperClamped, param_.uMin);

  // step 4: 结合 Anti-windup 回馈更新累积积分状态，并缓存当步误差
  state_.iSum = iCandidate + param_.kaw * (u - uRaw);
  state_.ePrev = e;

  // step 5: 向传入的 Output 结构体中写值
  output.u = u;
}

void PidController::setParam(const PidControllerStepParam &param) {
  param_ = param;
}

void PidController::resetParam() {
  // 利用现代 C++ 的值初始化 (Value Initialization) 或称为统一初始化 (Uniform
  // Initialization)：
  // 生成一个携带头文件内建默认值的临时匿名结构体进行对位覆盖，从而绝缘任何魔法数！
  param_ = PidControllerStepParam{};
}

void PidController::setState(const PidControllerStepState &state) {
  state_ = state;
}

void PidController::resetState() {
  // 同理，生成一个全新的、各成员为 0.0 的默认状态结构体直接覆盖全局状态
  state_ = PidControllerStepState{};
}

// --- PidControllerBuilder Implementation ---

PidControllerBuilder &PidControllerBuilder::withKp(Real kp) {
  param_.kp = kp;
  return *this;
}

PidControllerBuilder &PidControllerBuilder::withKi(Real ki) {
  param_.ki = ki;
  return *this;
}

PidControllerBuilder &PidControllerBuilder::withKd(Real kd) {
  param_.kd = kd;
  return *this;
}

PidControllerBuilder &PidControllerBuilder::withTs(Real ts) {
  param_.ts = ts;
  return *this;
}

PidControllerBuilder &PidControllerBuilder::withULimits(Real uMin, Real uMax) {
  param_.uMin = uMin;
  param_.uMax = uMax;
  return *this;
}

PidControllerBuilder &PidControllerBuilder::withKaw(Real kaw) {
  param_.kaw = kaw;
  return *this;
}

PidController PidControllerBuilder::build() const {
  return PidController(param_);
}

} // namespace control
