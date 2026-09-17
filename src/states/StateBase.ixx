export module cppism.async:states.StateBase;

import std;

namespace cppism::async {

struct StateBase {
  std::optional<std::coroutine_handle<>> outerHandle;

  StateBase();
};

}