#ifndef MODELMANAGER_H
#define MODELMANAGER_H
#include <array>
#include <variant>

struct Coordinates
{
    int x;
    int y;

    Coordinates(int x, int y);
    Coordinates();

    bool operator==(Coordinates other);
};
struct Point
{
    Coordinates coord;
    std::vector<Point> connected = {};

    int consumption;
    int generation;

    Point(int x, int y, int consumption, int generation);
    Point(int x, int y);
    Point();
};
struct NfcPoint : Point
{
    Point *parent = nullptr;

    NfcPoint(Point *parent);
    NfcPoint();

    void onNfcEnter(int generation, int consumption);
    void onNfcExit();
};
struct Edge
{
    int startLed;
    int endLed;
    int holding;

    Edge(int startLed, int endLed, int holding);
    Edge();
};
struct ModelManager
{
    using Cell = std::variant<std::monostate, Point>;
    std::array<std::array<Cell, 10>, 10> grid;

    NfcPoint NfcOne;
    std::vector<Point> getInbetween(Point startPoint, Point endPoint);
    std::vector<Edge> getElectricalFlow(Point startPoint, Point endPoint);

    ModelManager();
};

#endif