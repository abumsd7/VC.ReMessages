#include "../includes/SomeMacros.h"
#include "../includes/Messages.h"
#include "CControllerConfigManager.h"
#include "CFont.h"
#include "CHud.h"
#include "CMessages.h"
#include "CReplay.h"
#include "CTimer.h"
#include "common.h"
#include <patch.h>
#include "CPager.h"

tBigMessage *Messages::BIGMessages = reinterpret_cast<tBigMessage *>(0x861010);
tMessage *Messages::BriefMessages = reinterpret_cast<tMessage *>(0x9458D0);
tPreviousBrief *Messages::PreviousBriefs = reinterpret_cast<tPreviousBrief *>(0x7F9B78);

static wchar_t StringPool[STRING_POOL_SIZE][MAX_STRING_LEN];
static int StringPoolIndex = 0;

static const wchar_t *SaveStringToPool(const wchar_t *str) {
    if (!str)
        return nullptr;
    wchar_t *dst = StringPool[StringPoolIndex];
    int i = 0;
    while (i < MAX_STRING_LEN - 1) {
        if (!str[i])
            break;
        dst[i] = str[i];
        i++;
    }
    dst[i] = L'\0';
    StringPoolIndex = (StringPoolIndex + 1) % STRING_POOL_SIZE;
    return dst;
}

void __cdecl Messages::SetMessage(wchar_t *message) {
    int i = 0;
    for (i = 0; i < ARRAY_SIZE(CHud::m_Message); i++) {
        if (message[i] == 0)
            break;

        CHud::m_Message[i] = message[i];
    }
    CHud::m_Message[i] = 0;
}

void __cdecl Messages::Init() {
    int32_t i;

    CMessages::ClearMessages();

    for (i = 0; i < NUMPREVIOUSBRIEFS; i++) {
        PreviousBriefs[i].m_pText = nullptr;
        PreviousBriefs[i].m_pString = nullptr;
    }
}

unsigned short __cdecl Messages::GetWideStringLength(const wchar_t *src) {
    unsigned short length = 0;
    while (*(src++))
        length++;
    return length;
}

void __cdecl Messages::WideStringCopy(wchar_t *dst, const wchar_t *src, unsigned short size) {
    int32_t i = 0;
    if (src) {
        while (i < size - 1) {
            if (!src[i])
                break;
            dst[i] = src[i];
            i++;
        }
    } else {
        while (i < size - 1)
            dst[i++] = '\0';
    }
    dst[i] = '\0';
}

static inline wchar_t FixupChar(wchar_t c) {
#ifdef MORE_LANGUAGES
    if (CFont::IsJapanese())
        return c & 0x7fff;
#endif
    return c;
}

bool __cdecl Messages::WideStringCompare(const wchar_t *str1, const wchar_t *str2, unsigned short size) {
    unsigned short len1, len2;
    int32_t i;

    len1 = GetWideStringLength(str1);
    len2 = GetWideStringLength(str2);
    if (len1 != len2 && (len1 < size || len2 < size))
        return false;

    for (i = 0; i < size && FixupChar(str1[i]) != '\0'; i++) {
        if (FixupChar(str1[i]) != FixupChar(str2[i]))
            return false;
    }
    return true;
}

