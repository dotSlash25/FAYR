#pragma once

#include "ds.h"
#include "entity.h"
#include <stdint.h>

typedef struct Scene Scene;

struct Scene {
  uint32_t ID;
  List entities;
  Entity *root;
  uint32_t flags;
};

Scene *sceneCreate(void);
void sceneDestroy(Scene *scene);
void sceneSpawnEntity(Scene *scene, Entity *entity, Entity *parent);
Entity *sceneFindEntity(Scene *scene, uint32_t ID);
Entity *sceneFindEntityByName(Scene *scene, const char *entityName);

void sceneUpdate(Scene *scene, float dt);
void sceneDraw(Scene *scene);
