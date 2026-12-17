#ifndef HAWKSTAR_SYSTEMS_MOVEMENT_HPP_
#define HAWKSTAR_SYSTEMS_MOVEMENT_HPP_

#include <ecs/system.hpp>
#include <hawkstar/components/rigid_body.hpp>

namespace hawkstar
{
    namespace systems
    {
        class Movement : public ecs::System<hawkstar::components::RigidBody>
        {
        public:
            Movement();

            void perform(ecs::Entity const &, hawkstar::components::RigidBody *) override;

        private:
        };
    }
}

#endif
