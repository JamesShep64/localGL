#pragma once

#include "Vec3.h"
#include <vector>
class Canvas{
  struct Pixel{int r,g,b;};
  public:
    Vec3 position;
    int canvasHeight;
    int canvasWidth;
    int resHight;
    int resWidth;
    std::vector<std::vector<Pixel>> screen;
  private:
    
};
