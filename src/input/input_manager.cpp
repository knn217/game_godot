#include <bitset>

#include "input_manager.h"

//----------------------------------------------------------------
bool InputManager::configInput(const DeviceID& dev_id, const KeyID& key_phys)
{
    if (e_pn == this->mWaitInputPlay.first || e_input_key_n == this->mWaitInputPlay.second) // there is no player input waiting config
        {return false;}
    InputVirt input_virtual(dev_id, key_phys);
    this->mInputReader.erase_key(input_virtual); // erase the old index
    this->mInputReader.erase_value(this->mWaitInputPlay); // erase the old input
    this->mInputReader.insert(input_virtual, this->mWaitInputPlay); // assign the new input
    this->mWaitInputPlay = InputPlay(e_pn, e_input_key_n); // no longer waiting
    return true;
}
//----------------------------------------------------------------
void InputManager::physInputOn(const DeviceID& dev_id, const KeyID& key_phys)
{
    // this->configDevice(dev_id);
    // this->configInput(dev_id, key_phys);
    this->toggleInputOn(dev_id, key_phys);
    return;
}
//----------------------------------------------------------------
void InputManager::physInputOff(const DeviceID& dev_id, const KeyID& key_phys)
{
    this->toggleInputOff(dev_id, key_phys);
    return;
}
//----------------------------------------------------------------
void InputManager::toggleInputOn(const DeviceID& dev_id, const KeyID& key_phys)
{
    InputVirt input_virtual(dev_id, key_phys);
    if (!this->mInputReader.has_key(input_virtual))
        {return;}
    InputPlay input_player = this->mInputReader.get_value(input_virtual);
    if (!this->mInputActive[input_player.first])
        {return;}
    this->mToggleInput[input_player.first] |= (1u << input_player.second);
    this->updateSendFromToggle(input_player.first);
    this->updateInternalFromSend(input_player.first);
    // this->updateSavedFromSend(input_player.first);
    return;
}
//----------------------------------------------------------------
void InputManager::toggleInputOff(const DeviceID& dev_id, const KeyID& key_phys)
{
    InputVirt input_virtual(dev_id, key_phys);
    if (!this->mInputReader.has_key(input_virtual))
        {return;}
    InputPlay input_player = this->mInputReader.get_value(input_virtual);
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
