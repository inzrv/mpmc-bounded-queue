#pragma once

#include "task.h"

#include <type_traits>
#include <map>

template<DerivedFromTask T>
class Checker
{
public:
    explicit Checker(uint32_t total) : m_total(total) {}

    void add(T t)
    {
        std::scoped_lock lock{m_mutex};

        m_sequence.push_back(t.id);
        m_tasks[t.id].emplace_back(std::move(t));
    }

    bool check() const
    {
        std::scoped_lock lock{m_mutex};

        if (m_sequence.size() != m_total) {
            return false;
        }

        if (m_tasks.size() != m_total) {
            return false;
        }

        for (Task::Id i = 0; i < m_total; ++i) {
            if (!m_tasks.contains(i) || m_tasks.at(i).size() != 1) {
                return false;
            }
        }

        return true;
    }

private:
    mutable std::mutex m_mutex;

    uint32_t m_total = 0;
    std::vector<Task::Id> m_sequence; 
    std::map<Task::Id, std::vector<T>> m_tasks;
};
