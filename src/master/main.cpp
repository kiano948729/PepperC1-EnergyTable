#include <Arduino.h>
#include "master/MasterApp.h"

MasterApp app;

void setup()
{
    app.begin();
}

void loop()
{
    app.update();
}
