export module cppism.async:promises.Promise.Void;
import :promises.Promise;
import :states.State.Void;

namespace cppism::async {

template <template <typename> typename TTask>
class Promise<TTask, void> : public PromiseBase {
    const std::shared_ptr<State<>> _state;

    explicit Promise(std::shared_ptr<State<>> state) :
        PromiseBase(state),
        _state(std::move(state)) {
    }

  public:
    Promise() :
        Promise(std::make_shared<State<>>()) {
    }

    [[nodiscard]]
    TTask<void> get_return_object() const {
#ifdef CPPISM_TRACE
        std::cout << "Promise::get_return_object" << std::endl;
#endif
        return TTask<void>(_state);
    }

    void unhandled_exception() {
#ifdef CPPISM_TRACE
        std::cout << "Promise::unhandled_exception" << std::endl;
#endif
        std::rethrow_exception(std::current_exception());
    }

    void return_void() {
#ifdef CPPISM_TRACE
        std::cout << "Promise::return_void" << std::endl;
#endif
        _state->markAsReady();
    }
};

}