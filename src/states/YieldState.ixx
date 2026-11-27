export module cppism.async:states.YieldState;
import :YieldContext;
import :states.StateBase;

namespace cppism::async {

template <typename TResult = void>
struct YieldState : public StateBase {
    std::optional<TResult> current;
    std::coroutine_handle<> yieldHandle;
    std::shared_ptr<YieldContext> context;

    explicit YieldState(std::shared_ptr<YieldContext> context) :
        StateBase(),
        current(std::nullopt),
        yieldHandle(std::coroutine_handle<>::from_address(nullptr)),
        context(std::move(context)) {
    }

    [[nodiscard]]
    constexpr bool isReady() const override {
        return false;
    }
};

}