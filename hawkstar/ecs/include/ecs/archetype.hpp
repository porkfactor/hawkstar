#ifndef ECS_ARCHETYPE_HPP_
#define ECS_ARCHETYPE_HPP_

#include <ecs/identity_generator.hpp>

namespace ecs
{
    class ArchetypeIdentityGenerator : public IdentityGenerator<ArchetypeIdentityGenerator>
    {
    public:
        using identity_type = IdentityGenerator<ArchetypeIdentityGenerator>::identifier_type;
    };

    template<typename... T>
    class Archetype
    {
    public:
        using identity_type = ArchetypeIdentityGenerator::identity_type;
        using value_type = std::tuple<T...>;

        Archetype() :
            id_(ArchetypeIdentityGenerator::generate())
        {}

        static identity_type id()
        {
            static Archetype<T...> instance_;
            return instance_.id_;
        }

    private:
        identity_type id_;
    };
}

#endif
