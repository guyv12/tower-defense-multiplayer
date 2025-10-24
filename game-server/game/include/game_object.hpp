#ifndef GAME_OBJECT_HPP
#define GAME_OBJECT_HPP

#include <cstdint>
#include <string>
#include <vector>
#include <pthread.h>

//--------------------------- Game Object Class ------------------------------

class GameObject
{
    private:

        int32_t owner_id;

        int32_t id;
        
        int32_t hp;

        int32_t x;
        int32_t y;

    public:

        GameObject(int32_t owner_id, std::string type);

        ~GameObject();

        int32_t get_owner_id()  const { return owner_id; }
        int32_t get_id()        const { return id; }
        int32_t get_hp();
        int32_t get_x();
        int32_t get_y();
};

#endif
