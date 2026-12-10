#include "../headers/transform.h"
#include <stdio.h>
#include <stdlib.h>

void transformInit(Trnsfrm *t) {
  if (t == NULL) {
    printf("Transform allocation failure\n");
    abort();
  }
  t->localPosition = vec2Zero();
  t->localScale = vec2One();
  t->localRotation = 0;
  mat2DIdentity(t->local);
  mat2DIdentity(t->global);
}

void transformSanitise(Trnsfrm *tf, Trnsfrm *parentTf) {
  mat2Dmul(tf->local, parentTf->global, tf->global);
}
