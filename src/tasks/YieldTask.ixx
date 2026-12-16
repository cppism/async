export module cppism.async:tasks.YieldTask;
import :awaitables.Awaitable;
import :promises.YieldPromise;
import :states.YieldState;

namespace cppism::async {

export template <typename TResult = void>
class YieldTask {
    class Iterator {
        std::shared_ptr<YieldState<TResult>> _state;

      public:
        explicit Iterator(std::shared_ptr<YieldState<TResult>> state) :
            _state(std::move(state)) {
#ifdef CPPISM_TRACE
            std::cout << "YieldTask::Iterator::ctor" << std::endl;
#endif
        }

        TResult operator*() const {
#ifdef CPPISM_TRACE
            std::cout << "YieldTask::Iterator::operator::*" << std::endl;
#endif
            if (_state->exception)
                std::rethrow_exception(_state->exception);
            return _state->current.value();
        }

        Iterator &operator++() {
#ifdef CPPISM_TRACE
            std::cout << "YieldTask::Iterator::operator::++" << std::endl;
#endif
            _state->isReady = false;
            _state->exception = nullptr;
            _state->current.reset();
            _state->yieldHandle.resume();
            return *this;
        }

        bool operator!=(const std::default_sentinel_t & /*unused*/) const {
#ifdef CPPISM_TRACE
            std::cout << "YieldTask::Iterator::operator::!=" << std::endl;
#endif
            do {
                if (_state->isReady)
                    return true;
            } while (_state->context->suspend());
            return false;
        }
    };

  public:
    using promise_type = YieldPromise<YieldTask, TResult>;

  private:
    const std::shared_ptr<YieldState<TResult>> _state;

  public:
    explicit YieldTask(std::shared_ptr<YieldState<TResult>> state) :
        _state(std::move(state)) {
#ifdef CPPISM_TRACE
        std::cout << "YieldTask::ctor" << std::endl;
#endif
    }

    Awaitable<TResult> operator co_await() const {
#ifdef CPPISM_TRACE
        std::cout << "YieldTask::operator::co_await" << std::endl;
#endif
        return Awaitable<TResult>(_state);
    }

    [[nodiscard]]
    Iterator begin() const noexcept {
        return Iterator(_state);
    }

    [[nodiscard]]
    std::default_sentinel_t end() const noexcept {
        return std::default_sentinel;
    }
};

}