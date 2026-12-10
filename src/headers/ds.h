#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct List {
  void *data;
  size_t size;
  size_t maxSize;
  size_t elemSize;
} List;

void listFree(List *list) {
  free(list->data);
  list->data = NULL;
  list->size = 0;
  list->maxSize = 0;
  list->elemSize = 0;
}

int listInit(List *list, size_t elementSize) {
  if (elementSize <= 0)
    return 0;
  if (list->data != NULL)
    listFree(list);
  list->data = NULL;
  list->elemSize = elementSize;
  list->size = 0;
  list->maxSize = 0;
  return 1;
}

// self insertion will nuke it
int listPush(List *list, const void *element) {
  if (list == NULL || list->elemSize == 0 || element == NULL)
    return 0;
  if (list->size + 1 > list->maxSize) {
    if (list->maxSize > SIZE_MAX / 2)
      return 0;
    size_t newSize = list->maxSize == 0 ? 2 : 2 * list->maxSize;
    if (newSize > SIZE_MAX / list->elemSize)
      return 0;
    void *tmp = realloc(list->data, newSize * list->elemSize);
    if (tmp == NULL)
      return 0;
    list->data = tmp;
    list->maxSize = newSize;
  }
  memcpy((unsigned char *)list->data + list->size * list->elemSize, element,
         list->elemSize);
  list->size++;
  return 1;
}

// store data elsewhere after getting I dont guarantee ptr safety
void *listGet(List *list, size_t index) {
  if (list == NULL || list->elemSize == 0 || list->data == NULL ||
      index >= list->size)
    return NULL;
  return (unsigned char *)list->data + list->elemSize * index;
}

// store data elsewhere after getting I dont guarantee ptr safety
void *listPop(List *list) {
  if (list == NULL || list->elemSize == 0 || list->data == NULL ||
      list->size == 0)
    return NULL;
  void *val = listGet(list, list->size - 1);
  list->size--;
  return val;
}

int listReserve(List *list, size_t capacity) {
  if (list == NULL || list->elemSize == 0)
    return 0;
  if (capacity > SIZE_MAX / list->elemSize || capacity < list->maxSize)
    return 0;
  if (capacity == list->maxSize)
    return 1;
  void *tmp = realloc(list->data, capacity * list->elemSize);
  if (tmp == NULL)
    return 0;
  list->data = tmp;
  list->maxSize = capacity;
  return 1;
}

int listResize(List *list, size_t size) {
  if (list == NULL || list->elemSize == 0)
    return 0;
  if (size > list->maxSize) {
    int ok = listReserve(list, size);
    if (!ok)
      return 0;
    memset((unsigned char *)list->data + list->size * list->elemSize, 0,
           (size - list->size) * list->elemSize);
    list->size = size;
    return 1;
  }
  if (size > list->size) {
    memset((unsigned char *)list->data + list->size * list->elemSize, 0,
           (size - list->size) * list->elemSize);
    list->size = size;
    return 1;
  }
  if (size == list->size)
    return 1;
  list->size = size;
  return 1;
}

int listRemoveAt(List *list, size_t index) {
  if (list == NULL || list->elemSize == 0 || index >= list->size)
    return 0;
  memmove((unsigned char *)list->data + list->elemSize * index,
          (unsigned char *)list->data + list->elemSize * (index + 1),
          list->elemSize * (list->size - index - 1));
  list->size--;
  return 1;
}

// dont reference list element as out, or do your choice, but prefer not
int listPopAt(List *list, size_t index, void *out) {
  if (list == NULL || list->elemSize == 0 || index >= list->size)
    return 0;
  memcpy(out, (unsigned char *)list->data + index * list->elemSize,
         list->elemSize);
  listRemoveAt(list, index);
  return 1;
}

int listRemoveAtShuffled(List *list, size_t index) {
  if (list == NULL || list->elemSize == 0 || index >= list->size)
    return 0;
  void *dat = listGet(list, list->size - 1);
  memcpy((unsigned char *)list->data + index * list->elemSize, dat,
         list->elemSize);
  list->size--;
  return 1;
}
