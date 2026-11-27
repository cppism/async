export module cppism.async:promises.Promise.Throwable;
import :promises.Promise;
import :states.State.Throwable;

namespace cppism::async {

template <template <typename> typename TTask, typename TResult>
class Promise<TTask, Throwable<TResult>> : public PromiseBase {
    const std::shared_ptr<State<Throwable<TResult>>> _state;

    explicit Promise(std::shared_ptr<State<Throwable<TResult>>> state) :
        PromiseBase(state),
        _state(std::move(state)) {
    }

  public:
    Promise() :
        Promise(std::make_shared<State<Throwable<TResult>>>()) {
    }

    [[nodiscard]]
    TTask<Throwable<TResult>> get_return_object() {
#ifdef CPPISM_TRACE
        std::cout << "Promise<Throwable<>>::get_return_object" << std::endl;
#endif
        return TTask<Throwable<TResult>>(_state);
    }

    void unhandled_exception() {
#ifdef CPPISM_TRACE
        std::cout << "Promise<Throwable<>>::unhandled_exception" << std::endl;
#endif
        _state->result = std::unexpected(std::current_exception());
    }

    void return_value(TResult value) {
#ifdef CPPISM_TRACE
        std::cout << "Promise<Throwable<>>::return_value" << std::endl;
#endif
        _state->result.emplace(std::move(value));
    }
};

}