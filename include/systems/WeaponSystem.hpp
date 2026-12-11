#ifndef ZR_WEAPONSYSTEM_HPP
#define ZR_WEAPONSYSTEM_HPP
#include "../Common.hpp"
#include "../components/Actionable.hpp"
#include "../components/Events.hpp"
#include "../components/Movable.hpp"
#include "../components/Renderable.hpp"
#include "../components/Weaponized.hpp"
class WeaponSystem : public entityx::System<WeaponSystem>, public entityx::Receiver<WeaponSystem>
{
  public:
    void update(entityx::EntityManager &es, entityx::EventManager &events, entityx::TimeDelta dt);
    void configure(entityx::EventManager &event_manager);
    void receive(const CollisionEvent &event);

  private:
    void clearDestroyedProjectiles(entityx::EntityManager &es);
    std::vector<entityx::Entity::Id> mProjectedIds;
    std::vector<entityx::Entity::Id> mProjectedDestroy;
};
#endif
