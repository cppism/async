export module cppism.async.test:TestException;

import std;

namespace cppism::async::test {

export class TestException : public std::exception {
  public:
    [[nodiscard]]
    const char *what() const noexcept override {
        return "TestException";
    }
};

}