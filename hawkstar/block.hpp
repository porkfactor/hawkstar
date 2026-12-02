#ifndef HAWKSTAR_BLOCK_HPP_
#define HAWKSTAR_BLOCK_HPP_

namespace hawkstar
{
    struct Entity;

    class Block
    {
    public:
        Block();
        virtual ~Block() {}

        void stepOn(Entity *);
        void stepOff(Entity *);

    protected:
        virtual void onStepOn(Entity *) {}
        virtual void onStepOff(Entity *) {}

    private:
    };
}

#endif
