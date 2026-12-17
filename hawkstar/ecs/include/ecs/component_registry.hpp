#ifndef ECS_COMPONENT_REGISTRY_HPP_
#define ECS_COMPONENT_REGISTRY_HPP_

#include <unordered_map>

#include <ecs/object_pool.hpp>
#include <ecs/component.hpp>

namespace ecs
{
    namespace detail
    {
        class ComponentIdentityGenerator : public IdentityGenerator<ComponentIdentityGenerator>
        {
        public:
            using identity_type = IdentityGenerator<ComponentIdentityGenerator>::identifier_type;
        };
    
        template<typename T>
        class ComponentEntry
        {
        public:
            using identity_type = ComponentIdentityGenerator::identity_type;
            using value_type = typename std::remove_cv<T>::type;
            using pointer = value_type *;
            using reference = value_type &;
            using const_reference = value_type const &;
    
            static identity_type id()
            {
                static ComponentEntry<T> instance_;
                return instance_.id_;
            }
    
        private:
            ComponentEntry() :
                id_(ComponentIdentityGenerator::generate())
            {}
    
            identity_type id_;
        };
    }

    class ComponentRegistry
    {
    public:
        ComponentRegistry()
        {}

        template<typename T>
        void registerComponent(void)
        {
            auto id = detail::ComponentEntry<T>::id();
            auto it = components_.find(id);

            if (it == components_.end())
            {
                std::size_t element_count = 1024;
                components_.emplace(
                    std::piecewise_construct,
                    std::forward_as_tuple(id),
                    std::forward_as_tuple(sizeof(typename detail::ComponentEntry<T>::value_type), alignof(typename detail::ComponentEntry<T>::value_type), element_count)
                );
            }
        }

        template<typename T>
        void deregisterComponent(void)
        {
            auto id = detail::ComponentEntry<T>::id();
            auto it = components_.find(id);

            if (it != components_.end())
            {
                components_.erase(id);
            }
        }

        template<typename T, typename... Args>
        void add(std::size_t pos, Args &&...args)
        {
            auto id = detail::ComponentEntry<T>::id();
            auto it = components_.find(id);

            if (it != components_.end())
            {
                auto &storage = it->second;
                storage.template emplace<typename detail::ComponentEntry<T>::value_type>(pos, std::forward<Args>(args)...);
            }
        }

        template<typename T>
        void erase(std::size_t pos)
        {
            auto id = detail::ComponentEntry<T>::id();
            auto it = components_.find(id);

            if (it != components_.end())
            {
                auto &storage = it->second;
                storage.template erase<typename detail::ComponentEntry<T>::value_type>(pos);
            }
        }

        template<typename T>
        auto get(std::size_t pos) const -> typename detail::ComponentEntry<T>::pointer
        {
            auto id = detail::ComponentEntry<T>::id();
            auto it = components_.find(id);

            if (it != components_.end())
            {
                auto &storage = it->second;
                return &storage.template get<typename detail::ComponentEntry<T>::value_type>(pos);
            }

            return nullptr;
        }

    private:
        std::unordered_map<detail::ComponentIdentityGenerator::identity_type, ObjectPool> components_;
    };
}

#endif
