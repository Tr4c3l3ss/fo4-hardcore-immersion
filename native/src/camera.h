// camera.h — BodyCAM-связка «оружие ведёт, камера догоняет» + подъём к глазам.
#pragma once
namespace hmd::camera {
        void Tick();        // вызывается из PerFrameTick (render thread)
        void ResetState();  // при загрузке сейва / смене вида
}
