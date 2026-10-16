export module cppism.async:awaitables.Awaitable;
import :awaitables.AwaitableBase;
import :states.State;

namespace cppism::async {

template <class TResult = void>
class Awaitable : public AwaitableBase {
  const std::shared_ptr<State<TResult>> _state;

public:
  explicit Awaitable(std::shared_ptr<State<TResult>> state) :
      AwaitableBase(state),
      _state(std::move(state)) {
  }

  [[nodiscard]]
  bool await_ready() const {
#ifdef CPPISM_TRACE
    std::cout << "Awaitable<>::await_ready" << std::endl;
#endif
    return _state->result.has_value();
  }

  [[nodiscard]]
  TResult await_resume() const {
#ifdef CPPISM_TRACE
    std::cout << "Awaitable<>::await_resume" << std::endl;
#endif
    return std::move(_state->result.value());
  }
};

}