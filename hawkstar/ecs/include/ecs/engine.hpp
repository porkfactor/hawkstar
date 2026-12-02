#ifndef ECS_ENGINE_HPP_
#define ECS_ENGINE_HPP_

#include <ecs/entity.hpp>
#include <ecs/archetype_registry.hpp>
#include <ecs/component_registry.hpp>
#include <ecs/system_registry.hpp>

namespace ecs
{
    class Engine
    {
    public:
        Engine()
        {}

        template<typename T>
        void registerComponent(void)
        {
            components_.registerComponent<T>();
        }

        template<typename T>
        void registerSystem(void)
        {
            systems_.registerSystem<T>();
        }

        template<typename... T>
        void registerArchetype(void)
        {
            archetypes_.registerArchetype<T...>();
        }

        template<typename T, typename... Args>
        void addComponent(Entity const &e, Args &&...args)
        {
            components_.add<T>(e.id(), std::forward<Args>(args)...);
        }

        template<typename T>
        T *getComponent(Entity const &e)
        {
            return components_.get<T>(e.id());
        }

    private:
        ComponentRegistry components_;
        SystemRegistry systems_;
        ArchetypeRegistry archetypes_;
    };
}

#endif
