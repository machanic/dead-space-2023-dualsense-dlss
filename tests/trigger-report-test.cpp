#include "DualsenseMod.cpp"
#include "DS5_Output.h"
#include <array>
#include <cassert>
#include <cstring>
#include <set>

void __fastcall OriginalWeaponUpdate(int64_t, int64_t, int64_t, int64_t) {}

void Equip(int id) {
    alignas(8) std::array<uint8_t, 0x500> state{};
    alignas(8) std::array<uint8_t, 0x20> destination{};
    auto pointer = state.data();
    std::memcpy(state.data() + 0x4E4, &id, sizeof id);
    std::memcpy(destination.data() + 0x18, &pointer, sizeof pointer);
    DualsenseMod::ApplyWeaponState_Hook(0, 0, reinterpret_cast<int64_t>(destination.data()), 0);
    assert(g_currWeaponId.load() == id);
}

void Input(uint8_t l2, uint8_t r2) {
    DS5W::DS5InputState sample{};
    sample.leftTrigger = l2;
    sample.rightTrigger = r2;
    ProcessPhysicalInput(sample);
}

void AssertEffect(const NativeOutput::Effect& actual, const TriggerSetting& expected) {
    auto args = expected.extras;
    if (expected.isCustomTrigger) args.insert(args.begin(), static_cast<uint8_t>(expected.mode));
    assert(actual.profile == (expected.isCustomTrigger ? TriggerProfile::Custom : expected.profile));
    assert(actual.args == args);
}

std::array<uint8_t, 11> Encode(const NativeOutput::Frame& frame) {
    DS5W::DS5OutputState output{};
    output.triggerSettingEnabled = true;
    output.leftTriggerSetting.profile = frame.left.profile;
    output.leftTriggerSetting.extras = frame.left.args;
    output.rightTriggerSetting.profile = frame.right.profile;
    output.rightTriggerSetting.extras = frame.right.args;
    uint8_t report[78]{};
    __DS5W::Output::createHidOutputBuffer(report, &output);
    assert(report[0] == 0x0C && report[1] == 0);
    std::array<uint8_t, 11> right{};
    std::memcpy(right.data(), report + 0x0A, right.size());
    return right;
}

int main() {
    InitTriggerSettings();
    g_gameStarted = true;
    ApplyWeaponState_Original = OriginalWeaponUpdate;
    const std::array<const char*, 8> sameIds = {
        "Plasma Cutter", "Pulse Rifle", "Flamethrower", "Force Gun", "Line Gun", "Ripper", "Contact Beam", "Hand Cannon"
    };
    std::set<std::array<uint8_t,11>> rightPackets;
    for (int id = 0; id != static_cast<int>(sameIds.size()); ++id) {
        assert(g_Weapons[id] == sameIds[id]);
        Input(0, 0);
        Equip(id);
        const auto reference = g_TriggerSettings.at(sameIds[id]);
        AssertEffect(NativeOutput::Read().left, *reference.L2);
        Input(80, 0);
        auto frame = NativeOutput::Read();
        AssertEffect(frame.right, *reference.R2);
        rightPackets.insert(Encode(frame));
        g_HasAmmoInClip[id] = false;
        SendRightTrigger();
        assert(NativeOutput::Read().right.profile == TriggerProfile::GameCube);
        g_HasAmmoInClip[id] = true;
        Input(0, 0);
        assert(NativeOutput::Read().right.profile == TriggerProfile::Normal);
    }
    assert(rightPackets.size() == 8);

    Equip(0);
    Input(80, 0);
    Equip(6);
    AssertEffect(NativeOutput::Read().right, *g_TriggerSettings.at("Contact Beam").R2);
    Input(80, 255);
    g_R2FullPressStart[0] = GetTickCount64() - 502;
    Input(80, 255);
    AssertEffect(NativeOutput::Read().right, *g_TriggerSettings.at("ContactBeamActive").R2);
    Input(80, 30);
    AssertEffect(NativeOutput::Read().right, *g_TriggerSettings.at("Contact Beam").R2);
    Input(0, 0);

    Equip(5);
    SendLeftTrigger("RipperWithSaw");
    AssertEffect(NativeOutput::Read().left, *g_TriggerSettings.at("RipperWithSaw").L2);
    ResetAdaptiveTriggers();
    assert(NativeOutput::Read().left.profile == TriggerProfile::Normal);
    assert(NativeOutput::Read().right.profile == TriggerProfile::Normal);
    return 0;
}
