#include "game_object.hpp"

//--------------------------- Game Object Class ------------------------------

GameObject::GameObject(int32_t owner_id, std::string type) : owner_id(owner_id)
{
    //TODO
    this->id;
    this->hp;

    this->x;
    this->y;
}


GameObject::~GameObject()
{}


int32_t GameObject::get_hp()    { return hp; }

int32_t GameObject::get_x()     { return x; }

int32_t GameObject::get_y()     { return y; }
