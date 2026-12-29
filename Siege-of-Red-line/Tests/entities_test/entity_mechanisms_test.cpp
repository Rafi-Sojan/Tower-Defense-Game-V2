#include "entities.h"
#include "test_helpers.h"

void test_entity_mechanisms()
{
    const entity_position position;
    check(position.x == 0.0f && position.y == 0.0f, "position starts at the origin");

    const tower_upgrade upgrade;
    check(upgrade.damage_multiplier == 1.0f, "upgrade starts with no damage change");
    check(upgrade.range_multiplier == 1.0f, "upgrade starts with no range change");
    check(upgrade.cooldown_multiplier == 1.0f, "upgrade starts with no cooldown change");

    const projectile_attributes projectile_stats;
    check(projectile_stats.damage == 0.0f, "projectile damage starts at zero");
    check(projectile_stats.pierce_count == 1, "projectile pierce count starts at one");
    check(!projectile_stats.homes_in, "projectile homing is off by default");

    const projectile shot;
    check(!shot.active, "projectile starts inactive");
    check(shot.id == 0, "projectile id starts at zero");
    check(shot.remaining_lifetime == 0.0f, "projectile lifetime starts at zero");

    const castle keep;
    check(keep.health == 100.0f, "castle health starts at 100");
    check(keep.max_health == 100.0f, "castle maximum health starts at 100");
    check(keep.lives_remaining == 20, "castle starts with 20 lives");

    const obstacle wall;
    check(wall.blocks_enemies, "obstacle blocks enemies by default");
    check(wall.blocks_projectiles, "obstacle blocks projectiles by default");
    check(!wall.destructible, "obstacle is indestructible by default");
    check(wall.position.x == 0.0f && wall.position.y == 0.0f, "obstacle starts at the origin");
}

int main()
{
    test_entity_mechanisms();
    return failures == 0 ? 0 : 1;
}
