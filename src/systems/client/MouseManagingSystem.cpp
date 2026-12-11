#include "../../../include/systems/client/MouseManagingSystem.hpp"

void MouseManagingSystem::configure(entityx::EventManager &event_manager)
{
    // event_manager.subscribe<sf::Event>(*this);
}
void MouseManagingSystem::update(entityx::EntityManager &es, entityx::EventManager &events, entityx::TimeDelta dt)
{

    MouseEvent me;
    me.mPos = sf::Mouse::getPosition(mWindow);

    if (mWindow.hasFocus() && mWindow.getViewport(mWindow.getView()).contains(me.mPos))
    {

        events.emit(me);
        es.each<Playable, Actionable>([&](entityx::Entity entity, Playable &playable, Actionable &actionable) {
            auto vFloatMpos = Tools::convertToVFloat(me.mPos);
            actionable.mouseMove = vFloatMpos - actionable.lookAt;
            if (actionable.mouseMove.lengthSq() > 0)
                actionable.lookAt = vFloatMpos;
        });
    }
}
