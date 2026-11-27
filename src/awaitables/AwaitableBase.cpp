module cppism.async;

namespace cppism::async {

AwaitableBase::AwaitableBase(std::shared_ptr<StateBase> state) :
    _state(std::move(state)) {
#ifdef CPPISM_TRACE
    std::cout << "AwaitableBase::ctor" << std::endl;
#endif
}

[[nodiscard]]
bool AwaitableBase::await_ready() {
#ifdef CPPISM_TRACE
    std::cout << "AwaitableBase::await_ready" << std::endl;
#endif
    return _state->isReady();
}

void AwaitableBase::await_suspend(std::coroutine_handle<> handle) const {
#ifdef CPPISM_TRACE
    std::cout << "AwaitableBase::await_suspend" << std::endl;
#endif
    _state->outerHandle = handle;
}

}