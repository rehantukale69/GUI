#pragma once
#include "Basic.h"
#include <iostream>
#include <stdio.h>
#include <vector>
using namespace std;

enum RenderLayer { BACKGROUND = -700, WORLD = -400, FOREGROUND = -200 };

/*class Object {

private:
  int ID; // General ID for Tracking in the Entity List

public:
  Object(int id, float x, float y, RenderLayer layer, float w, float h,
         int slot, float theta, float density, float friction, int bodytype,
         vec2 PivotData, vec4 Color, b2WorldId *worldID);

  struct renderdata {
    Vertex Vertexes[4]; // All four vertex Data
    rect Rect;
    vec2 Orientation;  // Angle Made up with the Horizontal (Radians)
    vec2 Pivot;        // Pivot point for Rotation
    vec4 color;        // Color filter to be Applied to the Object
    float TextureSlot; // Texture Slot of Object
    float Theta;
  };

  struct simulationdata {
    Body body; // Data Type for Storing Physical Properties

    b2BodyDef BodyDef = b2DefaultBodyDef();
    b2BodyId BodyID;

    vector<FixtureData> Fixtures;
  };

  struct uidata {
    bool Editable = 0;
    bool Selected = 0;
    bool CreateFixture = 0;
    bool ShowFixtures = 1;
  };

  renderdata RenderData;
  simulationdata SimulationData;
  uidata UIData;

  void Update(); // Function to Update Coordinates and Dimensions
  int GetID() const { return ID; } // Function to Know ID in the Entity List
  b2BodyId GetBodyID() { return SimulationData.BodyID; }
};
*/