#ifndef ECS_COMPONENT_REGISTRY_HPP_
#define ECS_COMPONENT_REGISTRY_HPP_

#include <unordered_map>

#include <ecs/object_pool.hpp>
#include <ecs/component.hpp>

namespace ecs
{
    class ComponentRegistry
    {
    public:
        ComponentRegistry()
        {}

        template<typename T>
        void registerComponent(void)
        {
            auto id = Component<T>::id();
            auto it = components_.find(id);

            if (it == components_.end())
            {
                std::size_t element_count = 1024;
                components_.emplace(std::make_pair(id, ObjectPool{sizeof(T), alignof(T), element_count}));
            }
        }

        template<typename T>
        void deregisterComponent(void)
        {
            auto id = Component<T>::id();
            auto it = components_.find(id);

            if (it != components_.end())
            {
                components_.erase(id);
            }
        }

        template<typename T, typename... Args>
        void add(std::size_t pos, Args &&...args)
        {
            auto id = Component<T>::id();
            auto it = components_.find(id);

            if (it != components_.end())
            {
                auto &storage = it->second;
                storage.template emplace<T>(pos, std::forward<Args>(args)...);
            }
        }

        template<typename T>
        void erase(std::size_t pos)
        {
            auto id = Component<T>::id();
            auto it = components_.find(id);

            if (it != components_.end())
            {
                auto &storage = it->second;
                storage.template erase<T>(pos);
            }
        }

        template<typename T>
        T *get(std::size_t pos)
        {
            auto id = ecs::Component<T>::id();
            auto it = components_.find(id);

            if (it != components_.end())
            {
                auto &storage = it->second;
                return &storage.template get<T>(pos);
            }

            return nullptr;
        }

    private:
        std::unordered_map<ComponentIdentityGenerator::identity_type, ObjectPool> components_;
    };
}

#endif
