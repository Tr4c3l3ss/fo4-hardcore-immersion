namespace {
        bool OnSwfHello(RE::GFxMovieView* a_view, RE::GFxValue* a_root) // RE::GFxMovieView, RE::GFxValue
        {
                LOG("HUD SWF handshake received");
                state::hudDirty.store(true);
                return true;
        }
}

void RegisterScaleform()
{
        auto* si = F4SE::GetScaleformInterface();
        if (si) {
                // Порядок: callback, name
                si->Register(OnSwfHello, "HMD_Hello");
                LOG("scaleform fn registered");
        }
}
