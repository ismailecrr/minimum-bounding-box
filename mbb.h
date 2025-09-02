#ifndef MBB_H
#define MBB_H

#include "geometry.h"
#include <vector>

std::vector<Point2D> minimumBoundingBox(const std::vector<Point2D> &hull, double &minArea);
double computeIoU(const std::vector<Point2D> &shape, double boxArea);

#endif
