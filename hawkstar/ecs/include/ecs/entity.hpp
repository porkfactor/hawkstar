#ifndef ECS_ENTITY_HPP_
#define ECS_ENTITY_HPP_

#include <ecs/identity_generator.hpp>

namespace ecs
{
    class Entity;

    namespace detail
    {
        class EntityIdGenerator : public IdentityGenerator<Entity>
        {};
    }

    class Entity
    {
    public: 
        using id_type = uint32_t;

        Entity(id_type i) :
            id_(i)
        {}

        inline id_type id() const noexcept
        {
            return id_;
        }

    private:
        id_type id_;
    };
}

#endif
