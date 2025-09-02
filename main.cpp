#include <iostream>
#include <fstream>
#include <opencv2/opencv.hpp>
#include "geometry.h"
#include "mbb.h"

using namespace std;
using namespace cv;

int main() {
    vector<vector<Point2D>> shapes = {
        {{50,50},{150,80},{180,40},{120,150},{60,130}},
        {{200,200},{250,210},{280,250},{220,280}},
        {{50,250},{80,270},{100,260},{60,230}}
    };

    int width = 400, height = 400;
    Mat img(height, width, CV_8UC3, Scalar(255,255,255));

    ofstream out("mbb_results.txt");
    for(size_t s=0;s<shapes.size();s++){
        vector<Point2D> hull = convexHull(shapes[s]);
        double boxArea;
        vector<Point2D> mbb = minimumBoundingBox(hull, boxArea);
        double iou = computeIoU(hull, boxArea);

        out << "Shape " << s+1 << ":\n";
        out << "MBB corners:\n";
        for(auto p: mbb) out << "(" << p.x << "," << p.y << ")\n";
        out << "Box area: " << boxArea << "\n";
        out << "IoU: " << iou << "\n\n";

        for(size_t i=0;i<shapes[s].size();i++){
            line(img, Point(shapes[s][i].x, shapes[s][i].y),
                      Point(shapes[s][(i+1)%shapes[s].size()].x, shapes[s][(i+1)%shapes[s].size()].y),
                      Scalar(255,0,0), 2);
        }
        for(size_t i=0;i<mbb.size();i++){
            line(img, Point(mbb[i].x, mbb[i].y),
                      Point(mbb[(i+1)%mbb.size()].x, mbb[(i+1)%mbb.size()].y),
                      Scalar(0,0,255), 2);
        }
        putText(img, "Shape " + to_string(s+1) + " IoU: " + to_string(iou), Point(10,20+30*s), FONT_HERSHEY_SIMPLEX, 0.5, Scalar(0,0,0),1);
    }
    out.close();

    imshow("Shapes & MBBs", img);
    waitKey(0);
    return 0;
}
