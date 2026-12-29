#include "entities.h"
#include "test_helpers.h"

void test_enemy_attributes()
{
    const Kirby kirby;
    const auto& kirby_stats = kirby.get_attributes();
    check(kirby_stats.type == "Kirby", "Kirby has the right type");
    check(kirby_stats.health == 50.0f, "Kirby has 50 health");
    check(kirby_stats.defense == 5.0f, "Kirby has 5 defense");
    check(kirby_stats.speed == 1.0f, "Kirby has 1 speed");
    check(kirby_stats.attack == 2.0f, "Kirby has 2 attack");
    check(kirby_stats.attribute_multiplier == 4.0f, "Kirby has a multiplier of 4");
    check(kirby_stats.variants == std::vector<int>({0, 1, 2}), "Kirby has three variants");

    const MetaKnight meta_knight;
    const auto& meta_stats = meta_knight.get_attributes();
    check(meta_stats.type == "MetaKnight", "MetaKnight has the right type");
    check(meta_stats.health == 60.0f, "MetaKnight has 60 health");
    check(meta_stats.defense == 20.0f, "MetaKnight has 20 defense");
    check(meta_stats.speed == 2.0f, "MetaKnight has 2 speed");
    check(meta_stats.attack == 10.0f, "MetaKnight has 10 attack");
    check(meta_stats.attribute_multiplier == 2.5f, "MetaKnight has a multiplier of 2.5");
    check(meta_stats.variants == std::vector<int>({0, 1}), "MetaKnight has two variants");
}

int main()
{
    test_enemy_attributes();
    return failures == 0 ? 0 : 1;
}
