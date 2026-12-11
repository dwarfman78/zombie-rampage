#ifndef ZR_USINGS_HPP
#define ZR_USINGS_HPP
#include "Common.hpp"
#include "components/Movable.hpp"
#include "components/Projectable.hpp"
#include "components/Renderable.hpp"
#include "components/Weaponized.hpp"
class Networkable;
class Actionable;
// Define types shortcuts
using WorldState = std::map<entityx::Entity::Id, std::tuple<Renderable, Movable, Actionable, Networkable>>;
using Vec2f = sf::Vector2f;
using Vec2i = sf::Vector2i;
using State = std::tuple<unsigned int, Renderable, Movable, Actionable, Networkable>;
using PType = Projectable::Type;
using WType = Weaponized::Type;
#endif
