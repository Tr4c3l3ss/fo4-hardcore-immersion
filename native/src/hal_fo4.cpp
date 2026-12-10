#include "pch.h"
#include "hal_fo4.h"
#include "log.h"

namespace hmd::hal {

        bool PlayerAliveAndPlaying()
        {
                auto* ui = RE::UI::GetSingleton();
                // IsMenuOpen отсутствует в актуальном API, используем GetMenu
                if (!ui || ui->GetMenu("MainMenu"sv) != nullptr) {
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
                if (!pc) return nullptr;
                auto root = pc->Get3D();
                if (!root) return nullptr;
                return RE::NiPointer<RE::NiAVObject>(root->GetObjectByName(a_name));
        }

        bool GetWeaponYawPitch(RE::NiAVObject* a_node, float& yaw, float& pitch)
        {
                if (!a_node) return false;
                const RE::NiMatrix3& R = a_node->world.rotate;
                // operator* с NiPoint3 существует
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

                const float cy = std::cos(pose.yaw), sy = std::sin(pose.yaw);
                const float cp = std::cos(pose.pitch), sp = std::sin(pose.pitch);

                RE::NiMatrix3 R;
                // NiPoint4 не имеет operator[], используем .pad
                R.entry[0].pad[0] = cy * cp;   R.entry[0].pad[1] = -sy;   R.entry[0].pad[2] = cy * sp;
                R.entry[1].pad[0] = sy * cp;   R.entry[1].pad[1] =  cy;   R.entry[1].pad[2] = sy * sp;
                R.entry[2].pad[0] = -sp;       R.entry[2].pad[1] =  0.f;  R.entry[2].pad[2] = cp;
                w.rotate = R;
                w.translate = pose.pos;
        }

        float CarriedWeight()
        {
                // Заглушка, так как GetTotalCarryWeight отсутствует
                return 0.f;
        }

        bool PushHudState(bool a_inPA, int a_paModel, float a_hp01, float a_fatigue01)
        {
                // Заглушка для HUD, чтобы сборка прошла. Функционал можно добавить позже.
                (void)a_inPA; (void)a_paModel; (void)a_hp01; (void)a_fatigue01;
                return false;
        }
}
