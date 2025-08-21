#include "game_object.hpp"

//--------------------------- Game Object Class ------------------------------

GameObject::GameObject(int32_t owner_id, std::string type)
{
    this->owner_id = owner_id;

    //TODO
    this->id;
    this->hp;

    this->x;
    this->y;
}


GameObject::~GameObject()
{}