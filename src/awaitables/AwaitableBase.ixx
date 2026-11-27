export module cppism.async:awaitables.AwaitableBase;
import :states.StateBase;

namespace cppism::async {

class AwaitableBase {
    std::shared_ptr<StateBase> _state;

  public:
    explicit AwaitableBase(std::shared_ptr<StateBase> state);

    [[nodiscard]]
    bool await_ready();

    void await_suspend(std::coroutine_handle<> handle) const;
};

}