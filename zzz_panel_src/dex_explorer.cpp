#include "dex_explorer.h"
#include "offsets.h"
#include "menu.h"
#include "imgui.h"
#include <windows.h>
#include <vector>
#include <string>
#include <mutex>
#include <cstring>
#include <cmath>
#include <algorithm>

// ============================================================
// IL2CPP C API dynamically resolved from GameAssembly.dll
// ============================================================
namespace {
    struct Il2CppDomain;
    struct Il2CppAssembly;
    struct Il2CppImage;
    struct Il2CppClass;
    struct Il2CppType;
    struct FieldInfo;
    struct MethodInfo { void* methodPointer; };

    using t_il2cpp_domain_get            = Il2CppDomain*(*)();
    using t_il2cpp_domain_get_assemblies = const Il2CppAssembly**(*)(const Il2CppDomain*, size_t*);
    using t_il2cpp_assembly_get_image    = const Il2CppImage*(*)(const Il2CppAssembly*);
    using t_il2cpp_class_from_name       = Il2CppClass*(*)(const Il2CppImage*, const char*, const char*);
    using t_il2cpp_class_get_method      = const MethodInfo*(*)(Il2CppClass*, const char*, int);
    using t_il2cpp_object_get_class      = Il2CppClass*(*)(void*);
    using t_il2cpp_class_get_name        = const char*(*)(Il2CppClass*);
    using t_il2cpp_class_get_namespace   = const char*(*)(Il2CppClass*);
    using t_il2cpp_class_get_fields      = FieldInfo*(*)(Il2CppClass*, void**);
    using t_il2cpp_field_get_name        = const char*(*)(FieldInfo*);
    using t_il2cpp_field_get_offset      = size_t(*)(FieldInfo*);
    using t_il2cpp_field_get_type        = const Il2CppType*(*)(FieldInfo*);
    using t_il2cpp_field_get_flags       = int(*)(FieldInfo*);
    using t_il2cpp_field_get_value       = void(*)(void*, FieldInfo*, void*);
    using t_il2cpp_field_set_value       = void(*)(void*, FieldInfo*, void*);
    using t_il2cpp_type_get_type         = int(*)(const Il2CppType*);
    using t_il2cpp_type_get_object       = void*(*)(const Il2CppType*);
    using t_il2cpp_class_get_type        = const Il2CppType*(*)(Il2CppClass*);
    using t_il2cpp_string_new            = void*(*)(const char*);

    static t_il2cpp_domain_get            fn_domain_get       = nullptr;
    static t_il2cpp_domain_get_assemblies fn_domain_asms      = nullptr;
    static t_il2cpp_assembly_get_image    fn_asm_image        = nullptr;
    static t_il2cpp_class_from_name       fn_class_from_name  = nullptr;
    static t_il2cpp_class_get_method      fn_class_get_method = nullptr;
    static t_il2cpp_object_get_class      fn_obj_get_class    = nullptr;
    static t_il2cpp_class_get_name        fn_class_get_name   = nullptr;
    static t_il2cpp_class_get_namespace   fn_class_get_ns     = nullptr;
    static t_il2cpp_class_get_fields      fn_class_get_fields = nullptr;
    static t_il2cpp_field_get_name        fn_field_get_name   = nullptr;
    static t_il2cpp_field_get_offset      fn_field_get_offset = nullptr;
    static t_il2cpp_field_get_type        fn_field_get_type   = nullptr;
    static t_il2cpp_field_get_flags       fn_field_get_flags  = nullptr;
    static t_il2cpp_field_get_value       fn_field_get_val    = nullptr;
    static t_il2cpp_field_set_value       fn_field_set_val    = nullptr;
    static t_il2cpp_type_get_type         fn_type_get_type    = nullptr;
    static t_il2cpp_type_get_object       fn_type_get_object  = nullptr;
    static t_il2cpp_class_get_type        fn_class_get_type   = nullptr;
    static t_il2cpp_string_new            fn_string_new       = nullptr;

    static uintptr_t g_gaBase = 0;
    static void*     g_typeGameObject = nullptr;
    static void*     g_typeComponent  = nullptr;
    static void*     g_fnTmpGetText   = nullptr;
    static void*     g_fnTmpSetText   = nullptr;

    struct Vec3 { float x, y, z; };
    using tGetVec3Fn      = Vec3(__fastcall*)(void*, void*);
    using tSetVec3Fn      = void(__fastcall*)(void*, const Vec3*, void*);
    using tGetPtrFn       = void*(__fastcall*)(void*, void*);
    using tGetPtrArg1Fn   = void*(__fastcall*)(void*, void*, void*);
    using tGetPtrIdxFn    = void*(__fastcall*)(void*, int, void*);
    using tGetIntFn       = int(__fastcall*)(void*, void*);
    using tSetIntFn       = void(__fastcall*)(void*, int, void*);
    using tGetBoolFn      = bool(__fastcall*)(void*, void*);
    using tSetBoolFn      = void(__fastcall*)(void*, bool, void*);
    using tSetStrFn       = void(__fastcall*)(void*, void*, void*);
    using tStaticPtrFn    = void*(__fastcall*)(void*);
    using tStaticArg1Ptr  = void*(__fastcall*)(void*, void*);
    using tStaticArg1Void = void(__fastcall*)(void*, void*);
    using tWorldToScreen  = Vec3(__fastcall*)(void*, const Vec3*, void*);

    static bool IsNativeUnityAlive(void* obj) {
        if (!obj) return false;
        // UnityEngine.Object.m_CachedPtr @ +0x10 (zeroed on Destroy)
        __try {
            return *(void**)((uintptr_t)obj + 0x10) != nullptr;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            return false;
        }
    }

    static bool SafeReadIl2CppChars(void* strObj, wchar_t* outBuf, int maxChars, int& outLen) {
        outLen = 0;
        if (!strObj) return false;
        __try {
            int len = *(int*)((uintptr_t)strObj + 0x10);
            if (len <= 0 || len >= maxChars) return false;
            memcpy(outBuf, (void*)((uintptr_t)strObj + 0x14), (size_t)len * sizeof(wchar_t));
            outLen = len;
            return true;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            return false;
        }
    }

