#include "mbb.h"
#include <cmath>
using namespace std;

vector<Point2D> minimumBoundingBox(const vector<Point2D> &hull, double &minArea) {
    int n = hull.size();
    minArea = 1e18;
    vector<Point2D> bestBox(4);
    for(int i=0;i<n;i++){
        Point2D p1 = hull[i];
        Point2D p2 = hull[(i+1)%n];
        double angle = atan2(p2.y - p1.y, p2.x - p1.x) * 180 / M_PI;
        vector<Point2D> rotated;
        for(auto p:hull) rotated.push_back(rotatePoint(p, -angle));
        Point2D minP, maxP;
        double area = computeAABB(rotated, minP, maxP);
        if(area < minArea){
            minArea = area;
            bestBox[0] = rotatePoint({minP.x, minP.y}, angle);
            bestBox[1] = rotatePoint({maxP.x, minP.y}, angle);
            bestBox[2] = rotatePoint({maxP.x, maxP.y}, angle);
            bestBox[3] = rotatePoint({minP.x, maxP.y}, angle);
        }
    }
    return bestBox;
}

double computeIoU(const vector<Point2D> &shape, double boxArea) {
    double area = 0;
    int n = shape.size();
    for(int i=0;i<n;i++){
        Point2D p1 = shape[i];
        Point2D p2 = shape[(i+1)%n];
        area += (p1.x*p2.y - p2.x*p1.y);
    }
    area = fabs(area)/2.0;
    return area / boxArea;
}
