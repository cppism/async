export module cppism.async:promises.YieldPromise;
import :awaitables.YieldAwaitable;
import :promises.PromiseBase;
import :states.YieldState;

namespace cppism::async {

template <template <typename> typename TTask, typename TResult>
class YieldPromise : public PromiseBase {
    const std::shared_ptr<YieldState<TResult>> _state;

    explicit YieldPromise(std::shared_ptr<YieldState<TResult>> state) :
        PromiseBase(state),
        _state(std::move(state)) {
    }

  public:
    template <typename T, typename... Args>
    YieldPromise(
        const T & /*unused*/,
        std::shared_ptr<YieldContext> context,
        Args... /*unused*/
    ) :
        YieldPromise(std::move(context)) {
    }

    template <typename... Args>
    explicit YieldPromise(
        std::shared_ptr<YieldContext> context,
        Args... /*unused*/
    ) :
        YieldPromise(std::make_shared<YieldState<TResult>>(std::move(context))) {
    }

    TTask<TResult> get_return_object() {
#ifdef CPPISM_TRACE
        std::cout << "YieldPromise::get_return_object" << std::endl;
#endif
        return TTask<TResult>(_state);
    }

    YieldAwaitable<TResult> yield_value(TResult value) {
#ifdef CPPISM_TRACE
        std::cout << "YieldPromise::yield_value" << std::endl;
#endif
        _state->current.emplace(std::move(value));
        _state->isReady = true;
        return YieldAwaitable<TResult>(_state);
    }
};

}