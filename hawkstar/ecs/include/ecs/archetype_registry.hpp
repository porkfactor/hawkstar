#ifndef ECS_ARCHETYPE_REGISTRY_HPP_
#define ECS_ARCHETYPE_REGISTRY_HPP_

#include <unordered_map>

#include <ecs/object_pool.hpp>
#include <ecs/archetype.hpp>

namespace ecs
{
    class ArchetypeRegistry
    {
    public:
        ArchetypeRegistry()
        {}

        template<typename... T>
        void registerArchetype(void)
        {
            auto id = Archetype<T...>::id();
            auto it = systems_.find(id);

            if (it == systems_.end())
            {
                std::size_t element_count = 1024;
                systems_.emplace(std::make_pair(id, ObjectPool{sizeof(typename Archetype<T...>::value_type), alignof(typename Archetype<T...>::value_type), element_count}));
            }
        }

        template<typename... T>
        void deregisterArchetype(void)
        {
            auto id = Archetype<T...>::id();
            auto it = systems_.find(id);

            if (it != systems_.end())
            {
                systems_.erase(id);
            }
        }

        template<typename... T, typename... Args>
        void add(std::size_t pos, Args &&...args)
        {
            auto id = Archetype<T...>::id();
            auto it = systems_.find(id);

            if (it != systems_.end())
            {
                auto &storage = it->second;
                storage.template emplace<Archetype<T...>::value_type>(pos, std::forward<Args>(args)...);
            }
        }

        template<typename... T>
        void erase(std::size_t pos)
        {
            auto id = Archetype<T...>::id();
            auto it = systems_.find(id);

            if (it != systems_.end())
            {
                auto &storage = it->second;
                storage.template erase<Archetype<T...>::value_type>(pos);
            }
        }

        template<typename... T>
        typename Archetype<T...>::value_type *get(std::size_t pos)
        {
            auto id = ecs::Archetype<T...>::id();
            auto it = systems_.find(id);

            if (it != systems_.end())
            {
                auto &storage = it->second;
                return &storage.template get<Archetype<T...>::value_type>(pos);
            }

            return nullptr;
        }

    private:
        std::unordered_map<ArchetypeIdentityGenerator::identity_type, ObjectPool> systems_;
    };
}

#endif
