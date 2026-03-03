#include <gtest/gtest.h>

#include <pc/buffer.h>
#include <pc/task.h>
#include <pc/task_generator.h>
#include <pc/checker.h>

#include <atomic>
#include <thread>
#include <vector>
#include <unordered_set>
#include <mutex>

TEST(BufferMPMC, AllTasksProcessedExactlyOnce) {
    constexpr int kProducers = 8;
    constexpr int kConsumers = 4;
    constexpr int kPerProducer = 500;
    constexpr int kTotal = kProducers * kPerProducer;

    Buffer<Task> q;
    std::atomic<int> producers_left{kProducers};

    Checker<Task> checker{kTotal};
    TaskGenerator<Task> generator;

    auto producer = [&]() {
        for (int i = 0; i < kPerProducer; ) {
            Task t = generator.get();
            if (q.push(std::move(t))) {
                ++i;
            }
        }

        producers_left.fetch_sub(1, std::memory_order_release);
    };

    auto consumer = [&] {
        Task t;
        while (true) {
            if (q.pull(t)) {
                checker.add(t);
                continue;
            }

            if (producers_left.load(std::memory_order_acquire) == 0 && q.empty()) {
                break;
            }
        }
    };

    std::vector<std::thread> ps, cs;
    ps.reserve(kProducers);
    cs.reserve(kConsumers);

    for (int i = 0; i < kProducers; ++i) {
        ps.emplace_back(producer);
    }

    for (int i = 0; i < kConsumers; ++i) {
        cs.emplace_back(consumer);
    }

    for (auto& t : ps) {
        t.join();
    }

    for (auto& t : cs) {
        t.join();
    }

    EXPECT_TRUE(checker.check());
}
