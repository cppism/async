module cppism.async;

namespace cppism::async {

PromiseBase::PromiseBase(std::shared_ptr<StateBase> state) :
    _state(std::move(state)) {
#ifdef CPPISM_TRACE
    std::cout << "PromiseBase::ctor" << std::endl;
#endif
}

std::suspend_never PromiseBase::initial_suspend() noexcept {
#ifdef CPPISM_TRACE
    std::cout << "PromiseBase::initial_suspend" << std::endl;
#endif
    return std::suspend_never();
}

FinalAwaitable PromiseBase::final_suspend() const noexcept {
#ifdef CPPISM_TRACE
    std::cout << "PromiseBase::final_suspend" << std::endl;
#endif
    return FinalAwaitable(_state->outerHandle);
}

void PromiseBase::unhandled_exception() {
#ifdef CPPISM_TRACE
    std::cout << "PromiseBase::unhandled_exception" << std::endl;
#endif
    _state->exception = std::current_exception();
    _state->isReady = true;
}

}