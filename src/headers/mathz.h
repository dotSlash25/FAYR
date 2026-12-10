#pragma once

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
vec2 vec2RandomUnitCircle(void);

vec2 vec2Add(vec2 a, vec2 b);
vec2 vec2Subtract(vec2 a, vec2 b);
vec2 vec2Dot(vec2 a, vec2 b);
float vec2Cross(vec2 a, vec2 b);

vec2 vec2Scale(vec2 vec, float amnt);
vec2 vec2Rotate(vec2 vec, float angle);

float vec2Length(vec2 vec);
vec2 vec2Normalise(vec2 vec);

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

void mat2DScale(mat2D *mat, vec2 scale);
void mat2DTranslate(mat2D *mat, vec2 translation);
void mat2DRotate(mat2D *mat, float rotation);
float *mat2DToArr(mat2D mat);

void mat2Dmul(mat2D a, mat2D b, mat2D out) {
  out[0] = a[0] * b[0] + a[1] * b[3];
  out[1] = a[0] * b[1] + a[1] * b[4];
  out[2] = a[0] * b[2] + a[1] * b[5] + a[2];
  out[3] = a[3] * b[0] + a[4] * b[3];
  out[4] = a[3] * b[1] + a[4] * b[4];
  out[5] = a[3] * b[2] + a[4] * b[5] + a[5];
}

vec2 mat2DTransform(mat2D mat, vec2 vec);
