#ifndef HAWKSTAR_SYSTEMS_RIGID_BODY_HPP_
#define HAWKSTAR_SYSTEMS_RIGID_BODY_HPP_

#include <ecs/system.hpp>
#include <ecs/entity.hpp>

namespace hawkstar
{
    namespace components
    {
        class RigidBody;
    }

    namespace systems
    {
        class RigidBody
        {
        public:
            RigidBody();

            void process(ecs::Entity const &);
        private:
        };
    }
}

#endif
