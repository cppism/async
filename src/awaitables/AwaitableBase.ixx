export module cppism.async:awaitables.AwaitableBase;
import :states.StateBase;

namespace cppism::async {

class AwaitableBase {
  std::shared_ptr<StateBase> _state;

public:
  explicit AwaitableBase(std::shared_ptr<StateBase> state);

  void await_suspend(std::coroutine_handle<> handle) const;
};

}