    static std::string ReadIl2CppStr(void* strObj) {
        wchar_t wbuf[256] = {};
        int len = 0;
        if (!SafeReadIl2CppChars(strObj, wbuf, 256, len)) return "";
        char cbuf[512] = {};
        WideCharToMultiByte(CP_UTF8, 0, wbuf, len, cbuf, sizeof(cbuf) - 1, nullptr, nullptr);
        return std::string(cbuf);
    }

    static void* MakeIl2CppStr(const char* utf8) {
        if (!utf8) return nullptr;
        if (fn_string_new) return fn_string_new(utf8);
        return nullptr;
    }

    static Il2CppClass* FindClass(const char* ns, const char* name) {
        if (!fn_domain_get || !fn_domain_asms || !fn_asm_image || !fn_class_from_name) return nullptr;
        Il2CppDomain* dom = fn_domain_get();
        if (!dom) return nullptr;
        size_t count = 0;
        const Il2CppAssembly** asms = fn_domain_asms(dom, &count);
        for (size_t i = 0; i < count; ++i) {
            const Il2CppImage* img = fn_asm_image(asms[i]);
            if (!img) continue;
            if (Il2CppClass* k = fn_class_from_name(img, ns ? ns : "", name))
                return k;
        }
        return nullptr;
    }

    // ============================================================
    // Snapshot & Command Queue Data Structures
    // ============================================================
    struct DexFieldInfo {
        std::string name;
        int         il2cppType = 0; // 2=bool, 8=int32, 0x0C=float, 0x0E=string, 0x11=valuetype(Vec3)
        size_t      offset     = 0;
        bool        bVal       = false;
        int         iVal       = 0;
        float       fVal       = 0.f;
        Vec3        vVal       = {};
        std::string sVal;
        void*       rawField   = nullptr;
    };

    struct DexComponentInfo {
        void*       ptr        = nullptr;
        std::string className;
        bool        isBehaviour= false;
        bool        enabled    = true;
        bool        isTmpText  = false;
        std::string tmpText;
        std::vector<DexFieldInfo> fields;
    };

    struct DexNode {
        void*       go         = nullptr;
        void*       tf         = nullptr;
        void*       parentTf   = nullptr;
        std::string name;
        bool        activeSelf = true;
        int         childCount = 0;
        std::vector<int> children; // indices into snapshot.nodes
    };

    enum class GizmoMode { None = 0, Move = 1, Scale = 2 };

    struct DexCmd {
        enum Type {
            RefreshTree,
            SelectGO,
            SetActive,
            SetName,
            SetTag,
            SetLayer,
            SetPos,
            SetEuler,
            SetScale,
            CloneGO,
            DestroyGO,
            TeleportPlayer,
            SetCompEnabled,
            SetTmpText,
            SetFieldVal
        } type;
        void*       targetGo   = nullptr;
        void*       targetComp = nullptr;
        void*       rawField   = nullptr;
        bool        bVal       = false;
        int         iVal       = 0;
        int         fieldType  = 0;
        float       fVal       = 0.f;
        Vec3        vVal       = {};
        std::string sVal;
    };

    struct DexState {
        std::mutex           mtx;
        bool                 refreshQueued   = true;
        int                  sceneCount      = 0;
        std::vector<DexNode> nodes;
        std::vector<int>     rootIndices;
        void*                selectedGo      = nullptr;
        void*                selectedTf      = nullptr;
        std::string          selName;
        std::string          selTag;
        int                  selLayer        = 0;
        bool                 selActive       = true;
        bool                 selAlive        = false;
        Vec3                 selPos          = {};
        Vec3                 selEuler        = {};
        Vec3                 selScale        = { 1.f, 1.f, 1.f };
        std::vector<DexComponentInfo> selComponents;
        std::vector<DexCmd>  cmdQueue;

        // 3D Gizmo projection state (updated on main thread)
        GizmoMode            gizmoMode       = GizmoMode::None;
        bool                 gizmoVisible    = false;
        ImVec2               gizmoOrigin     = {};
        ImVec2               gizmoEndX       = {};
        ImVec2               gizmoEndY       = {};
        ImVec2               gizmoEndZ       = {};
        int                  activeAxis      = -1; // 0=X, 1=Y, 2=Z
    } g_dex;

    static char g_searchBuf[128] = "";
    static char g_renameBuf[128] = "";
    static char g_tagBuf[64]     = "";
    static void* g_lastEditGo    = nullptr;
    static std::string g_statusMsg;

    // Window placement state — synced from MenuConfig each frame by Render()
    static bool  g_dockRight      = true;
    static float g_explorerWidth  = 430.0f;



    static std::string BuildHierarchyPath(void* tf) {
        if (!IsNativeUnityAlive(tf) || !g_gaBase || !Offsets::RVA_Transform_GetParent) return "";
        std::vector<std::string> parts;
        void* cur = tf;
        int guard = 0;
        while (cur && IsNativeUnityAlive(cur) && guard++ < 32) {
            void* nameObj = ((tGetPtrFn)(g_gaBase + Offsets::RVA_Object_GetName))(cur, nullptr);
            parts.push_back(ReadIl2CppStr(nameObj));
            cur = ((tGetPtrFn)(g_gaBase + Offsets::RVA_Transform_GetParent))(cur, nullptr);
        }
        std::reverse(parts.begin(), parts.end());
        std::string path;
        for (size_t i = 0; i < parts.size(); ++i) {
            if (i) path += "/";
            path += parts[i];
        }
        return path;
    }

