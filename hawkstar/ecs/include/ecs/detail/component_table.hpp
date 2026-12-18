#ifndef ECS_DETAIL_COMPONENT_TABLE_HPP_
#define ECS_DETAIL_COMPONENT_TABLE_HPP_

#include <ecs/component.hpp>

namespace ecs
{
    namespace detail
    {
        struct component_data
        {
            std::size_t size;
            std::size_t align;
            void (*create)(blessed::span<blessed::byte>);
            void (*destroy)(blessed::span<blessed::byte>);
            void (*swap)(blessed::span<blessed::byte>, blessed::span<blessed::byte>);
        };

        class component_table
        {
        public:

            component_data &operator[](std::size_t pos)
            {
                return data_[pos];
            }

            component_data const &operator[](std::size_t pos) const
            {
                return data_[pos];
            }

        private:
            std::array<component_data, max_components> data_;
        };
    }
}

#endif