void __cdecl Messages::Process() {
    int32_t style, i;

    for (style = 0; style < 6; style++) {
        if (BIGMessages[style].m_Stack[0].m_pText != nullptr &&
            (unsigned int)CTimer::m_snTimeInMilliseconds >
                BIGMessages[style].m_Stack[0].m_nTime + BIGMessages[style].m_Stack[0].m_nStartTime) {
            BIGMessages[style].m_Stack[0].m_pText = nullptr;

            i = 0;
            while (i < 3) {
                if (BIGMessages[style].m_Stack[i + 1].m_pText == nullptr)
                    break;
                BIGMessages[style].m_Stack[i] = BIGMessages[style].m_Stack[i + 1];
                i++;
            }

            BIGMessages[style].m_Stack[i].m_pText = nullptr;
            BIGMessages[style].m_Stack[0].m_nStartTime = CTimer::m_snTimeInMilliseconds;
        }
    }

    if (BriefMessages[0].m_pText != nullptr &&
        (unsigned int)CTimer::m_snTimeInMilliseconds > BriefMessages[0].m_nTime + BriefMessages[0].m_nStartTime) {
        BriefMessages[0].m_pText = nullptr;
        for (i = 0; i < NUMBRIEFMESSAGES - 1 && BriefMessages[i + 1].m_pText != nullptr; i++) {
            BriefMessages[i] = BriefMessages[i + 1];
        }
        BriefMessages[i].m_pText = nullptr;
        BriefMessages[0].m_nStartTime = CTimer::m_snTimeInMilliseconds;
        if (BriefMessages[0].m_pText != nullptr)
            AddToPreviousBriefArray(BriefMessages[0].m_pText, BriefMessages[0].m_nNumber[0],
                                    BriefMessages[0].m_nNumber[1], BriefMessages[0].m_nNumber[2],
                                    BriefMessages[0].m_nNumber[3], BriefMessages[0].m_nNumber[4],
                                    BriefMessages[0].m_nNumber[5], BriefMessages[0].m_pString);
    }
}

void __cdecl Messages::Display() {
    wchar_t outstr[256];
    int32_t i;

    DefinedState();

    for (i = 0; i < NUMBIGMESSAGES; i++) {
        CMessages::InsertNumberInString(
            BIGMessages[i].m_Stack[0].m_pText,
            BIGMessages[i].m_Stack[0].m_nNumber[0],
            BIGMessages[i].m_Stack[0].m_nNumber[1],
            BIGMessages[i].m_Stack[0].m_nNumber[2],
            BIGMessages[i].m_Stack[0].m_nNumber[3],
            BIGMessages[i].m_Stack[0].m_nNumber[4],
            BIGMessages[i].m_Stack[0].m_nNumber[5],
            outstr);
        CMessages::InsertStringInString(outstr, BIGMessages[i].m_Stack[0].m_pString);
        CMessages::InsertPlayerControlKeysInString(outstr);
        CHud::SetBigMessage(outstr, i);
    }

    CMessages::InsertNumberInString(
        BriefMessages[0].m_pText,
        BriefMessages[0].m_nNumber[0],
        BriefMessages[0].m_nNumber[1],
        BriefMessages[0].m_nNumber[2],
        BriefMessages[0].m_nNumber[3],
        BriefMessages[0].m_nNumber[4],
        BriefMessages[0].m_nNumber[5],
        outstr);
    CMessages::InsertStringInString(outstr, BriefMessages[0].m_pString);
    CMessages::InsertPlayerControlKeysInString(outstr);
    CHud::SetMessage(outstr);
}

void __cdecl Messages::AddMessage(const wchar_t *msg, unsigned int time, unsigned short flag) {
    wchar_t outstr[512];
    int i;

    i = 0;
    CMessages::WideStringCopy(outstr, const_cast<wchar_t *>(msg), 256);
    CMessages::InsertPlayerControlKeysInString(outstr);
    CMessages::GetWideStringLength(outstr);

    while (i < NUMBRIEFMESSAGES && BriefMessages[i].m_pText != nullptr)
        i++;
    if (i >= NUMBRIEFMESSAGES)
        return;

    BriefMessages[i].m_pText = const_cast<wchar_t *>(SaveStringToPool(msg));
    BriefMessages[i].m_nFlag = flag;
    BriefMessages[i].m_nTime = time;
    BriefMessages[i].m_nStartTime = CTimer::m_snTimeInMilliseconds;
    BriefMessages[i].m_nNumber[0] = -1;
    BriefMessages[i].m_nNumber[1] = -1;
    BriefMessages[i].m_nNumber[2] = -1;
    BriefMessages[i].m_nNumber[3] = -1;
    BriefMessages[i].m_nNumber[4] = -1;
    BriefMessages[i].m_nNumber[5] = -1;
    BriefMessages[i].m_pString = nullptr;
    if (i == 0) {
        CMessages::AddToPreviousBriefArray(BriefMessages[0].m_pText, BriefMessages[0].m_nNumber[0],
                                           BriefMessages[0].m_nNumber[1], BriefMessages[0].m_nNumber[2],
                                           BriefMessages[0].m_nNumber[3], BriefMessages[0].m_nNumber[4],
                                           BriefMessages[0].m_nNumber[5], BriefMessages[0].m_pString);
    }
}

