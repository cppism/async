module cppism.async;

namespace cppism::async {

YieldContext::YieldContext() = default;

YieldContext::YieldContext(const YieldContext &other) = default;

YieldContext::YieldContext(YieldContext &&other) noexcept = default;

YieldContext &YieldContext::operator=(const YieldContext & /*other*/) = default;

YieldContext &YieldContext::operator=(YieldContext && /*other*/) noexcept = default;

YieldContext::~YieldContext() = default;

}