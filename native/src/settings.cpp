#include "settings.h"
#include "log.h"

namespace hmd::Settings {
        Data g;

        const char* IniPath() { return "Data\\F4SE\\HMD_F4SE.ini"; }

        static int I(const char* sec, const char* key, int def) {
                return GetPrivateProfileIntA(sec, key, def, IniPath());
        }
        static float F(const char* sec, const char* key, float def) {
                char buf[64]{};
                GetPrivateProfileStringA(sec, key, "", buf, sizeof(buf), IniPath());
                float v = 0.f; int n = sscanf_s(buf, "%f", &v);
                return n == 1 ? v : def;
        }
        static std::string S(const char* sec, const char* key, const char* def) {
                char buf[128]{};
                GetPrivateProfileStringA(sec, key, def, buf, sizeof(buf), IniPath());
                return buf;
        }

        void Load()
        {
                g.enabled         = I("General", "bEnabled", 1) != 0;

                g.bodycamEnabled  = I("Camera", "bBodycamEnabled", 1) != 0;
                g.bcThresholdDeg  = F("Camera", "fBcThresholdDeg", 12.0f);
                g.bcFollowFactor  = F("Camera", "fBcFollowFactor", 0.55f);
                g.bcLerpRate      = F("Camera", "fBcLerpRate", 9.0f);
                g.headOffsetZ     = F("Camera", "fHeadOffsetZ", 0.0f);
                g.fpWeaponNode    = S("Camera", "sFPWeaponNode", "WeaponNode");

                g.leanEnabled     = I("Lean", "bLeanEnabled", 1) != 0;
                g.leanDistance    = F("Lean", "fLeanDistance", 22.0f);
                g.leanRollDeg     = F("Lean", "fLeanRollDeg", 4.0f);
                g.leanSpeed       = F("Lean", "fLeanSpeed", 10.0f);
                g.leanDipZ        = I("Lean", "bLeanDipZ", 1) != 0;

                g.inertiaEnabled  = I("Inertia", "bInertiaEnabled", 1) != 0;
                g.inertiaGain     = F("Inertia", "fInertiaGain", 1.6f);
                g.inertiaStiff    = F("Inertia", "fInertiaStiff", 140.0f);
                g.inertiaDamp     = F("Inertia", "fInertiaDamp", 16.0f);
                g.inertiaMaxDeg   = F("Inertia", "fInertiaMaxDeg", 7.0f);

                g.hudPush         = I("Hud", "bHudPush", 1) != 0;
                LOG("settings loaded");
        }

        void Reload()
        {
                Load();
                LOG("settings reloaded from Papyrus");
        }
}
