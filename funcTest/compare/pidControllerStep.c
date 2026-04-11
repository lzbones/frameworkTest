// pidControllerStep.c
#include "pidControllerTypes.h"
#include <math.h>

/**
 * @brief 单自由度 PID 控制器模块，实现比例-积分-微分控制；前置条件：param->Ts >
 * 0 且 param->UMax >= param->UMin（由接口边界层参数校验保证）
 * @en_name pidControllerStep
 * @cn_name 单自由度PID控制器
 * @type widget_module
 * @config cn_name=比例增益, en_name=Kp, desc=比例环节增益, unit=1, type=Real,
 * range=[0,100], default=1.0
 * @config cn_name=积分增益, en_name=Ki, desc=积分环节增益, unit=1, type=Real,
 * range=[0,50], default=0.1
 * @config cn_name=微分增益, en_name=Kd, desc=微分环节增益, unit=1, type=Real,
 * range=[0,20], default=0.01
 * @config cn_name=采样周期, en_name=Ts, desc=离散采样时间, unit=s, type=Real,
 * range=[0.001,1.0], default=0.01
 * @config cn_name=输出上限, en_name=UMax, desc=控制器输出上限, unit=V,
 * type=Real, range=[-100,100], default=100
 * @config cn_name=输出下限, en_name=UMin, desc=控制器输出下限, unit=V,
 * type=Real, range=[-100,100], default=-100
 * @config cn_name=抗积分饱和系数, en_name=AwGain, desc=抗积分饱和回馈系数,
 * unit=1, type=Real, range=[0,1], default=0.5
 * @param[IN] Real Setpoint 期望值
 * @param[IN] Real Feedback 实际反馈值
 * @param[OUT] Real ControlOutput PID控制输出
 * @var Real PrevError 上一采样周期误差值
 * @var Real IntegralSum 积分累加值
 * @granularity atomic
 * @tag_level1 控制
 * @tag_level2 PID控制
 * @formula \f[
 * u(t) = K_p e(t) + K_i \int e(t) dt + K_d \frac{de(t)}{dt}
 * \f]
 * @version 1.0
 * @date 2026-02-08
 * @author aide
 */
void pidControllerStep(const PidControllerStepInput_t *input,
                       const PidControllerStepParam_t *param,
                       PidControllerStepState_t *state,
                       PidControllerStepOutput_t *output) {
  Real error0;
  Real derivative0;
  Real integralCandidate0;
  Real rawOutput0;
  Real upperClamped0;
  Real finalOutput0;

  // step 1: error
  error0 = input->Setpoint - input->Feedback;

  // step 2: integral and derivative
  integralCandidate0 = state->IntegralSum + error0 * param->Ts;
  derivative0 = (error0 - state->PrevError) / param->Ts;

  // step 3: unconstrained output and saturation
  rawOutput0 = param->Kp * error0 + param->Ki * integralCandidate0 +
               param->Kd * derivative0;
  upperClamped0 = fminf(rawOutput0, param->UMax);
  finalOutput0 = fmaxf(upperClamped0, param->UMin);

  // step 4: anti-windup back-calculation and state update
  state->IntegralSum =
      integralCandidate0 + param->AwGain * (finalOutput0 - rawOutput0);
  state->PrevError = error0;

  // step 5: output
  output->ControlOutput = finalOutput0;
}
