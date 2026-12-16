#include "actor_model.hpp"
#include <cassert>
#include <iostream>

int main() {
    ActorSystem system;

    auto counter = std::make_shared<CounterActor>("counter");
    system.registerActor(counter);
    system.startAll();

    counter->send(5);
    counter->send(10);
    counter->send(-3);

    // Даём время на обработку
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    assert(counter->value() == 12);

    counter->send(std::string("reset"));
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    assert(counter->value() == 0);

    system.stopAll();
    std::cout << "Actor Model: isolated actors, async messages\n";
    return 0;
}