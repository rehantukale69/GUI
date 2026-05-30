
#include "Object.h"
#include "Basic.h"
#include <iostream>
#include <stdio.h>
#include <vector>
using namespace std;

/*

Object::Object(int id, float x, float y, RenderLayer layer, float w, float h,
               int slot, float theta, float density = 1.0f,
               float friction = 0.0f, int bodytype = 1, vec2 PivotData = {0, 0},
               vec4 Color = {1.0f, 1.0f, 1.0f, 1.0f},
               b2WorldId *worldID = nullptr) {

  SimulationData.body.Rect.Coordinates.x = x;
  SimulationData.body.Rect.Coordinates.y = y;
  SimulationData.body.Rect.Coordinates.z = layer;

  SimulationData.body.Rect.Dimensions.x = w;
  SimulationData.body.Rect.Dimensions.y = h;

  RenderData.Rect.Coordinates.x = x;
  RenderData.Rect.Coordinates.y = y;
  RenderData.Rect.Coordinates.z = layer;

  RenderData.Rect.Dimensions.x = w;
  RenderData.Rect.Dimensions.y = h;

  RenderData.TextureSlot = slot;
  ID = id;

  RenderData.Theta = theta;
  RenderData.Orientation = RadtoVec2(theta);
  RenderData.Pivot = PivotData;

  SimulationData.body.Density = density;
  SimulationData.body.Friction = friction;

  SimulationData.body.BodyType = (float)bodytype;

  RenderData.color = Color;

  // Assigning of Essentail Data

  FixtureData DefaultFixture;

  switch ((int)SimulationData.body.BodyType) {
  case 0:
    // Static Non - Moving Body
    SimulationData.BodyDef.type = b2_staticBody;
    break;

  case 1:
    // Dynamic Body (Moving)
    SimulationData.BodyDef.type = b2_dynamicBody;

    DefaultFixture.ShapeDef.density = SimulationData.body.Density;
    DefaultFixture.ShapeDef.material.friction = SimulationData.body.Friction;

    break;

  case 2:

    SimulationData.BodyDef.type = b2_kinematicBody;
    break;
  }

  SimulationData.BodyDef.position =
      (b2Vec2){SimulationData.body.Rect.Coordinates.x,
               SimulationData.body.Rect.Coordinates.y};

  SimulationData.BodyDef.rotation =
      (b2Rot){RenderData.Orientation.x, RenderData.Orientation.y};

  SimulationData.BodyID = b2CreateBody((*worldID), &SimulationData.BodyDef);

  DefaultFixture.Location = {0, 0};
  DefaultFixture.Dimension = {10, 10};
  DefaultFixture.Orientation = RadtoVec2(0);
  DefaultFixture.Color = {1, 1, 1, 0.5};
  DefaultFixture.Theta = 0;
  DefaultFixture.Editable = 0;

  DefaultFixture.rect = b2MakeBox((SimulationData.body.Rect.Dimensions.x / 2),
                                  (SimulationData.body.Rect.Dimensions.y / 2));

  DefaultFixture.ShapeID = b2CreatePolygonShape(
      SimulationData.BodyID, &DefaultFixture.ShapeDef, &DefaultFixture.rect);
  SimulationData.Fixtures.push_back(DefaultFixture);
};

void Object::Update() {

  // Update the object's position, rotation, etc.

  RenderData.Vertexes[0].Coordinates.x =
      (RenderData.Rect.Coordinates.x + (RenderData.Pivot.x) +

       ((((RenderData.Rect.Dimensions.x / 2) - RenderData.Pivot.x) *
         (RenderData.Orientation.y)) -
        (((RenderData.Rect.Dimensions.y / 2) - RenderData.Pivot.y) *
         (RenderData.Orientation.x))));

  RenderData.Vertexes[0].Coordinates.y = (

      RenderData.Rect.Coordinates.y + (RenderData.Pivot.y) +
      ((((RenderData.Rect.Dimensions.x / 2) - RenderData.Pivot.x) *
        (RenderData.Orientation.x)) +
       (((RenderData.Rect.Dimensions.y / 2) - RenderData.Pivot.y) *
        (RenderData.Orientation.y))));
  RenderData.Vertexes[0].Coordinates.z = RenderData.Rect.Coordinates.z;
  RenderData.Vertexes[0].TextureCoordinates.x = 1.0f;
  RenderData.Vertexes[0].TextureCoordinates.y = 1.0f;
  RenderData.Vertexes[0].TextureSlot = RenderData.TextureSlot;
  RenderData.Vertexes[0].Color = RenderData.color;

  RenderData.Vertexes[1].Coordinates.x = (

      RenderData.Rect.Coordinates.x + (RenderData.Pivot.x) +
      ((((RenderData.Rect.Dimensions.x / 2) - RenderData.Pivot.x) *
        (RenderData.Orientation.y)) -
       ((-(RenderData.Rect.Dimensions.y / 2) - RenderData.Pivot.y) *
        (RenderData.Orientation.x))));
  RenderData.Vertexes[1].Coordinates.y = (

      RenderData.Rect.Coordinates.y + (RenderData.Pivot.y) +
      ((((RenderData.Rect.Dimensions.x / 2) - RenderData.Pivot.x) *
        (RenderData.Orientation.x)) +
       ((-(RenderData.Rect.Dimensions.y / 2) - RenderData.Pivot.y) *
        (RenderData.Orientation.y))));
  RenderData.Vertexes[1].Coordinates.z = RenderData.Rect.Coordinates.z;
  RenderData.Vertexes[1].TextureCoordinates.x = 1.0f;
  RenderData.Vertexes[1].TextureCoordinates.y = 0.0f;
  RenderData.Vertexes[1].TextureSlot = RenderData.TextureSlot;
  RenderData.Vertexes[1].Color = RenderData.color;

  RenderData.Vertexes[2].Coordinates.x = (

      RenderData.Rect.Coordinates.x + (RenderData.Pivot.x) +
      (((-(RenderData.Rect.Dimensions.x / 2) - RenderData.Pivot.x) *
        (RenderData.Orientation.y)) -
       ((-(RenderData.Rect.Dimensions.y / 2) - RenderData.Pivot.y) *
        (RenderData.Orientation.x))));
  RenderData.Vertexes[2].Coordinates.y = (

      RenderData.Rect.Coordinates.y + (RenderData.Pivot.y) +
      (((-(RenderData.Rect.Dimensions.x / 2) - RenderData.Pivot.x) *
        (RenderData.Orientation.x)) +
       ((-(RenderData.Rect.Dimensions.y / 2) - RenderData.Pivot.y) *
        (RenderData.Orientation.y))));
  RenderData.Vertexes[2].Coordinates.z = RenderData.Rect.Coordinates.z;
  RenderData.Vertexes[2].TextureCoordinates.x = 0.0f;
  RenderData.Vertexes[2].TextureCoordinates.y = 0.0f;
  RenderData.Vertexes[2].TextureSlot = RenderData.TextureSlot;
  RenderData.Vertexes[2].Color = RenderData.color;

  RenderData.Vertexes[3].Coordinates.x = (

      RenderData.Rect.Coordinates.x + (RenderData.Pivot.x) +
      (((-(RenderData.Rect.Dimensions.x / 2) - RenderData.Pivot.x) *
        (RenderData.Orientation.y)) -

       (((RenderData.Rect.Dimensions.y / 2) - RenderData.Pivot.y) *
        (RenderData.Orientation.x))));
  RenderData.Vertexes[3].Coordinates.y = (

      RenderData.Rect.Coordinates.y + (RenderData.Pivot.y) +
      (((-(RenderData.Rect.Dimensions.x / 2) - RenderData.Pivot.x) *
        (RenderData.Orientation.x)) +
       (((RenderData.Rect.Dimensions.y / 2) - RenderData.Pivot.y) *
        (RenderData.Orientation.y))));
  RenderData.Vertexes[3].Coordinates.z = RenderData.Rect.Coordinates.z;
  RenderData.Vertexes[3].TextureCoordinates.x = 0.0f;
  RenderData.Vertexes[3].TextureCoordinates.y = 1.0f;
  RenderData.Vertexes[3].TextureSlot = RenderData.TextureSlot;
  RenderData.Vertexes[3].Color = RenderData.color;

  if (UIData.Selected) {
    for (int i = 0; i < SimulationData.Fixtures.size(); i++) {
      SimulationData.Fixtures[i].Vertexes[0].Coordinates.x =
          (SimulationData.Fixtures[i].Location.x + (RenderData.Pivot.x) +
           RenderData.Rect.Coordinates.x +

           ((((SimulationData.Fixtures[i].Dimension.x / 2) -
              RenderData.Pivot.x) *
             (SimulationData.Fixtures[i].Orientation.y)) -
            (((SimulationData.Fixtures[i].Dimension.y / 2) -
              RenderData.Pivot.y) *
             (SimulationData.Fixtures[i].Orientation.x))));

      SimulationData.Fixtures[i].Vertexes[0].Coordinates.y = (

          SimulationData.Fixtures[i].Location.y + (RenderData.Pivot.y) +
          RenderData.Rect.Coordinates.y +
          ((((SimulationData.Fixtures[i].Dimension.x / 2) -
             RenderData.Pivot.x) *
            (SimulationData.Fixtures[i].Orientation.x)) +
           (((SimulationData.Fixtures[i].Dimension.y / 2) -
             RenderData.Pivot.y) *
            (SimulationData.Fixtures[i].Orientation.y))));
      SimulationData.Fixtures[i].Vertexes[0].Coordinates.z =
          RenderData.Rect.Coordinates.z + 2;
      SimulationData.Fixtures[i].Vertexes[0].TextureCoordinates.x = 1.0f;
      SimulationData.Fixtures[i].Vertexes[0].TextureCoordinates.y = 1.0f;
      SimulationData.Fixtures[i].Vertexes[0].TextureSlot = 3;
      SimulationData.Fixtures[i].Vertexes[0].Color =
          SimulationData.Fixtures[i].Color;

      SimulationData.Fixtures[i].Vertexes[1].Coordinates.x =
          (SimulationData.Fixtures[i].Location.x + (RenderData.Pivot.x) +
           RenderData.Rect.Coordinates.x +

           ((((SimulationData.Fixtures[i].Dimension.x / 2) -
              RenderData.Pivot.x) *
             (SimulationData.Fixtures[i].Orientation.y)) -
            ((-(SimulationData.Fixtures[i].Dimension.y / 2) -
              RenderData.Pivot.y) *
             (SimulationData.Fixtures[i].Orientation.x))));

      SimulationData.Fixtures[i].Vertexes[1].Coordinates.y = (

          SimulationData.Fixtures[i].Location.y + (RenderData.Pivot.y) +
          RenderData.Rect.Coordinates.y +
          ((((SimulationData.Fixtures[i].Dimension.x / 2) -
             RenderData.Pivot.x) *
            (SimulationData.Fixtures[i].Orientation.x)) +
           ((-(SimulationData.Fixtures[i].Dimension.y / 2) -
             RenderData.Pivot.y) *
            (SimulationData.Fixtures[i].Orientation.y))));
      SimulationData.Fixtures[i].Vertexes[1].Coordinates.z =
          RenderData.Rect.Coordinates.z  + 2;
      SimulationData.Fixtures[i].Vertexes[1].TextureCoordinates.x = 1.0f;
      SimulationData.Fixtures[i].Vertexes[1].TextureCoordinates.y = 1.0f;
      SimulationData.Fixtures[i].Vertexes[1].TextureSlot = 3;
      SimulationData.Fixtures[i].Vertexes[1].Color =
          SimulationData.Fixtures[i].Color;

      SimulationData.Fixtures[i].Vertexes[2].Coordinates.x =
          (SimulationData.Fixtures[i].Location.x + (RenderData.Pivot.x) +
           RenderData.Rect.Coordinates.x +

           (((-(SimulationData.Fixtures[i].Dimension.x / 2) -
              RenderData.Pivot.x) *
             (SimulationData.Fixtures[i].Orientation.y)) -
            ((-(SimulationData.Fixtures[i].Dimension.y / 2) -
              RenderData.Pivot.y) *
             (SimulationData.Fixtures[i].Orientation.x))));

      SimulationData.Fixtures[i].Vertexes[2].Coordinates.y = (

          SimulationData.Fixtures[i].Location.y + (RenderData.Pivot.y) +
          RenderData.Rect.Coordinates.y +
          (((-(SimulationData.Fixtures[i].Dimension.x / 2) -
             RenderData.Pivot.x) *
            (SimulationData.Fixtures[i].Orientation.x)) +
           ((-(SimulationData.Fixtures[i].Dimension.y / 2) -
             RenderData.Pivot.y) *
            (SimulationData.Fixtures[i].Orientation.y))));
      SimulationData.Fixtures[i].Vertexes[2].Coordinates.z =
          RenderData.Rect.Coordinates.z  + 2;
      SimulationData.Fixtures[i].Vertexes[2].TextureCoordinates.x = 1.0f;
      SimulationData.Fixtures[i].Vertexes[2].TextureCoordinates.y = 1.0f;
      SimulationData.Fixtures[i].Vertexes[2].TextureSlot = 3;
      SimulationData.Fixtures[i].Vertexes[2].Color =
          SimulationData.Fixtures[i].Color;

      SimulationData.Fixtures[i].Vertexes[3].Coordinates.x =
          (SimulationData.Fixtures[i].Location.x + (RenderData.Pivot.x) +
           RenderData.Rect.Coordinates.x +

           (((-(SimulationData.Fixtures[i].Dimension.x / 2) -
              RenderData.Pivot.x) *
             (SimulationData.Fixtures[i].Orientation.y)) -
            (((SimulationData.Fixtures[i].Dimension.y / 2) -
              RenderData.Pivot.y) *
             (SimulationData.Fixtures[i].Orientation.x))));

      SimulationData.Fixtures[i].Vertexes[3].Coordinates.y = (

          SimulationData.Fixtures[i].Location.y + (RenderData.Pivot.y) +
          RenderData.Rect.Coordinates.y +
          (((-(SimulationData.Fixtures[i].Dimension.x / 2) -
             RenderData.Pivot.x) *
            (SimulationData.Fixtures[i].Orientation.x)) +
           (((SimulationData.Fixtures[i].Dimension.y / 2) -
             RenderData.Pivot.y) *
            (SimulationData.Fixtures[i].Orientation.y))));
      SimulationData.Fixtures[i].Vertexes[3].Coordinates.z =
          RenderData.Rect.Coordinates.z  + 2;
      SimulationData.Fixtures[i].Vertexes[3].TextureCoordinates.x = 1.0f;
      SimulationData.Fixtures[i].Vertexes[3].TextureCoordinates.y = 1.0f;
      SimulationData.Fixtures[i].Vertexes[3].TextureSlot = 3;
      SimulationData.Fixtures[i].Vertexes[3].Color =
          SimulationData.Fixtures[i].Color;
    }
  }
}
  */