#include "../headers/engine.h"
#include "../headers/mathz.h"
#include "../headers/rhiBridge.h"
#include <stdlib.h>

Engine *engineInit(const char *projectTitle, vec2 screenSize) {
  Engine *engine = malloc(sizeof(Engine));
  engine->currentScene = NULL;
  engine->nextScene = NULL;
  engine->isLoading = 0;
  fayrCreateWindow(projectTitle, screenSize.x, screenSize.y);
  fayrSetFPS(fayrGetMaxFPS());
  return engine;
}

void engineLoadScene(Engine *engine, Scene *scene) {
  if (engine->isLoading)
    return;
  engine->nextScene = scene;
  engine->isLoading = 1;
}

void engineUpdate(Engine *engine) {
  if (engine->isLoading) {
    if (engine->currentScene != NULL)
      sceneDestroy(engine->currentScene);
    engine->currentScene = engine->nextScene;
    return;
  }
  sceneUpdate(engine->currentScene, GetFrameTime());
}

void engineRender(Engine *engine) {
  if (engine->isLoading) {
    return;
  }
  fayrDrawMode();
  sceneDraw(engine->currentScene);
  fayrEndDrawMode();
}

void engineDestroy(Engine *engine) {
  if (engine->currentScene != NULL) {
    sceneDestroy(engine->currentScene);
    engine->currentScene = NULL;
  }
  free(engine);
  fayrCloseWindow();
}
