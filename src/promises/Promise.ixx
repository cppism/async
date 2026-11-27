export module cppism.async:promises.Promise;
import :promises.PromiseBase;
import :states.State;

namespace cppism::async {

template <template <typename> typename TTask, typename TResult>
class Promise : public PromiseBase {
    const std::shared_ptr<State<TResult>> _state;

    explicit Promise(std::shared_ptr<State<TResult>> state) :
        PromiseBase(state),
        _state(std::move(state)) {
    }

  public:
    Promise() :
        Promise(std::make_shared<State<TResult>>()) {
    }

    [[nodiscard]]
    TTask<TResult> get_return_object() {
#ifdef CPPISM_TRACE
        std::cout << "Promise<>::get_return_object" << std::endl;
#endif
        return TTask<TResult>(_state);
    }

    void unhandled_exception() {
#ifdef CPPISM_TRACE
        std::cout << "Promise<>::unhandled_exception" << std::endl;
#endif
        std::rethrow_exception(std::current_exception());
    }

    void return_value(TResult value) {
#ifdef CPPISM_TRACE
        std::cout << "Promise<>::return_value" << std::endl;
#endif
        _state->result.emplace(std::move(value));
    }
};

}