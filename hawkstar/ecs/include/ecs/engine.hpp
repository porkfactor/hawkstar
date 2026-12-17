#ifndef ECS_ENGINE_HPP_
#define ECS_ENGINE_HPP_

#include <cstddef>
#include <cstdint>
#include <cassert>

#include <ecs/config.hpp>
#include <ecs/archetype.hpp>
#include <ecs/component.hpp>
#include <ecs/entity.hpp>

namespace ecs
{


    namespace detail
    {
        template<typename U>
        void mask_helperoo(ecs::component_mask &mask)
        {
            mask.set(Component::id<U>());
        }

        template<typename U, typename... T>
        void mask_helperoo(ecs::component_mask &mask)
        {
            mask.set(Component::id<U>());
            mask_helperoo<T...>(mask);
        }

        template<typename... T>
        ecs::component_mask generate_component_mask()
        {
            ecs::component_mask mask;

            mask_helperoo<T...>(mask);

            return mask;
        }
    }



    class Engine
    {
    public:
        Entity::id_type newEntity();

        template<typename T>
        void registerComponent(void)
        {
            static_assert(std::is_constructible<T>::value, "");
            static_assert(std::is_copy_constructible<T>::value || std::is_move_constructible<T>::value, "");
            static_assert(std::is_copy_assignable<T>::value || std::is_move_assignable<T>::value, "");
        }

        template<typename T, typename... Args>
        void registerSystem(Args &&...args BLESSED_UNUSED)
        {

        }

        template<typename T, typename... Args>
        void addComponent(Entity::id_type e, Args &&...args BLESSED_UNUSED)
        {
            auto entity = getEntity(e);

            if (entity)
            {
                auto archetype = entity->archetype();
                auto id = Component::id<T>();

                if (archetype)
                {
                    if (!archetype->hasComponent(id))
                    {
                        // TODO: migrate entity from this archetype to new
                        auto mask = archetype->mask();
                        mask.set(id);
    
                        auto newArchetype = getArchetype(mask);
    
                        // TODO: how do we migrate the old entity and emplace the new component
                        newArchetype->addEntity(id);
                        archetype->removeEntity(id);
                    }
                }               
            }
        }

        template<typename... T, typename... Args>
        Entity::id_type createEntity(Args &&...args)
        {
            // TODO: generate a new entity id

            Entity::id_type entityId;

            // TODO: locate an appropriate archetype (if exists)
            // TODO: bitset is the wrong choice
            ecs::component_mask mask = detail::generate_component_mask<T...>();

            auto archetype = getArchetype(mask);

            if (!archetype)
            {
                archetype = createArchetype(mask);
            }

            if (archetype)
            {
                auto entity = archetype->addEntity(entityId, std::forward<Args>(args)...);
                entities_.emplace(entityId, entity);
            }
        }

        void run(void)
        {
            assert(false);
        }

        template<typename... Cs>
        void execute(std::function<void (Entity::id_type, Cs*...)> &&fn)
        {
            component_mask m = detail::generate_component_mask<Cs...>();

            for (auto const &a : archetypes_)
            {
                if ((a.second.mask() & m) == m)
                {
                    for (auto const &e : a.second)
                    {
                        fn(e.first);
                    }
                }
            }
        }

    private:
        template<typename... C>
        detail::Archetype *createArchetype()
        {
            return createArchetype(detail::generate_component_mask<C...>());
        }

        detail::Archetype *createArchetype(component_mask const &mask)
        {
            auto res = archetypes_.emplace(std::piecewise_construct, std::forward_as_tuple(mask), std::forward_as_tuple(detail::Archetype{}));

            return &res.first->second;
        }

        template<typename... C>
        detail::Archetype *getArchetype()
        {
            return getArchetype(detail::generate_component_mask<C...>());
        }

        detail::Archetype *getArchetype(component_mask const &mask)
        {
            auto it = archetypes_.find(mask);

            if (it != archetypes_.end())
            {
                return &it->second;
            }

            return {};
        }

        detail::EntityData *getEntity(Entity::id_type id)
        {
            auto it = entities_.find(id);

            if (it != entities_.end())
            {
                return it->second;
            }

            return {};
        }

        std::unordered_map<component_mask, detail::Archetype> archetypes_;
        std::unordered_map<Entity::id_type, detail::EntityData *> entities_;
    };
}

#endif
