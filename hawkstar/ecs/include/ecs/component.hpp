#ifndef ECS_COMPONENT_HPP_
#define ECS_COMPONENT_HPP_

#include <ecs/config.hpp>
#include <ecs/identity_generator.hpp>

namespace ecs
{
    class Component;

    namespace detail
    {
        template<typename T>
        struct ComponentAdapter
        {
            static void create(blessed::span<blessed::byte> object)
            {
                new (blessed::reinterpret_as<T>(object)) T();
            }

            static void destroy(blessed::span<blessed::byte> object)
            {
                blessed::reinterpret_as<T>(object)->~T();
            }
        
            static void swap(blessed::span<blessed::byte> to, blessed::span<blessed::byte> from)
            {
                *blessed::reinterpret_as<T>(to) = std::move(*blessed::reinterpret_as<T>(from));
            }
        };

        template<typename T>
        struct ComponentIdGenerator
        {
        public:
            using id_type = IdentityGenerator<ecs::Component>::identifier_type;

            static id_type id()
            {
                static ComponentIdGenerator instance_(IdentityGenerator<ecs::Component>::generate());
                return instance_.id_;
            }

        private:
            ComponentIdGenerator(id_type i) :
                id_(i)
            {}

            id_type id_;
        };
    }

    class Component
    {
    public:
        using id_type = uint32_t;

        template<typename U>
        static id_type id()
        {
            return detail::ComponentIdGenerator<U>::id();
        }

    private:
    };
}

#endif
