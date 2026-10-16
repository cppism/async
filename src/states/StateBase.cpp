module cppism.async;

namespace cppism::async {

StateBase::StateBase() :
    outerHandle(std::nullopt) {
}

StateBase::StateBase(const StateBase &other) = default;

StateBase::StateBase(StateBase &&other) noexcept = default;

StateBase &StateBase::operator=(const StateBase & /*other*/) = default;

StateBase &StateBase::operator=(StateBase && /*other*/) noexcept = default;

}