#include <gtest/gtest.h>

import std;
import cppism.async;
import cppism.async.tests;

using cppism::async::YieldContext;
using cppism::async::YieldTask;
using cppism::async::tests::AwaitableBase;
using cppism::async::tests::Executor;
using cppism::async::tests::TestException;

namespace {

class Awaitable : public AwaitableBase<bool> {
  public:
    explicit Awaitable(std::shared_ptr<Executor<bool>> executor) :
        AwaitableBase(std::move(executor)) {
    }

    [[nodiscard]]
    bool await_resume() const {
        return _result;
    }
};

class Context : public YieldContext {
    const std::shared_ptr<Executor<bool>> _executor;
    std::optional<bool> _current;

  public:
    explicit Context(std::shared_ptr<Executor<bool>> executor) :
        _executor(std::move(executor)),
        _current(std::nullopt) {
    }

    [[nodiscard]]
    bool suspend() override {
        if (!_current.has_value()) {
            _current = false;
        } else if (!_current.value()) {
            _current = true;
        } else {
            throw TestException();
        }
        _executor->resume(_current.value());
        return true;
    }
};

class YieldTaskExceptionTest : public testing::Test {
  protected:
    std::shared_ptr<Executor<bool>> executor;

    void SetUp() override {
        executor = std::make_shared<Executor<bool>>();
    }

    [[nodiscard]]
    YieldTask<bool> yieldAsync(const std::shared_ptr<Context> /*context*/) const {
        while (true) {
            Awaitable awaitable(executor);
            const bool result(co_await awaitable);
            co_yield result;
        }
    }
};

TEST_F(
    YieldTaskExceptionTest,
    Handling
) {
    int counter = 0;
    bool isCaught = false;
    const std::shared_ptr<Context> context(std::make_shared<Context>(executor));
    try {
        for (const bool i : yieldAsync(context)) {
            switch (counter++) {
                case 0:
                    ASSERT_FALSE(i);
                    break;
                case 1:
                    ASSERT_TRUE(i);
                    break;
                default:
                    FAIL();
            }
        }
    } catch (const TestException &) {
        isCaught = true;
    }
    ASSERT_TRUE(isCaught);
    ASSERT_EQ(counter, 2);
}

}