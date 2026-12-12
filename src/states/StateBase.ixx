export module cppism.async:states.StateBase;

import std;

namespace cppism::async {

struct StateBase {
    bool isReady;
    std::exception_ptr exception;
    std::optional<std::coroutine_handle<>> outerHandle;

    StateBase();

    StateBase(const StateBase &other);

    StateBase(StateBase &&other) noexcept;

    StateBase &operator=(const StateBase &other);

    StateBase &operator=(StateBase &&other) noexcept;

    virtual ~StateBase() = default;
};

}