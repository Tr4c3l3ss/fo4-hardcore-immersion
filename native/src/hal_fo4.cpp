#include "hal_fo4.h"
#include "log.h"

namespace hmd::hal {

        bool PlayerAliveAndPlaying()
        {
                auto* ui = RE::UI::GetSingleton();
                if (!ui || ui->IsMenuOpen("MainMenu"sv)) return false;
                auto* pc = RE::PlayerCharacter::GetSingleton();
                return pc && !pc->IsDead(false);
        }

        // ... InFirstPerson, FindFPWeaponNode без изменений

        bool GetWeaponYawPitch(RE::NiAVObject* a_node, float& yaw, float& pitch)
        {
                if (!a_node) return false;
                const RE::NiMatrix3& R = a_node->world.rotate;
                const RE::NiPoint3 dir = R * RE::NiPoint3{ 1.f, 0.f, 0.f }; // operator* есть
                yaw   = std::atan2(dir.y, dir.x);
                pitch = std::asin(std::clamp(dir.z, -1.f, 1.f));
                return true;
        }

        void WriteCameraPose(const Pose& pose)
        {
                // ...
                RE::NiMatrix3 R;
                // NiPoint4 имеет operator[], но можно использовать entry[i][j]
                R.entry[0][0] = cy * cp;   R.entry[0][1] = -sy;          R.entry[0][2] = cy * sp;
                R.entry[1][0] = sy * cp;   R.entry[1][1] =  cy;          R.entry[1][2] = sy * sp;
                R.entry[2][0] = -sp;       R.entry[2][1] =  0.f;         R.entry[2][2] = cp;
                w.rotate = R;
                w.translate = pose.pos;
        }

        float CarriedWeight()
        {
                auto* pc = RE::PlayerCharacter::GetSingleton();
                if (!pc) return 0.f;
                return pc->GetTotalCarryWeight(); // наследуется от Actor, существует
        }

        bool PushHudState(bool a_inPA, int a_paModel, float a_hp01, float a_fatigue01)
        {
                auto* ui = RE::UI::GetSingleton();
                if (!ui) return false;
                auto menu = ui->GetMenu("HUDMenu"sv);
                if (!menu) return false;
                auto movie = menu->uiMovie;
                if (!movie) return false;

                RE::GFxValue args[4]; // RE::GFxValue, не Scaleform::GFx::Value
                args[0].SetBoolean(a_inPA);
                args[1].SetNumber(static_cast<double>(a_paModel));
                args[2].SetNumber(static_cast<double>(a_hp01));
                args[3].SetNumber(static_cast<double>(a_fatigue01));
                movie->Invoke("HMD_OnState", nullptr, args, 4); // Movie::Invoke существует
                return true;
        }
}
