#ifndef ECS_SYSTEM_REGISTRY_HPP_
#define ECS_SYSTEM_REGISTRY_HPP_

#include <unordered_map>

#include <ecs/object_pool.hpp>
#include <ecs/system.hpp>

namespace ecs
{
    class SystemRegistry
    {
    public:
        SystemRegistry()
        {}

        template<typename T>
        void registerSystem(void)
        {
            auto id = System<T>::id();
            auto it = systems_.find(id);

            if (it == systems_.end())
            {
                std::size_t element_count = 1024;
                systems_.emplace(std::make_pair(id, ObjectPool{sizeof(T), alignof(T), element_count}));
            }
        }

        template<typename T>
        void deregisterSystem(void)
        {
            auto id = System<T>::id();
            auto it = systems_.find(id);

            if (it != systems_.end())
            {
                systems_.erase(id);
            }
        }

        template<typename T, typename... Args>
        void add(std::size_t pos, Args &&...args)
        {
            auto id = System<T>::id();
            auto it = systems_.find(id);

            if (it != systems_.end())
            {
                auto &storage = it->second;
                storage.template emplace<T>(pos, std::forward<Args>(args)...);
            }
        }

        template<typename T>
        void erase(std::size_t pos)
        {
            auto id = System<T>::id();
            auto it = systems_.find(id);

            if (it != systems_.end())
            {
                auto &storage = it->second;
                storage.template erase<T>(pos);
            }
        }

        template<typename T>
        T *get(std::size_t pos)
        {
            auto id = ecs::System<T>::id();
            auto it = systems_.find(id);

            if (it != systems_.end())
            {
                auto &storage = it->second;
                return &storage.template get<T>(pos);
            }

            return nullptr;
        }

    private:
        std::unordered_map<SystemIdentityGenerator::identity_type, ObjectPool> systems_;
    };
}

#endif
