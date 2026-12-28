#include "mathAlt/mathModelAlt.h"

pattern updateTable(times *time, seasons *season)
{
}
void onNfcEnter()
{
}
void changeTime(times *time)
{
    if (&time == times::night)
    {
        time = times::day;
    }
    else if (&time == seasons::day)
    {
        time = seasons::night;
    }
}
void changeSeason(seasons *season)
{
    if (&season == seasons::winter)
    {
        season = seasons::summer;
    }
    else if (&season == seasons::summer)
    {
        season = seasons::winter;
    }
}