    static void InspectSelectedObject(void* go) {
        if (!IsNativeUnityAlive(go)) {
            g_dex.selAlive = false;
            g_dex.selComponents.clear();
            return;
        }
        void* tf = ((tGetPtrFn)(g_gaBase + Offsets::RVA_GO_GetTransform))(go, nullptr);
        if (!IsNativeUnityAlive(tf)) {
            g_dex.selAlive = false;
            return;
        }
        g_dex.selectedTf = tf;
        g_dex.selAlive   = true;
        g_dex.selName    = ReadIl2CppStr(((tGetPtrFn)(g_gaBase + Offsets::RVA_Object_GetName))(go, nullptr));
        g_dex.selTag     = ReadIl2CppStr(((tGetPtrFn)(g_gaBase + Offsets::RVA_GO_GetTag))(go, nullptr));
        g_dex.selLayer   = ((tGetIntFn)(g_gaBase + Offsets::RVA_GO_GetLayer))(go, nullptr);
        g_dex.selActive  = ((tGetBoolFn)(g_gaBase + Offsets::RVA_GO_GetActiveSelf))(go, nullptr);
        g_dex.selPos     = ((tGetVec3Fn)(g_gaBase + Offsets::RVA_Transform_GetPosition))(tf, nullptr);
        g_dex.selEuler   = ((tGetVec3Fn)(g_gaBase + Offsets::RVA_Transform_GetEuler))(tf, nullptr);
        g_dex.selScale   = ((tGetVec3Fn)(g_gaBase + Offsets::RVA_Transform_GetLocalScale))(tf, nullptr);

        g_dex.selComponents.clear();
        if (g_typeComponent && Offsets::RVA_GO_GetComponents) {
            void* arr = ((tGetPtrArg1Fn)(g_gaBase + Offsets::RVA_GO_GetComponents))(go, g_typeComponent, nullptr);
            if (arr) {
                int len = *(int*)((uintptr_t)arr + 0x18);
                if (len > 0 && len < 64) {
                    for (int i = 0; i < len; ++i) {
                        void* comp = *(void**)((uintptr_t)arr + 0x20 + (size_t)i * sizeof(void*));
                        if (!IsNativeUnityAlive(comp)) continue;
                        DexComponentInfo ci;
                        ci.ptr = comp;
                        Il2CppClass* klass = fn_obj_get_class ? fn_obj_get_class(comp) : nullptr;
                        ci.className = (klass && fn_class_get_name) ? fn_class_get_name(klass) : "Component";
                        if (ci.className.find("Behaviour") != std::string::npos ||
                            ci.className.find("Controller") != std::string::npos ||
                            ci.className.find("Animator") != std::string::npos ||
                            ci.className.find("Collider") != std::string::npos ||
                            ci.className.find("Camera") != std::string::npos ||
                            ci.className.find("Text") != std::string::npos ||
                            ci.className.find("Light") != std::string::npos) {
                            ci.isBehaviour = true;
                            ci.enabled = ((tGetBoolFn)(g_gaBase + Offsets::RVA_Behaviour_GetEnabled))(comp, nullptr);
                        }
                        if (g_fnTmpGetText && (ci.className == "TextMeshProUGUI" || ci.className == "TextMeshPro" || ci.className == "TMP_Text")) {
                            ci.isTmpText = true;
                            ci.tmpText = ReadIl2CppStr(((tGetPtrFn)g_fnTmpGetText)(comp, nullptr));
                        }
                        if (klass && fn_class_get_fields && fn_field_get_name && fn_field_get_type && fn_type_get_type && fn_field_get_val && fn_field_get_flags) {
                            void* iter = nullptr;
                            int fcnt = 0;
                            while (FieldInfo* fld = fn_class_get_fields(klass, &iter)) {
                                if (fcnt >= 24) break;
                                int flags = fn_field_get_flags(fld);
                                if (flags & 0x10 /*FIELD_ATTRIBUTE_STATIC*/) continue;
                                const Il2CppType* ftype = fn_field_get_type(fld);
                                int tcode = fn_type_get_type(ftype);
                                DexFieldInfo df;
                                df.name = fn_field_get_name(fld);
                                df.il2cppType = tcode;
                                df.rawField = fld;
                                if (tcode == 2 /*BOOLEAN*/) {
                                    fn_field_get_val(comp, fld, &df.bVal);
                                    ci.fields.push_back(df); fcnt++;
                                } else if (tcode == 8 /*I4*/ || tcode == 9 /*U4*/) {
                                    fn_field_get_val(comp, fld, &df.iVal);
                                    ci.fields.push_back(df); fcnt++;
                                } else if (tcode == 0x0C /*R4*/) {
                                    fn_field_get_val(comp, fld, &df.fVal);
                                    ci.fields.push_back(df); fcnt++;
                                } else if (tcode == 0x0E /*STRING*/) {
                                    void* sObj = nullptr;
                                    fn_field_get_val(comp, fld, &sObj);
                                    df.sVal = ReadIl2CppStr(sObj);
                                    ci.fields.push_back(df); fcnt++;
                                }
                            }
                        }
                        g_dex.selComponents.push_back(std::move(ci));
                    }
                }
            }
        }
    }

