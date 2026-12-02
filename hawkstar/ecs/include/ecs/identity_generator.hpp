#ifndef ECS_IDENTITY_GENERATOR_HPP_
#define ECS_IDENTITY_GENERATOR_HPP_

#include <cstdint>
#include <atomic>

namespace ecs
{
    template<typename _Derived, typename _Type = uint32_t>
    class IdentityGenerator
    {
    public:
        using identifier_type = _Type;

        IdentityGenerator(IdentityGenerator &) = delete;
        IdentityGenerator &operator=(IdentityGenerator &) = delete;
        IdentityGenerator(IdentityGenerator &&) = delete;
        IdentityGenerator &operator=(IdentityGenerator &&) = delete;

        static identifier_type constexpr nil = static_cast<identifier_type>(-1);

        static identifier_type generate(void)
        {
            return instance().generate_();
        }

    private:
        static IdentityGenerator &instance(void)
        {
            static IdentityGenerator instance_;
            return instance_;
        }

        identifier_type generate_(void)
        {
            return generator_++;
        }

        IdentityGenerator(void) :
            generator_{}
        {}

        std::atomic<identifier_type> generator_;
    };
}

#endif
