#pragma once

#include <mutex>
#include <condition_variable>
#include <deque>
#include <chrono>
#include <utility>

// Bounded MPMC queue (multiple producers / multiple consumers) with blocking push/pull via mutex + 2 condition_variables.
// push/pull wait up to m_wait_time (wait_for) for space/data; return false on timeout. Uses deque for O(1) pop_front.
template<typename T>
struct Buffer
{
public:
    explicit Buffer(size_t max_size = 10, std::chrono::milliseconds wait_time = std::chrono::milliseconds(5))
        : m_max_size(max_size), m_wait_time(wait_time) {}

    template<class U>
    bool push(U&& val)
    {
        std::unique_lock<std::mutex> lock{m_mutex};
        const auto pred = m_not_full_cv.wait_for(lock, m_wait_time, [this]() { return can_push(); });
        if (!pred) {
            return false;
        }

        m_buf.emplace_back(std::forward<U>(val));
        lock.unlock();
        m_not_empty_cv.notify_one();
        return true;
    }

    bool full() const
    {
        std::scoped_lock<std::mutex> lock{m_mutex};
        return m_buf.size() >= m_max_size;
    }

    bool empty() const
    {
        std::scoped_lock<std::mutex> lock{m_mutex};
        return m_buf.empty();
    }

    bool pull(T& val)
    {
        std::unique_lock<std::mutex> lock{m_mutex};
        const auto pred = m_not_empty_cv.wait_for(lock, m_wait_time, [this]() { return can_pull(); });
        if (!pred) {
            return false;
        }

        val = std::move(m_buf.front());
        m_buf.pop_front();
    
        lock.unlock();
        m_not_full_cv.notify_one();

        return true;
    }
private:
    bool can_pull() const
    {
        return !m_buf.empty();
    }

    bool can_push() const
    {
        return m_buf.size() < m_max_size;
    }

private:
    std::deque<T> m_buf;
    size_t m_max_size;
    std::chrono::milliseconds m_wait_time;

    mutable std::mutex m_mutex;
    std::condition_variable m_not_empty_cv;
    std::condition_variable m_not_full_cv;
};
