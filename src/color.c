#include "color.h"

#include <stdio.h>

void print_rgb888(const Color *c) {
    u8 r = (u8) (255.999f * c->e1);
    u8 g = (u8) (255.999f * c->e2);
    u8 b = (u8) (255.999f * c->e3);
    printf("(%d, %d, %d)\n", r, g, b);
}