    static void RebuildSceneTree() {
        if (!g_gaBase || !g_typeGameObject || !Offsets::RVA_Object_FindAll) return;
        g_dex.nodes.clear();
        g_dex.rootIndices.clear();
        if (Offsets::RVA_SceneMgr_GetCount)
            g_dex.sceneCount = ((int(__fastcall*)(void*))(g_gaBase + Offsets::RVA_SceneMgr_GetCount))(nullptr);

        void* arr = ((tStaticArg1Ptr)(g_gaBase + Offsets::RVA_Object_FindAll))(g_typeGameObject, nullptr);
        if (!arr) return;
        int total = *(int*)((uintptr_t)arr + 0x18);
        if (total <= 0) return;
        int cap = (total > 4000) ? 4000 : total;

        // First collect all live GameObjects and map Transform -> node index
        std::vector<std::pair<void*, int>> tfToIdx;
        tfToIdx.reserve(cap);
        for (int i = 0; i < cap; ++i) {
            void* go = *(void**)((uintptr_t)arr + 0x20 + (size_t)i * sizeof(void*));
            if (!IsNativeUnityAlive(go)) continue;
            void* tf = ((tGetPtrFn)(g_gaBase + Offsets::RVA_GO_GetTransform))(go, nullptr);
            if (!IsNativeUnityAlive(tf)) continue;
            DexNode node;
            node.go         = go;
            node.tf         = tf;
            node.parentTf   = ((tGetPtrFn)(g_gaBase + Offsets::RVA_Transform_GetParent))(tf, nullptr);
            node.name       = ReadIl2CppStr(((tGetPtrFn)(g_gaBase + Offsets::RVA_Object_GetName))(go, nullptr));
            if (node.name.empty()) node.name = "(Unnamed)";
            node.activeSelf = ((tGetBoolFn)(g_gaBase + Offsets::RVA_GO_GetActiveSelf))(go, nullptr);
            node.childCount = ((tGetIntFn)(g_gaBase + Offsets::RVA_Transform_GetChildCount))(tf, nullptr);
            int idx = (int)g_dex.nodes.size();
            g_dex.nodes.push_back(std::move(node));
            tfToIdx.push_back({ tf, idx });
        }
        std::sort(tfToIdx.begin(), tfToIdx.end(), [](const auto& a, const auto& b) { return a.first < b.first; });

        for (int i = 0; i < (int)g_dex.nodes.size(); ++i) {
            void* pTf = g_dex.nodes[i].parentTf;
            if (!pTf) {
                g_dex.rootIndices.push_back(i);
            } else {
                auto it = std::lower_bound(tfToIdx.begin(), tfToIdx.end(), pTf,
                    [](const auto& pair, void* key) { return pair.first < key; });
                if (it != tfToIdx.end() && it->first == pTf) {
                    g_dex.nodes[it->second].children.push_back(i);
                } else {
                    g_dex.rootIndices.push_back(i);
                }
            }
        }
    }

    static void DrawTreeNode(int idx, const std::string& filterLower) {
        if (idx < 0 || idx >= (int)g_dex.nodes.size()) return;
        const auto& n = g_dex.nodes[idx];

        if (!filterLower.empty()) {
            std::string nl;
            for (char c : n.name) nl += (char)tolower((unsigned char)c);
            bool selfMatch = (nl.find(filterLower) != std::string::npos);
            if (!selfMatch) {
                for (int ch : n.children) DrawTreeNode(ch, filterLower);
                return;
            }
        }

        ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_SpanAvailWidth;
        if (n.children.empty()) flags |= ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;
        if (g_dex.selectedGo == n.go) flags |= ImGuiTreeNodeFlags_Selected;

        ImGui::PushID(idx);
        bool active = n.activeSelf;
        if (ImGui::Checkbox("##act", &active)) {
            DexCmd c; c.type = DexCmd::SetActive; c.targetGo = n.go; c.bVal = active;
            g_dex.cmdQueue.push_back(c);
        }
        ImGui::SameLine();

        if (!n.activeSelf) ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.55f, 0.55f, 0.55f, 1.0f));
        bool opened = ImGui::TreeNodeEx("##node", flags, "%s", n.name.c_str());
        if (!n.activeSelf) ImGui::PopStyleColor();

        if (ImGui::IsItemClicked() && !ImGui::IsItemToggledOpen()) {
            DexCmd c; c.type = DexCmd::SelectGO; c.targetGo = n.go;
            g_dex.cmdQueue.push_back(c);
        }

        if (ImGui::BeginPopupContextItem("ctx")) {
            if (ImGui::MenuItem("Move (3D Axis Gizmo)")) {
                DexCmd c; c.type = DexCmd::SelectGO; c.targetGo = n.go;
                g_dex.cmdQueue.push_back(c);
                g_dex.gizmoMode = GizmoMode::Move;
            }
            if (ImGui::MenuItem("Resize / Scale (3D Axis Gizmo)")) {
                DexCmd c; c.type = DexCmd::SelectGO; c.targetGo = n.go;
                g_dex.cmdQueue.push_back(c);
                g_dex.gizmoMode = GizmoMode::Scale;
            }
            if (ImGui::MenuItem("Clone / Duplicate")) {
                DexCmd c; c.type = DexCmd::CloneGO; c.targetGo = n.go;
                g_dex.cmdQueue.push_back(c);
            }
            if (ImGui::MenuItem("Teleport Player To")) {
                DexCmd c; c.type = DexCmd::TeleportPlayer; c.targetGo = n.go;
                g_dex.cmdQueue.push_back(c);
            }
            if (ImGui::MenuItem("Copy Name")) {
                ImGui::SetClipboardText(n.name.c_str());
                g_statusMsg = "Copied: " + n.name;
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Delete / Destroy")) {
                DexCmd c; c.type = DexCmd::DestroyGO; c.targetGo = n.go;
                g_dex.cmdQueue.push_back(c);
            }
            ImGui::EndPopup();
        }

        if (opened && !n.children.empty()) {
            for (int ch : n.children) DrawTreeNode(ch, filterLower);
            ImGui::TreePop();
        }
        ImGui::PopID();
    }
} // namespace

