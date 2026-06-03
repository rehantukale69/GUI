
#include "Basic.h"


#include <fstream>
#include <iostream>
#include <math.h>
#include <stdio.h>
using namespace std;

float DegreeToRad(float theta) { return theta * (M_PI / 180.0f); }

vec2 RadtoVec2(float theta) {

  // Function to convert Angle into vector os Sin and Cos values

  return {sin(DegreeToRad(theta) + ((float)M_PI / 2)),
          cos(DegreeToRad(theta) + ((float)M_PI / 2))};
}
