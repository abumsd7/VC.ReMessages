#include "../includes/Hooks.h"
#include "../includes/Messages.h"

using namespace plugin;

void Hooks::MessageHooksVC() {
    patch::RedirectJump(0x584940, Messages::WideStringCopy);
    patch::RedirectJump(0x5566A0, Messages::SetMessage);
    patch::RedirectJump(0x584550, Messages::Display);
    patch::RedirectJump(0x584410, Messages::AddMessage);
    patch::RedirectJump(0x584300, Messages::AddMessageJumpQ);
    patch::RedirectJump(0x583440, Messages::AddMessageJumpQWithNumber);
    patch::RedirectJump(0x583220, Messages::AddMessageJumpQWithString);
    patch::RedirectJump(0x583DE0, Messages::AddToPreviousBriefArray);
    patch::RedirectJump(0x583560, Messages::AddMessageWithNumber);
    patch::RedirectJump(0x584050, Messages::AddBigMessage);
    patch::RedirectJump(0x583F40, Messages::AddBigMessageQ);
    patch::RedirectJump(0x583350, Messages::AddBigMessageWithNumber);
    patch::RedirectJump(0x582FA0, Messages::ClearThisPrint);
    patch::RedirectJump(0x582CF0, Messages::ClearThisBigPrint);
    patch::RedirectJump(0x582C70, Messages::ClearAllMessagesDisplayedByGame);
    patch::RedirectJump(0x584650, Messages::Process);
    patch::RedirectJump(0x5849C0, Messages::Init);
    patch::RedirectJump(0x5849A0, Messages::GetWideStringLength);
    patch::RedirectJump(0x5848D0, Messages::WideStringCompare);
    patch::RedirectJump(0x5841E0, Messages::ClearMessages);
    patch::RedirectJump(0x584130, Messages::ClearSmallMessagesOnly);
}

void Hooks::MessageHooksIII() {
#ifdef GTA3
    // GTA III hooks disabled (focus is on VC)
#endif
}

void Hooks::MessageHooksSA() {
    /* GTA SA hooks disabled (focus is on VC)
    */
}
