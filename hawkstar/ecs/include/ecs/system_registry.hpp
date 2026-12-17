#ifndef ECS_SYSTEM_REGISTRY_HPP_
#define ECS_SYSTEM_REGISTRY_HPP_

#include <unordered_map>

#include <ecs/system_base.hpp>

namespace ecs
{
    class SystemBase;

    namespace detail
    {
        class SystemIdentityGenerator : public IdentityGenerator<SystemIdentityGenerator>
        {
        public:
            using identity_type = IdentityGenerator<SystemIdentityGenerator>::identifier_type;
        };

        template<typename T>
        class SystemEntry
        {
        public:
            using identity_type = SystemIdentityGenerator::identity_type;
            using value_type = T;
            using pointer = T *;
            using reference = T &;
            using const_reference = T const &;

            SystemEntry() :
                id_(SystemIdentityGenerator::generate())
            {}

            virtual ~SystemEntry() {}

            void process()
            {
                upcast(this)->process();
            }

            static identity_type id()
            {
                static SystemEntry<T> instance_;
                return instance_.id_;
            }

        private:
            static inline pointer upcast(SystemEntry *ptr)
            {
                static_assert(std::is_base_of<SystemEntry, T>::value, "");

                return static_cast<pointer>(ptr);
            }

            identity_type id_;
        };
    }

    class SystemRegistry
    {
    public:
        using storage_type = std::unordered_map<detail::SystemIdentityGenerator::identity_type, std::unique_ptr<SystemBase>>;
        using iterator = storage_type::iterator;
        using const_iterator = storage_type::const_iterator;

        SystemRegistry()
        {}

        template<typename T, typename... Args>
        void registerSystem(Args &&...args)
        {
            auto id = detail::SystemEntry<T>::id();
            auto it = systems_.find(id);

            if (it == systems_.end())
            {
                systems_.emplace(
                    std::piecewise_construct,
                    std::forward_as_tuple(id),
                    std::forward_as_tuple(new T(std::forward(args)...))
                );
            }
        }

        template<typename T>
        void deregisterSystem(void)
        {
            auto id = detail::SystemEntry<T>::id();
            auto it = systems_.find(id);

            if (it != systems_.end())
            {
                systems_.erase(id);
            }
        }

        template<typename T, typename... Args>
        void add(std::size_t pos, Args &&...args)
        {
            auto id = detail::SystemEntry<T>::id();
            auto it = systems_.find(id);

            if (it != systems_.end())
            {
                systems_.emplace(pos, new T(std::forward<Args>(args)...));
            }
        }

        template<typename T>
        void erase(std::size_t pos)
        {
            auto id = detail::SystemEntry<T>::id();
            auto it = systems_.find(id);

            if (it != systems_.end())
            {
                auto &storage = it->second;
                storage.template erase<typename detail::SystemEntry<T>::value_type>(pos);
            }
        }

        template<typename T>
        T *get(std::size_t pos)
        {
            auto id = detail::SystemEntry<T>::id();
            auto it = systems_.find(id);

            if (it != systems_.end())
            {
                auto &storage = it->second;
                return &storage.template get<typename detail::SystemEntry<T>::value_type>(pos);
            }

            return nullptr;
        }

        inline iterator begin()
        {
            return systems_.begin();
        }

        inline iterator end()
        {
            return systems_.end();
        }

        inline const_iterator begin() const
        {
            return systems_.begin();
        }

        inline const_iterator end() const
        {
            return systems_.end();
        }

        inline const_iterator cbegin()
        {
            return systems_.begin();
        }

        inline const_iterator cend()
        {
            return systems_.end();
        }

    private:
        std::unordered_map<detail::SystemIdentityGenerator::identity_type, std::unique_ptr<SystemBase>> systems_;
    };
}

#endif
