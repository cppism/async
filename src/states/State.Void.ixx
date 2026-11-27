export module cppism.async:states.State.Void;
import :states.State;

namespace cppism::async {

template <>
struct State<void> : public StateBase {
  private:
    bool _isReady;

  public:
    State() :
        StateBase(),
        _isReady(false) {
    }

    [[nodiscard]]
    bool isReady() const override {
        return _isReady;
    }

    void markAsReady() {
        _isReady = true;
    }
};

}