#ifndef ZR_PROJECTABLE_HPP
#define ZR_PROJECTABLE_HPP
#include "../Common.hpp"
struct Projectable
{
    enum class Type
    {
        BULLET_9MM
    };
    Projectable(Type pType, const sf::Vector2f pFrom) : type(pType), from(pFrom)
    {
    }
    Type type;
    sf::Vector2f from;
};
#endif
