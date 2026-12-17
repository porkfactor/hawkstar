#ifndef ECS_OBJECT_POOL_HPP_
#define ECS_OBJECT_POOL_HPP_

#include <cstddef>
#include <cassert>

#include <blessed/span.hpp>
#include <blessed/byte.hpp>

namespace ecs
{
    struct ObjectTraits final
    {
        ObjectTraits(std::size_t s, std::size_t a) :
            size(s),
            align(a)
        {}

        std::size_t size;
        std::size_t align;
    };

    /**
     * @brief A type-less vector-like container.
     * 
     * This needs to ensure data alignment without any knowledge of the underlying type. The
     * underlying data is stored as a byte array and sliced according
     */
    class ObjectPool final
    {
    public:
        ObjectPool(size_t element_size, size_t element_align, size_t element_count) :
            traits_(element_size, element_align)
        {
            std::size_t byte_size = element_size * element_count;
            std::size_t alloc_size = byte_size + element_align;

            storage_.reset(new blessed::byte[alloc_size]);

            void *p = static_cast<void *>(storage_.get());
            std::size_t space = alloc_size;

            if (std::align(traits_.align, traits_.size, p, space))
            {
                assert(space >= byte_size);

                data_ = blessed::span<blessed::byte>(static_cast<blessed::byte *>(p), byte_size);
            }
        }

        ObjectPool(ObjectPool &&) = default;
        ObjectPool &operator=(ObjectPool &&) = default;

        ObjectPool(ObjectPool const &) = delete;
        ObjectPool &operator=(ObjectPool const &) = delete;

        ~ObjectPool()
        {}

        template<typename T>
        inline T &get(std::size_t pos) const
        {
            return blessed::reinterpret_as<T>(data_)[pos];
        }

        template<typename T, typename... Args>
        void emplace(std::size_t pos, Args &&...args)
        {
            new (&get<T>(pos)) T(std::forward<Args>(args)...);
        }

        template<typename T>
        void erase(std::size_t pos)
        {
            get<T>(pos).~T();
        }

        template<typename T>
        void swap(std::size_t to, std::size_t from)
        {
            std::swap(get<T>(to), get<T>(from));
        }

        blessed::span<blessed::byte> operator[](std::size_t idx) const
        {
            return data_.subspan(idx * traits_.size, traits_.size);
        }

        std::size_t size() const
        {
            assert((data_.size_bytes() % traits_.size) == 0);
            return data_.size_bytes() / traits_.size;
        }

        std::size_t max_size() const
        {
            assert((data_.size_bytes() % traits_.size) == 0);
            return data_.size_bytes() / traits_.size;
        }

    private:
        ObjectTraits traits_;
        std::unique_ptr<blessed::byte[]> storage_;
        blessed::span<blessed::byte> data_;
    };
}

#endif
