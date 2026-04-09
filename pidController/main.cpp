#include "pidController.hpp"
#include <iomanip>
#include <iostream>

int main() {
  std::cout << "--- OOP Framework PID Controller Test Start ---\n";

  using namespace control;

  // 1. 初始化控制器，并将参数与系统内存状态死死封装在类实例内
  PidController pid = PidControllerBuilder()
                          .withKp(1.0)
                          .withKi(0.5)
                          .withKd(0.1)
                          .withTs(0.01)
                          .withULimits(-100.0, 100.0)
                          .withKaw(1.0)
                          .build();

  // 2. 初始化明确暴露给业务端的两大接口交互结构：Input 和 Output
  PidControllerStepInput input;
  input.r = 50.0;  // 设定系统初态
  input.y = 0.0;

  PidControllerStepOutput output;

  std::cout << "Reference r(k): " << std::fixed << std::setprecision(2)
            << input.r << "\n\n";
  std::cout << "Step\ty(k)\t\tu(k)\n";
  std::cout << "----------------------------------------------\n";

  // 3. 模拟系统运行和控制循环
  for (int step = 1; step <= 50; step++) {
    // 这就是您需要的终极模板：利用面向对象屏蔽底层，同时暴露出清晰的 input 与 output 结构
    pid.step(input, output);

    std::cout << step << "\t" << std::fixed << std::setprecision(4) << input.y
              << "\t\t" << std::fixed << std::setprecision(4) << output.u
              << "\n";

    // 利用最终计算的输出控制律更新反馈
    input.y += 0.1 * output.u;
  }

  std::cout << "----------------------------------------------\n";
  std::cout << "---     PID Controller Test End     ---\n";

  return 0;
}
