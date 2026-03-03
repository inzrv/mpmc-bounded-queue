#pragma once

#include <cstdint>
#include <type_traits>

struct Task
{
    using Id = uint32_t;
    Id id;
};

template<typename T>
concept DerivedFromTask = std::is_base_of_v<Task, T>;
