#include <cassert>

#include <SDL3/SDL.h>

#include <hawkstar/components/rigid_body.hpp>
#include <hawkstar/components/player.hpp>
#include <hawkstar/components/sprite.hpp>
// #include <hawkstar/systems/movement.hpp>
#include <hawkstar/application.hpp>

#include "application.hpp"

namespace hawkstar
{
    Application::Application(SDL_Window *w, SDL_Renderer *r) :
        window_(w),
        renderer_(r)
    {
        int keyCount{};
        bool const *keyState = SDL_GetKeyboardState(&keyCount);

        keyState_ = blessed::span<bool const>(keyState, static_cast<std::size_t>(keyCount));

        engine_.registerComponent<hawkstar::components::Player>();
        engine_.registerComponent<hawkstar::components::RigidBody>();
        engine_.registerComponent<hawkstar::components::Sprite>();

        // engine_.registerSystem<hawkstar::systems::Movement>();

        engine_.registerArchetype<hawkstar::components::Sprite, hawkstar::components::RigidBody>();

        ecs::Entity::id_type e1 = engine_.createEntity();
        engine_.addComponent<hawkstar::components::RigidBody>(e1, hawkstar::components::RigidBody{});
        engine_.addComponent<hawkstar::components::Sprite>(e1);
        engine_.addComponent<hawkstar::components::Player>(e1);


        // engine_.addSystem<hawkstar::systems::Movement>();

        return;
    }

    /**
     * thought screed on rendering
     * 
     * We have a screen co-ordinate system with (0, 0) at the top-left. This is based on the
     * window size (use the window parameter as a reference).
     * 
     * We have a tile map with [0, 0] at the bottom left and a grid size of x tiles by y tiles. The
     * tile size is a multiple of pixels. 
     * 
     * We have a world with a [0, 0] at the bottom left and a grid size of <tile-width> *
     * <tile-columns> by <tile-height> * <tile-rows>. Conversion between world and tile co-ordinates
     * should always be trivial linear algebra.
     * 
     * The camera position is always based on world co-ordinates. The screen is typically rendered with
     * the camera co-ordinates [cx, cy] centred on [<screen-width> / 2, <screen-height> / 2]. 
     * 
     * We make exceptions to this rule for the purpose of smooth player movement; we may not want to 
     * rigidly bind the camera to the player for small movement. Some investigatgion later we see that
     * there are a few common models:
     *     a) strict player/camera binding (e.g. Magic Pockets)
     *     b) camera bound to an outer box, moves as the player pushes towards the edges (e.g. Gods)
     *     c) camera snaps to coarse grid (e.g. Rick Dangerous). This works better in games with 
     *        clearly zoned areas. 
     *     d) camera has a delayed pan (e.g. Killing Game Show). This works very well where vertical
     *        movement is limited, unclear how well this works where the player can move large
     *        vertical distances
     * In many cases, the treatment of the x axis is different to the y-axis. The x axis typically
     * has a fixed pan.
     */

    rectangle<double> Application::getScreenBounds(void) const
    {
        int w{};
        int h{};

        SDL_GetWindowSize(window(), &w, &h);

        return rectangle<double>(static_cast<double>(w), static_cast<double>(h));
    }

    rectangle<double> Application::getRenderBounds(void) const
    {
        int w{};
        int h{};

        SDL_GetRenderOutputSize(renderer(), &w, &h);

        double dw = static_cast<double>(w);
        double dh = static_cast<double>(h);

        return rectangle<double>(
            camera_.x() - (dw / 2.0),
            camera_.y() - (dh / 2.0),
            dw,
            dh
        );
    }
    static SDL_FRect translateRenderRect(rectangle<double> const &world, rectangle<double> const &render) SDL_UNUSED;
    static SDL_FRect translateRenderRect(rectangle<double> const &world, rectangle<double> const &render) 
    {
        return SDL_FRect{
            static_cast<float>(world.x() - render.x()),
            static_cast<float>((render.y() + render.height()) - (world.y() + world.height())),
            static_cast<float>(world.width()),
            static_cast<float>(world.height())
        };
    }

    void Application::periodic(std::chrono::milliseconds deltat SDL_UNUSED)
    {
        double seconds SDL_UNUSED = static_cast<double>(deltat.count()) / 1000.0;

        engine_.execute<hawkstar::components::Player, hawkstar::components::RigidBody>([](ecs::Entity::id_type, hawkstar::components::Player *, hawkstar::components::RigidBody *) {

        });

        engine_.execute<hawkstar::components::Player>([](ecs::Entity::id_type, hawkstar::components::Player *) {

        });
    }

    /**
     * one problem to resolve - if we assume the world co-ordinate system is
     * double-precision then we need to deal with the 'snap' from the tile
     * system. 
     * 
     * e.g. say the camera is at (100.5, 100.5) we need the tile region 
     * surrounding that (-923.5, -667.5, 1024, 768), but ... that has to snap
     * to a whole-number position because tiles are tiles, so we get tiles at
     * (-924, -668, 1024, 768) which expands to (-928, -672, 1040, 784).
     * 
     * question: does the renderer deal with clipping? that will be handy if it
     * does.
     * 
     * The top-left tile (-928, -672) needs to be clipped to (-923.5, -667.5, 
     * 14.5, 15.5) - so delta rect is (-1.5, -0.5, -1.5, -0.5), or do we just
     * use a translation point (-1.5, -0.5) - in general we're setting a
     * clipping point at one of the four vertices
     * 
     * Update: so, we've got this a little wrong. The camera needs to be dead-
     * centre, but we're currently translating the player position based on
     * bottom-left corner, so the camera is offset by <pw/2, ph/2>. 
     * 
     * It makes sense that the camera is <0,0> on pseudo-screen co-ordinates at
     * all tims. It may make sense for the player position to be centre located.
     * 
     * In fact, all 'live' screen entities should be centre bounded. Ugh. 
     * 
     * 1/ Setting camera position. This needs to translate not the player position
     * but the player centre to the centre of the screen.
     * 
     * 2/ Establish a viewport. A rectangle based on world co-ordinates that maps
     * the screen location to the world. 
     * 
     */

    void Application::draw(void)
    {
        SDL_SetRenderDrawColor(renderer(), 0, 0, 0, 255);
        SDL_RenderClear(renderer());
        SDL_SetRenderScale(renderer(), 1.0f, 1.0f);

        SDL_RenderPresent(renderer());
    }

    void Application::onKeyDown(SDL_KeyboardEvent const &e SDL_UNUSED)
    {
    }

    void Application::onKeyUp(SDL_KeyboardEvent const &e SDL_UNUSED)
    {
    }

    bool Application::running(void) const noexcept
    {
        return true;
    }
}
