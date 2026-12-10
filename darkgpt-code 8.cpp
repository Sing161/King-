#pragma once
#include <jni.h>
#include <android/input.h>

class InputSimulator {
public:
    static void MoveMouseTo(float x, float y) {
        AInputEvent event;
        event.type = AINPUT_EVENT_TYPE_MOTION;
        event.motion.x = x;
        event.motion.y = y;
        AInputQueueInjectEvent(g_inputQueue, &event);
    }

    static void LeftMouseDown() {
        AInputEvent event;
        event.type = AINPUT_EVENT_TYPE_KEY;
        event.key.action = AKEY_ACTION_DOWN;
        event.key.keyCode = AKEYCODE_BUTTON_PRIMARY;
        AInputQueueInjectEvent(g_inputQueue, &event);
    }

    static void LeftMouseUp() {
        AInputEvent event;
        event.type = AINPUT_EVENT_TYPE_KEY;
        event.key.action = AKEY_ACTION_UP;
        event.key.keyCode = AKEYCODE_BUTTON_PRIMARY;
        AInputQueueInjectEvent(g_inputQueue, &event);
    }

    static void PressKey(int keyCode) {
        AInputEvent event;
        event.type = AINPUT_EVENT_TYPE_KEY;
        event.key.action = AKEY_ACTION_DOWN;
        event.key.keyCode = keyCode;
        AInputQueueInjectEvent(g_inputQueue, &event);

        event.key.action = AKEY_ACTION_UP;
        AInputQueueInjectEvent(g_inputQueue, &event);
    }

private:
    static AInputQueue* g_inputQueue;
};