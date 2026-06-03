#pragma once
#include "Basic.h"
#include "Engine.h"
#include <cstdint>
#include <iostream>
#include <stdio.h>
#include <unordered_map>
using namespace std;

// top 0
// right 1
// bottom 2
// left 3
// centre 4

class System {
private:
  Engine *API = nullptr;
  vector<uint16_t> elements;

  vector<uint16_t> panelids[5];
  unordered_map<uint16_t, panel> layout[5];

  unordered_map<uint16_t, text> textdata;

  int count;

public:
  System(Engine *api);

  uint16_t addlayout(int section, vec4 color);

  void addtext(uint16_t layoutid, text data, int section);
  void deletetext(uint16_t layoutid, uint16_t textid, int section);
  void update();
  void render();
};