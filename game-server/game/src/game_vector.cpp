#include "game_vector.hpp"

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
    enemies.push_back(obj);
}


void GameVector::remove(GameObject *obj)
{
    //TODO
}