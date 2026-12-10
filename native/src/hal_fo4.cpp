// ============================================================================
// hal_fo4.cpp — ВСЕ точки контакта с движком собраны здесь.
// ============================================================================
#include "hal_fo4.h"
#include "log.h"

namespace hmd::hal {

        bool PlayerAliveAndPlaying()
        {
                auto* ui = RE::UI::GetSingleton();
                if (!ui || ui->IsMenuOpen("MainMenu"sv)) {
                        return false;
                }
                auto* pc = RE::PlayerCharacter::GetSingleton();
                return pc && !pc->IsDead(false); // false = проверять смерть даже для essential
        }

        bool InFirstPerson()
        {
                auto* cam = RE::PlayerCamera::GetSingleton();
                if (!cam || !cam->currentState) {
                        return false;
                }
                return cam->currentState->id.get() == RE::CameraState::kFirstPerson;
        }

        RE::NiPointer<RE::NiAVObject> FindFPWeaponNode(const char* a_name)
        {
                auto* pc = RE::PlayerCharacter::GetSingleton();
                if (!pc) {
                        return nullptr;
                }
                auto root = pc->Get3D();
                if (!root) {
                        return nullptr;
                }
                auto node = root->GetObjectByName(a_name);
                return RE::NiPointer<RE::NiAVObject>(node);
        }

        bool GetWeaponYawPitch(RE::NiAVObject* a_node, float& yaw, float& pitch)
        {
                if (!a_node) {
                        return false;
                }
                const RE::NiMatrix3& R = a_node->world.rotate;
                const RE::NiPoint3 dir = R * RE::NiPoint3{ 1.f, 0.f, 0.f };
                yaw   = std::atan2(dir.y, dir.x);
                pitch = std::asin(std::clamp(dir.z, -1.f, 1.f));
                return true;
        }

        bool ReadCameraPose(Pose& out)
        {
                auto* cam = RE::PlayerCamera::GetSingleton();
                if (!cam || !cam->cameraRoot) {
                        return false;
                }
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
                if (!cam || !cam->cameraRoot) {
                        return;
                }
                auto& w = cam->cameraRoot->world;

                const float cy = std::cos(pose.yaw), sy = std::sin(pose.yaw);
                const float cp = std::cos(pose.pitch), sp = std::sin(pose.pitch);
                RE::NiMatrix3 R;
                R.entry[0][0] = cy * cp;   R.entry[0][1] = -sy;          R.entry[0][2] = cy * sp;
                R.entry[1][0] = sy * cp;   R.entry[1][1] =  cy;          R.entry[1][2] = sy * sp;
                R.entry[2][0] = -sp;       R.entry[2][1] =  0.f;         R.entry[2][2] = cp;
                w.rotate = R;
                w.translate = pose.pos;
        }

        float CarriedWeight()
        {
                auto* pc = RE::PlayerCharacter::GetSingleton();
                if (!pc) {
                        return 0.f;
                }
                return pc->GetWeight(); // или GetInventory() для ручного подсчёта
        }

        bool PushHudState(bool a_inPA, int a_paModel, float a_hp01, float a_fatigue01)
        {
                auto* ui = RE::UI::GetSingleton();
                if (!ui) {
                        return false;
                }
                auto menu = ui->GetMenu("HUDMenu"sv);
                if (!menu) {
                        return false;
                }
                auto movie = menu->uiMovie;
                if (!movie) {
                        return false;
                }
                RE::Scaleform::GFx::Value args[4];
                args[0].SetBoolean(a_inPA);
                args[1].SetNumber(static_cast<double>(a_paModel));
                args[2].SetNumber(static_cast<double>(a_hp01));
                args[3].SetNumber(static_cast<double>(a_fatigue01));
                movie->Invoke("HMD_OnState", nullptr, args, 4);
                return true;
        }
}
