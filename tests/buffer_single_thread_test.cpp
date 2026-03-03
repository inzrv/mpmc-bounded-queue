#include <gtest/gtest.h>

#include <pc/buffer.h>
#include <pc/task.h>

TEST(BufferSingleThread, PushPullFIFO) {
    Buffer<Task> q;

    Task a{.id = 1};
    Task b{.id = 2};

    EXPECT_TRUE(q.push(a));
    EXPECT_TRUE(q.push(b));

    Task out;
    ASSERT_TRUE(q.pull(out));
    EXPECT_EQ(out.id, 1u);

    ASSERT_TRUE(q.pull(out));
    EXPECT_EQ(out.id, 2u);
}

TEST(BufferSingleThread, EmptyAndFull) {
    constexpr int kSize = 10;
    Buffer<Task> q{10};

    EXPECT_TRUE(q.empty());
    EXPECT_FALSE(q.full());

    for (uint32_t i = 0; i < kSize; ++i) {
        Task t{.id = i};
        EXPECT_TRUE(q.push(std::move(t)));
    }

    EXPECT_TRUE(q.full());
}
