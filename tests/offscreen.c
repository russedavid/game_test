// Test-only raylib platform for machines without a WindowServer connection.
#define GL_SILENCE_DEPRECATION
#include <OpenGL/OpenGL.h>
#include <dlfcn.h>
#include <unistd.h>
#include "rcore.c"
static CGLContextObj ctx;
// An offline core profile has no drawable at framebuffer zero. Supply a
// real colour attachment for the final composite and HUD, as a window would.
static GLuint surface, color;
static PFNGLBINDFRAMEBUFFERPROC bindFramebuffer;
static void bindSurface(GLenum target,GLuint id){
    bindFramebuffer(target,id?id:surface);
}
static void *findGL(const char *name){return dlsym(RTLD_DEFAULT,name);}
int InitPlatform(void) {
    setbuf(stdout,NULL);
    CGLPixelFormatAttribute attr[] = { kCGLPFAOpenGLProfile, (CGLPixelFormatAttribute)kCGLOGLPVersion_3_2_Core, kCGLPFAAllowOfflineRenderers, 0 };
    CGLPixelFormatObj format;
    GLint count;
    if (CGLChoosePixelFormat(attr,&format,&count) || !count || CGLCreateContext(format,NULL,&ctx) || CGLSetCurrentContext(ctx)) {
        fprintf(stderr,"No offscreen OpenGL context available.\n");
        exit(1);
    }
    CGLReleasePixelFormat(format);
    rlLoadExtensions((void *)findGL);
    glGenFramebuffers(1,&surface);
    glBindFramebuffer(GL_FRAMEBUFFER,surface);
    glGenRenderbuffers(1,&color);
    glBindRenderbuffer(GL_RENDERBUFFER,color);
    glRenderbufferStorage(GL_RENDERBUFFER,GL_RGBA8,CORE.Window.screen.width,CORE.Window.screen.height);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_RENDERBUFFER,color);
    if(glCheckFramebufferStatus(GL_FRAMEBUFFER)!=GL_FRAMEBUFFER_COMPLETE){
        fprintf(stderr,"Incomplete offscreen display.\n");
        exit(1);
    }
    glBindRenderbuffer(GL_RENDERBUFFER,0);
    bindFramebuffer=glad_glBindFramebuffer;
    glad_glBindFramebuffer=bindSurface;
    CORE.Window.currentFbo=CORE.Window.render=CORE.Window.display=CORE.Window.screen;
    CORE.Window.ready=true;
    InitTimer();
    return 0;
}
void ClosePlatform(void){
    glad_glBindFramebuffer=bindFramebuffer;
    glDeleteRenderbuffers(1,&color);
    glDeleteFramebuffers(1,&surface);
    CGLSetCurrentContext(NULL);CGLReleaseContext(ctx);
}
double GetTime(void){return clock_gettime_nsec_np(CLOCK_MONOTONIC)/1e9;}
Vector2 GetWindowScaleDPI(void){return (Vector2){1,1};}
void SwapScreenBuffer(void){ fprintf(stderr,"Frame complete.\n"); }
void PollInputEvents(void){}
void ToggleBorderlessWindowed(void){}
void SetWindowSize(int w,int h){(void)w;(void)h;}
void SetWindowPosition(int x,int y){(void)x;(void)y;}
void MaximizeWindow(void){}
void MinimizeWindow(void){}
void SetWindowMinSize(int w,int h){(void)w;(void)h;}
int GetCurrentMonitor(void){return 0;}
int GetMonitorWidth(int n){return 1440;}
int GetMonitorHeight(int n){return 810;}
bool WindowShouldClose(void){return true;}

// Feed the same key edges that the desktop event pump would supply.
void testKey(int key, bool down) {
    CORE.Input.Keyboard.currentKeyState[key]=down;
}
void testClick(float x,float y,bool down){
    CORE.Input.Mouse.currentPosition=(Vector2){x,y};
    CORE.Input.Mouse.currentButtonState[MOUSE_BUTTON_LEFT]=down;
}
void testText(const char *text){
    while(*text && CORE.Input.Keyboard.charPressedQueueCount<MAX_CHAR_PRESSED_QUEUE)
        CORE.Input.Keyboard.charPressedQueue[CORE.Input.Keyboard.charPressedQueueCount++]=*text++;
}
void testWheel(float wheel){CORE.Input.Mouse.currentWheelMove.y=wheel;}
void SetClipboardText(const char *text){(void)text;}

// The gamepad shim belongs to the test platform only. Keep levels separate
// from press edges so that holding guard cannot turn into a second tap.
void testPad(bool plugged,int first,int second,float x,float y){
    CORE.Input.Gamepad.ready[0]=plugged;
    memcpy(CORE.Input.Gamepad.previousButtonState[0],CORE.Input.Gamepad.currentButtonState[0],
           sizeof(CORE.Input.Gamepad.currentButtonState[0]));
    for(int i=0;i<MAX_GAMEPAD_BUTTONS;i++)
        CORE.Input.Gamepad.currentButtonState[0][i]=plugged&&(i==first||i==second);
    CORE.Input.Gamepad.axisState[0][GAMEPAD_AXIS_LEFT_X]=x;
    CORE.Input.Gamepad.axisState[0][GAMEPAD_AXIS_LEFT_Y]=y;
}
