#ifndef ECS_CONFIG_HPP_
#define ECS_CONFIG_HPP_

#include <cstddef>
#include <bitset>

namespace ecs
{
    static std::size_t constexpr max_components = static_cast<std::size_t>(64);
    static std::size_t constexpr max_archetypes = static_cast<std::size_t>(1024);
    static std::size_t constexpr max_entities = static_cast<std::size_t>(131072);

    using component_mask = std::bitset<max_components>;
}

#endif
