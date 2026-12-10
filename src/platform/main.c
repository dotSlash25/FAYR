#include "../headers/engine.h"
#include "../headers/mathz.h"
#include "../headers/rhiBridge.h"

int main(void) {
  Engine *engine = engineInit("Bang", (vec2){300, 300});
  Scene *mainLevel = sceneCreate();
  Entity *player = entityCreate("Player");
  Entity *weaponParent = entityCreate("WeaponPar");
  Entity *spear = entityCreate("Spear");
  entityAddChild(player, weaponParent);
  entityAddChild(weaponParent, spear);
  sceneSpawnEntity(mainLevel, player, NULL);
  engineLoadScene(engine, mainLevel);

  while (!fayrWindowShouldClose()) {
    engineUpdate(engine);
  }

  engineDestroy(engine);
  return 0;
}
