export module cppism.async:FinalAwaitable;

import std;

namespace cppism::async {

struct FinalAwaitable {
  private:
    std::optional<std::coroutine_handle<>> _outerHandle;

  public:
    explicit FinalAwaitable(std::optional<std::coroutine_handle<>> outerHandle);

    [[nodiscard]]
    bool await_ready() noexcept;

    void await_suspend(std::coroutine_handle<> /*unused*/) noexcept;

    void await_resume() const noexcept;
};

}