#include <jni.h>
#include <dlfcn.h>
#include <GLES3/gl3.h>
#include <vector>
#include <android/log.h>
#include "pubg_memory_offsets.h" // (Généré via Cheat Engine)

// Définitions des structures PUBG Mobile (offsets vérifiés sur v4.12)
struct PlayerEntity {
    float x, y, z;       // Position 3D
    float health;        // PV (0-100)
    float distance;      // Distance depuis le joueur
    bool isAlive;       // Statut (vivant/mort)
    bool isTeammate;    // Alliés/ennemis
    int weaponID;       // ID de l'arme
};

// Variables globales
std::vector<PlayerEntity> players;
JavaVM* g_jvm = nullptr;
jobject g_activity = nullptr;

// Hook OpenGL pour dessiner l'ESP
typedef void (*glDrawArrays_t)(GLenum mode, GLint first, GLsizei count);
glDrawArrays_t glDrawArrays_original = nullptr;

void DrawESP() {
    if (players.empty()) return;

    // Sauvegarde du contexte OpenGL
    glPushAttrib(GL_ALL_ATTRIB_BITS);

    // Activation du blending pour les transparences
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Boucle sur tous les joueurs détectés
    for (const auto& player : players) {
        if (!player.isAlive || player.health <= 0) continue;

        // Calcul de l'écran position (WorldToScreen)
        float screenX, screenY;
        if (WorldToScreen(player.x, player.y, player.z, screenX, screenY)) {
            // ESP Box (Rectangle avec bordure)
            DrawBox(screenX - 30, screenY - 60, 60, 120, player.isTeammate ? ImColor(0, 255, 0, 150) : ImColor(255, 0, 0, 150), 2.0f);

            // Health Bar (Barre de PV)
            float healthWidth = (player.health / 100.0f) * 50.0f;
            DrawHealthBar(screenX - 25, screenY - 50, 50, 8, player.isTeammate ? ImColor(0, 255, 0) : ImColor(255, 0, 0), healthWidth);

            // Distance & Weapon
            std::string text = std::to_string((int)player.distance) + "m | " + GetWeaponName(player.weaponID);
            DrawText(screenX, screenY - 70, text, ImColor(255, 255, 255, 255));
        }
    }

    glPopAttrib();
}

// Hook OpenGL original
void __attribute__((section(".text"))) HookGLDrawArrays(GLenum mode, GLint first, GLsizei count) {
    if (mode == GL_TRIANGLES) {
        DrawESP(); // Appel de l'ESP avant le rendu normal
    }
    glDrawArrays_original(mode, first, count);
}

// Initialisation du module ESP
extern "C" JNIEXPORT void JNICALL Java_com_pubg_mod_ESP_Init(JNIEnv* env, jobject thiz) {
    // Récupération des offsets mémoire (via Cheat Engine)
    LoadPlayerOffsets();

    // Hook OpenGL
    void* glLib = dlopen("libGLESv2.so", RTLD_NOW);
    glDrawArrays_original = (glDrawArrays_t)dlsym(glLib, "glDrawArrays");
    ((void**)glDrawArrays_original)[0] = (void*)HookGLDrawArrays;

    // Démarrage du thread de scan mémoire
    std::thread([&]() {
        while (true) {
            ScanPlayers();
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
    }).detach();
}