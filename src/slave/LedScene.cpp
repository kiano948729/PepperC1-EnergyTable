#include "slave/LedScene.h"
#include "slave/SlaveConfig.h"

void LedScene::setup(SectionComets &leds)
{
    leds.begin();

    int section = leds.addSectionRange(0, SlaveConfig::LED_COUNT);

    for (int i = 0; i < 20; ++i)
    {
        CometOptions comet{};
        comet.color = {
            (uint8_t)random(10, 81),
            (uint8_t)random(10, 81),
            (uint8_t)random(10, 81)};
        comet.direction = random(0, 2) == 0 ? -1 : 1;
        comet.speed = random(1, 7) * 2.0f;
        comet.gap = random(0, 5);
        comet.position = random(0, SlaveConfig::LED_COUNT);
        comet.showHead = false;

        leds.addComet(section, comet);
    }

    // Voorbeeld met meerdere secties (uit de oorspronkelijke main.cpp):
    //
    // int section  = leds.addSectionRange(0, 10);
    // int section2 = leds.addSectionRange(21, 34);
    // int section3 = leds.addSectionRange(38, 50);
    //
    // CometOptions cometEnergy;
    // cometEnergy.color = {20, 20, 80};
    // cometEnergy.direction = -1;
    // cometEnergy.speed = 16.0f;
    // cometEnergy.tailLength = 3;
    // cometEnergy.gap = 0;
    //
    // CometOptions cometHeat;
    // cometHeat.color = {80, 10, 0};
    // cometHeat.direction = -1;
    // cometHeat.speed = 2.0f;
    // cometHeat.tailLength = 3;
    // cometHeat.gap = 3;
    //
    // leds.addComet(section, cometEnergy);
    // leds.addComet(section, cometHeat);
    // leds.addComet(section2, cometEnergy);
    // leds.addComet(section3, cometHeat);
}
