// ============================================================================
// hal_fo4.h — единственный слой прямого контакта с движком.
// ============================================================================
#pragma once
#include "pch.h"

namespace hmd::hal {
        struct Pose {
                RE::NiPoint3 pos{ 0.f, 0.f, 0.f };
                float yaw = 0.f;    // вокруг Z
                float pitch = 0.f;  // вверх/вниз
        };

        bool        InFirstPerson();               // игрок в FP-виде?
        bool        PlayerAliveAndPlaying();       // не в меню/не мёртв
        RE::NiPointer<RE::NiAVObject> FindFPWeaponNode(const char* a_name);
        bool        GetWeaponYawPitch(RE::NiAVObject* a_node, float& yaw, float& pitch);
        bool        ReadCameraPose(Pose& a_out);
        void        WriteCameraPose(const Pose& a_pose);
        float       CarriedWeight();

        bool        PushHudState(bool a_inPA, int a_paModel, float a_hp01, float a_fatigue01);
}
