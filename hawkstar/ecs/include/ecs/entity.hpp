#ifndef ECS_ENTITY_HPP_
#define ECS_ENTITY_HPP_

namespace ecs
{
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
