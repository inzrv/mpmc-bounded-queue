#include "pc/buffer.h"
#include "pc/checker.h"
#include "pc/task.h"
#include "pc/task_generator.h"

#include <iostream>
#include <thread>
#include <stdexcept>
#include <chrono>

int main() {
    Buffer<Task> buffer;
    std::atomic<int> producers_left = 10;

    Checker<Task> checker{1'000};
    TaskGenerator<Task> generator;

    auto produce_fast = [&]() {
 
        for (Task::Id i = 0; i < 100; ++i) {
            auto task = generator.get();

            while (!buffer.push(task)) {}
        }

        --producers_left;
    };

    auto consume_slow = [&]() {
        Task task;
        while (true) {
            if (buffer.pull(task)) {
                checker.add(task);
                std::this_thread::sleep_for(std::chrono::milliseconds(5));
                continue;
            }

            if (producers_left.load() == 0 && buffer.empty()) {
                break;
            }
        }
    };

    std::vector<std::thread> producers;
    for (uint32_t i = 0; i < 10; ++i) {
        producers.emplace_back(produce_fast);
    }

    std::vector<std::thread> consumers;
    for (uint32_t i = 0; i < 3; ++i) {
        consumers.emplace_back(consume_slow);
    }

    for (auto& producer : producers) {
        producer.join();
    }

    for (auto& consumer : consumers) {
        consumer.join();
    }

    if (!checker.check()) {
        std::cout << "Test failed\n";
        return 1;
    }

    std::cout << "Test passed\n";
}
