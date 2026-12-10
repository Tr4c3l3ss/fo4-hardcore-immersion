// ============================================================================
// hal_fo4.cpp — ВСЕ точки контакта с движком собраны здесь.
// Каждая помечена [verify]: при первой CI-сборке сверяем сигнатуры с
// актуальной CommonLibF4 (ветка ng) и правим только этот файл.
// ============================================================================
#include "hal_fo4.h"
#include "log.h"

namespace hmd::hal {

        bool PlayerAliveAndPlaying()
        {
                auto* ui = RE::UI::GetSingleton();                       // [verify]
                if (!ui || ui->IsMenuOpen("MainMenu") || ui->gamePauseActive) {  // [verify]
                        return false;
                }
                auto* pc = RE::PlayerCharacter::GetSingleton();          // [verify]
                return pc && !pc->IsDead();
        }

        bool InFirstPerson()
        {
                auto* cam = RE::PlayerCamera::GetSingleton();            // [verify]
                if (!cam) {
                        return false;
                }
                // [verify] FO4: FirstPersonState унаследован от TESCameraState;
                // проверка типа через колл или GetState()->GetType().
                return cam->currentState && cam->currentState->GetType() == RE::FirstPersonState::TYPE;
        }

        NiPointer<RE::NiAVObject> FindFPWeaponNode(const char* a_name)
        {
                auto* pc = RE::PlayerCharacter::GetSingleton();          // [verify]
                if (!pc) {
                        return nullptr;
                }
                // [verify] Доступ к 3D от первого лица. Вариант через собственный
                // актор 1-й персоны; если в актуальной CommonLibF4 поле называется
                // иначе — поправить доступ, остальной код не меняется.
                auto root = pc->Get3D();                                 // [verify]
                if (!root) {
                        return nullptr;
                }
                auto node = root->GetObjectByName(a_name);               // [verify] NiAVObject::GetObjectByName
                return NiPointer<RE::NiAVObject>(node);
        }

        bool GetWeaponYawPitch(RE::NiAVObject* a_node, float& yaw, float& pitch)
        {
                if (!a_node) {
                        return false;
                }
                // Оружие смотрит вдоль +X локальной оси ноды. Берём мировое
                // направление ствола и переводим в yaw/pitch.
                const RE::NiMatrix3& R = a_node->world.rotate;           // [verify]
                const RE::NiPoint3 dir = R * RE::NiPoint3{ 1.f, 0.f, 0.f };
                yaw   = std::atan2(dir.y, dir.x);
                pitch = std::asin(std::clamp(dir.z, -1.f, 1.f));
                return true;
        }

        bool ReadCameraPose(Pose& out)
        {
                auto* cam = RE::PlayerCamera::GetSingleton();            // [verify]
                if (!cam || !cam->cameraRoot) {                          // [verify]
                        return false;
                }
                const auto& w = cam->cameraRoot->world;                  // [verify]
                out.pos = w.translate;
                // Раскладываем матрицу на yaw/pitch (roll FP-камеры в FO4 = 0).
                const RE::NiMatrix3& R = w.rotate;
                const RE::NiPoint3 fwd = R * RE::NiPoint3{ 0.f, 1.f, 0.f };
                out.yaw   = std::atan2(fwd.y, fwd.x);
                out.pitch = std::asin(std::clamp(fwd.z, -1.f, 1.f));
                return true;
        }

        void WriteCameraPose(const Pose& pose)
        {
                auto* cam = RE::PlayerCamera::GetSingleton();            // [verify]
                if (!cam || !cam->cameraRoot) {                          // [verify]
                        return;
                }
                auto& w = cam->cameraRoot->world;                        // [verify]

                // Поворот: сначала pitch вокруг X, потом yaw вокруг Z.
                const float cy = std::cos(pose.yaw), sy = std::sin(pose.yaw);
                const float cp = std::cos(pose.pitch), sp = std::sin(pose.pitch);
                RE::NiMatrix3 R;                                         // [verify] — сборка матрицы
                R.entry[0][0] = cy * cp;   R.entry[0][1] = -sy;          R.entry[0][2] = cy * sp;
                R.entry[1][0] = sy * cp;   R.entry[1][1] =  cy;          R.entry[1][2] = sy * sp;
                R.entry[2][0] = -sp;       R.entry[2][1] =  0.f;         R.entry[2][2] = cp;
                w.rotate = R;
                w.translate = pose.pos;
        }

        float CarriedWeight()
        {
                auto* pc = RE::PlayerCharacter::GetSingleton();          // [verify]
                if (!pc) {
                        return 0.f;
                }
                return pc->GetTotalItemWeight();                         // [verify]
        }

        bool PushHudState(bool a_inPA, int a_paModel, float a_hp01, float a_fatigue01)
        {
                auto* ui = RE::UI::GetSingleton();                       // [verify]
                if (!ui) {
                        return false;
                }
                auto view = ui->GetMenu<RE::IMenu>("HUDMenu");           // [verify]
                if (!view) {
                        return false;
                }
                auto movie = view->uiMovie;                              // [verify]
                if (!movie) {
                        return false;
                }
                // Вызов в SWF: HMD_OnState(inPA, paModel, hp01, fatigue01)
                RE::GFx::Value args[4];                                  // [verify] GFx::Value
                args[0].SetBoolean(a_inPA);
                args[1].SetNumber(static_cast<double>(a_paModel));
                args[2].SetNumber(static_cast<double>(a_hp01));
                args[3].SetNumber(static_cast<double>(a_fatigue01));
                movie->Invoke("HMD_OnState", nullptr, args, 4);          // [verify]
                return true;
        }
}
