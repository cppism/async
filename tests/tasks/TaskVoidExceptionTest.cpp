#include <gtest/gtest.h>

import std;
import cppism.async;
import cppism.async.tests;

using cppism::async::Task;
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

class TaskVoidExceptionTest : public testing::TestWithParam<bool> {
  protected:
    std::shared_ptr<Executor<bool>> executor;
    bool isExceptionCaugth;

    void SetUp() override {
        executor = std::make_shared<Executor<bool>>();
        isExceptionCaugth = false;
    }

    Task<> testAsync() {
        try {
            (co_await doAsync());
        } catch (const TestException &) {
            isExceptionCaugth = true;
        }
    }

  private:
    [[nodiscard]]
    Task<> doAsync() const {
        if (co_await Awaitable(executor))
            throw TestException();
        co_return;
    }
};

TEST_P(
    TaskVoidExceptionTest,
    CatchesException
) {
    const bool expected(GetParam());
    testAsync();
    ASSERT_FALSE(isExceptionCaugth);
    executor->resume(expected);
    ASSERT_EQ(isExceptionCaugth, expected);
}

INSTANTIATE_TEST_SUITE_P(
    ThrowCases,
    TaskVoidExceptionTest,
    testing::Values(false, true)
);

}