#pragma once

#include "utils.h"
#include <math.h>
typedef struct vec2 vec2;
typedef float mat2D[6];

struct vec2 {
  float x;
  float y;
};

vec2 vec2Zero(void) { return (vec2){0, 0}; }
vec2 vec2Right(void) { return (vec2){1, 0}; }
vec2 vec2Down(void) { return (vec2){0, 1}; }
vec2 vec2One(void) { return (vec2){1, 1}; }
vec2 vec2RandomUnitCircle(void) {
  float rndAng = getRandomFloat(0, 2 * 3.14156);
  return (vec2){cosf(rndAng), sinf(rndAng)};
}

vec2 vec2Add(vec2 a, vec2 b) { return (vec2){a.x + b.x, a.y + b.y}; }
vec2 vec2Subtract(vec2 a, vec2 b) { return (vec2){a.x - b.x, a.y - b.y}; }
float vec2Dot(vec2 a, vec2 b) { return a.x * b.x + a.y * b.y; }
float vec2Cross(vec2 a, vec2 b) { return a.x * b.y - a.y * b.x; }

vec2 vec2Scale(vec2 vec, float amnt) {
  return (vec2){vec.x * amnt, vec.y * amnt};
}
vec2 vec2Rotate(vec2 vec, float angle) {
  return (vec2){vec.x * cosf(angle) - vec.y * sinf(angle),
                vec.x * sinf(angle) + vec.y * cosf(angle)};
}

float vec2Length(vec2 vec) { return sqrtf(vec.x * vec.x + vec.y * vec.y); };
vec2 vec2Normalise(vec2 vec) {
  float len = vec2Length(vec);
  if (len == 0)
    return vec2Zero();
  return vec2Scale(vec, 1.0f / len);
}

void mat2DFromArr(float *arr, mat2D out) {
  out[0] = arr[0];
  out[1] = arr[1];
  out[2] = arr[2];
  out[3] = arr[3];
  out[4] = arr[4];
  out[5] = arr[5];
}

void mat2DIdentity(mat2D out) {
  out[0] = 1;
  out[1] = 0;
  out[2] = 0;
  out[3] = 1;
  out[4] = 0;
  out[5] = 0;
}

void mat2Dmul(mat2D a, mat2D b, mat2D out) {
  float res[6];
  res[0] = a[0] * b[0] + a[1] * b[3];
  res[1] = a[0] * b[1] + a[1] * b[4];
  res[2] = a[0] * b[2] + a[1] * b[5] + a[2];
  res[3] = a[3] * b[0] + a[4] * b[3];
  res[4] = a[3] * b[1] + a[4] * b[4];
  res[5] = a[3] * b[2] + a[4] * b[5] + a[5];
  mat2DFromArr(res, out);
}

void mat2DScale(mat2D mat, vec2 scale) {
  float arr[6] = {scale.x, 0, 0, scale.y, 0, 0};
  mat2D sclMat;
  mat2DFromArr(arr, sclMat);
  mat2Dmul(mat, sclMat, mat);
}
void mat2DTranslate(mat2D mat, vec2 translation) {
  float arr[6] = {0, 0, 0, 0, translation.x, translation.y};
  mat2D trMat;
  mat2DFromArr(arr, trMat);
  mat2Dmul(mat, trMat, mat);
};
void mat2DRotate(mat2D mat, float rotation) {
  float arr[6] = {cosf(rotation), 0, 0, sinf(rotation), 0, 0};
  mat2D rotMat;
  mat2DFromArr(arr, rotMat);
  mat2Dmul(mat, rotMat, mat);
}

vec2 mat2DTransform(mat2D mat, vec2 vec) {
  return (vec2){mat[0] * vec.x + mat[2] * vec.y + mat[4],
                mat[1] * vec.x + mat[3] * vec.y + mat[5]};
}
