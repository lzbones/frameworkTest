#include "simpleMath.hpp"
#include <iostream>

int main() {
    using namespace control;

    // 1. 初始化类并注定参数 
    SimpleMath mathBlock = SimpleMathBuilder()
                               .withMultiplier(2.5) 
                               .build();

    // 2. 显式赋予公共输入和输出结构体大括号初值（使用类辖定符，血统纯正清晰！）
    SimpleMath::Input input = { .value = 0.0 };
    SimpleMath::Output output = { .result = 0.0 };
    
    // 显式赋值一个偏置量作为 State 的初值
    SimpleMath::State state = { .offset = 1.0 };
    mathBlock.setState(state);

    std::cout << "Simulating: output = (input + 1.0) * 2.5\n\n";

    // 3. 五个步长的连续运行测试
    for (int step = 1; step <= 5; step++) {
        input.value = step; 
        
        mathBlock.run(input, output);
        
        std::cout << "Step " << step 
                  << " | IN: " << input.value 
                  << " -> OUT: " << output.result 
                  << "\n";
    }

    return 0;
}
