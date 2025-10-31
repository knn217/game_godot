#pragma once

#include <cstdint>
#include <string>
#include <algorithm>
#include <bit>

#include <godot_cpp/classes/global_constants.hpp>

#include "singleton/singleton.h"
#include "bidirectional_map.hpp"
#include "input_data.h"

/*
For clarity, we will separate the device/key into Physical and Virtual
- Physical: the input at raw layer (device code, key code)
- Virtual: the input proccessed at InputManager layer (Device index, key code, player index, input control)
*/
//-------------------------------------------------------------------------
using InputPlay = std::pair<PlayerIndex, InputControl>;
//-------------------------------------------------------------------------
using DeviceVirt = std::int8_t;
using DevicePhys = std::int32_t;
using DeviceReader = BiMap<DevicePhys, DeviceVirt>;
//-------------------------------------------------------------------------
using KeyPhys = godot::Key;
using KeyVirt = KeyPhys;
using InputVirt = std::pair<DeviceVirt, KeyVirt>;
using InputReader = BiMap<InputVirt, InputPlay>;
//-------------------------------------------------------------------------
using InputToggle = std::uint16_t;

class InputManager : public Singleton<InputManager>
{
public:
    InputManager(){}
    ~InputManager(){}

    DeviceVirt getWaitDevice(){ return (this->mWaitDeviceVirt); }
    InputPlay getWaitInput(){ return (this->mWaitInputPlay); }

    void toggleWaitDevice(DeviceVirt dev_virt){ this->mWaitDeviceVirt = dev_virt; }
    void toggleWaitDevice(std::uint8_t dev_virt){ this->mWaitDeviceVirt = (DeviceVirt)dev_virt; }
    void toggleWaitInput(PlayerIndex player_idx, InputControl input){ this->mWaitInputPlay = InputPlay(player_idx, input); }
    void toggleWaitInput(std::uint8_t player_idx, std::uint8_t input){ this->mWaitInputPlay = InputPlay((PlayerIndex)player_idx, (InputControl)input); }
    void clearWaitDevice(){ this->mWaitDeviceVirt = -1; }
    void clearWaitInput(){ this->mWaitInputPlay = InputPlay(e_pn, e_input_key_n); }
    void setInputActive(std::uint8_t index, bool value){ this->mInputActive[index] = value; }
    bool configDevice(const DevicePhys& dev_phys);
    bool configInput(const DevicePhys& dev_phys, const KeyPhys& key_phys);

    void physInputOn(const DevicePhys& dev_phys, const KeyPhys& key_phys);
    void physInputOff(const DevicePhys& dev_phys, const KeyPhys& key_phys);

    InputToggle getToggleInput(std::uint8_t index) { return (this->mToggleInput[index]); }
    InputAligned getInternalInput(std::uint8_t index) { return (this->mInternalInput[index]); }
    InputCompressed getSendInput(std::uint8_t index) { return (this->mSendInput[index]); }
    std::string getDebugStr(PlayerIndex index);

    DeviceVirt devicePhys2Virt(DevicePhys phys){ return (this->mDeviceReader.get_safe_value(phys)); }
    DevicePhys deviceVirt2Phys(DeviceVirt virt){ return (this->mDeviceReader.get_safe_key(virt)); }
    DevicePhys deviceVirt2Phys(std::uint8_t virt){ return (this->deviceVirt2Phys((DeviceVirt)virt)); }
    InputPlay inputVirt2Play(InputVirt virt){ return (this->mInputReader.get_safe_value(virt)); }
    InputVirt inputPlay2Virt(InputPlay play){ return (this->mInputReader.get_safe_key(play)); }
    InputVirt inputPlay2Virt(PlayerIndex index, InputControl control){ return (this->mInputReader.get_safe_key(InputPlay(index, control))); }
    InputVirt inputPlay2Virt(std::uint8_t index, std::uint8_t control){ return (this->mInputReader.get_safe_key(InputPlay((PlayerIndex)index, (InputControl)control))); }

    std::uint8_t getInput(std::uint8_t input, std::uint8_t index){ return this->extractBits(this->mToggleInput[index], 1, input); }
    const DeviceReader& getDeviceReader(){ return this->mDeviceReader; }
private:
    // const std::endian mEndian{ std::endian::native };
    InputData mInputData{};
    bool mInputActive[e_pn]{ false };
    InputToggle mToggleInput[e_pn]{ 0 }; // this class represent each button press as 1 bit, good for toggling by window DevicePhys but has no context.
    InputAligned mInternalInput[e_pn]{}; // this class is byte aligned, better for internal bit operations to find the context.
    InputCompressed mSendInput[e_pn]{}; // this class is only 2 bytes but carry the same context as InputAligned, better for sending than toggle input since we can skip finding context on the other end 
    // operation chart:
    // (window toggle input) -> (find context) -> (compress) -> (send over connection) -> (DevicePhys conntext on other end)

    // PlayerIndex mCurrPlayerIdx{ e_pn }; // use a current index since input is DevicePhysd by 1 thread

    // Waiting members for input config
    DeviceVirt mWaitDeviceVirt{ -1 };
    InputPlay mWaitInputPlay{ InputPlay(e_pn, e_input_key_n) };

    // Reader members for physical <--> virtual conversion
    DeviceReader mDeviceReader{ DeviceReader() };
    InputReader mInputReader{ InputReader() };

    void updateSendFromToggle(PlayerIndex index);
    void updateInternalFromSend(PlayerIndex index);
    void toggleInputOn(const DevicePhys& dev_phys, const KeyPhys& key_phys);
    void toggleInputOff(const DevicePhys& dev_phys, const KeyPhys& key_phys);

    inline std::uint8_t extractBits(std::uint16_t number, std::uint8_t size, std::uint8_t pos){ return (((1 << size) - 1) & (number >> pos)); }
};
