#ifdef __PS3__
#include "rsx_framebuffer.h"
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/memory.h>

// Direct CPU-rendered ARGB transfer into two RSX display buffers.
// API integration is based on PSL1GHT's RSX display-buffer documentation.
bool survivalRSXInit(SurvivalRSX &fb) {
    memset(&fb, 0, sizeof(fb));
    fb.front = 0;
    fb.io = (uint8_t*)memalign(1024*1024, 1024*1024);
    if (!fb.io) return false;
    fb.context = rsxInit(0x100000, 1024*1024, fb.io);
    if (!fb.context) { free(fb.io); fb.io=0; return false; }

    videoResolution resolution;
    resolution.width = SURVIVAL_FB_WIDTH;
    resolution.height = SURVIVAL_FB_HEIGHT;
    videoConfigure(VIDEO_OUT, VIDEO_MODE_480, VIDEO_FORMAT_ARGB, VIDEO_FORMAT_32BIT, 0);
    gcmSetFlipMode(GCM_FLIP_VSYNC);

    for (int i=0;i<2;i++) {
        fb.buffers[i]=(uint32_t*)rsxMemalign(64,SURVIVAL_FB_WIDTH*SURVIVAL_FB_HEIGHT*4);
        if (!fb.buffers[i] || rsxAddressToOffset(fb.buffers[i],&fb.offsets[i])) return false;
        memset(fb.buffers[i],0,SURVIVAL_FB_WIDTH*SURVIVAL_FB_HEIGHT*4);
        gcmSetDisplayBuffer(i,fb.offsets[i],SURVIVAL_FB_WIDTH*4,SURVIVAL_FB_WIDTH,SURVIVAL_FB_HEIGHT);
    }
    gcmResetFlipStatus();
    return true;
}

void survivalRSXPresent(SurvivalRSX &fb,const uint32_t *argb,int width,int height) {
    if (!fb.context || !argb || width<=0 || height<=0) return;
    int next=1-fb.front;
    uint32_t *dst=fb.buffers[next];
    for(int y=0;y<SURVIVAL_FB_HEIGHT;y++) {
        int sy=y*height/SURVIVAL_FB_HEIGHT;
        for(int x=0;x<SURVIVAL_FB_WIDTH;x++) {
            int sx=x*width/SURVIVAL_FB_WIDTH;
            dst[y*SURVIVAL_FB_WIDTH+x]=argb[sy*width+sx];
        }
    }
    gcmSetFlip(fb.context,next);
    rsxFlushBuffer(fb.context);
    gcmSetWaitFlip();
    fb.front=next;
}

void survivalRSXShutdown(SurvivalRSX &fb) {
    if (fb.context) rsxFinish(fb.context,0);
    for(int i=0;i<2;i++) if(fb.buffers[i]) rsxFree(fb.buffers[i]);
    if(fb.io) free(fb.io);
    memset(&fb,0,sizeof(fb));
}
#endif
