#ifndef GAME_VECTOR_HPP
#define GAME_VECTOR_HPP

#include "game_object.hpp"

#include <vector>
#include <pthread.h>

//--------------------------- Game Vector Class ------------------------------

class GameVector
{
    private:

        pthread_mutex_t vec_lock;

        std::vector<GameObject *> enemies;

    public:

        GameVector();

        ~GameVector();

        void push_back(GameObject *obj);

        void remove(GameObject *obj);

        GameObject *get(int32_t obj_id);

        void update_game_state();
};

#endif
