import frida
import time

# Détection des fonctions suspectes (pour les contourner)
def on_message(message, data):
    if message['type'] == 'send':
        print(f"[Frida] {message['payload']}")

    elif message['type'] == 'error':
        print(f"[Frida Error] {message}")

# Hook des fonctions de sécurité PUBG
def hook_anti_cheat(pid):
    js_code = """
    // Hook des fonctions de vérification de mémoire
    Interceptor.attach(Module.findExportByName