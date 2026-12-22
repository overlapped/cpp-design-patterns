#include <gtest/gtest.h>
#include <chrono>
#include "actor_model.hpp"

using namespace std::chrono_literals;

TEST(ActorModelTest, SingleCounter) {
    ActorSystem system;
    auto counter = std::make_shared<CounterActor>("counter");
    system.registerActor(counter);
    system.startAll();

    counter->send(5);
    counter->send(10);
    std::this_thread::sleep_for(50ms);
    EXPECT_EQ(counter->value(), 15);

    system.stopAll();
}

TEST(ActorModelTest, MultipleActors) {
    ActorSystem system;
    auto c1 = std::make_shared<CounterActor>("c1");
    auto c2 = std::make_shared<CounterActor>("c2");
    system.registerActor(c1);
    system.registerActor(c2);
    system.startAll();

    c1->send(1);
    c2->send(2);
    std::this_thread::sleep_for(50ms);
    EXPECT_EQ(c1->value(), 1);
    EXPECT_EQ(c2->value(), 2);

    system.stopAll();
}

TEST(ActorModelTest, Reset) {
    ActorSystem system;
    auto counter = std::make_shared<CounterActor>("counter");
    system.registerActor(counter);
    system.startAll();

    counter->send(42);
    std::this_thread::sleep_for(50ms);
    EXPECT_EQ(counter->value(), 42);

    counter->send(std::string("reset"));
    std::this_thread::sleep_for(50ms);
    EXPECT_EQ(counter->value(), 0);

    system.stopAll();
}

TEST(ActorModelTest, ActorNotFound) {
    ActorSystem system;
    EXPECT_THROW(system.get("missing"), std::runtime_error);
}