#pragma once

#include "mathz.h"

typedef struct Trnsfrm Trnsfrm;

struct Trnsfrm {
  vec2 localPosition;
  vec2 localScale;
  float localRotation;
  mat2D local;  // a c x <- this shit mat conv
  mat2D global; // b d y
};

void transformInit(Trnsfrm *tf);
void transformSanitise(Trnsfrm *tf, Trnsfrm *parentTf);
vec2 transformGetLocalPosition(Trnsfrm tf);
vec2 transformGetLocalScale(Trnsfrm tf);
float transformGetLocalRotation(Trnsfrm tf);

void transformSetLocalPosition(Trnsfrm *tf, vec2 localPos);
void transformSetLocalScale(Trnsfrm *tf, vec2 localScale);
void transformSetLocalRotation(Trnsfrm *tf, float localRot);
