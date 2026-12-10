#include "pch.h"        // Обязательно первым
#include "papyrus.h"
#include "settings.h"
#include "state.h"
#include "lean.h"
#include "camera.h"
#include "inertia.h"
#include "log.h"

namespace hmd::papyrus {
        void Register()
        {
                // Заглушка для Papyrus, чтобы сборка прошла. API требует уточнения.
                LOG("papyrus registration skipped (pending API)");
        }
}
