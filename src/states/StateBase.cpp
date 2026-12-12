module cppism.async;

namespace cppism::async {

StateBase::StateBase() :
    isReady(false),
    exception(nullptr),
    outerHandle(std::nullopt) {
}

StateBase::StateBase(const StateBase &other) = default;

StateBase::StateBase(StateBase &&other) noexcept = default;

StateBase &StateBase::operator=(const StateBase & /*other*/) = default;

StateBase &StateBase::operator=(StateBase && /*other*/) noexcept = default;

}