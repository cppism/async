#include <gtest/gtest.h>

import std;
import cppism.async;
import cppism.async.tests;

using cppism::async::YieldContext;
using cppism::async::YieldTask;
using cppism::async::tests::AwaitableBase;
using cppism::async::tests::Executor;

namespace {

class Awaitable : public AwaitableBase<int> {
  public:
    explicit Awaitable(std::shared_ptr<Executor<int>> executor) :
        AwaitableBase(std::move(executor)) {
    }

    [[nodiscard]]
    int await_resume() const {
        return _result;
    }
};

class Context : public YieldContext {
    const std::shared_ptr<Executor<int>> _executor;
    const int _max;
    int _current;

  public:
    Context(
        std::shared_ptr<Executor<int>> executor,
        const int max
    ) :
        _executor(std::move(executor)),
        _max(max),
        _current(0) {
    }

    [[nodiscard]]
    int getCurrent() const {
        return _current;
    }

    [[nodiscard]]
    bool isActive() const {
        return _current != _max;
    }

    [[nodiscard]]
    bool suspend() override {
        if (isActive()) {
            _executor->resume(++_current);
            return true;
        }
        return false;
    }
};

class YieldTaskTest : public testing::Test {
  public:
    std::shared_ptr<Executor<int>> executor;

    void SetUp() override {
        executor = std::make_shared<Executor<int>>();
    }

    [[nodiscard]]
    YieldTask<int> yieldAsync(const std::shared_ptr<Context> context) const {
        while (context->isActive()) {
            Awaitable awaitable(executor);
            const int result(co_await awaitable);
            co_yield result;
        }
    }
};

TEST_F(
    YieldTaskTest,
    Handling
) {
    constexpr int loops = 3;
    const std::shared_ptr<Context> context(std::make_shared<Context>(executor, loops));
    for (const int i : yieldAsync(context))
        ASSERT_EQ(i, context->getCurrent());
    ASSERT_EQ(context->getCurrent(), loops);
}

}