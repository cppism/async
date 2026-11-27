export module cppism.async:tasks.Task;
import :awaitables.Awaitable;
import :promises.Promise;

namespace cppism::async {

export template <typename TResult = void>
class Task {
  public:
    using promise_type = Promise<Task, TResult>;

  private:
    const std::shared_ptr<State<TResult>> _state;

  public:
    explicit Task(std::shared_ptr<State<TResult>> state) :
        _state(std::move(state)) {
#ifdef CPPISM_TRACE
        std::cout << "Task::ctor" << std::endl;
#endif
    }

    Awaitable<TResult> operator co_await() const {
#ifdef CPPISM_TRACE
        std::cout << "Task::operator::co_await" << std::endl;
#endif
        return Awaitable<TResult>(_state);
    }
};

}