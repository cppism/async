export module cppism.async:promises.Promise.Throwable.Void;
import :promises.Promise;
import :states.State.Throwable.Void;

namespace cppism::async {

template <template <typename> typename TTask>
class Promise<TTask, Throwable<>> : public PromiseBase {
    const std::shared_ptr<State<Throwable<>>> _state;

    explicit Promise(std::shared_ptr<State<Throwable<>>> state) :
        PromiseBase(state),
        _state(std::move(state)) {
    }

  public:
    Promise() :
        Promise(std::make_shared<State<Throwable<>>>()) {
    }

    [[nodiscard]]
    TTask<Throwable<>> get_return_object() const {
#ifdef CPPISM_TRACE
        std::cout << "Promise<Throwable>::get_return_object" << std::endl;
#endif
        return TTask<Throwable<>>(_state);
    }

    void unhandled_exception() {
#ifdef CPPISM_TRACE
        std::cout << "Promise<Throwable>::unhandled_exception" << std::endl;
#endif
        _state->result = std::unexpected<std::exception_ptr>(std::current_exception());
    }

    void return_void() {
#ifdef CPPISM_TRACE
        std::cout << "Promise<Throwable>::return_void" << std::endl;
#endif
        _state->result = std::expected<void, std::exception_ptr>();
    }
};

}