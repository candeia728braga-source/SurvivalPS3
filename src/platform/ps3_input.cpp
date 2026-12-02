#ifdef __PS3__
#include "ps3_input.h"
#include <cstring>

bool ps3InputInit() { return padInit(7) == 0; }

PS3Input ps3InputPoll() {
    PS3Input out = {0,0,false,false,false};
    padData data; std::memset(&data,0,sizeof(data));
    if (padGetData(0,&data) != 0 || data.len == 0) return out;
    // Analog sticks are reported as 0..255, neutral near 128.
    out.moveX = ((float)data.ANA_L_H - 128.0f) / 127.0f;
    out.moveY = (128.0f - (float)data.ANA_L_V) / 127.0f;
    if (out.moveX > -0.18f && out.moveX < 0.18f) out.moveX=0;
    if (out.moveY > -0.18f && out.moveY < 0.18f) out.moveY=0;
    out.attack = (data.BTN_CROSS != 0);
    out.interact = (data.BTN_CIRCLE != 0);
    out.pause = (data.BTN_START != 0);
    return out;
}
#endif
