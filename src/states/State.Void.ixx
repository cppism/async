export module cppism.async:states.State.Void;
import :states.State;

namespace cppism::async {

template <>
struct State<void> : public StateBase {
    State() :
        StateBase() {
    }
};

}