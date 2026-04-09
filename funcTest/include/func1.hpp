#pragma once

namespace control {

using Real = double;

// 核心组件 Func1 声明
class Func1 {
public:
    struct Input {
        Real value = 0.0;
    };
    
    struct Output {
        Real result = 0.0;
    };
    
    struct Param {
        Real multiplier = 1.0;
    };
    
    struct State {
        Real offset = 0.0;
    };

    explicit Func1(const Param& param);
    
    void run(const Input& input, Output& output);
    
    void setParam(const Param& param);
    void resetParam();
    
    void setState(const State& state);
    void resetState();

private:
    Param param_;
    State state_;
};

class Func1Builder {
public:
    Func1Builder() = default;
    
    Func1Builder& withMultiplier(Real multiplier);
    
    [[nodiscard]] Func1 build() const;

private:
    Func1::Param param_;
};

} // namespace control
