#pragma once
#include <cstdint>

namespace DexExplorer {
    // Initialize IL2CPP C API exports and resolve Unity/TMPro helper methods
    void Init(uintptr_t gaBase);

    // Resolve any IL2CPP method pointer at runtime: klassName::methodName(argCount)
    void* ResolveMethodPtr(const char* ns, const char* klassName, const char* methodName, int argCount);

    // Must be called on the Unity Main Thread (e.g., from hkPushCamState)
    void OnMainThreadTick(uintptr_t gaBase, void* playerTransform);

    // Render the Dex Explorer window (Explorer Tree + Properties Inspector + Context Menu)
    void Render();

    // Render the 3D Move / Scale Axis Gizmo overlay on top of the game viewport
    void RenderGizmoOverlay();
}
