#include "../include/systems/WeaponSystem.hpp"
#include <SFML/System/Angle.hpp>
#include <SFML/System/Vector2.hpp>

void WeaponSystem::update(entityx::EntityManager &es, entityx::EventManager &events, entityx::TimeDelta dt)
{
    es.each<Weaponized, Actionable, Renderable>(
        [&](entityx::Entity entity, Weaponized &weaponized, Actionable &actionable, Renderable &renderable) {
            if (actionable.actions[Actionable::Action::SHOOT])
            {
                auto projectile = es.create();
                mProjectedIds.push_back(projectile.id());

                ::Vec2f barrelTrans = {14.f, 8.f};
                barrelTrans = barrelTrans.rotatedBy(sf::radians(renderable.mRotation));
                ::Vec2f initialPos = renderable.mPos + sf::Vector2f(16.f, 16.f) + barrelTrans;
                if (weaponized.currentWeapon == WType::GLOCK)
                {
                    projectile.assign<Projectable>(PType::BULLET_9MM, initialPos);
                }
                projectile.assign<Renderable>(initialPos);
                ::Vec2f pVelocity(cos(renderable.mRotation), sin(renderable.mRotation));

                pVelocity = pVelocity * 800.f;
                projectile.assign<Movable>(pVelocity);
            }
        });
    clearDestroyedProjectiles(es);
}
void WeaponSystem::clearDestroyedProjectiles(entityx::EntityManager &es)
{
    for (auto &eId : mProjectedDestroy)
    {
        es.destroy(eId);
    }
    mProjectedDestroy.clear();
}
void WeaponSystem::receive(const CollisionEvent &event)
{
    auto pIt = std::find(mProjectedIds.begin(), mProjectedIds.end(), event.mEntityId);
    if (pIt != mProjectedIds.end())
    {
        mProjectedIds.erase(pIt);
        mProjectedDestroy.push_back(event.mEntityId);
    }
}
void WeaponSystem::configure(entityx::EventManager &event_manager)
{
    event_manager.subscribe<CollisionEvent>(*this);
}
