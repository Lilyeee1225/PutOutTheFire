#include "Character.h"

void Character::changeHealth(int delta) {
    health += delta;
    if (health < 0) {
        health = 0;
    }
}
