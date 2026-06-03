#include "System.h"
#include "Basic.h"
#include "Engine.h"
#include <algorithm>
#include <iostream>
#include <stdio.h>
#include <unordered_map>
using namespace std;

System::System(Engine *api = nullptr) {
  API = api;
  count = 0;
}

uint16_t System::addlayout(int section, vec4 color) {
  uint16_t id = count++;

  panelids[section].push_back(id);

  panel data;

  data.color = color;

  layout[section][id] = data;
  elements.push_back(id);

  return id;
}

void System::addtext(uint16_t layoutid, text data, int section = -1) {

  if (section == -1) {

    for (int i = 0; i < 5; i++) {

      auto it = layout[i].find(layoutid);
      if (it != layout[i].end()) {
        section = i;
        break;
      }
    }
  }

  layout[section][layoutid].elements.push_back(data.id);
  textdata[data.id] = data;
  elements.push_back(data.id);
  count++;
};

void System::deletetext(uint16_t layoutid, uint16_t textid, int section = -1) {
  if (section == -1) {

    for (int i = 0; i < 5; i++) {

      auto it = layout[i].find(layoutid);
      if (it != layout[i].end()) {
        section = i;
        break;
      }
    }
  }

  auto it = layout[section][layoutid].elements;
  it.erase(remove(it.begin(), it.end(), textid), it.end());
  textdata.erase(textid);
  elements.erase(remove(elements.begin(), elements.end(), textid),
                 elements.end());
}

void System::update() {

};

void System::render() {

  for (int i = 0; i < panelids[0].size(); ++i) {

    vec2 dimension = (vec2){600, 30};
    vec2 location = (vec2){0.0f, SCR_HEIGHT / 2};
    layout[0][panelids[0][i]].location =
        API->ScreentoWorldPoint(location, -400);
    layout[0][panelids[0][i]].dimension =
        (vec2){API->ScreentoWorldPoint(dimension, -400).x,
               API->ScreentoWorldPoint(dimension, -400).y};

    cout << API->ScreentoWorldPoint(dimension, -400).x << " ->"
         << API->ScreentoWorldPoint(dimension, -400).y << endl;

    API->AddLayout(layout[0][panelids[0][i]].location,
                   layout[0][panelids[0][i]].dimension,
                   layout[0][panelids[0][i]].color, 50);
  }
};