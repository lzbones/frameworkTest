#include "../include/func1.hpp"
#include "../include/func2.hpp"
#include <iostream>

int main() {
    using namespace control;
    std::cout << "--- Func1 & Func2 Standalone Demo ---\n\n";

    // 1. 测试 Func1 的黑盒调用
    Func1 f1 = Func1Builder().withMultiplier(2.0).build();
    Func1::Input in1 = { .value = 5.0 };
    Func1::Output out1;
    Func1::State s1 = { .offset = 1.0 };
    f1.setState(s1);

    f1.run(in1, out1);
    
    std::cout << "[Func1 Test]\n";
    std::cout << "  Rule:   result = (value + offset) * multiplier\n";
    std::cout << "  Input:  value=" << in1.value << "\n";
    std::cout << "  State:  offset=" << s1.offset << "\n"; 
    std::cout << "  Param:  multiplier=2.0\n";
    std::cout << "  Result: " << out1.result << "\n\n";

    // 2. 测试改名后的 Func2 
    Func2 f2 = Func2Builder().withMultiplier(3.0).build();
    Func2::Input in2 = { .in1 = 10.0, .in2 = 2.0 };
    Func2::Output out2;
    Func2::State s2 = { .s = 0.5 };
    f2.setState(s2);

    f2.run(in2, out2);
    
    std::cout << "[Func2 Test]\n";
    std::cout << "  Rule1:  out1 = (in1 + in2 + s) * m\n";
    std::cout << "  Rule2:  out2 = in1 - in2\n";
    std::cout << "  Input:  in1=" << in2.in1 << ", in2=" << in2.in2 << "\n";
    std::cout << "  State:  s=" << s2.s << "\n";
    std::cout << "  Param:  m=3.0\n";
    std::cout << "  Out1:   " << out2.out1 << "\n";
    std::cout << "  Out2:   " << out2.out2 << "\n\n";

    std::cout << "--- End of Standalone Demo ---\n";
    return 0;
}
