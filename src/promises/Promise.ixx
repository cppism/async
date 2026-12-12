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

    void return_value(TResult value) {
#ifdef CPPISM_TRACE
        std::cout << "Promise<>::return_value" << std::endl;
#endif
        _state->result.emplace(std::move(value));
        _state->isReady = true;
    }
};

}