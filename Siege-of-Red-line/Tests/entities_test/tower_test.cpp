#include "entities.h"
#include "test_helpers.h"

template <typename TowerType>
struct tower_with_stats : TowerType {
    const tower::tower_attributes& stats() const
    {
        return this->attributes;
    }
};

void test_towers()
{
    const tower_with_stats<archer_tower> archer;
    check(archer.stats().type == "archer tower", "archer tower has the right type");
    check(archer.stats().element == "normal", "archer tower has the normal element");
    check(archer.stats().cost == 100.0f, "archer tower costs 100");
    check(archer.stats().damage == 20.0f, "archer tower deals 20 damage");
    check(archer.stats().upgrades.size() == 5, "archer tower has five upgrades");

    const tower_with_stats<lightning_tower> lightning;
    check(lightning.stats().type == "lightning tower", "lightning tower has the right type");
    check(lightning.stats().element == "electric", "lightning tower has the electric element");
    check(lightning.stats().damage == 40.0f, "lightning tower deals 40 damage");
    check(lightning.stats().projectile == 3.0f, "lightning tower fires three projectiles");
    check(lightning.stats().upgrades.size() == 3, "lightning tower has three upgrades");

    const tower_with_stats<fire_tower> fire;
    check(fire.stats().type == "fire tower", "fire tower has the right type");
    check(fire.stats().element == "fire", "fire tower has the fire element");
    check(fire.stats().cost == 200.0f, "fire tower costs 200");
    check(fire.stats().delay == 3.0f, "fire tower delay is three seconds");
    check(fire.stats().upgrades.size() == 3, "fire tower has three upgrades");
}

int main()
{
    test_towers();
    return failures == 0 ? 0 : 1;
}