void DexExplorer::Init(uintptr_t gaBase) {
    g_gaBase = gaBase;
    HMODULE hGA = (HMODULE)gaBase;
    if (!hGA) return;
    fn_domain_get       = (t_il2cpp_domain_get)GetProcAddress(hGA, "il2cpp_domain_get");
    fn_domain_asms      = (t_il2cpp_domain_get_assemblies)GetProcAddress(hGA, "il2cpp_domain_get_assemblies");
    fn_asm_image        = (t_il2cpp_assembly_get_image)GetProcAddress(hGA, "il2cpp_assembly_get_image");
    fn_class_from_name  = (t_il2cpp_class_from_name)GetProcAddress(hGA, "il2cpp_class_from_name");
    fn_class_get_method = (t_il2cpp_class_get_method)GetProcAddress(hGA, "il2cpp_class_get_method_from_name");
    fn_obj_get_class    = (t_il2cpp_object_get_class)GetProcAddress(hGA, "il2cpp_object_get_class");
    fn_class_get_name   = (t_il2cpp_class_get_name)GetProcAddress(hGA, "il2cpp_class_get_name");
    fn_class_get_ns     = (t_il2cpp_class_get_namespace)GetProcAddress(hGA, "il2cpp_class_get_namespace");
    fn_class_get_fields = (t_il2cpp_class_get_fields)GetProcAddress(hGA, "il2cpp_class_get_fields");
    fn_field_get_name   = (t_il2cpp_field_get_name)GetProcAddress(hGA, "il2cpp_field_get_name");
    fn_field_get_offset = (t_il2cpp_field_get_offset)GetProcAddress(hGA, "il2cpp_field_get_offset");
    fn_field_get_type   = (t_il2cpp_field_get_type)GetProcAddress(hGA, "il2cpp_field_get_type");
    fn_field_get_flags  = (t_il2cpp_field_get_flags)GetProcAddress(hGA, "il2cpp_field_get_flags");
    fn_field_get_val    = (t_il2cpp_field_get_value)GetProcAddress(hGA, "il2cpp_field_get_value");
    fn_field_set_val    = (t_il2cpp_field_set_value)GetProcAddress(hGA, "il2cpp_field_set_value");
    fn_type_get_type    = (t_il2cpp_type_get_type)GetProcAddress(hGA, "il2cpp_type_get_type");
    fn_type_get_object  = (t_il2cpp_type_get_object)GetProcAddress(hGA, "il2cpp_type_get_object");
    fn_class_get_type   = (t_il2cpp_class_get_type)GetProcAddress(hGA, "il2cpp_class_get_type");
    fn_string_new       = (t_il2cpp_string_new)GetProcAddress(hGA, "il2cpp_string_new");

    if (fn_class_get_type && fn_type_get_object) {
        if (Il2CppClass* kGO = FindClass("UnityEngine", "GameObject"))
            g_typeGameObject = fn_type_get_object(fn_class_get_type(kGO));
        if (Il2CppClass* kComp = FindClass("UnityEngine", "Component"))
            g_typeComponent = fn_type_get_object(fn_class_get_type(kComp));
    }
    g_fnTmpGetText = ResolveMethodPtr("TMPro", "TMP_Text", "get_text", 0);
    g_fnTmpSetText = ResolveMethodPtr("TMPro", "TMP_Text", "set_text", 1);
}

void* DexExplorer::ResolveMethodPtr(const char* ns, const char* klassName, const char* methodName, int argCount) {
    Il2CppClass* k = FindClass(ns, klassName);
    if (!k || !fn_class_get_method) return nullptr;
    const MethodInfo* mi = fn_class_get_method(k, methodName, argCount);
    return mi ? mi->methodPointer : nullptr;
}

