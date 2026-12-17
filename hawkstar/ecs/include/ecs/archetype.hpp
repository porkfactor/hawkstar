#ifndef ECS_ARCHETYPE_HPP_
#define ECS_ARCHETYPE_HPP_

#include <cstdint>
#include <cstddef>
#include <bitset>
#include <unordered_map>

#include <blessed/byte.hpp>
#include <blessed/span.hpp>

#include <ecs/config.hpp>
#include <ecs/component.hpp>
#include <ecs/entity.hpp>

namespace ecs
{
    namespace detail
    {
        struct ComponentIndex
        {
            uint32_t entity: 18;
            uint32_t offset: 14;
        };

        /**
         * Lookups required: 
         *     Archetype -> entity index (delete)
         *     Archetype -> component index
         * 
         *     Prioritize Execution
         * 
         *     System<T...> ->
         *         foreach id, Component<T*>...c in Archetype<U...,T...>[]:
         *             perform(id, c...)
         *              
         *     1/ Iterate over matching archetypes
         *     2/ Iterate over objects within archetype
         */

        /**
         * assume max 16KiB per block (-> 14-bit offset)
         */
        class ArchetypeBlock
        {
        public:
            using size_type = std::size_t;

            ArchetypeBlock(std::size_t element_count, std::size_t element_size, std::size_t element_align) :
                count_{},
                element_count_(element_count),
                element_size_(element_size),
                element_align_(element_align)
            {
                std::size_t byte_size = element_size * element_count;
                std::size_t alloc_size = byte_size + element_align;

                storage_.reset(new blessed::byte[alloc_size]);

                void *p = static_cast<void *>(storage_.get());
                std::size_t space = alloc_size;

                if (std::align(element_align, element_size, p, space))
                {
                    assert(space >= byte_size);

                    data_ = blessed::span<blessed::byte>(static_cast<blessed::byte *>(p), byte_size);
                }
            }

            ArchetypeBlock(ArchetypeBlock const &) = delete;
            ArchetypeBlock &operator=(ArchetypeBlock const &) = delete;

            ArchetypeBlock(ArchetypeBlock &&other) :
                storage_(std::move(other.storage_))
            {

            }
            
            ArchetypeBlock &operator=(ArchetypeBlock &&other)
            {
                storage_ = std::move(other.storage_);
                return *this;
            }

            inline size_type size() const noexcept
            {
                return count_;
            }

            inline size_type capacity() const noexcept
            {
                return element_count_;
            }

            inline bool empty() const noexcept
            {
                return count_ == 0;
            }

            blessed::span<blessed::byte> append()
            {
                if (size() < capacity())
                {
                    return data_.subspan(count_++ * element_size_, element_size_);
                }

                return {};
            }

            blessed::span<blessed::byte> at(size_type pos) const noexcept
            {
                if (pos < size())
                {
                    return data_.subspan(pos * element_size_, element_size_);
                }

                return {};
            }

            blessed::span<blessed::byte> operator[](size_type pos) const noexcept
            {
                if (pos < size())
                {
                    return data_.subspan(pos * element_size_, element_size_);
                }

                return {};
            }

            // TODO: how to iterate the data array - need a tuple adapter
            // TODO: how do we access the data - component ordering is ... what is it?

            std::unique_ptr<blessed::byte[]> storage_;
            blessed::span<blessed::byte> data_;
            size_type count_;
            size_type element_count_;
            size_type element_size_;
            size_type element_align_;
        };

        /**
         * System<X, Y, Z>::run()
         *     component_mask<X, Y, Z> -> Archetype archetypes[]
         *     for archetype in archetypes:
         *         for id, data in archetype:
         *             this->action(id, data.get<X>, data.get<Y>, data.get<Z>);
         * 
         * implies the iterator needs to provide get(Component::id_type) which in
         * turn should just be an index into the size/offset lookup table. 
         */

        /**
         * Add Entity (id)
         * Add Component(entity, component(s))
         *     find current archetype
         *     find target archetype -> in-place create / copy
         * 
         * [problem: where do I find entity (i) -> need to lookup entity table to find corresponding components -> archetype]
         * 
         * 
         * 
         * Remove Component (entity, component(s))
         */
        class Archetype;

        class EntityData
        {
        public:
            EntityData(detail::Archetype *a, std::size_t b, std::size_t o) :
                archetype_(a),
                block_(b),
                offset_(o)
            {

            }

            EntityData(EntityData const &) = default;
            EntityData &operator=(EntityData const &) = default;

            inline Archetype *archetype() const noexcept
            {
                return archetype_;
            }

            inline std::size_t block() const noexcept
            {
                return block_;
            }

            inline std::size_t offset() const noexcept
            {
                return offset_;
            }

        private:
            detail::Archetype *archetype_;
            std::size_t block_;
            std::size_t offset_;
        };

        struct ArchetypeAdapter
        {
            std::function<void(blessed::span<blessed::byte>)> create;
            std::function<void(blessed::span<blessed::byte>)> destroy;
            std::function<void(blessed::span<blessed::byte>, blessed::span<blessed::byte>)> swap;

            inline std::size_t tuple_size() const noexcept
            {
                assert(false || "implement me");
                return 0;
            }

            inline std::size_t tuple_align() const noexcept
            {
                assert(false || "implement me");
                return 0;
            }
        };

