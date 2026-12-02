#ifndef ECS_ENTITY_HPP_
#define ECS_ENTITY_HPP_

#include <ecs/identity_generator.hpp>

namespace ecs
{
    class Entity
    {
    public: 
        using identity_generator = IdentityGenerator<Entity>;
        using identity_type = identity_generator::identifier_type;

        Entity() :
            id_(identity_generator::generate())
        {}
        
        Entity(Entity const &) = delete;
        Entity &operator=(Entity const &) = delete;
        
        Entity(Entity &&) = default;
        Entity &operator=(Entity &&) = default;

        identity_type id() const
        {
            return id_;
        }

        friend inline bool operator==(Entity const &l, Entity const &r)
        {
            return l.id_ == r.id_;
        }

        friend inline bool operator!=(Entity const &l, Entity const &r)
        {
            return l.id_ != r.id_;
        }

    private:
        identity_type id_;
    };
}

#endif
