export module cppism.async:awaitables.Awaitable.Void;
import :awaitables.Awaitable;
import :states.State.Void;

namespace cppism::async {

template <>
class Awaitable<void> : public AwaitableBase {
  const std::shared_ptr<State<>> _state;

public:
  explicit Awaitable(std::shared_ptr<State<>> state) :
      AwaitableBase(state),
      _state(std::move(state)) {
  }

  [[nodiscard]]
  bool await_ready() const {
#ifdef CPPISM_TRACE
    std::cout << "Awaitable::await_ready" << std::endl;
#endif
    return _state->returns;
  }

  void await_resume() const {
#ifdef CPPISM_TRACE
    std::cout << "Awaitable::await_resume" << std::endl;
#endif
  }
};

}