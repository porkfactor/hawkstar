#ifndef ECS_ENGINE_HPP_
#define ECS_ENGINE_HPP_

#include <cstddef>
#include <cstdint>
#include <cassert>

#include <ecs/config.hpp>
#include <ecs/archetype.hpp>
#include <ecs/component.hpp>
#include <ecs/detail/component_mask.hpp>
#include <ecs/detail/component_table.hpp>
#include <ecs/entity.hpp>

namespace ecs
{
    class Engine
    {
    public:
        template<typename T>
        void registerComponent(void)
        {
            static_assert(std::is_constructible<T>::value, "");
            static_assert(std::is_copy_constructible<T>::value || std::is_move_constructible<T>::value, "");
            static_assert(std::is_copy_assignable<T>::value || std::is_move_assignable<T>::value, "");

            auto id = Component::id<T>();
            components_[id] = detail::component_data{
                static_cast<uint16_t>(sizeof(T)),
                static_cast<uint16_t>(alignof(T)),
                detail::ComponentAdapter<T>::create,
                detail::ComponentAdapter<T>::destroy,
                detail::ComponentAdapter<T>::swap
            };
        }

        template<typename T, typename... Args>
        void registerSystem(Args &&...args BLESSED_UNUSED)
        {

        }

        template<typename... Cs>
        void registerArchetype()
        {
            auto mask = detail::generate_component_mask<Cs...>();
            auto it = archetypes_.find(mask);

            if (it == archetypes_.end())
            {
                createArchetype<Cs...>();
            }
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
    
                        auto newArchetype = getOrCreateArchetype(mask);
    
                        if (newArchetype)
                        {
                            (*entity) = (*newArchetype->addEntity(id));
                            archetype->removeEntity(id);
                        }
                        else
                        {
                            throw std::runtime_error("failed to allocate archetype");
                        }
                    }
                }               
            }
            else
            {
                throw std::runtime_error("unregistered entity");
            }
        }

        template<typename... T, typename... Args>
        Entity::id_type createEntity(Args &&...args)
        {
            Entity::id_type id = detail::EntityIdGenerator::generate();
            ecs::component_mask mask = detail::generate_component_mask<T...>();

            auto archetype = getOrCreateArchetype(mask);

            if (archetype)
            {
                auto entity = archetype->addEntity(id, std::forward<Args>(args)...);
                entities_.emplace(id, entity);
            }

            return id;
        }

        void run(void)
        {
            assert(false);
        }

        template<typename... Ps, typename F>
        inline void _invoke(F &&fn, ecs::Entity::id_type id, Ps *...parameters)
        {
            fn(id, parameters...);
        }

        template<typename C, typename... Ps, typename F>
        inline void _invoke_helper(F &&fn, ecs::Entity::id_type id, ecs::detail::EntityData const &data, Ps *...parameters)
        {
            _invoke(std::move(fn), id, parameters..., data.getComponent<C>(id));
        }

        template<typename C, typename... Cs, typename... Ps, typename F, typename std::enable_if<sizeof...(Cs) >= 1, int>::type = 0>
        inline void _invoke_helper(F &&fn, ecs::Entity::id_type id, ecs::detail::EntityData const &data, Ps *...parameters)
        {
            _invoke_helper<Cs...>(std::move(fn), id, data, parameters..., data.getComponent<C>(id));
        }

        template<typename... Cs, typename F>
        void execute(F &&fn)
        {
            component_mask m = detail::generate_component_mask<Cs...>();

            for (auto const &a : archetypes_)
            {
                if ((a.second.mask() & m) == m)
                {
                    for (auto const &e : a.second)
                    {
                        _invoke_helper<Cs...>(std::move(fn), e.first, e.second);
                    }
                }
            }
        }

    private:
        /**
         * @brief create an archetype for a given set of components
         * 
         * The ordering of components in the archetype data is explicit based on the template parameter
         * order, e.g.
         * 
         * createArchetype<X, Y, Z>() explicitly orders components X, Y, X irrespective of component
         * registration.
         */
        template<typename... Cs>
        detail::Archetype *createArchetype()
        {
            auto mask = detail::generate_component_mask<Cs...>();
            auto res = archetypes_.emplace(std::piecewise_construct, std::forward_as_tuple(mask), std::forward_as_tuple());

            if (res.second)
            {
                auto &archetype = res.first->second;
                // TODO: move to construction; the archetype should be immutable with respect to components once constructed.
                archetype.template add_components<Cs...>(components_);

                return &archetype;
            }

            return {};
        }

        /**
         * @brief create an archetype for a given set of components
         * 
         * The ordering of components in the archetype data is implicit based on the registration order
         * of the constituent components, e.g.
         * 
         * createArchetype(X, Y, Z) implicitly orders componets X, Y, and Z on their individual registration
         * order.
         */
        detail::Archetype *createArchetype(component_mask const &mask)
        {
            auto res = archetypes_.emplace(std::piecewise_construct, std::forward_as_tuple(mask), std::forward_as_tuple(components_, mask));
            
            if (res.second)
            {
                return &res.first->second;
            }

            return {};
        }

        template<typename... Cs>
        detail::Archetype *getArchetype()
        {
            return getArchetype(detail::generate_component_mask<Cs...>());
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

        template<typename... Cs>
        detail::Archetype *getOrCreateArchetype()
        {
            auto archetype = getArchetype<Cs...>();

            if (!archetype)
            {
                archetype = createArchetype<Cs...>();
            }

            return archetype;
        }

        detail::Archetype *getOrCreateArchetype(component_mask const &mask)
        {
            auto archetype = getArchetype(mask);

            if (!archetype)
            {
                archetype = createArchetype(mask);
            }

            return archetype;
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
        detail::component_table components_;
    };
}

#endif
