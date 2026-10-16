export module cppism.async:awaitables.Awaitable.Throwable.Void;
import :awaitables.Awaitable;
import :states.State.Throwable.Void;

namespace cppism::async {

template <>
class Awaitable<Throwable<>> : public AwaitableBase {
  const std::shared_ptr<State<Throwable<>>> _state;

public:
  explicit Awaitable(std::shared_ptr<State<Throwable<>>> state) :
      AwaitableBase(state),
      _state(std::move(state)) {
  }

  [[nodiscard]]
  bool await_ready() const {
#ifdef CPPISM_TRACE
    std::cout << "Awaitable<Throwable>::await_ready" << std::endl;
#endif
    return _state->result.has_value();
  }

  [[nodiscard]]
  Throwable<> await_resume() const {
#ifdef CPPISM_TRACE
    std::cout << "Awaitable<Throwable>::await_resume" << std::endl;
#endif
    return Throwable<>(_state->result);
  }
};

}