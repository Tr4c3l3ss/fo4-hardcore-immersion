// inertia.h — пружинная инерция FP-оружия (референс: FP Gunplay Overhaul).
#pragma once
namespace hmd::inertia {
        void Tick();
        void ResetState(); // при загрузке сейва / смене оружия
}
