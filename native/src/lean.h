// lean.h — визуальные наклоны Q/E. Камера смещается вбок; капсула игрока
// НЕ двигается: ноль проблем с физикой, хитбоксами и Survival-механиками.
#pragma once
namespace hmd::lean {
        void InstallInputSink();  // F4SEPlugin_Load
        void Tick();              // PerFrameTick
        void SetEnabled(bool a_enable);
        void ResetState();        // при загрузке сейва
}