        class Archetype
        {
        public:
            using iterator = std::unordered_map<uint32_t, EntityData>::iterator;
            using const_iterator = std::unordered_map<uint32_t, EntityData>::const_iterator;

            Archetype();

            template<typename T>
            bool hasComponent() const
            {
                return hasComponent(Component::id<T>());
            }

            bool hasComponent(Component::id_type id) const
            {
                return component_mask_.test(id);
            }

            ecs::component_mask const &mask() const
            {
                return component_mask_;
            }

            void addEntity(Entity::id_type id)
            {
                auto it = entities_.find(id);

                if (it == entities_.end())
                {
                    std::size_t offset{};
                    std::size_t block_idx{};
                    
                    if (blocks_.empty() || (blocks_.back().size() >= blocks_.back().capacity()))
                    {
                        block_idx = blocks_.size();
                        assert(false || "TODO: propagate row information");
                        blocks_.emplace_back(1024, adapter_.tuple_size(), adapter_.tuple_align());
                    }
                    
                    offset = blocks_[block_idx].size();
                    adapter_.create(blocks_[block_idx].append());
                    entities_.emplace(std::piecewise_construct, std::forward_as_tuple(id), std::forward_as_tuple(this, offset, block_idx));
                }
            }

            void removeEntity(Entity::id_type id)
            {
                auto it = entities_.find(id);

                if (it != entities_.end())
                {
                    auto old_block = getEntityData(it->second);
                    blessed::span<blessed::byte> last_block{};

                    if (!blocks_.back().empty())
                    {
                        last_block = blocks_.back().at(blocks_.back().size() - 1);
                        // TODO: who are we swapping with? we have no lookup for this.
                        assert(false || "need to update entity index for swapped entry");
                    }

                    if (!last_block.empty())
                    {
                        adapter_.swap(old_block, last_block);
                        old_block = last_block;
                    }

                    adapter_.destroy(old_block);
                }
            }

            iterator begin()
            {
                return entities_.begin();
            }

            iterator end()
            {
                return entities_.end();
            }

            const_iterator begin() const
            {
                return entities_.begin();
            }

            const_iterator end() const
            {
                return entities_.end();
            }

            const_iterator cbegin() const
            {
                return entities_.cbegin();
            }

            const_iterator cend() const
            {
                return entities_.cend();
            }

        private:
            inline blessed::span<blessed::byte> getEntityData(EntityData const &e) const noexcept
            {
                return blocks_[e.block()].at(e.offset());
            }

            ArchetypeAdapter adapter_;
            ecs::component_mask component_mask_;
            std::vector<ArchetypeBlock> blocks_;
            /** map entity ID -> block / offset */
            std::unordered_map<uint32_t, EntityData> entities_;
        };

        class Archetype;
    
        struct ArchetypeIterator
        {
        public:
            using iterator = std::unordered_map<uint32_t, detail::EntityData>::iterator;
    
            ArchetypeIterator(iterator i) :
                iterator_(i)
            {}
    
            ArchetypeIterator &operator++()
            {
                return *this;
            }
    
            ArchetypeIterator &operator++(int)
            {
                return *this;
            }
    
            Entity::id_type const &operator*() const
            {
                return iterator_->first;
            }
    
            friend bool operator==(ArchetypeIterator const &l, ArchetypeIterator const &r)
            {
                return l.iterator_ == r.iterator_;
            }
    
            friend bool operator!=(ArchetypeIterator const &l, ArchetypeIterator const &r)
            {
                return l.iterator_ != r.iterator_;
            }
    
        private:
            iterator iterator_;
        };

        struct ArchetypeConstIterator
        {
        public:
            using iterator = std::unordered_map<uint32_t, detail::EntityData>::const_iterator;
    
            ArchetypeConstIterator(iterator i) :
                iterator_(i)
            {}
    
            ArchetypeConstIterator &operator++()
            {
                return *this;
            }
    
            ArchetypeConstIterator &operator++(int)
            {
                return *this;
            }
    
            Entity::id_type const &operator*() const
            {
                return iterator_->first;
            }
    
            friend bool operator==(ArchetypeConstIterator const &l, ArchetypeConstIterator const &r)
            {
                return l.iterator_ == r.iterator_;
            }
    
            friend bool operator!=(ArchetypeConstIterator const &l, ArchetypeConstIterator const &r)
            {
                return l.iterator_ != r.iterator_;
            }
    
        private:
            iterator iterator_;
        };
    }

    class Archetype
    {
    public:
        using iterator = detail::ArchetypeIterator;
        using const_iterator = const detail::ArchetypeConstIterator;

        Archetype(detail::Archetype *a) :
            archetype_(a)
        {}

        template<typename T>
        T *getComponent(Entity::id_type) const
        {
            return {};
        }

        iterator begin()
        {
            return iterator{archetype_->begin()};
        }

        iterator end()
        {
            return iterator{archetype_->end()};
        }

        const_iterator begin() const
        {
            return const_iterator{archetype_->begin()};
        }

        const_iterator end() const
        {
            return const_iterator{archetype_->end()};
        }

        const_iterator cbegin() const
        {
            return const_iterator{archetype_->cbegin()};
        }

        const_iterator cend() const
        {
            return const_iterator{archetype_->cend()};
        }

    private:
        detail::Archetype *archetype_;
    };
}

#endif
