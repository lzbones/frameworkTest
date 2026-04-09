#pragma once

namespace control {

using Real = double;

/**
 * @brief pidController 核心输入
 */
struct PidControllerStepInput {
  Real r = 0.0; // 参考设定值 (Reference)
  Real y = 0.0; // 实际反馈值 (Feedback / Process Variable)
};

/**
 * @brief pidController 核心输出
 */
struct PidControllerStepOutput {
  Real u = 0.0; // 最终的控制律输出 (Control Signal)
};

/**
 * @brief pidController 算法参数
 */
struct PidControllerStepParam {
  Real kp = 1.0;                 // 比例增益 K_p
  Real ki = 0.1;                 // 积分增益 K_i
  Real kd = 0.01;                // 微分增益 K_d
  Real ts = 0.01;                // 采样周期 T_s
  Real uMin = -100.0;            // 控制量下限 U_min
  Real uMax = 100.0;             // 控制量上限 U_max
  Real kaw = 0.5;                // 抗积分饱和增益 K_aw
};

/**
 * @brief pidController 内部状态 
 */
struct PidControllerStepState {
  Real ePrev = 0.0;              // 上一时刻的误差 e(k-1)
  Real iSum = 0.0;               // 积分累计项 \int e dt
};

/**
 * @brief 面向对象风格的 PID 控制器
 */
class PidController {
public:
    explicit PidController(const PidControllerStepParam& param);
    
    // 核心调用步骤：采用 Input 结构体入参，Output 结构体引用出参的设计模板
    void step(const PidControllerStepInput& input, PidControllerStepOutput& output);
    
    // 参数的动态设置与重置（恢复为头文件默认值）
    void setParam(const PidControllerStepParam& param);
    void resetParam();

    // 内部状态的强制覆盖与重置（恢复为零状态）
    void setState(const PidControllerStepState& state);
    void resetState();

private:
    // Param 和 State 被优雅地收束封装在内部
    PidControllerStepParam param_;
    PidControllerStepState state_;
};

/**
 * @brief Builder 模式的 PID 构造器
 */
class PidControllerBuilder {
public:
    PidControllerBuilder() = default;
    
    PidControllerBuilder& withKp(Real kp);
    PidControllerBuilder& withKi(Real ki);
    PidControllerBuilder& withKd(Real kd);
    PidControllerBuilder& withTs(Real ts);
    PidControllerBuilder& withULimits(Real uMin, Real uMax);
    PidControllerBuilder& withKaw(Real kaw);
    
    [[nodiscard]] PidController build() const;

private:
    PidControllerStepParam param_;
};

} // namespace control
