#ifndef ECS_SYSTEM_BASE_HPP_
#define ECS_SYSTEM_BASE_HPP_

namespace ecs
{
    class Engine;
    class Archetype;

    class SystemBase
    {
    public:
        virtual ~SystemBase() {}
        virtual void process(ecs::Engine const &, ecs::Archetype const &) = 0;
    };
}

#endif
