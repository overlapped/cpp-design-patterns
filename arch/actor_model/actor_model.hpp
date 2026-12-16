#pragma once
#include <functional>
#include <memory>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <unordered_map>
#include <string>
#include <any>
#include <atomic>
#include <stdexcept>

// Actor Model: акторы — изолированные объекты с очередью сообщений.
// Они не разделяют состояние, общаются только асинхронными
// сообщениями. Каждый актор обрабатывает сообщения в своём потоке.
//
// В отличие от Active Object (один объект + один worker), здесь
// много акторов, и они могут отправлять сообщения друг другу.

class ActorSystem;

class Actor {
public:
    using Message = std::any;
    using Handler = std::function<void(const Message&)>;

    explicit Actor(std::string name) : name_(std::move(name)) {}
    virtual ~Actor() = default;

    const std::string& name() const { return name_; }

    // Отправить сообщение актору (асинхронно)
    void send(Message msg) {
        {
            std::lock_guard lock(mtx_);
            queue_.push(std::move(msg));
        }
        cv_.notify_one();
    }

    // Запустить обработку (вызывается ActorSystem)
    void start() {
        thread_ = std::thread([this] { run(); });
    }

    // Остановить (вызывается ActorSystem)
    void stop() {
        {
            std::lock_guard lock(mtx_);
            stop_ = true;
        }
        cv_.notify_all();
        if (thread_.joinable()) thread_.join();
    }

protected:
    // Переопределяется в наследниках
    virtual void handle(const Message& msg) = 0;

private:
    void run() {
        while (true) {
            Message msg;
            {
                std::unique_lock lock(mtx_);
                cv_.wait(lock, [this] { return stop_ || !queue_.empty(); });
                if (stop_ && queue_.empty()) return;
                msg = std::move(queue_.front());
                queue_.pop();
            }
            handle(msg);
        }
    }

    std::string name_;
    std::queue<Message> queue_;
    std::mutex mtx_;
    std::condition_variable cv_;
    std::thread thread_;
    bool stop_ = false;
};

class ActorSystem {
public:
    void registerActor(std::shared_ptr<Actor> actor) {
        actors_[actor->name()] = std::move(actor);
    }

    void startAll() {
        for (auto& [_, actor] : actors_) actor->start();
    }

    void stopAll() {
        for (auto& [_, actor] : actors_) actor->stop();
    }

    std::shared_ptr<Actor> get(const std::string& name) {
        auto it = actors_.find(name);
        if (it == actors_.end()) throw std::runtime_error("actor not found: " + name);
        return it->second;
    }

private:
    std::unordered_map<std::string, std::shared_ptr<Actor>> actors_;
};

// Пример актора: счётчик
class CounterActor : public Actor {
public:
    explicit CounterActor(std::string name) : Actor(std::move(name)) {}

    int value() const { return value_.load(); }

protected:
    void handle(const Message& msg) override {
        if (msg.type() == typeid(int)) {
            value_ += std::any_cast<int>(msg);
        } else if (msg.type() == typeid(std::string)) {
            auto s = std::any_cast<std::string>(msg);
            if (s == "reset") value_ = 0;
        }
    }

private:
    std::atomic<int> value_{0};
};