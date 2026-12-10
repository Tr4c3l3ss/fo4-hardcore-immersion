class LeanInputSink : public RE::BSTEventSink<RE::InputEvent*> {
public:
        RE::BSEventNotifyControl ProcessEvent(
                RE::InputEvent* const* a_event, // правильная сигнатура для InputEvent*
                RE::BSTEventSource<RE::InputEvent*>*) override
        {
                if (!Settings::g.leanEnabled || !g_enabled) {
                        return RE::BSEventNotifyControl::kContinue;
                }
                for (auto e = *a_event; e; e = e->next) { // разыменовываем указатель на указатель
                        if (e->eventType.get() != RE::INPUT_EVENT_TYPE::kButton) continue;
                        auto* btn = e->AsButtonEvent(); // метод существует
                        if (!btn) continue;
                        const auto code = btn->idCode;
                        if (code == DIK_Q) g_qHeld = btn->IsPressed(); // IsPressed существует
                        else if (code == DIK_E) g_eHeld = btn->IsPressed();
                }
                return RE::BSEventNotifyControl::kContinue;
        }
};

void InstallInputSink()
{
        auto* mgr = RE::BSInputDeviceManager::GetSingleton();
        if (mgr) {
                mgr->AddEventSink(&g_sink); // метод существует
                LOG("lean input sink installed");
        }
}

bool LeanAllowed()
{
        auto* pc = RE::PlayerCharacter::GetSingleton();
        if (!pc) return false;
        return hal::PlayerAliveAndPlaying() &&
               !RE::UI::GetSingleton()->IsMenuOpen("DialogueMenu"sv);
}
