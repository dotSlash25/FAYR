#include "../headers/scene.h"
#include "../headers/transform.h"
#include "../headers/utils.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Scene *sceneCreate(void) {
  Scene *scn = malloc(sizeof(Scene));
  scn->ID = assignID();
  int ok = listInit(&scn->entities, sizeof(Entity *));
  if (!ok) {
    printf("Failed to initialise scene\n");
    abort();
  }
  scn->root = entityCreate("root");
  scn->root->scene = scn;
  listPush(&scn->entities, &scn->root);
  return scn;
}

void sceneDestroy(Scene *scene) {
  entityDestroy(scene->root);
  listFree(&scene->entities);
  free(scene);
}

void sceneSpawnEntity(Scene *scene, Entity *entity, Entity *parent) {
  listPush(&scene->entities, &entity);
  if (parent != NULL) {
    entityAddChild(parent, entity);
  } else {
    entityAddChild(scene->root, entity);
  }
}

void entityQueueDestroy(Entity *entity) {
  if (getFlag(entity->flags, ENTITY_FLAG_QUEUED_DEL))
    return;
  setFlag(&entity->flags, ENTITY_FLAG_QUEUED_DEL);
  for (int i = 0; i < (int)entity->components.size; i++) {
    Component *comp = *(Component **)listGet(&entity->components, i);
    if (!getFlag(comp->flags, COMPONENT_FLAG_ENABLED))
      continue;
    comp->signals->onDestroy(comp);
  }
  int index = entityGetChildIndex(entity->parent, entity);
  listRemoveAt(&entity->parent->children, index);
  for (size_t i = 0; i < entity->children.size; i++) {
    entityQueueDestroy(*(Entity **)listGet(&entity->children, i));
  }
}

Entity *sceneFindEntity(Scene *scene, uint32_t ID) {
  for (int i = 0; i < (int)scene->entities.size; i++) {
    Entity *e = *(Entity **)listGet(&scene->entities, i);
    if (e->ID == ID) {
      return e;
    }
  }
  return NULL;
}

Entity *sceneFindEntityByName(Scene *scene, const char *entityName) {
  for (int i = 0; i < (int)scene->entities.size; i++) {
    Entity *e = *(Entity **)listGet(&scene->entities, i);
    if (strcmp(e->name, entityName) == 0) {
      return e;
    }
  }
  return NULL;
}

void sceneUpdate(Scene *scene, float dt) {
  for (size_t i = 0; i < scene->entities.size; i++) {
    Entity *e = *(Entity **)listGet(&scene->entities, i);
    if (getFlag(e->flags, ENTITY_FLAG_QUEUED_DEL)) {
      listRemoveAtShuffled(&scene->entities, i--);
      entityDestroy(e);
    }
  }
  entityUpdate(scene->root, dt);
}

void sceneDraw(Scene *scene) { entityDraw(scene->root); }

Entity *entityCreate(const char *name) {
  Entity *e = malloc(sizeof(Entity));
  e->ID = assignID();
  if (name == NULL) {
    snprintf(e->name, 16, "Entity%d", e->ID);
  } else {
    snprintf(e->name, 16, "%s", name);
  }
  e->name[15] = 0;
  transformInit(&e->transform);
  e->parent = NULL;
  listInit(&e->children, sizeof(Entity *));
  listInit(&e->components, sizeof(Component *));
  e->scene = NULL;
  e->flags = 0;
  setFlag(&e->flags, ENTITY_FLAG_DIRTY_TF);
  return e;
}

void entityAddChild(Entity *entity, Entity *child) {
  if (child->parent != NULL) {
    entityReparent(child, entity);
    return;
  }
  child->parent = entity;
  child->scene = entity->scene;
  setFlag(&child->flags, ENTITY_FLAG_DIRTY_TF);
  listPush(&entity->children, &child);
}

void entityReparent(Entity *entity, Entity *newParent) {
  int index = entityGetChildIndex(entity->parent, entity);
  if (index < 0) {
    printf("Failed to reparent\n");
    return;
  }
  listRemoveAt(&entity->parent->children, index);
  entity->parent = NULL;
  entityAddChild(newParent, entity);
}

