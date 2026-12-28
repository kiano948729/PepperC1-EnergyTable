#ifndef MODELMANAGERALT_H
#define MODELMANAGERALT_H
#include <array>

enum mode
{
    none,
    meteor,
    error
};
struct pattern
{
    mode mode;
    std::array<int, 3> colour;

    int speed;
    int direction;
};
enum times
{
    day,
    night
};
enum seasons
{
    summer,
    winter
};
enum nfcTypes
{
    consumer,
    generator
}
struct nfcPoint
{
    nfcType type;

    int generation;
    int consumption;
};

void onNfcEnter();
void changeSeason(seasons *season);
void changeTime(times *time);

pattern updateTable(times *time, seasons *season);

#endif