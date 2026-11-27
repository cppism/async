export module cppism.async:promises.YieldPromise;
import :YieldAwaitable;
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
    template <typename... Args>
    YieldPromise(
        std::shared_ptr<YieldContext> context,
        Args... /*unused*/
    ) :
        YieldPromise(std::make_shared<YieldState<TResult>>(std::move(context))) {
    }

    template <typename T, typename... Args>
    YieldPromise(
        const T & /*unused*/,
        std::shared_ptr<YieldContext> context,
        Args... /*unused*/
    ) :
        YieldPromise(std::move(context)) {
    }

    TTask<TResult> get_return_object() {
#ifdef CPPISM_TRACE
        std::cout << "YieldPromise::get_return_object" << std::endl;
#endif
        return TTask<TResult>(_state);
    }

    void unhandled_exception() {
#ifdef CPPISM_TRACE
        std::cout << "YieldPromise::unhandled_exception" << std::endl;
#endif
        std::rethrow_exception(std::current_exception());
    }

    YieldAwaitable<TResult> yield_value(TResult value) {
#ifdef CPPISM_TRACE
        std::cout << "YieldPromise::yield_value" << std::endl;
#endif
        _state->current.emplace(std::move(value));
        return YieldAwaitable<TResult>(_state);
    }
};

}