void DexExplorer::OnMainThreadTick(uintptr_t gaBase, void* playerTransform) {
    if (!gaBase) return;
    g_gaBase = gaBase;
    std::lock_guard<std::mutex> lock(g_dex.mtx);

    if (g_dex.refreshQueued) {
        g_dex.refreshQueued = false;
        RebuildSceneTree();
    }

    for (const auto& c : g_dex.cmdQueue) {
        switch (c.type) {
            case DexCmd::RefreshTree:
                RebuildSceneTree();
                break;
            case DexCmd::SelectGO:
                g_dex.selectedGo = c.targetGo;
                InspectSelectedObject(c.targetGo);
                break;
            case DexCmd::SetActive:
                if (IsNativeUnityAlive(c.targetGo))
                    ((tSetBoolFn)(gaBase + Offsets::RVA_GO_SetActive))(c.targetGo, c.bVal, nullptr);
                break;
            case DexCmd::SetName:
                if (IsNativeUnityAlive(c.targetGo))
                    ((tSetStrFn)(gaBase + Offsets::RVA_Object_SetName))(c.targetGo, MakeIl2CppStr(c.sVal.c_str()), nullptr);
                break;
            case DexCmd::SetTag:
                if (IsNativeUnityAlive(c.targetGo))
                    ((tSetStrFn)(gaBase + Offsets::RVA_GO_SetTag))(c.targetGo, MakeIl2CppStr(c.sVal.c_str()), nullptr);
                break;
            case DexCmd::SetLayer:
                if (IsNativeUnityAlive(c.targetGo))
                    ((tSetIntFn)(gaBase + Offsets::RVA_GO_SetLayer))(c.targetGo, c.iVal, nullptr);
                break;
            case DexCmd::SetPos:
                if (IsNativeUnityAlive(c.targetGo)) {
                    void* tf = ((tGetPtrFn)(gaBase + Offsets::RVA_GO_GetTransform))(c.targetGo, nullptr);
                    if (IsNativeUnityAlive(tf))
                        ((tSetVec3Fn)(gaBase + Offsets::RVA_Transform_SetPosition))(tf, &c.vVal, nullptr);
                }
                break;
            case DexCmd::SetEuler:
                if (IsNativeUnityAlive(c.targetGo)) {
                    void* tf = ((tGetPtrFn)(gaBase + Offsets::RVA_GO_GetTransform))(c.targetGo, nullptr);
                    if (IsNativeUnityAlive(tf))
                        ((tSetVec3Fn)(gaBase + Offsets::RVA_Transform_SetEuler))(tf, &c.vVal, nullptr);
                }
                break;
            case DexCmd::SetScale:
                if (IsNativeUnityAlive(c.targetGo)) {
                    void* tf = ((tGetPtrFn)(gaBase + Offsets::RVA_GO_GetTransform))(c.targetGo, nullptr);
                    if (IsNativeUnityAlive(tf))
                        ((tSetVec3Fn)(gaBase + Offsets::RVA_Transform_SetLocalScale))(tf, &c.vVal, nullptr);
                }
                break;
            case DexCmd::CloneGO:
                if (IsNativeUnityAlive(c.targetGo) && Offsets::RVA_Object_Instantiate) {
                    void* cloned = ((tStaticArg1Ptr)(gaBase + Offsets::RVA_Object_Instantiate))(c.targetGo, nullptr);
                    if (cloned) { g_dex.selectedGo = cloned; RebuildSceneTree(); }
                }
                break;
            case DexCmd::DestroyGO:
                if (IsNativeUnityAlive(c.targetGo) && Offsets::RVA_Object_Destroy) {
                    ((tStaticArg1Void)(gaBase + Offsets::RVA_Object_Destroy))(c.targetGo, nullptr);
                    if (g_dex.selectedGo == c.targetGo) { g_dex.selectedGo = nullptr; g_dex.selAlive = false; }
                    RebuildSceneTree();
                }
                break;
            case DexCmd::TeleportPlayer:
                if (IsNativeUnityAlive(c.targetGo) && IsNativeUnityAlive(playerTransform)) {
                    void* tf = ((tGetPtrFn)(gaBase + Offsets::RVA_GO_GetTransform))(c.targetGo, nullptr);
                    if (IsNativeUnityAlive(tf)) {
                        Vec3 p = ((tGetVec3Fn)(gaBase + Offsets::RVA_Transform_GetPosition))(tf, nullptr);
                        ((tSetVec3Fn)(gaBase + Offsets::RVA_Transform_SetPosition))(playerTransform, &p, nullptr);
                    }
                }
                break;
            case DexCmd::SetCompEnabled:
                if (IsNativeUnityAlive(c.targetComp))
                    ((tSetBoolFn)(gaBase + Offsets::RVA_Behaviour_SetEnabled))(c.targetComp, c.bVal, nullptr);
                break;
            case DexCmd::SetTmpText:
                if (IsNativeUnityAlive(c.targetComp) && g_fnTmpSetText)
                    ((tSetStrFn)g_fnTmpSetText)(c.targetComp, MakeIl2CppStr(c.sVal.c_str()), nullptr);
                break;
            case DexCmd::SetFieldVal:
                if (IsNativeUnityAlive(c.targetComp) && c.rawField && fn_field_set_val) {
                    if (c.fieldType == 2) { bool b = c.bVal; fn_field_set_val(c.targetComp, (FieldInfo*)c.rawField, &b); }
                    else if (c.fieldType == 8 || c.fieldType == 9) { int iv = c.iVal; fn_field_set_val(c.targetComp, (FieldInfo*)c.rawField, &iv); }
                    else if (c.fieldType == 0x0C) { float fv = c.fVal; fn_field_set_val(c.targetComp, (FieldInfo*)c.rawField, &fv); }
                    else if (c.fieldType == 0x0E) { void* sv = MakeIl2CppStr(c.sVal.c_str()); fn_field_set_val(c.targetComp, (FieldInfo*)c.rawField, sv); }
                }
                break;
        }
    }
    g_dex.cmdQueue.clear();

    // Refresh selected object live state & 3D gizmo projection
    g_dex.gizmoVisible = false;
    if (g_dex.selectedGo) {
        if (!IsNativeUnityAlive(g_dex.selectedGo)) {
            g_dex.selAlive = false;
        } else if (g_dex.gizmoMode != GizmoMode::None) {
            void* tf = ((tGetPtrFn)(gaBase + Offsets::RVA_GO_GetTransform))(g_dex.selectedGo, nullptr);
            void* cam = ((tStaticPtrFn)(gaBase + Offsets::RVA_Camera_GetMain))(nullptr);
            if (IsNativeUnityAlive(tf) && IsNativeUnityAlive(cam) && Offsets::RVA_Camera_WorldToScreen) {
                Vec3 pos = ((tGetVec3Fn)(gaBase + Offsets::RVA_Transform_GetPosition))(tf, nullptr);
                g_dex.selPos = pos;
                auto fnW2S = (tWorldToScreen)(gaBase + Offsets::RVA_Camera_WorldToScreen);
                Vec3 s0 = fnW2S(cam, &pos, nullptr);
                if (s0.z > 0.1f) {
                    float sh = ImGui::GetIO().DisplaySize.y;
                    Vec3 px = { pos.x + 1.2f, pos.y, pos.z };
                    Vec3 py = { pos.x, pos.y + 1.2f, pos.z };
                    Vec3 pz = { pos.x, pos.y, pos.z + 1.2f };
                    Vec3 sx = fnW2S(cam, &px, nullptr);
                    Vec3 sy = fnW2S(cam, &py, nullptr);
                    Vec3 sz = fnW2S(cam, &pz, nullptr);
                    g_dex.gizmoOrigin  = ImVec2(s0.x, sh - s0.y);
                    g_dex.gizmoEndX    = ImVec2(sx.x, sh - sx.y);
                    g_dex.gizmoEndY    = ImVec2(sy.x, sh - sy.y);
                    g_dex.gizmoEndZ    = ImVec2(sz.x, sh - sz.y);
                    g_dex.gizmoVisible = true;
                }
            }
        }
    }
}

