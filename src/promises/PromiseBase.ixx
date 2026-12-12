export module cppism.async:promises.PromiseBase;
import :FinalAwaitable;
import :states.StateBase;

namespace cppism::async {

class PromiseBase {
    const std::shared_ptr<StateBase> _state;

  protected:
    explicit PromiseBase(std::shared_ptr<StateBase> state);

  public:
    [[nodiscard]]
    std::suspend_never initial_suspend() noexcept;

    [[nodiscard]]
    FinalAwaitable final_suspend() const noexcept;

    void unhandled_exception();
};

}