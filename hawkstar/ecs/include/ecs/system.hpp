#ifndef ECS_SYSTEM_HPP_
#define ECS_SYSTEM_HPP_

#include <ecs/identity_generator.hpp>

namespace ecs
{
    class SystemIdentityGenerator : public IdentityGenerator<SystemIdentityGenerator>
    {
    public:
        using identity_type = IdentityGenerator<SystemIdentityGenerator>::identifier_type;
    };

    template<typename T>
    class System
    {
    public:
        using identity_type = SystemIdentityGenerator::identity_type;

        System() :
            id_(SystemIdentityGenerator::generate())
        {}

        static identity_type id()
        {
            static System<T> instance_;
            return instance_.id_;
        }

    private:

        identity_type id_;
    };
}

#endif
