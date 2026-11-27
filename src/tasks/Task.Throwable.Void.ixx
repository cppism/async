export module cppism.async:tasks.Task.Throwable.Void;
import :awaitables.Awaitable.Throwable.Void;
import :states.State.Throwable.Void;
import :tasks.Task;

namespace cppism::async {

template <>
class Task<Throwable<>> {
  public:
    using promise_type = Promise<Task, Throwable<>>;

  private:
    const std::shared_ptr<State<Throwable<>>> _state;

  public:
    explicit Task(std::shared_ptr<State<Throwable<>>> state) :
        _state(std::move(state)) {
#ifdef CPPISM_TRACE
        std::cout << "Task<Throwable>::ctor" << std::endl;
#endif
    }

    Awaitable<Throwable<>> operator co_await() const {
#ifdef CPPISM_TRACE
        std::cout << "Task<Throwable>::operator::co_await" << std::endl;
#endif
        return Awaitable<Throwable<>>(_state);
    }
};

}