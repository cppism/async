export module cppism.async:awaitables.Awaitable.Throwable;
import :awaitables.Awaitable;
import :states.State.Throwable;

namespace cppism::async {

template <class TResult>
class Awaitable<Throwable<TResult>> : public AwaitableBase {
  const std::shared_ptr<State<Throwable<TResult>>> _state;

public:
  explicit Awaitable(std::shared_ptr<State<Throwable<TResult>>> state) :
      AwaitableBase(state),
      _state(std::move(state)) {
  }

  [[nodiscard]]
  bool await_ready() const {
#ifdef CPPISM_TRACE
    std::cout << "Awaitable<Throwable<>>::await_ready" << std::endl;
#endif
    return _state->result.has_value();
  }

  Throwable<TResult> await_resume() const {
#ifdef CPPISM_TRACE
    std::cout << "Awaitable<Throwable<>>::await_resume" << std::endl;
#endif
    return Throwable<TResult>(std::move(_state->result));
  }
};

}