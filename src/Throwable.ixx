export module cppism.async:Throwable;

import std;

namespace cppism::async {

export template <typename TResult = void>
class Throwable {
    std::expected<TResult, std::exception_ptr> _result;

  public:
    explicit Throwable(std::expected<TResult, std::exception_ptr> result) :
        _result(std::move(result)) {
    }

    operator TResult() const {
        if (_result.has_value())
            return std::move(_result.value());
        std::rethrow_exception(_result.error());
    }

    void verify() const {
        if (!_result.has_value())
            std::rethrow_exception(_result.error());
    }
};

}