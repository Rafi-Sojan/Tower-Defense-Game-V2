#include "entities.h"

#include <iostream>

namespace {

int failures = 0;

void check(bool passed, const char* message)
{
    if (!passed) {
        std::cerr << "FAIL: " << message << '\n';
        ++failures;
    }
}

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
    check(archer.stats().cost == 100.0f, "archer tower costs 100");
    check(archer.stats().upgrades.size() == 5, "archer tower has five upgrades");

    const tower_with_stats<lightning_tower> lightning;
    check(lightning.stats().type == "lightning tower", "lightning tower has the right type");
    check(lightning.stats().projectile == 3.0f, "lightning tower fires three projectiles");
    check(lightning.stats().upgrades.size() == 3, "lightning tower has three upgrades");

    const tower_with_stats<fire_tower> fire;
    check(fire.stats().type == "fire tower", "fire tower has the right type");
    check(fire.stats().cost == 200.0f, "fire tower costs 200");
    check(fire.stats().delay == 3.0f, "fire tower delay is three seconds");
}

void test_enemy_construction()
{
    (void)Kirby{};
    (void)MetaKnight{};
}

void test_entity_defaults()
{
    const projectile_attributes projectile_stats;
    check(projectile_stats.pierce_count == 1, "projectile pierce count starts at one");
    check(!projectile_stats.homes_in, "projectile homing is off by default");

    const projectile shot;
    check(!shot.active, "projectile starts inactive");
    check(shot.id == 0, "projectile id starts at zero");

    const castle keep;
    check(keep.health == 100.0f, "castle health starts at 100");
    check(keep.lives_remaining == 20, "castle starts with 20 lives");

    const obstacle wall;
    check(wall.blocks_enemies, "obstacle blocks enemies by default");
    check(wall.blocks_projectiles, "obstacle blocks projectiles by default");
    check(!wall.destructible, "obstacle is indestructible by default");
}

} // namespace

int main()
{
    test_towers();
    test_enemy_construction();
    test_entity_defaults();

    if (failures > 0) {
        std::cerr << failures << " test(s) failed.\n";
        return 1;
    }

    std::cout << "All entity tests passed.\n";
    return 0;
}