void entityDestroy(Entity *entity) {
  for (size_t i = 0; i < entity->children.size; i++)
    entityDestroy(*(Entity **)listGet(&entity->children, i));
  for (size_t i = 0; i < entity->components.size; i++) {
    free(*(Component **)listGet(&entity->components, i));
  }
  listFree(&entity->children);
  listFree(&entity->components);
  free(entity);
}

int entityGetChildIndex(Entity *entity, Entity *child) {
  for (size_t i = 0; i < entity->children.size; i++) {
    Entity *e = *(Entity **)listGet(&entity->children, i);
    if (e->ID == child->ID) {
      return i;
    }
  }
  return -1;
}

int entityFindChildByName(Entity *entity, const char *name, Entity **out) {
  for (size_t i = 0; i < entity->children.size; i++) {
    Entity *e = *(Entity **)listGet(&entity->children, i);
    if (strcmp(e->name, name) == 0) {
      *out = e;
      return i;
    }
  }
  *out = NULL;
  return -1;
}

int entityFindComponent(Entity *entity, uint32_t type, Component **out) {
  for (size_t i = 0; i < entity->components.size; i++) {
    Component *comp = *(Component **)listGet(&entity->components, i);
    if (comp->type == type) {
      *out = comp;
      return i;
    }
  }
  *out = NULL;
  return -1;
}

void entityAddComponent(Entity *entity, Component *comp) {
  listPush(&entity->components, &comp);
  comp->owner = entity;
  setFlag(&comp->flags, COMPONENT_FLAG_ENABLED);
  unsetFlag(&comp->flags, COMPONENT_FLAG_STARTED);
  comp->signals->onAttach(comp);
}

void entityDestroyComponent(Entity *entity, uint32_t type) {
  for (int i = 0; i < (int)entity->components.size; i++) {
    Component *comp = *(Component **)listGet(&entity->components, i);
    if (comp->type == type) {
      comp->signals->onDestroy(comp);
      listRemoveAt(&entity->components, i);
      free(comp);
      return;
    }
  }
}

void entityUpdate(Entity *entity, float dt) {
  if (getFlag(entity->flags, ENTITY_FLAG_QUEUED_DEL))
    return;
  if (getFlag(entity->flags, ENTITY_FLAG_DIRTY_TF)) {
    if (entity->parent != NULL) {
      transformSanitise(&entity->transform, &entity->parent->transform);
    }
  }
  for (int i = 0; i < (int)entity->components.size; i++) {
    Component *comp = *(Component **)listGet(&entity->components, i);
    if (!getFlag(comp->flags, COMPONENT_FLAG_ENABLED))
      continue;
    if (getFlag(comp->flags, COMPONENT_FLAG_STARTED)) {
      comp->signals->onUpdate(comp, dt);
    } else {
      comp->signals->onStart(comp);
      setFlag(&comp->flags, COMPONENT_FLAG_STARTED);
    }
  }
  for (int i = 0; i < (int)entity->children.size; i++) {
    Entity *e = *(Entity **)listGet(&entity->children, i);
    if (getFlag(entity->flags, ENTITY_FLAG_DIRTY_TF))
      setFlag(&e->flags, ENTITY_FLAG_DIRTY_TF);
    entityUpdate(e, dt);
  }
  if (getFlag(entity->flags, ENTITY_FLAG_DIRTY_TF))
    unsetFlag(&entity->flags, ENTITY_FLAG_DIRTY_TF);
}

void entityDraw(Entity *entity) {
  for (int i = 0; i < (int)entity->children.size; i++) {
    entityDraw(*(Entity **)listGet(&entity->children, i));
  }
  for (int i = 0; i < (int)entity->components.size; i++) {
    Component *comp = *(Component **)listGet(&entity->components, i);
    if (!getFlag(comp->flags, COMPONENT_FLAG_ENABLED))
      continue;
    comp->signals->onDraw(comp);
  }
}

Component *componentCreate(const ComponentSignals *signals, uint32_t type) {
  Component *comp = malloc(sizeof(Component));
  comp->signals = signals;
  comp->owner = NULL;
  comp->type = type;
  comp->flags = 0;
  return comp;
}

void componentEnable(Component *comp) {
  setFlag(&comp->flags, COMPONENT_FLAG_ENABLED);
}

void componentDisable(Component *comp) {
  unsetFlag(&comp->flags, COMPONENT_FLAG_ENABLED);
}
