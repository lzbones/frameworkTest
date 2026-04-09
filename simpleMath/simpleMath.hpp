#pragma once

namespace control {

using Real = double;

// 核心类
class SimpleMath {
public:
    // --- 框架统一定义：四大数据结构体被优雅地收敛并内嵌到作用域中 ---
    struct Input {
        Real value = 0.0;  // 外部传入的具体数值
    };
    
    struct Output {
        Real result = 0.0; // 计算的结果
    };
    
    struct Param {
        Real multiplier = 1.0; // 内部使用的乘数参数
    };
    
    struct State {
        Real offset = 0.0; // 内部缓存的偏量状态
    };

    explicit SimpleMath(const Param& param);
    
    // 核心接口规范
    void run(const Input& input, Output& output);
    
    // 运行时参数的读写
    void setParam(const Param& param);
    void resetParam();
    
    // 运行时状态的强设与还原
    void setState(const State& state);
    void resetState();

private:
    Param param_;
    State state_;
};

// 参数 Builder 构造器
class SimpleMathBuilder {
public:
    SimpleMathBuilder() = default;
    
    SimpleMathBuilder& withMultiplier(Real multiplier);
    
    [[nodiscard]] SimpleMath build() const;

private:
    SimpleMath::Param param_;
};

} // namespace control
