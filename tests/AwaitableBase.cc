export module cppism.async.tests:AwaitableBase;
import :Executor;

import std;

namespace cppism::async::tests {

export template <typename T>
class AwaitableBase {
    std::shared_ptr<Executor<T>> _executor;

  protected:
    T _result;

  public:
    explicit AwaitableBase(std::shared_ptr<Executor<T>> executor) :
        _executor(std::move(executor)) {
    }

    bool await_ready() {
        return false;
    }

    void await_suspend(std::coroutine_handle<> handle) {
        _executor->addCallback([this, handle](T result) -> void {
            _result = result;
            handle.resume();
        });
    }
};

}