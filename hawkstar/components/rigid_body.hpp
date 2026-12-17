#ifndef HAWKSTAR_COMPONENTS_RIGID_BODY_HPP_
#define HAWKSTAR_COMPONENTS_RIGID_BODY_HPP_

#include <hawkstar/types.hpp>

namespace hawkstar
{
    namespace components
    {
        class RigidBody
        {
        public:
            RigidBody()
            {}

            RigidBody(RigidBody const &) = default;
            RigidBody &operator=(RigidBody const &) = default;
            

        private:
            hawkstar::world_point position_;
            hawkstar::world_vector acceleration_;
            hawkstar::world_vector velocity_;
        };
    }
}

#endif
