#pragma once

#include "ds.h"
#include "transform.h"
#include <stdint.h>

typedef struct Entity Entity;
typedef struct Component Component;

typedef struct Scene Scene; // fwd dec

#define ENTITY_FLAG_DIRTY_TF 0
#define ENTITY_FLAG_QUEUED_DEL 1

#define COMPONENT_FLAG_ENABLED 0
#define COMPONENT_FLAG_STARTED 1

struct Entity {
  uint32_t ID;
  char name[16];
  Trnsfrm transform;
  Entity *parent;
  List children;
  List components;
  Scene *scene;
  uint32_t flags; // dirty? childChanged? Which? CompCh? Wh?
};

typedef struct ComponentSignals {
  void (*onAttach)(Component *self);
  void (*onStart)(Component *self);
  void (*onUpdate)(Component *self, float dt);
  void (*onDestroy)(Component *self);
  void (*onDraw)(Component *self);
} ComponentSignals;

struct Component {
  const ComponentSignals *signals;
  Entity *owner;
  uint32_t type;
  uint32_t flags; // started enabled
};

Entity *entityCreate(const char *name);
void entityAddChild(Entity *entity, Entity *child);
void entityReparent(Entity *entity, Entity *newParent);
void entityQueueDestroy(Entity *entity);
void entityDestroy(Entity *entity);
int entityGetChildIndex(Entity *entity, Entity *child);
int entityFindChildByName(Entity *entity, const char *name, Entity **out);
int entityFindComponent(Entity *entity, uint32_t type, Component **out);
void entityAddComponent(Entity *entity, Component *comp);
void entityDestroyComponent(Entity *entity, uint32_t type);
void entitySanitise(Entity *entity);

void entityUpdate(Entity *entity, float dt);
void entityDraw(Entity *entity);

Component *componentCreate(const ComponentSignals *signals, uint32_t type);
void componentEnable(Component *comp);
void componentDisable(Component *comp);
