#pragma once

#include "mathz.h"
#include "scene.h"

struct Engine {
  Scene *currentScene;
  Scene *nextScene;
  int isLoading;
};
typedef struct Engine Engine;

Engine *engineInit(const char *projectTitle, vec2 screenSize);
void engineLoadScene(Engine *engine, Scene *scene);
void engineUpdate(Engine *engine);
void engineRender(Engine *engine);
void engineDestroy(Engine *engine);