void DexExplorer::Render() {
    std::lock_guard<std::mutex> lock(g_dex.mtx);
    // Sync placement state from the menu config (settings pane)
    {
        g_dockRight     = g_cfg.explorer_dock_right;
        g_explorerWidth = g_cfg.explorer_width;
    }
    // Separate window docked at the RIGHT EDGE of the screen (outside the
    // main panel), full height — same placement as in-game Dex Explorer.
    // Applied every frame (no ImGuiCond_Once) so live settings changes
    // (dock toggle / width slider) take effect immediately.
    ImGuiIO& io = ImGui::GetIO();
    float w = g_explorerWidth > 320.0f ? g_explorerWidth : 430.0f;
    ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x - w, 0.0f), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(w, io.DisplaySize.y), ImGuiCond_Always);
    if (!ImGui::Begin("Scene Explorer", nullptr,
                      ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize)) {
        ImGui::End();
        return;
    }

    if (ImGui::Button("Refresh Scene")) g_dex.refreshQueued = true;
    ImGui::SameLine();
    ImGui::Text("Scenes: %d | Objects: %d", g_dex.sceneCount, (int)g_dex.nodes.size());
    ImGui::SameLine();
    ImGui::SetNextItemWidth(220);
    ImGui::InputTextWithHint("##dexfilter", "Filter objects...", g_searchBuf, sizeof(g_searchBuf));
    ImGui::SameLine();
    if (ImGui::RadioButton("No Gizmo", g_dex.gizmoMode == GizmoMode::None))  g_dex.gizmoMode = GizmoMode::None;
    ImGui::SameLine();
    if (ImGui::RadioButton("Move",     g_dex.gizmoMode == GizmoMode::Move))  g_dex.gizmoMode = GizmoMode::Move;
    ImGui::SameLine();
    if (ImGui::RadioButton("Scale",    g_dex.gizmoMode == GizmoMode::Scale)) g_dex.gizmoMode = GizmoMode::Scale;

    if (!g_statusMsg.empty()) {
        ImGui::SameLine();
        ImGui::TextColored(ImVec4(0.4f, 1.0f, 0.5f, 1.0f), "%s", g_statusMsg.c_str());
    }

    ImGui::Separator();

    // Left Pane: Scene Hierarchy Tree
    ImGui::BeginChild("DexHierarchy", ImVec2(360, 0), true);
    std::string fl;
    for (char c : std::string(g_searchBuf)) fl += (char)tolower((unsigned char)c);
    for (int rIdx : g_dex.rootIndices) DrawTreeNode(rIdx, fl);
    ImGui::EndChild();

    ImGui::SameLine();

    // Right Pane: Properties Inspector
    ImGui::BeginChild("DexInspector", ImVec2(0, 0), true);
    if (!g_dex.selectedGo || !g_dex.selAlive) {
        ImGui::TextDisabled("Select an object in the hierarchy to inspect and edit its properties.");
    } else {
        if (g_lastEditGo != g_dex.selectedGo) {
            g_lastEditGo = g_dex.selectedGo;
            snprintf(g_renameBuf, sizeof(g_renameBuf), "%s", g_dex.selName.c_str());
            snprintf(g_tagBuf, sizeof(g_tagBuf), "%s", g_dex.selTag.c_str());
        }

        if (ImGui::Checkbox("Active##insp", &g_dex.selActive)) {
            DexCmd c; c.type = DexCmd::SetActive; c.targetGo = g_dex.selectedGo; c.bVal = g_dex.selActive;
            g_dex.cmdQueue.push_back(c);
        }
        ImGui::SameLine();
        if (ImGui::Button("Refresh Inspector")) {
            DexCmd c; c.type = DexCmd::SelectGO; c.targetGo = g_dex.selectedGo;
            g_dex.cmdQueue.push_back(c);
        }
        ImGui::SameLine();
        if (ImGui::Button("Teleport Player")) {
            DexCmd c; c.type = DexCmd::TeleportPlayer; c.targetGo = g_dex.selectedGo;
            g_dex.cmdQueue.push_back(c);
        }
        ImGui::SameLine();
        if (ImGui::Button("Clone")) {
            DexCmd c; c.type = DexCmd::CloneGO; c.targetGo = g_dex.selectedGo;
            g_dex.cmdQueue.push_back(c);
        }
        ImGui::SameLine();
        if (ImGui::Button("Destroy")) {
            DexCmd c; c.type = DexCmd::DestroyGO; c.targetGo = g_dex.selectedGo;
            g_dex.cmdQueue.push_back(c);
        }

        if (ImGui::InputText("Name", g_renameBuf, sizeof(g_renameBuf), ImGuiInputTextFlags_EnterReturnsTrue)) {
            DexCmd c; c.type = DexCmd::SetName; c.targetGo = g_dex.selectedGo; c.sVal = g_renameBuf;
            g_dex.cmdQueue.push_back(c);
        }
        if (ImGui::InputText("Tag", g_tagBuf, sizeof(g_tagBuf), ImGuiInputTextFlags_EnterReturnsTrue)) {
            DexCmd c; c.type = DexCmd::SetTag; c.targetGo = g_dex.selectedGo; c.sVal = g_tagBuf;
            g_dex.cmdQueue.push_back(c);
        }
        if (ImGui::InputInt("Layer", &g_dex.selLayer)) {
            DexCmd c; c.type = DexCmd::SetLayer; c.targetGo = g_dex.selectedGo; c.iVal = g_dex.selLayer;
            g_dex.cmdQueue.push_back(c);
        }

        ImGui::Separator();
        if (ImGui::CollapsingHeader("Transform", ImGuiTreeNodeFlags_DefaultOpen)) {
            if (ImGui::DragFloat3("Position", &g_dex.selPos.x, 0.1f)) {
                DexCmd c; c.type = DexCmd::SetPos; c.targetGo = g_dex.selectedGo; c.vVal = g_dex.selPos;
                g_dex.cmdQueue.push_back(c);
            }
            if (ImGui::DragFloat3("Rotation", &g_dex.selEuler.x, 0.5f)) {
                DexCmd c; c.type = DexCmd::SetEuler; c.targetGo = g_dex.selectedGo; c.vVal = g_dex.selEuler;
                g_dex.cmdQueue.push_back(c);
            }
            if (ImGui::DragFloat3("Scale", &g_dex.selScale.x, 0.05f)) {
                DexCmd c; c.type = DexCmd::SetScale; c.targetGo = g_dex.selectedGo; c.vVal = g_dex.selScale;
                g_dex.cmdQueue.push_back(c);
            }
        }

        ImGui::Separator();
        ImGui::Text("Components (%d)", (int)g_dex.selComponents.size());
        for (int ci = 0; ci < (int)g_dex.selComponents.size(); ++ci) {
            auto& comp = g_dex.selComponents[ci];
            ImGui::PushID(ci);
            if (ImGui::CollapsingHeader(comp.className.c_str())) {
                if (comp.isBehaviour && ImGui::Checkbox("Enabled", &comp.enabled)) {
                    DexCmd c; c.type = DexCmd::SetCompEnabled; c.targetComp = comp.ptr; c.bVal = comp.enabled;
                    g_dex.cmdQueue.push_back(c);
                }
                if (comp.isTmpText) {
                    static char tbuf[256] = {};
                    snprintf(tbuf, sizeof(tbuf), "%s", comp.tmpText.c_str());
                    if (ImGui::InputText("TMP Text", tbuf, sizeof(tbuf), ImGuiInputTextFlags_EnterReturnsTrue)) {
                        comp.tmpText = tbuf;
                        DexCmd c; c.type = DexCmd::SetTmpText; c.targetComp = comp.ptr; c.sVal = tbuf;
                        g_dex.cmdQueue.push_back(c);
                    }
                }
                for (int fi = 0; fi < (int)comp.fields.size(); ++fi) {
                    auto& f = comp.fields[fi];
                    ImGui::PushID(fi);
                    if (f.il2cppType == 2) {
                        if (ImGui::Checkbox(f.name.c_str(), &f.bVal)) {
                            DexCmd c; c.type = DexCmd::SetFieldVal; c.targetComp = comp.ptr; c.rawField = f.rawField;
                            c.fieldType = 2; c.bVal = f.bVal;
                            g_dex.cmdQueue.push_back(c);
                        }
                    } else if (f.il2cppType == 8 || f.il2cppType == 9) {
                        if (ImGui::DragInt(f.name.c_str(), &f.iVal)) {
                            DexCmd c; c.type = DexCmd::SetFieldVal; c.targetComp = comp.ptr; c.rawField = f.rawField;
                            c.fieldType = f.il2cppType; c.iVal = f.iVal;
                            g_dex.cmdQueue.push_back(c);
                        }
                    } else if (f.il2cppType == 0x0C) {
                        if (ImGui::DragFloat(f.name.c_str(), &f.fVal, 0.05f)) {
                            DexCmd c; c.type = DexCmd::SetFieldVal; c.targetComp = comp.ptr; c.rawField = f.rawField;
                            c.fieldType = 0x0C; c.fVal = f.fVal;
                            g_dex.cmdQueue.push_back(c);
                        }
                    } else if (f.il2cppType == 0x0E) {
                        ImGui::Text("%s = \"%s\"", f.name.c_str(), f.sVal.c_str());
                    }
                    ImGui::PopID();
                }
            }
            ImGui::PopID();
        }
    }
    ImGui::EndChild();
    ImGui::End();
}

