#pragma once

// Offsets des joueurs dans la mémoire PUBG Mobile
struct PlayerOffsets {
    uintptr_t baseEntityList = 0x12345678; // À trouver via Cheat Engine
    uintptr_t playerCount = 0x87654321;
    uintptr_t playerArray = 0xABCDEF12;
    uintptr_t playerHealth = 0x34;
    uintptr_t playerPosition = 0x18;
    uintptr_t playerTeamID = 0x5C;
    uintptr_t playerWeaponID = 0x78;
};

// Fonction pour scanner les joueurs en mémoire
void ScanPlayers() {
    uintptr_t entityList = ReadMemory<uintptr_t>(PlayerOffsets::baseEntityList);
    int playerCount = ReadMemory<int>(entityList + PlayerOffsets::playerCount);

    players.clear();
    for (int i = 0; i < playerCount; i++) {
        uintptr_t playerPtr = ReadMemory<uintptr_t>(entityList + PlayerOffsets::playerArray + (i * 0x10));
        if (playerPtr == 0) continue;

        PlayerEntity player;
        player.x = ReadMemory<float>(playerPtr + PlayerOffsets::playerPosition);
        player.y = ReadMemory<float>(playerPtr + PlayerOffsets::playerPosition + 0x4);
        player.z = ReadMemory<float>(playerPtr + PlayerOffsets::playerPosition + 0x8);
        player.health = ReadMemory<float>(playerPtr + PlayerOffsets::playerHealth);
        player.isAlive = (player.health > 0);
        player.isTeammate = (ReadMemory<int>(playerPtr + PlayerOffsets::playerTeamID) == GetLocalPlayerTeam());
        player.weaponID = ReadMemory<int>(playerPtr + PlayerOffsets::playerWeaponID);
        player.distance = CalculateDistance(player.x, player.y, player.z);

        players.push_back(player);
    }
}