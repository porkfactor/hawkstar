#include <hawkstar/systems/movement.hpp>

namespace hawkstar
{
    namespace systems
    {
        Movement::Movement()
        {}

        void Movement::perform(ecs::Entity const &, hawkstar::components::RigidBody *)
        {
            // now need to iterate over rigid body-having entities
        }
    }
}