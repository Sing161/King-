#include <jni.h>
#include <vector>
#include <android/log.h>
#include "pubg_input_hooks.h"

// Structure pour stocker les joueurs ciblés
struct TargetPlayer {
    float x, y, z;
    float distance;
    bool isValid;
};

// Variables globales
std::vector<TargetPlayer> targets;
bool isAiming = false;
bool isTriggering = false;
bool isAutoMoving = false;

// Hook Unity Input (pour intercepter les mouvements)
typedef void (*UnitySendMessage_t)(const char* obj, const char* method, int paramCount, ...);
UnitySendMessage_t UnitySendMessage_original = nullptr;

void __attribute__((section(".text"))) HookUnitySendMessage(const char* obj, const char* method, int paramCount, ...) {
    if (strcmp(method, "Update") == 0) {
        AutoAim();
        AutoTrigger();
        AutoMove();
    }
    UnitySendMessage_original(obj, method, paramCount, ...);
}

// Fonction pour trouver le meilleur target
TargetPlayer FindBestTarget() {
    TargetPlayer bestTarget;
    bestTarget.distance = FLT_MAX;
    bestTarget.isValid = false;

    for (const auto& player : targets) {
        if (player.isValid && player.distance < bestTarget.distance) {
            bestTarget = player;
        }
    }
    return bestTarget;
}

// AimBot (Rotation automatique vers le target)
void AutoAim() {
    if (!isAiming) return;

    TargetPlayer target = FindBestTarget();
    if (!target.isValid) return;

    // Calcul de la direction (WorldToScreen)
    float screenX, screenY;
    if (WorldToScreen(target.x, target.y, target.z, screenX, screenY)) {
        // Envoi des inputs de souris (via InputSimulator)
        InputSimulator::MoveMouseTo(screenX, screenY);
        InputSimulator::LeftMouseDown();
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        InputSimulator::LeftMouseUp();
    }
}

// TriggerBot (Tir automatique)
void AutoTrigger() {
    if (!isTriggering) return;

    TargetPlayer target = FindBestTarget();
    if (target.isValid && target.distance < 50.0f) { // Tir si distance < 50m
        InputSimulator::LeftMouseDown();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        InputSimulator::LeftMouseUp();
    }
}

// AutoMove (Déplacement vers la position du target)
void AutoMove() {
    if (!isAutoMoving) return;

    TargetPlayer target = FindBestTarget();
    if (target.isValid && target.distance < 100.0f) {
        // Calcul de la direction (Vector3)
        Vector3 direction = Vector3(target.x, target.y, target.z) - GetLocalPlayerPosition();
        direction.Normalize();

        // Envoi des inputs clavier (WASD)
        if (direction.x > 0.1f) InputSimulator::PressKey(VK_RIGHT);
        else if (direction.x < -0.1f) InputSimulator::PressKey(VK_LEFT);

        if (direction.y > 0.1f) InputSimulator::PressKey(VK_DOWN);
        else if (direction.y < -0.1f) InputSimulator::PressKey(VK_UP);

        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
}

// Initialisation du module AutoBot
extern "C" JNIEXPORT void JNICALL Java_com_pubg_mod_AutoBot_Init(JNIEnv* env, jobject thiz) {
    // Hook Unity Input
    void* unityLib = dlopen("libunity.so", RTLD_NOW);
    UnitySendMessage_original = (UnitySendMessage_t)dlsym(unityLib, "UnitySendMessage");
    ((void**)UnitySendMessage_original)[0] = (void*)HookUnitySendMessage;

    // Démarrage du thread de scan des targets
    std::thread([&]() {
        while (true) {
            ScanTargets();
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }).detach();
}