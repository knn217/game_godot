#pragma once

#include <cstdint>
#include <string>
#include <algorithm>
#include <bit>

#include <godot_cpp/classes/global_constants.hpp>

#include "nlohmann/json.hpp"

#include "singleton/singleton.h"
#include "bidirectional_map.hpp"
#include "input_data.h"

//-------------------------------------------------------------------------
using InputPlay = std::pair<PlayerIndex, InputControl>;
//-------------------------------------------------------------------------
using DeviceID = std::int32_t;
using KeyID = godot::Key;
using InputVirt = std::pair<DeviceID, KeyID>;
using InputReader = BiMap<InputVirt, InputPlay>;
//-------------------------------------------------------------------------
using InputToggle = std::uint16_t;

class InputManager : public Singleton<InputManager>
{
public:
    InputManager(){}
    ~InputManager(){}

    InputPlay getWaitInput(){ return (this->mWaitInputPlay); }

    void toggleWaitInput(PlayerIndex player_idx, InputControl input){ this->mWaitInputPlay = InputPlay(player_idx, input); }
    void toggleWaitInput(std::uint8_t player_idx, std::uint8_t input){ this->mWaitInputPlay = InputPlay((PlayerIndex)player_idx, (InputControl)input); }
    void clearWaitInput(){ this->mWaitInputPlay = InputPlay(e_pn, e_input_key_n); }
    void setInputActive(std::uint8_t index, bool value){ this->mInputActive[index] = value; }
    bool configInput(const DeviceID& dev_id, const KeyID& key_id);

    void physInputOn(const DeviceID& dev_id, const KeyID& key_id);
    void physInputOff(const DeviceID& dev_id, const KeyID& key_id);

    bool saveConfig(std::string file_name);
    bool loadConfig(std::string file_name);

    InputToggle getToggleInput(std::uint8_t index) { return (this->mToggleInput[index]); }
    InputAligned getInternalInput(std::uint8_t index) { return (this->mInternalInput[index]); }
    InputCompressed getSendInput(std::uint8_t index) { return (this->mSendInput[index]); }
    std::string getDebugStr(PlayerIndex index);

    bool inputVirt2Play(InputPlay& ret, InputVirt virt){ ret = this->mInputReader.get_safe_value(virt); return this->mInputReader.has_key(virt); }
    bool inputVirt2Play(InputPlay& ret, DeviceID dev_id, KeyID key_id){ return (this->inputVirt2Play(ret, InputVirt(dev_id, key_id))); }
    bool inputPlay2Virt(InputVirt& ret, InputPlay play){ ret = this->mInputReader.get_safe_key(play); return this->mInputReader.has_value(play); }
    bool inputPlay2Virt(InputVirt& ret, PlayerIndex index, InputControl control){ return (this->inputPlay2Virt(ret, InputPlay(index, control))); }
    bool inputPlay2Virt(InputVirt& ret, std::uint8_t index, std::uint8_t control){ return (this->inputPlay2Virt(ret, InputPlay((PlayerIndex)index, (InputControl)control))); }

    std::uint8_t getInput(std::uint8_t input, std::uint8_t index){ return this->extractBits(this->mToggleInput[index], 1, input); }
private:
    // const std::endian mEndian{ std::endian::native };
    InputData mInputData{};
    bool mInputActive[e_pn]{ false };
    InputToggle mToggleInput[e_pn]{ 0 }; // this class represent each button press as 1 bit, good for toggling by window DeviceID but has no context.
    InputAligned mInternalInput[e_pn]{}; // this class is byte aligned, better for internal bit operations to find the context.
    InputCompressed mSendInput[e_pn]{}; // this class is only 2 bytes but carry the same context as InputAligned, better for sending than toggle input since we can skip finding context on the other end 
    // operation chart:
    // (window toggle input) -> (find context) -> (compress) -> (send over connection) -> (DeviceID context on other end)

    InputPlay mWaitInputPlay{ InputPlay(e_pn, e_input_key_n) };
    InputReader mInputReader{ InputReader() };

    void updateSendFromToggle(PlayerIndex index);
    void updateInternalFromSend(PlayerIndex index);
    void toggleInputOn(const DeviceID& dev_id, const KeyID& key_id);
    void toggleInputOff(const DeviceID& dev_id, const KeyID& key_id);

    inline std::uint8_t extractBits(std::uint16_t number, std::uint8_t size, std::uint8_t pos){ return (((1 << size) - 1) & (number >> pos)); }

    void to_json(nlohmann::json& json_config, const InputReader& input_reader);
    void from_json(const nlohmann::json& json_config, InputReader& input_reader);

};
