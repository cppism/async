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

enum class ThrowIn : std::uint8_t {
    Never,
    Function,
    Awaitable,
};

struct TestResults {
    std::optional<ThrowIn> value;
    bool isExceptionCatched;

    TestResults() :
        value(),
        isExceptionCatched(false) {
    }

    TestResults(
        std::optional<ThrowIn> value,
        bool isExceptionCatched
    ) :
        value(value),
        isExceptionCatched(isExceptionCatched) {
    }

    bool operator==(const TestResults &other) const {
        return value == other.value && isExceptionCatched == other.isExceptionCatched;
    }
};

struct TestParam {
    ThrowIn throwIn;
    TestResults expected;
};

class Awaitable : public AwaitableBase<ThrowIn> {
  public:
    explicit Awaitable(std::shared_ptr<Executor<ThrowIn>> executor) :
        AwaitableBase(std::move(executor)) {
    }

    [[nodiscard]]
    ThrowIn await_resume() const {
        if (_result == ThrowIn::Awaitable)
            throw TestException();
        return _result;
    }
};

class TaskThrowableTest : public testing::TestWithParam<TestParam> {
  protected:
    std::shared_ptr<Executor<ThrowIn>> executor;
    TestResults results;

    void SetUp() override {
        executor = std::make_shared<Executor<ThrowIn>>();
        results = TestResults();
    }

    Task<> testAsync() {
        try {
            results.value = co_await getAsync();
        } catch (const TestException &) {
            results.isExceptionCatched = true;
        }
    }

  private:
    [[nodiscard]]
    Task<Throwable<ThrowIn>> getAsync() const {
        Awaitable awaitable(executor);
        const ThrowIn result(co_await awaitable);
        if (result == ThrowIn::Function)
            throw TestException();
        co_return result;
    }
};

TEST_P(
    TaskThrowableTest,
    Handling
) {
    const auto [throwIn, expected](GetParam());
    testAsync();
    executor->resume(throwIn);
    ASSERT_EQ(results, expected);
}

INSTANTIATE_TEST_SUITE_P(
    ThrowCases,
    TaskThrowableTest,
    testing::Values(
        TestParam(ThrowIn::Never, TestResults(ThrowIn::Never, false)),
        TestParam(ThrowIn::Function, TestResults(std::nullopt, true)),
        TestParam(ThrowIn::Awaitable, TestResults(std::nullopt, true))
    )
);

}