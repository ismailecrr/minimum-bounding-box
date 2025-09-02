#include "geometry.h"
#include <algorithm>
#include <cmath>
using namespace std;

double cross(const Point2D &O, const Point2D &A, const Point2D &B) {
    return (A.x - O.x)*(B.y - O.y) - (A.y - O.y)*(B.x - O.x);
}

vector<Point2D> convexHull(vector<Point2D> P) {
    int n = P.size(), k = 0;
    if (n <= 3) return P;
    sort(P.begin(), P.end(), [](const Point2D &a, const Point2D &b){
        return a.x < b.x || (a.x == b.x && a.y < b.y);
    });
    vector<Point2D> H(2*n);
    for(int i=0;i<n;i++){
        while(k>=2 && cross(H[k-2], H[k-1], P[i]) <=0) k--;
        H[k++] = P[i];
    }
    for(int i=n-2,t=k+1;i>=0;i--){
        while(k>=t && cross(H[k-2], H[k-1], P[i]) <=0) k--;
        H[k++] = P[i];
    }
    H.resize(k-1);
    return H;
}

Point2D rotatePoint(const Point2D &p, double angle) {
    double rad = angle * M_PI / 180.0;
    double x = p.x * cos(rad) - p.y * sin(rad);
    double y = p.x * sin(rad) + p.y * cos(rad);
    return {x, y};
}

double computeAABB(const vector<Point2D> &pts, Point2D &minP, Point2D &maxP) {
    double minX=1e9, minY=1e9, maxX=-1e9, maxY=-1e9;
    for(auto p: pts){
        if(p.x < minX) minX = p.x;
        if(p.y < minY) minY = p.y;
        if(p.x > maxX) maxX = p.x;
        if(p.y > maxY) maxY = p.y;
    }
    minP = {minX, minY};
    maxP = {maxX, maxY};
    return (maxX - minX)*(maxY - minY);
}
