export module cppism.async:states.State;
import :states.StateBase;

namespace cppism::async {

template <typename TResult = void>
struct State : public StateBase {
    std::optional<TResult> result;

    State() :
        StateBase(),
        result(std::nullopt) {
    }

    [[nodiscard]]
    bool isReady() const override {
        return result.has_value();
    }
};

}