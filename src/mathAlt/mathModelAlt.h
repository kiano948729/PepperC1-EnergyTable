#ifndef MODELMANAGERALT_H
#define MODELMANAGERALT_H
#include <array>

enum mode {
    none,
    meteor,
    error
};

struct pattern {
    mode mode;
    std::array<int, 3> colour;

    int speed;
    int direction;
};

enum times {
    day,
    night
};

enum seasons {
    summer,
    winter
};

void recalculateTotalDraw();
void onNfcEnter();

pattern updateTable(times time, seasons season);

#endif