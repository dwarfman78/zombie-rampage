#ifndef ZR_RENDERABLE_HPP
#define ZR_RENDERABLE_HPP

#include "../Common.hpp"

struct Renderable
{
    Renderable()
    {
    }
    Renderable(sf::Vector2f pPos, float pRotation = 0.f) : mPos(pPos), mRotation(pRotation)
    {
    }
    bool operator!=(const Renderable &other) const
    {
        return (mPos != other.mPos && mRect != other.mRect) || mRotation != other.mRotation;
    }
    sf::Vector2f mPos;
    sf::FloatRect mRect;
    float mRotation;
};

#endif
