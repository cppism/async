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

class TaskVoidTest : public testing::Test {
protected:
  std::shared_ptr<Executor<bool>> executor;
  bool started;
  bool finished;
  bool returns;

  void SetUp() override {
    executor = std::make_shared<Executor<bool>>();
    started = false;
    finished = false;
    returns = false;
  }

  Task<> testAsync() {
    co_await doAsync();
    returns = true;
  }

private:
  [[nodiscard]]
  Task<> doAsync() {
    started = true;
    finished = co_await Awaitable(executor);
    co_return;
  }
};

TEST_F(TaskVoidTest, Returns) {
  testAsync();
  ASSERT_TRUE(started);
  ASSERT_FALSE(finished);
  ASSERT_FALSE(returns);
  executor->resume(true);
  ASSERT_TRUE(finished);
  ASSERT_TRUE(returns);
}

}