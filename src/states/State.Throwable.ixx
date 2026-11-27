export module cppism.async:states.State.Throwable;
import :Throwable;
import :states.State;

namespace cppism::async {

template <typename TResult>
struct State<Throwable<TResult>> : public StateBase {
    std::expected<TResult, std::exception_ptr> result;

    State() :
        StateBase(),
        result(std::unexpected<std::exception_ptr>(nullptr)) {
    }

    [[nodiscard]]
    bool isReady() const override {
        return result.has_value() || result.error() != nullptr;
    }
};

}