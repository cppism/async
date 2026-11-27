#include <gtest/gtest.h>

import std;
import cppism.async;
import cppism.async.tests;

using cppism::async::Task;
using cppism::async::Throwable;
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

class TaskThrowableVoidTest : public testing::TestWithParam<bool> {
  protected:
    std::shared_ptr<Executor<bool>> executor;
    bool isExceptionCatched;

    void SetUp() override {
        executor = std::make_shared<Executor<bool>>();
        isExceptionCatched = false;
    }

    Task<> testAsync() {
        try {
            (co_await doAsync()).verify();
        } catch (const TestException &) {
            isExceptionCatched = true;
        }
    }

  private:
    [[nodiscard]]
    Task<Throwable<>> doAsync() const {
        if (co_await Awaitable(executor))
            throw TestException();
        co_return;
    }
};

TEST_P(
    TaskThrowableVoidTest,
    CatchesException
) {
    const bool expected(GetParam());
    testAsync();
    ASSERT_FALSE(isExceptionCatched);
    executor->resume(expected);
    ASSERT_EQ(isExceptionCatched, expected);
}

INSTANTIATE_TEST_SUITE_P(
    ThrowCases,
    TaskThrowableVoidTest,
    testing::Values(false, true)
);

}