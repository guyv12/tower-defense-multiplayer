#include "game_vector.hpp"

#include <algorithm>

GameVector::GameVector()
{
    pthread_mutex_init(&this->vec_lock, NULL);
}


GameVector::~GameVector()
{
    pthread_mutex_destroy(&this->vec_lock);

    for (auto enemy : enemies)
        delete enemy;

    enemies.clear();
}


void GameVector::push_back(GameObject *obj)
{
    pthread_mutex_lock(&this->vec_lock);

    enemies.push_back(obj);

    pthread_mutex_unlock(&this->vec_lock);
}


void GameVector::remove(GameObject *removed_obj)
{
    pthread_mutex_lock(&this->vec_lock);

    int target_id = removed_obj->get_id();

    auto it = std::find_if(
        enemies.begin(), enemies.end(), [target_id](GameObject *obj) 
        {
            return obj->get_id() == target_id;
        });

    if (it != enemies.end())
        enemies.erase(it);

    pthread_mutex_unlock(&this->vec_lock);
}


GameObject *GameVector::get(int32_t obj_id)
{
    pthread_mutex_lock(&this->vec_lock);

    auto it = std::find_if(
        enemies.begin(), enemies.end(), [obj_id](GameObject *obj) 
        {
            return obj->get_id() == obj_id;
        });

    GameObject* result = (it != enemies.end()) ? *it : nullptr;

    pthread_mutex_unlock(&this->vec_lock);

    return result;
}


void GameVector::update_game_state()
{
    // for (GameObject *enemy : enemies)
    // {
    //     enemy.update_position();
    // }
}