void __cdecl Messages::AddMessageJumpQ(const wchar_t *msg, unsigned int time, unsigned short flag) {
    wchar_t outstr[512];

    CMessages::WideStringCopy(outstr, const_cast<wchar_t *>(msg), 256);
    CMessages::InsertPlayerControlKeysInString(outstr);
    CMessages::GetWideStringLength(outstr);

    BriefMessages[0].m_pText = const_cast<wchar_t *>(SaveStringToPool(msg));
    BriefMessages[0].m_nFlag = flag;
    BriefMessages[0].m_nTime = time;
    BriefMessages[0].m_nStartTime = CTimer::m_snTimeInMilliseconds;
    BriefMessages[0].m_nNumber[0] = -1;
    BriefMessages[0].m_nNumber[1] = -1;
    BriefMessages[0].m_nNumber[2] = -1;
    BriefMessages[0].m_nNumber[3] = -1;
    BriefMessages[0].m_nNumber[4] = -1;
    BriefMessages[0].m_nNumber[5] = -1;
    BriefMessages[0].m_pString = nullptr;
    CMessages::AddToPreviousBriefArray(BriefMessages[0].m_pText, -1, -1, -1, -1, -1, -1, nullptr);
}

void __cdecl Messages::AddMessageJumpQWithString(const wchar_t *text, unsigned int time, unsigned short flag,
                                                        const wchar_t *str) {
    wchar_t outstr[512];

    CMessages::WideStringCopy(outstr, const_cast<wchar_t *>(text), 256);
    CMessages::InsertStringInString(outstr, const_cast<wchar_t *>(str));
    CMessages::InsertPlayerControlKeysInString(outstr);
    CMessages::GetWideStringLength(outstr);

    BriefMessages[0].m_pText = const_cast<wchar_t *>(SaveStringToPool(text));
    BriefMessages[0].m_nFlag = flag;
    BriefMessages[0].m_nTime = time;
    BriefMessages[0].m_nStartTime = CTimer::m_snTimeInMilliseconds;
    BriefMessages[0].m_nNumber[0] = -1;
    BriefMessages[0].m_nNumber[1] = -1;
    BriefMessages[0].m_nNumber[2] = -1;
    BriefMessages[0].m_nNumber[3] = -1;
    BriefMessages[0].m_nNumber[4] = -1;
    BriefMessages[0].m_nNumber[5] = -1;
    BriefMessages[0].m_pString = const_cast<wchar_t *>(SaveStringToPool(str));
    CMessages::AddToPreviousBriefArray(BriefMessages[0].m_pText, -1, -1, -1, -1, -1, -1, BriefMessages[0].m_pString);
}

void __cdecl Messages::AddMessageJumpQWithNumber(const wchar_t *str, unsigned int time, unsigned short flag,
                                                        int n1, int n2, int n3, int n4, int n5, int n6) {
    wchar_t outstr[512];

    CMessages::InsertNumberInString(const_cast<wchar_t *>(str), n1, n2, n3, n4, n5, n6, outstr);
    CMessages::InsertPlayerControlKeysInString(outstr);
    CMessages::GetWideStringLength(outstr);

    BriefMessages[0].m_pText = const_cast<wchar_t *>(SaveStringToPool(str));
    BriefMessages[0].m_nFlag = flag;
    BriefMessages[0].m_nTime = time;
    BriefMessages[0].m_nStartTime = CTimer::m_snTimeInMilliseconds;
    BriefMessages[0].m_nNumber[0] = n1;
    BriefMessages[0].m_nNumber[1] = n2;
    BriefMessages[0].m_nNumber[2] = n3;
    BriefMessages[0].m_nNumber[3] = n4;
    BriefMessages[0].m_nNumber[4] = n5;
    BriefMessages[0].m_nNumber[5] = n6;
    BriefMessages[0].m_pString = nullptr;
    CMessages::AddToPreviousBriefArray(BriefMessages[0].m_pText, n1, n2, n3, n4, n5, n6, nullptr);
}