void DexExplorer::RenderGizmoOverlay() {
    std::lock_guard<std::mutex> lock(g_dex.mtx);
    if (!g_dex.gizmoVisible || g_dex.gizmoMode == GizmoMode::None || !g_dex.selectedGo || !g_dex.selAlive)
        return;

    ImDrawList* dl = ImGui::GetBackgroundDrawList();
    ImVec2 o = g_dex.gizmoOrigin;
    ImVec2 ends[3]  = { g_dex.gizmoEndX, g_dex.gizmoEndY, g_dex.gizmoEndZ };
    ImU32  cols[3]  = { IM_COL32(255, 65, 65, 255), IM_COL32(65, 255, 85, 255), IM_COL32(65, 145, 255, 255) };
    const char* lbl[3] = { "X", "Y", "Z" };

    ImVec2 mouse = ImGui::GetIO().MousePos;
    bool mouseDown = ImGui::IsMouseDown(ImGuiMouseButton_Left);
    bool mouseClicked = ImGui::IsMouseClicked(ImGuiMouseButton_Left);

    if (!mouseDown) g_dex.activeAxis = -1;

    for (int a = 0; a < 3; ++a) {
        dl->AddLine(o, ends[a], cols[a], 3.0f);
        dl->AddCircleFilled(ends[a], 7.0f, cols[a]);
        dl->AddText(ImVec2(ends[a].x + 8.0f, ends[a].y - 6.0f), cols[a], lbl[a]);

        float dx = mouse.x - ends[a].x;
        float dy = mouse.y - ends[a].y;
        if (mouseClicked && (dx * dx + dy * dy <= 16.0f * 16.0f)) {
            g_dex.activeAxis = a;
        }
    }

    if (mouseDown && g_dex.activeAxis >= 0 && g_dex.activeAxis < 3) {
        int a = g_dex.activeAxis;
        ImVec2 dir(ends[a].x - o.x, ends[a].y - o.y);
        float len = sqrtf(dir.x * dir.x + dir.y * dir.y);
        if (len > 1.0f) {
            ImVec2 delta = ImGui::GetIO().MouseDelta;
            float proj = (delta.x * (dir.x / len) + delta.y * (dir.y / len)) * 0.03f;
            if (fabsf(proj) > 0.0001f) {
                if (g_dex.gizmoMode == GizmoMode::Move) {
                    if (a == 0) g_dex.selPos.x += proj;
                    if (a == 1) g_dex.selPos.y += proj;
                    if (a == 2) g_dex.selPos.z += proj;
                    DexCmd c; c.type = DexCmd::SetPos; c.targetGo = g_dex.selectedGo; c.vVal = g_dex.selPos;
                    g_dex.cmdQueue.push_back(c);
                } else if (g_dex.gizmoMode == GizmoMode::Scale) {
                    if (a == 0) g_dex.selScale.x = fmaxf(0.05f, g_dex.selScale.x + proj);
                    if (a == 1) g_dex.selScale.y = fmaxf(0.05f, g_dex.selScale.y + proj);
                    if (a == 2) g_dex.selScale.z = fmaxf(0.05f, g_dex.selScale.z + proj);
                    DexCmd c; c.type = DexCmd::SetScale; c.targetGo = g_dex.selectedGo; c.vVal = g_dex.selScale;
                    g_dex.cmdQueue.push_back(c);
                }
            }
        }
    }
}
