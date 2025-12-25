#include <bitset>
#include <fstream>

#include "log/log.hpp"
#include "define.h"
#include "input_manager.h"

//----------------------------------------------------------------
bool InputManager::configInput(const DeviceID& dev_id, const KeyID& key_id)
{
    if (e_pn == this->mWaitPlayerControl.first || e_control__key_n == this->mWaitPlayerControl.second) // there is no player input waiting config
        {return false;}
    InputDevKey input_dev_key(dev_id, key_id);
    this->mKeyMapControl.erase_key(input_dev_key); // erase the old index
    this->mKeyMapControl.erase_value(this->mWaitPlayerControl); // erase the old input
    this->mKeyMapControl.insert(input_dev_key, this->mWaitPlayerControl); // assign the new input
    this->mWaitPlayerControl = PlayerControl(e_pn, e_control__key_n); // no longer waiting
    return true;
}
//----------------------------------------------------------------
void InputManager::physInputOn(const DeviceID& dev_id, const KeyID& key_id)
{
    this->toggleInputOn(dev_id, key_id);
    return;
}
//----------------------------------------------------------------
void InputManager::physInputOff(const DeviceID& dev_id, const KeyID& key_id)
{
    this->toggleInputOff(dev_id, key_id);
    return;
}
//----------------------------------------------------------------
void InputManager::toggleInputOn(const DeviceID& dev_id, const KeyID& key_id)
{
    InputDevKey input_dev_key(dev_id, key_id);
    if (!this->mKeyMapControl.has_key(input_dev_key))
        {return;}
    PlayerControl input_player = this->mKeyMapControl.get_value(input_dev_key);
    if (!this->mInputActive[input_player.first])
        {return;}
    this->mToggleInput[input_player.first] |= (1u << input_player.second);
    this->updateSendFromToggle(input_player.first);
    this->updateInternalFromSend(input_player.first);
    // this->updateSavedFromSend(input_player.first);
    return;
}
//----------------------------------------------------------------
void InputManager::toggleInputOff(const DeviceID& dev_id, const KeyID& key_id)
{
    InputDevKey input_dev_key(dev_id, key_id);
    if (!this->mKeyMapControl.has_key(input_dev_key))
        {return;}
    PlayerControl input_player = this->mKeyMapControl.get_value(input_dev_key);
    if (!this->mInputActive[input_player.first])
        {return;}
    this->mToggleInput[input_player.first] &= ~(1u << input_player.second);
    this->updateSendFromToggle(input_player.first);
    this->updateInternalFromSend(input_player.first);
    // this->updateSavedFromSend(input_player.first);
    return;
}
//----------------------------------------------------------------
auto InputManager::updateSendFromToggle(PlayerIndex index) -> void
{
    this->mSendInput[index].mMovementX = this->mInputData.mMovementHori[this->extractBits(this->mToggleInput[index], 2, 4 )];
    this->mSendInput[index].mMovementY = this->mInputData.mMovementVert[this->extractBits(this->mToggleInput[index], 2, 0 )];
    this->mSendInput[index].mMotionX   = this->mInputData.mMotionHori  [this->extractBits(this->mToggleInput[index], 4, 4 )];
    this->mSendInput[index].mMotionY   = this->mInputData.mMotionVert  [this->extractBits(this->mToggleInput[index], 4, 0 )];
    this->mSendInput[index].mAttack    = this->extractBits(this->mToggleInput[index], 4, 8 ); // edge input
    this->mSendInput[index].mJump      = this->extractBits(this->mToggleInput[index], 1, 12); // edge input
    this->mSendInput[index].mShield    = this->extractBits(this->mToggleInput[index], 1, 13);
    this->mSendInput[index].mRun       = this->extractBits(this->mToggleInput[index], 1, 14);
    return;
}
//----------------------------------------------------------------
auto InputManager::updateInternalFromSend(PlayerIndex index) -> void
{
    this->mInternalInput[index].mMovementX = this->mSendInput[index].mMovementX;
    this->mInternalInput[index].mMovementY = this->mSendInput[index].mMovementY;
    this->mInternalInput[index].mMotionX   = this->mSendInput[index].mMotionX;
    this->mInternalInput[index].mMotionY   = this->mSendInput[index].mMotionY;
    this->mInternalInput[index].mAttack    = this->mSendInput[index].mAttack;
    this->mInternalInput[index].mJump      = this->mSendInput[index].mJump;
    this->mInternalInput[index].mShield    = this->mSendInput[index].mShield;
    this->mInternalInput[index].mRun       = this->mSendInput[index].mRun;
    return;
}
//----------------------------------------------------------------
std::string InputManager::getDebugStr(PlayerIndex index)
{
    std::string debug_str = std::bitset< 16 >(this->getToggleInput(index)).to_string();
    return debug_str;
}
//----------------------------------------------------------------
void InputManager::to_json(nlohmann::json& json_config) {
    nlohmann::json json_input;
    for (int i = 0; i < e_pn; i++){
        for (int j = 0; j < e_control__key_n; j++){
            InputDevKey input_dev_key = this->mKeyMapControl.get_safe_key(PlayerControl((PlayerIndex)i, (ControlEncoding)j));
            json_input[i][j][SAVE_JSON__DEV_ID] = input_dev_key.first;
            json_input[i][j][SAVE_JSON__KEY_ID] = input_dev_key.second;
        }
    }
    json_config = nlohmann::json{ {SAVE_JSON__KEY_MAP_CONTROL, json_input}};
}
//----------------------------------------------------------------
void InputManager::from_json(const nlohmann::json& json_config) {
    nlohmann::json json_input;
    if (!json_config.contains(SAVE_JSON__KEY_MAP_CONTROL))
        {return;}
    json_config[SAVE_JSON__KEY_MAP_CONTROL].get_to(json_input);
    for (int i = 0; i < e_pn; i++){
        for (int j = 0; j < e_control__key_n; j++){
            InputDevKey input_dev_key(json_input[i][j][SAVE_JSON__DEV_ID], json_input[i][j][SAVE_JSON__KEY_ID]);
            this->mKeyMapControl.insert(input_dev_key, PlayerControl((PlayerIndex)i, (ControlEncoding)j));
        }
    }
}
//----------------------------------------------------------------
bool InputManager::saveConfig(std::string file_name)
{
    std::ofstream output_file(file_name);
    if (!output_file) {
        DBG_LOG_STD("Error: Could not save config file: %s\n", file_name.c_str());
        return false;
    }

    nlohmann::json json_config;
    this->to_json(json_config);
    std::string json_config_str = json_config.dump(4, ' ', true);
    output_file.write(json_config_str.c_str(), json_config_str.length());
    output_file.close(); // close file after saving
    return true;
}
//----------------------------------------------------------------
bool InputManager::loadConfig(std::string file_name)
{
    std::ifstream input_file(file_name);
    if (!input_file.is_open()) {
        DBG_LOG_STD("Could not load config file: %s\n", file_name.c_str());
        return false;
    }

    std::string content((std::istreambuf_iterator<char>(input_file)), std::istreambuf_iterator<char>());
    nlohmann::json json_config = nlohmann::json::parse(content, nullptr, false);
    if (json_config.is_discarded()) {
        DBG_LOG_STD("Error: Could not parse invalid JSON file: %s\n", file_name.c_str());
        return false;
    }

    this->from_json(json_config);
    return true;
}
