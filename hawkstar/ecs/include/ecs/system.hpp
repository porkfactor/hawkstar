#ifndef ECS_SYSTEM_HPP_
#define ECS_SYSTEM_HPP_

#include <ecs/system_base.hpp>
#include <ecs/engine.hpp>
#include <ecs/archetype.hpp>

namespace ecs
{
    class Engine;

    template<typename... Cs>
    class System : public SystemBase
    {
    public:
        using fn = std::function<void(ecs::Entity const &, Cs &...)>;

        virtual void perform(ecs::Entity const &, Cs *...) = 0;

        void process(ecs::Engine const &engine BLESSED_UNUSED, ecs::Archetype const &archetype) override
        {
            for (auto const &id : archetype)
            {
                return execute<Cs...>(archetype, ecs::Entity(id));
            }
        }

        template<typename U, typename... Ts>
        inline void execute(ecs::Archetype const &archetype, ecs::Entity const &entity, Ts *...args)
        {
            /**
             * Archetype::get<C>(id) ->
             *     archetype is a wrapper, so there is no possible virtual access? Component<T> will
             *     give us a runtime-determined component ID, but we need to map that to a compile-
             *     time determined tuple index. How. 
             * 
             *     a runtime index makes no sense since the tuple is strongly typed. the alternative
             *     is to abandon strong typing when marshalling data and use a byte offset. seems risky
             *     and requires maintaining a component id -> index table. eh. worse things happen at
             *     sea.
             * 
             *     map<CompnoentId -> std::ptrdiff_t>
             * 
             *     this seems excessive, but it may be the only approach. hate it. fucking nonsense.
             *     we could, thankfully, limit the number of times we pull this. fuck it, we have no
             *     option. 
             * 
             *     Is there some way we can cache this information? probably. In the system or the 
             *     archetype? probably. 
             * 
             *     So, maybe the archetype provides interpretive and absolute indexing. 
             * 
             *     T *Archetype::get<T> -> map Component<T>::id() to an index or (npos)
             *     std::size_t Archetype::indexof<T>();
             *     void *Archetype::getField(std::size_t);
             * 
             *     T *Archetype::get<T>() -> 
             *         Archetype::getField(Archetype::indexof<T>(Component<T>::id))
             */

            return execute(entity, args..., archetype.getComponent<U>(entity.id()));
        }

        template<typename... Ts>
        inline void execute(ecs::Entity const &entity, Ts *...args)
        {
            return perform(entity, args...);
        }
    };
}

#endif
