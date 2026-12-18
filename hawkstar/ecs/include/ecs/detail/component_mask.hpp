#ifndef ECS_DETAIL_COMPONENT_MASK_HPP_
#define ECS_DETAIL_COMPONENT_MASK_HPP_

#include <ecs/config.hpp>

namespace ecs
{
    namespace detail
    {
        template<typename C>
        inline void mask_element(ecs::component_mask &mask)
        {
            mask.set(ecs::Component::id<C>());
        }

        template<typename C, typename... Cs, typename std::enable_if<sizeof...(Cs) >= 1, int>::type = 0>
        inline void mask_element(ecs::component_mask &mask)
        {
            mask.set(ecs::Component::id<C>());
            mask_element<Cs...>(mask);
        }

        template<typename... Cs, typename std::enable_if<sizeof...(Cs) == 0, int>::type = 0>
        inline void mask_element(ecs::component_mask &)
        {}

        template<typename... T>
        ecs::component_mask generate_component_mask()
        {
            ecs::component_mask mask;

            mask_element<T...>(mask);

            return mask;
        }
    }
}

#endif
