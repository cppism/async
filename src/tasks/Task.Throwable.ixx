export module cppism.async:tasks.Task.Throwable;
import :awaitables.Awaitable.Throwable;
import :states.State.Throwable;
import :tasks.Task;

namespace cppism::async {

template <typename TResult>
class Task<Throwable<TResult>> {
  public:
    using promise_type = Promise<Task, Throwable<TResult>>;

  private:
    const std::shared_ptr<State<Throwable<TResult>>> _state;

  public:
    explicit Task(std::shared_ptr<State<Throwable<TResult>>> state) :
        _state(std::move(state)) {
#ifdef CPPISM_TRACE
        std::cout << "Task<Throwable<>>::ctor" << std::endl;
#endif
    }

    Awaitable<Throwable<TResult>> operator co_await() const {
#ifdef CPPISM_TRACE
        std::cout << "Task<Throwable<>>::operator::co_await" << std::endl;
#endif
        return Awaitable<Throwable<TResult>>(_state);
    }
};

}