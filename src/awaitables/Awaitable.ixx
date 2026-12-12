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
    TResult await_resume() const {
#ifdef CPPISM_TRACE
        std::cout << "Awaitable<>::await_resume" << std::endl;
#endif
        if (_state->exception)
            std::rethrow_exception(_state->exception);
        return std::move(_state->result.value());
    }
};

}