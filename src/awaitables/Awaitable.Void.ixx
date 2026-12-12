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

    void await_resume() const {
#ifdef CPPISM_TRACE
        std::cout << "Awaitable::await_resume" << std::endl;
#endif
        if (_state->exception)
            std::rethrow_exception(_state->exception);
    }
};

}