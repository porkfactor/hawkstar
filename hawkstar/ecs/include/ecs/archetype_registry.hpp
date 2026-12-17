#ifndef ECS_ARCHETYPE_REGISTRY_HPP_
#define ECS_ARCHETYPE_REGISTRY_HPP_

#include <blessed/algorithm.hpp>

#include <unordered_map>
#include <ecs/object_pool.hpp>
#include <ecs/component.hpp>

namespace ecs
{
    namespace detail
    {
        class ArchetypeIdentityGenerator : public IdentityGenerator<ArchetypeIdentityGenerator>
        {
        public:
            using identity_type = IdentityGenerator<ArchetypeIdentityGenerator>::identifier_type;
        };

        template<typename... T>
        class ArchetypeEntry
        {
        public:
            using identity_type = ArchetypeIdentityGenerator::identity_type;

            ArchetypeEntry() :
                id_(ArchetypeIdentityGenerator::generate())
            {}

            static identity_type id()
            {
                static ArchetypeEntry<T...> instance_;
                return instance_.id_;
            }

        private:
            identity_type id_;
        };

        class ArchetypeHandlerInterface
        {
        public:
            using iterator = std::vector<ecs::Entity::identity_type>::iterator;
            using const_iterator = std::vector<ecs::Entity::identity_type>::const_iterator;

            virtual ~ArchetypeHandlerInterface() {}

            virtual void *getComponent(std::size_t pos, detail::ComponentIdentityGenerator::identifier_type) const = 0;

            template<typename T>
            T *get(std::size_t pos) const
            {
                return static_cast<T *>(getComponent(pos, detail::ComponentEntry<T>::id()));
            }

            template<typename T>
            T *get(ecs::Entity const &e) const
            {
                return static_cast<T *>(getComponent(e.id(), detail::ComponentEntry<T>::id()));
            }

            inline iterator begin()
            {
                return entities_.begin();
            }

            inline iterator end()
            {
                return entities_.end();
            }

            inline const_iterator begin() const
            {
                return entities_.begin();
            }

            inline const_iterator end() const
            {
                return entities_.end();
            }

            inline const_iterator cbegin() const
            {
                return entities_.cbegin();
            }

            inline const_iterator cend() const
            {
                return entities_.cend();
            }

        protected:
            std::vector<ecs::Entity::identity_type> entities_;
        };

        template<typename... Cs>
        class ArchetypeHandler : public ArchetypeHandlerInterface
        {
        public:
            using identity_type = typename detail::ArchetypeEntry<Cs...>::identity_type;
            using value_type = std::tuple<Cs...>;
            using pointer = value_type *;
            using reference = value_type &;
            using const_reference = value_type const &;
            using iterator = std::vector<ecs::Entity::identity_type>::iterator;
            using const_iterator = std::vector<ecs::Entity::identity_type>::const_iterator;

            template <size_t I, typename Tuple>
            struct offset_of
            {
                static constexpr size_t value = blessed::algo::align_ceil(
                    offset_of<I - 1, Tuple>::value + sizeof(std::tuple_element<I - 1, Tuple>::type),
                    std::alignment_of<typename std::tuple_element<I, Tuple>::type>::value
                );
            };

            template <typename Tuple>
            struct offset_of<0, Tuple>
            {
                static constexpr size_t value = 0;
            };

            ArchetypeHandler()
            {
                for (std::size_t i = 0; i < std::tuple_size<value_type>::value; ++i)
                {
                    auto component_id = detail::ComponentEntry<typename std::tuple_element<0, value_type>::type>::id();
                    auto component_offset = offset_of<0, value_type>::value;

                    field_offsets_.insert(std::make_pair(component_id, component_offset));
                }
            }

            template<typename... Args>
            void emplace(Entity const &e, Args &&...args)
            {
                if (entities_.size() < data_.max_size())
                {
                    entities_.push_back(e.id());
                    offsets_.emplace(e.id(), data_.size());
                    data_.emplace<value_type>(std::forward(args)...);
                }
            }