void __cdecl Messages::AddMessageWithNumber(const wchar_t *str, unsigned int time, unsigned short flag, int n1,
                                                   int n2, int n3, int n4, int n5, int n6) {
    wchar_t outstr[512];
    int i;


    CMessages::InsertNumberInString(const_cast<wchar_t *>(str), n1, n2, n3, n4, n5, n6, outstr);
    CMessages::InsertPlayerControlKeysInString(outstr);
    CMessages::GetWideStringLength(outstr);

    i = 0;
    while (i < NUMBRIEFMESSAGES && BriefMessages[i].m_pText != nullptr)
        i++;
    if (i >= NUMBRIEFMESSAGES)
        return;

    BriefMessages[i].m_pText = const_cast<wchar_t *>(SaveStringToPool(str));
    BriefMessages[i].m_nFlag = flag;
    BriefMessages[i].m_nTime = time;
    BriefMessages[i].m_nStartTime = CTimer::m_snTimeInMilliseconds;
    BriefMessages[i].m_nNumber[0] = n1;
    BriefMessages[i].m_nNumber[1] = n2;
    BriefMessages[i].m_nNumber[2] = n3;
    BriefMessages[i].m_nNumber[3] = n4;
    BriefMessages[i].m_nNumber[4] = n5;
    BriefMessages[i].m_nNumber[5] = n6;
    BriefMessages[i].m_pString = nullptr;
    if (i == 0) {
        CMessages::AddToPreviousBriefArray(BriefMessages[0].m_pText, BriefMessages[0].m_nNumber[0],
                                           BriefMessages[0].m_nNumber[1], BriefMessages[0].m_nNumber[2],
                                           BriefMessages[0].m_nNumber[3], BriefMessages[0].m_nNumber[4],
                                           BriefMessages[0].m_nNumber[5], BriefMessages[0].m_pString);
    }
}

void __cdecl Messages::AddBigMessage(const wchar_t *msg, unsigned int time, unsigned short style) {
    wchar_t outstr[512];

    CMessages::WideStringCopy(outstr, const_cast<wchar_t *>(msg), 256);
    CMessages::InsertPlayerControlKeysInString(outstr);
    CMessages::GetWideStringLength(outstr);

    BIGMessages[style].m_Stack[0].m_pText = const_cast<wchar_t *>(SaveStringToPool(msg));
    BIGMessages[style].m_Stack[0].m_nFlag = 0;
    BIGMessages[style].m_Stack[0].m_nTime = time;
    BIGMessages[style].m_Stack[0].m_nStartTime = CTimer::m_snTimeInMilliseconds;
    BIGMessages[style].m_Stack[0].m_nNumber[0] = -1;
    BIGMessages[style].m_Stack[0].m_nNumber[1] = -1;
    BIGMessages[style].m_Stack[0].m_nNumber[2] = -1;
    BIGMessages[style].m_Stack[0].m_nNumber[3] = -1;
    BIGMessages[style].m_Stack[0].m_nNumber[4] = -1;
    BIGMessages[style].m_Stack[0].m_nNumber[5] = -1;
    BIGMessages[style].m_Stack[0].m_pString = nullptr;
}

void __cdecl Messages::AddBigMessageQ(const wchar_t *msg, unsigned int time, unsigned short style) {
    wchar_t outstr[512];
    int i;

    CMessages::WideStringCopy(outstr, const_cast<wchar_t *>(msg), 256);
    CMessages::InsertPlayerControlKeysInString(outstr);
    CMessages::GetWideStringLength(outstr);

    i = 0;
    while (i < 4 && BIGMessages[style].m_Stack[i].m_pText != nullptr)
        i++;
    if (i >= 4)
        return;

    BIGMessages[style].m_Stack[i].m_pText = const_cast<wchar_t *>(SaveStringToPool(msg));
    BIGMessages[style].m_Stack[i].m_nFlag = 0;
    BIGMessages[style].m_Stack[i].m_nTime = time;
    BIGMessages[style].m_Stack[i].m_nStartTime = CTimer::m_snTimeInMilliseconds;
    BIGMessages[style].m_Stack[i].m_nNumber[0] = -1;
    BIGMessages[style].m_Stack[i].m_nNumber[1] = -1;
    BIGMessages[style].m_Stack[i].m_nNumber[2] = -1;
    BIGMessages[style].m_Stack[i].m_nNumber[3] = -1;
    BIGMessages[style].m_Stack[i].m_nNumber[4] = -1;
    BIGMessages[style].m_Stack[i].m_nNumber[5] = -1;
    BIGMessages[style].m_Stack[i].m_pString = nullptr;
}

