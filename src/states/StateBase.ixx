export module cppism.async:states.StateBase;

import std;

namespace cppism::async {

struct StateBase {
    std::optional<std::coroutine_handle<>> outerHandle;

    StateBase();

    StateBase(const StateBase &other);

    StateBase(StateBase &&other) noexcept;

    StateBase &operator=(const StateBase &other);

    StateBase &operator=(StateBase &&other) noexcept;

    virtual ~StateBase() = default;

    [[nodiscard]]
    virtual bool isReady() const = 0;
};

}