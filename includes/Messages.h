#pragma once
#include "plugin.h"

#define STRING_POOL_SIZE 64
#define MAX_STRING_LEN 256

#ifdef GTAVC

#define NUMBRIEFMESSAGES 8
#define NUMBIGMESSAGES 6
#define NUMPREVIOUSBRIEFS 5

struct tMessage {
    wchar_t *m_pText;
    unsigned short m_nFlag;

  private:
    char _pad6[2];

  public:
    unsigned int m_nTime;
    unsigned int m_nStartTime;
    int m_nNumber[6];
    wchar_t *m_pString;
};

struct tBigMessage {
    tMessage m_Stack[4];
};

struct tPreviousBrief {
    wchar_t *m_pText;
    int m_nNumber[6];
    wchar_t *m_pString;
};
#endif

class Messages {
  public:
    static tMessage* BriefMessages;
    static tBigMessage* BIGMessages;
    static tPreviousBrief* PreviousBriefs;

    static void __cdecl WideStringCopy(wchar_t *dst, const wchar_t *src, unsigned short size);
    static void __cdecl Init();
    static unsigned short __cdecl GetWideStringLength(const wchar_t *src);
    static bool __cdecl WideStringCompare(const wchar_t *str1, const wchar_t *str2, unsigned short size);
    static void __cdecl SetMessage(wchar_t *message);
    static void __cdecl Display();
    static void __cdecl AddMessage(const wchar_t *msg, unsigned int time, unsigned short flag);
    static void __cdecl AddMessageJumpQ(const wchar_t *msg, unsigned int time, unsigned short flag);
    static void __cdecl AddMessageJumpQWithString(const wchar_t *text, unsigned int time, unsigned short flag,
                                                        const wchar_t *str);
    static void __cdecl AddMessageJumpQWithNumber(const wchar_t *str, unsigned int time, unsigned short flag, int n1,
                                                        int n2, int n3, int n4, int n5, int n6);
    static void __cdecl AddMessageWithNumber(const wchar_t *str, unsigned int time, unsigned short flag, int n1,
                                                int n2, int n3, int n4, int n5, int n6);
    static void __cdecl AddBigMessage(const wchar_t *msg, unsigned int time, unsigned short style);
    static void __cdecl AddBigMessageQ(const wchar_t *msg, unsigned int time, unsigned short style);
    static void __cdecl AddBigMessageWithNumber(const wchar_t *str, unsigned int time, unsigned short style, int n1,
                                                    int n2, int n3, int n4, int n5, int n6);
    static void __cdecl AddToPreviousBriefArray(const wchar_t *text, int n1, int n2, int n3, int n4, int n5, int n6,
                                                    const wchar_t *string);
    static void __cdecl ClearThisPrint(wchar_t *str);
    static void __cdecl ClearThisBigPrint(wchar_t *str);
    static void __cdecl ClearAllMessagesDisplayedByGame();
    static void __cdecl Process();
    static void __cdecl ClearMessages();
    static void __cdecl ClearSmallMessagesOnly();
};