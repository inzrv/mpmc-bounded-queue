#pragma once

#include "task.h"

#include <map>
#include <mutex>

template<DerivedFromTask T>
class TaskGenerator
{
public:
    T get()
    {
        std::scoped_lock lock{m_mutex};

        auto t = generate(m_seq_num++);
        m_tasks[t.id] = t;
        return t;
    }

    T get(Task::Id id)
    {
        std::scoped_lock lock{m_mutex};

        if (m_tasks.contains(id)) {
            return m_tasks.at(id);
        }

        auto t = generate(id);
        m_tasks[id] = t;
        return t;
    }
private:
    T generate(Task::Id id) const
    {
        T t;
        t.id = id;
        return t;
    }

private:
    mutable std::mutex m_mutex;
    std::map<Task::Id, T> m_tasks;
    Task::Id m_seq_num = 0;
};
