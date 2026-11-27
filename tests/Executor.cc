export module cppism.async.tests:Executor;

import std;

namespace cppism::async::tests {

export template <typename TResult>
class Executor {
    std::queue<std::function<void(TResult)>> _callbacks;
    std::queue<TResult> _values;

  public:
    void addCallback(std::function<void(TResult)> callback) {
        if (_values.empty())
            _callbacks.push(std::move(callback));
        else
            callback(getFront(_values));
    }

    void resume(TResult value) {
        if (_callbacks.empty())
            _values.push(value);
        else
            getFront(_callbacks)(value);
    }

  private:
    template <typename R>
    R getFront(std::queue<R> &queue) {
        R value(queue.front());
        queue.pop();
        return value;
    }
};

}