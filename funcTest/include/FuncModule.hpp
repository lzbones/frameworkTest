#pragma once

#include <utility>

namespace control {

// C++20 Concept约束：一个合法的Traits必须包含Input, Output, Param, State定义
template <typename T>
concept ModuleTraits = requires {
  typename T::Input;
  typename T::Output;
  typename T::Param;
  typename T::State;
  typename T::Sub;
};

template <ModuleTraits Traits> class FuncModule {
public:
  using Input = typename Traits::Input;
  using Output = typename Traits::Output;
  using Param = typename Traits::Param;
  using State = typename Traits::State;
  using Sub = typename Traits::Sub;

  explicit FuncModule(Param param = Param{}, Sub sub = Sub{}) 
      : param_(std::move(param)), sub_(std::move(sub)) {}
      
  virtual ~FuncModule() = default;

  // 非共性接口
  virtual void run(const Input &input, Output &output) = 0;

  // 共性实现
  virtual void setParam(const Param &param) { param_ = param; }
  virtual void resetParam() { param_ = Param{}; }

  virtual void setState(const State &state) { state_ = state; }
  virtual void resetState() { state_ = State{}; }

protected:
  Param param_;
  Sub sub_;
  State state_;
};

} // namespace control
