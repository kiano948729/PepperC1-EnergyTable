#include <vector>
#include <queue>
#include <unordered_map>
#include <algorithm>
#include <cstdlib>
#include "math/modelManager.h"

/*
    Coordinates of a point:
    -init with coords
    -empty init creates (0,0)

    -== operator to save writing long if statement
    -!= operater has same function as == but inverse
*/
Coordinates::Coordinates(int x, int y) : x(x), y(y) {}
Coordinates::Coordinates() : x(0), y(0) {}
bool Coordinates::operator==(Coordinates other)
{
    if (this->x == other.x && this->y == other.y)
        return true;
    else
        return false;
}

// defenitions for the point structure defined in modelManager.h
Point::Point(int x, int y, int consumption, int generation) : coord(Coordinates(x, y)), consumption(consumption), generation(generation) {}
Point::Point(int x, int y) : coord(Coordinates(x, y)) {}
Point::Point() : coord(Coordinates()), consumption(0), generation(0) {}

// defenitions for the edge structure defined in modelManager.h
Edge::Edge(int startLed, int endLed, int holding) : startLed(startLed), endLed(endLed), holding(holding) {}
Edge::Edge() : startLed(0), endLed(0) {}

NfcPoint::NfcPoint(Point *parent) : parent(parent) {}
NfcPoint::NfcPoint() {}
void NfcPoint::onNfcEnter(int generation, int consumption)
{
    this->parent->generation = generation;
    this->parent->consumption = consumption;
}
void NfcPoint::onNfcExit()
{
    this->parent->consumption = 0;
    this->parent->generation = 0;
}

ModelManager::ModelManager()
{
    // define the points on the map
    Point start = Point(0, 0, -200, 1000);
    Point pOne = Point(0, 1, -200, 0);
    Point pTwo = Point(1, 1, -200, 0);
    Point pThree = Point(1, 2, 0, 0);
    Point pFour = Point(2, 1, -200, 1000);
    Point pFive = Point(2, 0, -200, 1000);

    // connect the points
    start.connected.push_back(pOne);
    pOne.connected.push_back(pTwo);
    pTwo.connected.push_back(pThree);
    pTwo.connected.push_back(pFour);
    pFour.connected.push_back(pFive);

    // adding points to the grid using a loop and list
    std::vector<Point> points = {
        start,
        pOne,
        pTwo,
        pThree,
        pFour,
        pFive};

    for (Point p : points)
    {
        this->grid[p.coord.y][p.coord.x] = p;
    }

    // define point that are nfcreaders, need to use the grid bc of lifetime
    NfcOne = NfcPoint(std::get<Point>(grid[1][2]));
}
std::vector<Point> ModelManager::getInbetween(Point startPoint, Point endPoint)
{
    // encode coordinate as a single key (use your real grid width)
    const int width = static_cast<int>(grid[0].size());
    auto key = [&](const Coordinates &c)
    { return c.y * width + c.x; };

    auto dist = [](const Coordinates &a, const Coordinates &b)
    {
        return std::abs(a.x - b.x) + std::abs(a.y - b.y); // Manhattan
    };

    struct Node
    {
        int f;
        int g;
        Coordinates c;
    };

    auto cmp = [](const Node &a, const Node &b)
    { return a.f > b.f; };

    std::priority_queue<Node, std::vector<Node>, decltype(cmp)> open(cmp);

    std::unordered_map<int, int> bestG; // key -> lowest cost found
    std::unordered_map<int, Coordinates> cameFrom;

    bestG[key(startPoint.coord)] = 0;
    open.push({dist(startPoint.coord, endPoint.coord), 0, startPoint.coord});

    while (!open.empty())
    {
        Node cur = open.top();
        open.pop();

        if (cur.c == endPoint.coord)
        {
            // rebuild path
            std::vector<Point> path;
            Coordinates c = endPoint.coord;
            while (true)
            {
                path.push_back(std::get<Point>(grid[c.y][c.x]));
                if (c == startPoint.coord)
                    break;
                c = cameFrom[key(c)];
            }
            std::reverse(path.begin(), path.end());
            return path;
        }

        if (cur.g > bestG[key(cur.c)])
            continue; // stale queue entry

        const Point &node = std::get<Point>(grid[cur.c.y][cur.c.x]);
        for (const Point &next : node.connected)
        {
            int g = cur.g + dist(cur.c, next.coord); // edge cost
            auto it = bestG.find(key(next.coord));
            if (it == bestG.end() || g < it->second)
            {
                bestG[key(next.coord)] = g;
                cameFrom[key(next.coord)] = cur.c;
                open.push({g + dist(next.coord, endPoint.coord), g, next.coord});
            }
        }
    }

    return {}; // no path exists
}
std::vector<Edge> ModelManager::getElectricalFlow(Point startPoint, Point endPoint)
{
    std::vector<Point> inbetween = getInbetween(startPoint, endPoint);
    std::vector<Edge> edges;
    Edge prevEdge;

    int deltaGen = 0;
    
    //todo rewrite for morris
    for (Point &p : inbetween)
    {
        deltaGen += p.generation + p.consumption;
        Edge newEdge = Edge(prevEdge.startLed, prevEdge.endLed, deltaGen);
        edges.push_back(newEdge);
        prevEdge = newEdge;
    }

    return edges;
}