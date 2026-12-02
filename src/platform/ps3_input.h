#pragma once
#ifdef __PS3__
#include <pad.h>

struct PS3Input {
    float moveX, moveY;
    bool attack, interact, pause;
};

bool ps3InputInit();
PS3Input ps3InputPoll();
#endif
