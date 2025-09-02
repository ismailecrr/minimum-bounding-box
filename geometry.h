#ifndef GEOMETRY_H
#define GEOMETRY_H

#include <vector>

struct Point2D {
    double x, y;
};

double cross(const Point2D &O, const Point2D &A, const Point2D &B);
std::vector<Point2D> convexHull(std::vector<Point2D> P);
Point2D rotatePoint(const Point2D &p, double angle);
double computeAABB(const std::vector<Point2D> &pts, Point2D &minP, Point2D &maxP);

#endif
