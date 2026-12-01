#include <iostream>
#include <cmath>
#include <vector>
#include <stdexcept>
#include <fstream>
#include <iomanip>
#include <functional>
struct Points_xy
{
    double x, y;
    Points_xy(double _x,double _y){}};

 class lineal_regression
 {
 private:

    std::vector<Points_xy>XYvalues;
 public:
    
    lineal_regression(/* args */);
    ~lineal_regression();
 };
 
 lineal_regression::lineal_regression(/* args */)
 {
 }
 
 lineal_regression::~lineal_regression()
 {
 }
 