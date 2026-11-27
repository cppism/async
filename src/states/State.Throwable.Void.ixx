export module cppism.async:states.State.Throwable.Void;
import :Throwable;
import :states.State;

namespace cppism::async {

template <>
struct State<Throwable<>> : public StateBase {
    std::expected<void, std::exception_ptr> result;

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