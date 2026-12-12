export module cppism.async:awaitables.YieldAwaitable;
import :states.YieldState;

namespace cppism::async {

template <typename TResult>
class YieldAwaitable {
    std::shared_ptr<YieldState<TResult>> _state;

  public:
    explicit YieldAwaitable(std::shared_ptr<YieldState<TResult>> state) :
        _state(std::move(state)) {
#ifdef CPPISM_TRACE
        std::cout << "YieldAwaitable<>::ctor" << std::endl;
#endif
    }

    [[nodiscard]]
    bool await_ready() {
#ifdef CPPISM_TRACE
        std::cout << "YieldAwaitable<>::await_ready" << std::endl;
#endif
        return false;
    }

    void await_suspend(std::coroutine_handle<> handle) const {
#ifdef CPPISM_TRACE
        std::cout << "YieldAwaitable<>::await_suspend" << std::endl;
#endif
        _state->yieldHandle = handle;
    }

    void await_resume() {
#ifdef CPPISM_TRACE
        std::cout << "YieldAwaitable<>::await_resume" << std::endl;
#endif
        if (_state->exception)
            std::rethrow_exception(_state->exception);
    }
};

}