export module cppism.async:YieldContext;

namespace cppism::async {

export class YieldContext {
  public:
    YieldContext();

    YieldContext(const YieldContext &other);

    YieldContext(YieldContext &&other) noexcept;

    YieldContext &operator=(const YieldContext &other);

    YieldContext &operator=(YieldContext &&other) noexcept;

    virtual ~YieldContext();

    virtual bool suspend() = 0;
};

}