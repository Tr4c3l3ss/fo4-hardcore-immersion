// hal_fo4.cpp — ВСЕ точки контакта с движком собраны здесь.
// Сигнатуры сверены с заголовками CommonLibF4 (ветка community):
//   UI::GetMenuOpen (IsMenuOpen в этой ветке нет), Actor::IsDead(bool),
//   TESCameraState::id — stl::enumeration (.get()),
//   NiMatrix3::entry[i] — NiPoint4, доступ через .pt[j]
//   (NiPoint4 НЕ имеет operator[] — см. RE/NetImmerse/NiPoint4.h),
//   NiMatrix3::operator*(NiPoint3), NiAVObject::GetObjectByName(BSFixedString).
#include "pch.h"
#include "hal_fo4.h"
#include "log.h"

namespace hmd::hal {

        bool PlayerAliveAndPlaying()
        {
                auto* ui = RE::UI::GetSingleton();
                if (!ui || ui->GetMenuOpen("MainMenu"sv) || ui->GetMenuOpen("PauseMenu"sv)) {
                        return false;
                }
                auto* pc = RE::PlayerCharacter::GetSingleton();
                return pc && !pc->IsDead(false);  // Actor::IsDead(bool a_notEssential)
        }

        bool InFirstPerson()
        {
                auto* cam = RE::PlayerCamera::GetSingleton();
                if (!cam || !cam->currentState) return false;
                // TESCameraState::id — stl::enumeration<CameraState, std::uint32_t>
                return cam->currentState->id.get() == RE::CameraState::kFirstPerson;
        }

        RE::NiPointer<RE::NiAVObject> FindFPWeaponNode(const char* a_name)
        {
                auto* pc = RE::PlayerCharacter::GetSingleton();
                if (!pc) return nullptr;
                auto root = pc->Get3D();  // NiAVObject* Get3D() const
                if (!root) return nullptr;
                return RE::NiPointer<RE::NiAVObject>(root->GetObjectByName(a_name));
        }

        bool GetWeaponYawPitch(RE::NiAVObject* a_node, float& yaw, float& pitch)
        {
                if (!a_node) return false;
                const RE::NiMatrix3& R = a_node->world.rotate;
                // NiMatrix3::operator*(const NiPoint3&) — проверен
                const RE::NiPoint3 dir = R * RE::NiPoint3{ 1.f, 0.f, 0.f };
                yaw   = std::atan2(dir.y, dir.x);
                pitch = std::asin(std::clamp(dir.z, -1.f, 1.f));
                return true;
        }

        bool ReadCameraPose(Pose& out)
        {
                auto* cam = RE::PlayerCamera::GetSingleton();
                if (!cam || !cam->cameraRoot) return false;
                const auto& w = cam->cameraRoot->world;
                out.pos = w.translate;
                const RE::NiMatrix3& R = w.rotate;
                const RE::NiPoint3 fwd = R * RE::NiPoint3{ 0.f, 1.f, 0.f };
                out.yaw   = std::atan2(fwd.y, fwd.x);
                out.pitch = std::asin(std::clamp(fwd.z, -1.f, 1.f));
                return true;
        }

        void WriteCameraPose(const Pose& pose)
        {
                auto* cam = RE::PlayerCamera::GetSingleton();
                if (!cam || !cam->cameraRoot) return;
                auto& w = cam->cameraRoot->world;

                // Поворот: сначала pitch вокруг X, потом yaw вокруг Z.
                const float cy = std::cos(pose.yaw), sy = std::sin(pose.yaw);
                const float cp = std::cos(pose.pitch), sp = std::sin(pose.pitch);

                RE::NiMatrix3 R;
                // entry[i] — NiPoint4 (union { NiPoint4Struct v; float pt[4]; }):
                // доступ только через .pt[j] или .v.x — operator[] отсутствует.
                R.entry[0].pt[0] = cy * cp;  R.entry[0].pt[1] = -sy;  R.entry[0].pt[2] = cy * sp;
                R.entry[1].pt[0] = sy * cp;  R.entry[1].pt[1] =  cy;  R.entry[1].pt[2] = sy * sp;
                R.entry[2].pt[0] = -sp;      R.entry[2].pt[1] = 0.f; R.entry[2].pt[2] = cp;
                w.rotate = R;
                w.translate = pose.pos;
        }

        float CarriedWeight()
        {
                // В горячем пути не используется (HUD-вес отложен на v2) — заглушка допустима.
                return 0.f;
        }

        bool PushHudState(bool, int, float, float)
        {
                // Реальный пуш делает scaleform.cpp (PushToHud):
                // UI::GetMenu("HUDMenu")->uiMovie->Invoke("HMD_OnState", ...) — интерфейсный мост.
                return false;
        }
}
