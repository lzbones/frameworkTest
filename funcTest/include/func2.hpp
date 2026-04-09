#pragma once

namespace control {

using Real = double;

// 核心组件 Func2 声明
class Func2 {
public:
    struct Input {
        Real in1 = 0.0;
        Real in2 = 0.0;
    };
    
    struct Output {
        Real out1 = 0.0;
        Real out2 = 0.0;
    };
    
    struct Param {
        Real m = 1.0;
    };
    
    struct State {
        Real s = 0.0;
    };

    explicit Func2(const Param& param);
    
    void run(const Input& input, Output& output);
    
    void setParam(const Param& param);
    void resetParam();
    
    void setState(const State& state);
    void resetState();

private:
    Param param_;
    State state_;
};

class Func2Builder {
public:
    Func2Builder() = default;
    
    Func2Builder& withMultiplier(Real multiplier);
    
    [[nodiscard]] Func2 build() const;

private:
    Func2::Param param_;
};

} // namespace control