            void *getComponent(std::size_t pos, detail::ComponentIdentityGenerator::identifier_type id BLESSED_UNUSED) const override
            {
                return data_.get<value_type>(pos);
            }

            void erase(Entity const &e)
            {
                if (!entities_.empty())
                {
                    auto it = offsets_.find(e.id());
        
                    if (it != offsets_.end())
                    {
                        std::size_t old_pos = it->second;
                        std::size_t end_pos = entities_.size() - 1;
        
                        if (old_pos != end_pos)
                        {
                            auto end_id = entities_[end_pos];
                            // TODO: this feels incredibly dubious
                            std::swap(data_.get<value_type>(old_pos), data_.get<value_type>(end_pos));
                            std::swap(entities_[old_pos], entities_[end_pos]);
                            offsets_[end_id] = old_pos;
                        }
        
                        assert(entities_.back() == e.id());

                        offsets_.erase(it);
                        entities_.pop_back();
                    }
                }
            }

        private:
            std::unordered_map<Entity::identity_type, std::size_t> offsets_;
            std::unordered_map<std::size_t, std::size_t> field_offsets_;
            ObjectPool data_;
        };
    }

    class ArchetypeRegistry
    {
    public:
        using container_type = std::unordered_map<detail::ArchetypeIdentityGenerator::identity_type, std::unique_ptr<detail::ArchetypeHandlerInterface>>;
        using iterator = container_type::iterator;
        using const_iterator = container_type::const_iterator;

        ArchetypeRegistry()
        {}

        template<typename... Cs>
        void registerArchetype(void)
        {
            auto id = detail::ArchetypeEntry<Cs...>::id();
            auto it = archetypes_.find(id);

            if (it == archetypes_.end())
            {
                std::size_t element_count = 1024;
                archetypes_.emplace(
                    std::piecewise_construct,
                    std::forward_as_tuple(id),
                    new detail::ArchetypeHandler<Cs...>(element_count)
                );
            }
        }

        template<typename... Cs>
        void deregisterArchetype(void)
        {
            auto id = detail::ArchetypeEntry<Cs...>::id();
            auto it = archetypes_.find(id);

            if (it != archetypes_.end())
            {
                archetypes_.erase(id);
            }
        }

        template<typename... Cs, typename... Args>
        void addEntity(std::size_t pos, Args &&...args)
        {
            auto id = detail::ArchetypeEntry<Cs...>::id();
            auto it = archetypes_.find(id);

            if (it != archetypes_.end())
            {
                auto &storage = it->second;
                storage->addEntity(pos, std::forward<Args>(args)...);
            }
        }

        template<typename... Cs>
        void erase(std::size_t pos)
        {
            auto id = detail::ArchetypeEntry<Cs...>::id();
            auto it = archetypes_.find(id);

            if (it != archetypes_.end())
            {
                auto &storage = it->second;
                storage.template erase<detail::ArchetypeEntry<Cs...>::value_type>(pos);
            }
        }

        template<typename... Cs>
        auto get(std::size_t pos) -> typename detail::ArchetypeEntry<Cs...>::pointer
        {
            auto id = detail::ArchetypeEntry<Cs...>::id();
            auto it = archetypes_.find(id);

            if (it != archetypes_.end())
            {
                auto &storage = it->second;
                return &storage.template get<detail::ArchetypeEntry<Cs...>::value_type>(pos);
            }

            return nullptr;
        }

        iterator begin()
        {
            return archetypes_.begin();
        }

        iterator end()
        {
            return archetypes_.end();
        }

        const_iterator begin() const
        {
            return archetypes_.begin();
        }

        const_iterator end() const
        {
            return archetypes_.end();
        }

        const_iterator cbegin() const
        {
            return archetypes_.cbegin();
        }

        const_iterator cend() const
        {
            return archetypes_.cend();
        }

    private:
        container_type archetypes_;
    };
}

#endif
