export module cppism.async:states.State.Void;
import :states.State;

template <>
struct cppism::async::State<void> : public StateBase {
    State() :
        StateBase() {
    }
};