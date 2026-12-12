#include <gtest/gtest.h>

import std;
import cppism.async;
import cppism.async.tests;

using cppism::async::Task;
using cppism::async::tests::AwaitableBase;
using cppism::async::tests::Executor;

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

class TaskTest : public testing::Test {
  protected:
    std::shared_ptr<Executor<bool>> executor;
    bool value;

    void SetUp() override {
        executor = std::make_shared<Executor<bool>>();
        value = false;
    }

    Task<> returnAsync() {
        value = co_await getAsync();
    }

    Task<> awaitAsync() {
        value = co_await getAwaitableAsync();
    }

  private:
    [[nodiscard]]
    static Task<bool> getAsync() {
        co_return true;
    }

    [[nodiscard]]
    Task<bool> getAwaitableAsync() const {
        Awaitable awaitable(executor);
        co_return co_await awaitable;
    }
};

TEST_F(
    TaskTest,
    Return
) {
    returnAsync();
    ASSERT_EQ(value, true);
}

TEST_F(
    TaskTest,
    Await
) {
    awaitAsync();
    executor->resume(true);
    ASSERT_EQ(value, true);
}

}