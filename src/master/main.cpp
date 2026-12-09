#include <Arduino.h>
#include "master/MasterApp.h"
#include "mathAlt/mathModelAlt.h"

const TIME_BUTTON = 1;
const SEASON_BUTTON = 2;
const MAX_DRAW = 1000;
int curDraw = 0;

MasterApp app;

seasons curSeason = seasons::summer;
times curTime = times::day;

void setup()
{
    app.begin();
    pinMode(TIME_BUTTON, INPUT_PULLUP);
    pinMode(SEASON_BUTTON, INPUT_PULLUP);
}

void loop()
{
    app.update();
    app.onEvent();

    if (digitalRead(TIME_BUTTON) == HIGH)
    {
        changeTime(&curTime);
    }
    if (digitalRead(SEASON_BUTTON) == HIGH)
    {
        changeSeason(&curSeason);
    }
}
