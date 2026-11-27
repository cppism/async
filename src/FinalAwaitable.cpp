module cppism.async;

namespace cppism::async {

FinalAwaitable::FinalAwaitable(std::optional<std::coroutine_handle<>> outerHandle) :
    _outerHandle(outerHandle) {
#ifdef CPPISM_TRACE
    std::cout << "FinalAwaitable::ctor" << std::endl;
#endif
}

bool FinalAwaitable::await_ready() noexcept {
#ifdef CPPISM_TRACE
    std::cout << "FinalAwaitable::await_ready" << std::endl;
#endif
    return true;
}

void FinalAwaitable::await_suspend(std::coroutine_handle<> /*unused*/) noexcept {
#ifdef CPPISM_TRACE
    std::cout << "FinalAwaitable::await_suspend" << std::endl;
#endif
}

void FinalAwaitable::await_resume() const noexcept {
#ifdef CPPISM_TRACE
    std::cout << "FinalAwaitable::await_resume" << std::endl;
#endif
    if (_outerHandle.has_value())
        _outerHandle.value().resume();
}

}