void __cdecl Messages::AddBigMessageWithNumber(const wchar_t *str, unsigned int time, unsigned short style,
                                                      int n1, int n2, int n3, int n4, int n5, int n6) {
    wchar_t outstr[512];

    CMessages::InsertNumberInString(const_cast<wchar_t *>(str), n1, n2, n3, n4, n5, n6, outstr);
    CMessages::InsertPlayerControlKeysInString(outstr);
    CMessages::GetWideStringLength(outstr);

    BIGMessages[style].m_Stack[0].m_pText = const_cast<wchar_t *>(SaveStringToPool(str));
    BIGMessages[style].m_Stack[0].m_nFlag = 0;
    BIGMessages[style].m_Stack[0].m_nTime = time;
    BIGMessages[style].m_Stack[0].m_nStartTime = CTimer::m_snTimeInMilliseconds;
    BIGMessages[style].m_Stack[0].m_nNumber[0] = n1;
    BIGMessages[style].m_Stack[0].m_nNumber[1] = n2;
    BIGMessages[style].m_Stack[0].m_nNumber[2] = n3;
    BIGMessages[style].m_Stack[0].m_nNumber[3] = n4;
    BIGMessages[style].m_Stack[0].m_nNumber[4] = n5;
    BIGMessages[style].m_Stack[0].m_nNumber[5] = n6;
    BIGMessages[style].m_Stack[0].m_pString = nullptr;
}

void __cdecl Messages::AddToPreviousBriefArray(const wchar_t *text, int n1, int n2, int n3, int n4, int n5,
                                                      int n6, const wchar_t *string) {
    int i;

    for (i = 0; i < NUMPREVIOUSBRIEFS && PreviousBriefs[i].m_pText != nullptr; i++) {
        if (PreviousBriefs[i].m_nNumber[0] == n1 && PreviousBriefs[i].m_nNumber[1] == n2 &&
            PreviousBriefs[i].m_nNumber[2] == n3 && PreviousBriefs[i].m_nNumber[3] == n4 &&
            PreviousBriefs[i].m_nNumber[4] == n5 && PreviousBriefs[i].m_nNumber[5] == n6 &&
            PreviousBriefs[i].m_pText == text && PreviousBriefs[i].m_pString == string)
            return;
    }

    if (i != 0) {
        if (i == NUMPREVIOUSBRIEFS)
            i -= 2;
        else
            i--;

        while (i >= 0) {
            PreviousBriefs[i + 1] = PreviousBriefs[i];
            i--;
        }
    }
    PreviousBriefs[0].m_pText = const_cast<wchar_t *>(SaveStringToPool(text));
    PreviousBriefs[0].m_nNumber[0] = n1;
    PreviousBriefs[0].m_nNumber[1] = n2;
    PreviousBriefs[0].m_nNumber[2] = n3;
    PreviousBriefs[0].m_nNumber[3] = n4;
    PreviousBriefs[0].m_nNumber[4] = n5;
    PreviousBriefs[0].m_nNumber[5] = n6;
    PreviousBriefs[0].m_pString = const_cast<wchar_t *>(SaveStringToPool(string));
}

static inline bool FastWideStringComparison(const wchar_t *str1, const wchar_t *str2) {
    while (*str1 == *str2) {
        ++str1;
        ++str2;
        if (!*str1 && !*str2)
            return true;
    }
    return false;
}

