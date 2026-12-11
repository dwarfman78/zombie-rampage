#ifndef ZR_ACTIONABLE_HPP
#define ZR_ACTIONABLE_HPP
#include "../Common.hpp"
#include "../Usings.hpp"
struct Actionable
{
    enum class Action
    {
        RUNUP,
        RUNDOWN,
        RUNLEFT,
        RUNRIGHT,
        SHOOT
    };

    Actionable(const ::Vec2f pLookAt = {0.f, 0.f}) : lookAt(pLookAt)
    {
        actions[Actionable::Action::RUNLEFT] = false;

        actions[Actionable::Action::RUNRIGHT] = false;

        actions[Actionable::Action::RUNDOWN] = false;

        actions[Actionable::Action::RUNUP] = false;

        actions[Actionable::Action::SHOOT] = false;
    }
    bool isRunning()
    {

        return actions[Actionable::Action::RUNLEFT] || actions[Actionable::Action::RUNRIGHT] ||
               actions[Actionable::Action::RUNDOWN] || actions[Actionable::Action::RUNUP];
    }

    std::map<Action, bool> actions;
    ::Vec2f mouseMove{0.f, 0.f};
    ::Vec2f lookAt{0.f,0.f};
};
#endif
