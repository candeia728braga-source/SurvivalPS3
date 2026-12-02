#pragma once
#ifdef __PS3__
#include <stdint.h>
#include <rsx/rsx.h>
#include <video.h>

#define SURVIVAL_FB_WIDTH  640
#define SURVIVAL_FB_HEIGHT 480

struct SurvivalRSX {
    gcmContextData *context;
    uint32_t *buffers[2];
    uint32_t offsets[2];
    uint8_t *io;
    int front;
};

bool survivalRSXInit(SurvivalRSX &fb);
void survivalRSXPresent(SurvivalRSX &fb, const uint32_t *argb, int width, int height);
void survivalRSXShutdown(SurvivalRSX &fb);
#endif
