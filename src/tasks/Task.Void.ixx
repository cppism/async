export module cppism.async:tasks.Task.Void;
import :awaitables.Awaitable.Void;
import :states.State.Void;
import :tasks.Task;

namespace cppism::async {

template <>
class Task<void> {
  public:
    using promise_type = Promise<Task, void>;

  private:
    const std::shared_ptr<State<>> _state;

  public:
    explicit Task(std::shared_ptr<State<>> state) :
        _state(std::move(state)) {
#ifdef CPPISM_TRACE
        std::cout << "Task::ctor" << std::endl;
#endif
    }

    Awaitable<> operator co_await() const {
#ifdef CPPISM_TRACE
        std::cout << "Task::operator::co_await" << std::endl;
#endif
        return Awaitable<>(_state);
    }
};

}