void __cdecl Messages::ClearThisPrint(wchar_t *str) {
    bool equal;
    uint16_t i;

    do {
        equal = false;
        for (i = 0; i < NUMBRIEFMESSAGES && BriefMessages[i].m_pText != nullptr; i++) {
            equal = FastWideStringComparison(str, BriefMessages[i].m_pText);

            if (equal)
                break;
        }

        if (equal) {
            if (i != 0) {
                BriefMessages[i].m_pText = nullptr;
                for (; i < NUMBRIEFMESSAGES - 1 && BriefMessages[i + 1].m_pText != nullptr; i++) {
                    BriefMessages[i] = BriefMessages[i + 1];
                }
                BriefMessages[i].m_pText = nullptr;
            } else {
                BriefMessages[0].m_pText = nullptr;
                for (; i < NUMBRIEFMESSAGES - 1 && BriefMessages[i + 1].m_pText != nullptr; i++) {
                    BriefMessages[i] = BriefMessages[i + 1];
                }
                BriefMessages[i].m_pText = nullptr;
                BriefMessages[0].m_nStartTime = CTimer::m_snTimeInMilliseconds;
                if (BriefMessages[0].m_pText != nullptr)
                    AddToPreviousBriefArray(BriefMessages[0].m_pText, BriefMessages[0].m_nNumber[0],
                                            BriefMessages[0].m_nNumber[1], BriefMessages[0].m_nNumber[2],
                                            BriefMessages[0].m_nNumber[3], BriefMessages[0].m_nNumber[4],
                                            BriefMessages[0].m_nNumber[5], BriefMessages[0].m_pString);
            }
        }
    } while (equal);
}

void __cdecl Messages::ClearThisBigPrint(wchar_t *str) {
    bool equal;
    uint16_t i, style;

    do {
        i = 0;
        equal = false;
        style = 0;
        while (style < NUMBIGMESSAGES) {
            if (i >= 4)
                break;

            if (BIGMessages[style].m_Stack[i].m_pText == nullptr || equal)
                break;

            equal = FastWideStringComparison(str, BIGMessages[style].m_Stack[i].m_pText);

            if (!equal && ++i == 4) {
                i = 0;
                style++;
            }
        }
        if (equal) {
            if (i != 0) {
                BIGMessages[style].m_Stack[i].m_pText = nullptr;
                while (i < 3) {
                    if (BIGMessages[style].m_Stack[i + 1].m_pText == nullptr)
                        break;
                    BIGMessages[style].m_Stack[i] = BIGMessages[style].m_Stack[i + 1];
                    i++;
                }
                BIGMessages[style].m_Stack[i].m_pText = nullptr;
            } else {
                BIGMessages[style].m_Stack[0].m_pText = nullptr;
                i = 0;
                while (i < 3) {
                    if (BIGMessages[style].m_Stack[i + 1].m_pText == nullptr)
                        break;
                    BIGMessages[style].m_Stack[i] = BIGMessages[style].m_Stack[i + 1];
                    i++;
                }
                BIGMessages[style].m_Stack[i].m_pText = nullptr;
                BIGMessages[style].m_Stack[0].m_nStartTime = CTimer::m_snTimeInMilliseconds;
            }
        }
    } while (equal);
}

void __cdecl Messages::ClearAllMessagesDisplayedByGame() {
    int32_t i;

    ClearMessages();
    for (i = 0; i < NUMPREVIOUSBRIEFS; i++) {
        PreviousBriefs[i].m_pText = nullptr;
        PreviousBriefs[i].m_pString = nullptr;
    }
    CHud::GetRidOfAllHudMessages();
    //CPager_ClearMessages() was not a thiscall in plugin-sdk
    ((void(__thiscall *)(void *))0x584B40)((void *)0x978AA8);
}

void __cdecl Messages::ClearMessages() {
    int32_t i, j;

    for (i = 0; i < NUMBIGMESSAGES; i++) {
        for (j = 0; j < 4; j++) {
            BIGMessages[i].m_Stack[j].m_pText = nullptr;
            BIGMessages[i].m_Stack[j].m_pString = nullptr;
        }
    }
    ClearSmallMessagesOnly();
}

void __cdecl Messages::ClearSmallMessagesOnly() {
    int32_t i;

    for (i = 0; i < NUMBRIEFMESSAGES; i++) {
        BriefMessages[i].m_pText = nullptr;
        BriefMessages[i].m_pString = nullptr;
    }
}
