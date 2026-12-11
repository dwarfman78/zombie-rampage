#ifndef ZR_WEAPONIZED_HPP
#define ZR_WEAPONIZED_HPP
struct Weaponized
{
    enum class Type
    {
        GLOCK
    };
    Weaponized(Type pCurrentWeapon) : currentWeapon(pCurrentWeapon)
    {
    }
    Type currentWeapon;
};
#endif
