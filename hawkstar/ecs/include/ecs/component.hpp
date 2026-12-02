#ifndef ECS_COMPONENT_HPP_
#define ECS_COMPONENT_HPP_

#include <array>
#include <algorithm>

#include <ecs/identity_generator.hpp>
#include <ecs/entity.hpp>

namespace ecs
{
    class ComponentIdentityGenerator : public IdentityGenerator<ComponentIdentityGenerator>
    {
    public:
        using identity_type = IdentityGenerator<ComponentIdentityGenerator>::identifier_type;
    };

    template<typename T>
    class Component
    {
    public:
        using identity_type = ComponentIdentityGenerator::identity_type;

        Component() :
            id_(ComponentIdentityGenerator::generate())
        {}

        static identity_type id()
        {
            static Component<T> instance_;
            return instance_.id_;
        }

    private:

        identity_type id_;
    };
}

#endif
