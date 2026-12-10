namespace {
        int32_t GetVersion(RE::StaticFunctionTag*) { return kVersion; } // RE::StaticFunctionTag
        void ReloadSettings(RE::StaticFunctionTag*) { Settings::Reload(); }
        // ... остальные с RE::StaticFunctionTag
}

void Register()
{
        auto* pi = F4SE::GetPapyrusInterface();
        if (!pi) return;
        pi->Register([](RE::BSScript::IVirtualMachine* vm) {
                vm->RegisterFunction("GetVersion"sv, "HMD_F4SE"sv, GetVersion); // string_view
                vm->RegisterFunction("ReloadSettings"sv, "HMD_F4SE"sv, ReloadSettings);
                // ...
                return true;
        });
}
