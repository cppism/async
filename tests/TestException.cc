export module cppism.async.tests:TestException;

import std;

namespace cppism::async::tests {

export class TestException : public std::exception {
  public:
    [[nodiscard]]
    const char *what() const noexcept override {
        return "TestException";
    }
};

}