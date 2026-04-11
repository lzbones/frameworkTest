// pidControllerTypes.h
#ifndef PID_CONTROLLER_TYPES_H
#define PID_CONTROLLER_TYPES_H

#include "baseTypes.h"

/**
 * @brief pidController输入
 * @en_name PidControllerStepInput
 * @tag STRUCT
 * @field name=Setpoint, type=Real, unit=1, desc=desired value
 * @field name=Feedback, type=Real, unit=1, desc=actual feedback value
 * @version 1.0
 * @date 2026-02-08
 * @author aide
 */
typedef struct {
    Real Setpoint;              // desired value
    Real Feedback;              // actual feedback value
} PidControllerStepInput_t;

/**
 * @brief pidController参数
 * @en_name PidControllerStepParam
 * @tag STRUCT
 * @field name=Kp, type=Real, unit=1, desc=proportional gain
 * @field name=Ki, type=Real, unit=1, desc=integral gain
 * @field name=Kd, type=Real, unit=1, desc=derivative gain
 * @field name=Ts, type=Real, unit=s, desc=sampling period, unit: s
 * @field name=UMax, type=Real, unit=1, desc=output upper limit
 * @field name=UMin, type=Real, unit=1, desc=output lower limit
 * @field name=AwGain, type=Real, unit=1, desc=anti-windup gain
 * @version 1.0
 * @date 2026-02-08
 * @author aide
 */
typedef struct {
    Real Kp;                    // proportional gain
    Real Ki;                    // integral gain
    Real Kd;                    // derivative gain
    Real Ts;                    // sampling period, unit: s
    Real UMax;                  // output upper limit
    Real UMin;                  // output lower limit
    Real AwGain;                // anti-windup gain
} PidControllerStepParam_t;

/**
 * @brief pidController状态
 * @en_name PidControllerStepState
 * @tag STRUCT
 * @field name=PrevError, type=Real, unit=1, desc=previous sample period error
 * @field name=IntegralSum, type=Real, unit=1, desc=integral accumulator
 * @version 1.0
 * @date 2026-02-08
 * @author aide
 */
typedef struct {
    Real PrevError;             // previous sample period error
    Real IntegralSum;           // integral accumulator
} PidControllerStepState_t;

/**
 * @brief pidController输出
 * @en_name PidControllerStepOutput
 * @tag STRUCT
 * @field name=ControlOutput, type=Real, unit=1, desc=PID control output
 * @version 1.0
 * @date 2026-02-08
 * @author aide
 */
typedef struct {
    Real ControlOutput;         // PID control output
} PidControllerStepOutput_t;

void pidControllerStep(const PidControllerStepInput_t* input,
                       const PidControllerStepParam_t* param,
                       PidControllerStepState_t* state,
                       PidControllerStepOutput_t* output);

#endif /* PID_CONTROLLER_TYPES_H */
