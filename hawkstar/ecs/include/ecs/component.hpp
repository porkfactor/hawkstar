#ifndef ECS_COMPONENT_HPP_
#define ECS_COMPONENT_HPP_

#include <ecs/config.hpp>
#include <ecs/identity_generator.hpp>

namespace ecs
{
    class Component;

    namespace detail
    {
        struct ComponentHandler
        {
            std::function<void(void *, size_t, void *, size_t)> thing;
        };

        template<typename T>
        struct ComponentIdGenerator : public IdentityGenerator<ecs::Component>
        {

        };
    }

    class Component
    {
    public:
        using id_type = uint32_t;

        template<typename U>
        static id_type id()
        {
            return detail::ComponentIdGenerator<U>::generate();
        }

    private:
    };
}

#endif
