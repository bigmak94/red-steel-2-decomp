#ifndef AI2CPP_INTERFACES_H
#define AI2CPP_INTERFACES_H
// Script interface classes. A model/_libs class inherits the ones it implements VIRTUALLY:
//   class RS2_Mover_libs : public SCR2CPP_BaseModel, public virtual Message_LIB, public virtual CheckPoint_LIB
// Virtual function order is taken from the original vtables (__vt__11Message_LIB etc).
// Return types verified from the base implementations (value left in r3/f1).
#include "ai2cpp/scr2cpp.h"

struct SCR_tt_StringID_ { unsigned long id; unsigned long id2; };   // 8 bytes (verified: MSGLIB_IsValidID tests both words)
struct SCR_tt_Trigger_;   // 0xE0-byte record; define locally if you need its fields
struct S_Message;
struct S_DamageContext;

class Message_LIB : public virtual SCR2CPP_Root {
public:
    Message_LIB();
    virtual ~Message_LIB();
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_ id, long arg);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_DoAction(long action);
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_ id);
    // non-virtual helpers (return types verified from asm)
    void MSGLIB_SendMessage(S_Message msg);
    void MSGLIB_DebugReception(object from, SCR_tt_StringID_ id, long a, long b);
    long MSGLIB_IsValidID(SCR_tt_StringID_ id);
    void MSGLIB_CheckMessages(object o, SCR_tt_StringID_* ids, long n);
    static void StaticInit();
    void Init(SCR* scr);
    long m_msgUnk8;   // +0x8 (after the vptr; vptr placement follows the first virtual)
};

class CheckPoint_LIB : public virtual SCR2CPP_Root {
public:
    CheckPoint_LIB();
    virtual ~CheckPoint_LIB();
    virtual long Actor_GetValidKey(object o);
    virtual void Actor_CheckpointExchange(long* data, long mode);
    virtual long Actor_CheckpointPersistancy();
    virtual void Actor_UpdateDataFromLastCheckpoint(object o);
    // non-virtual helpers (return types verified from asm)
    void Chkp_TestDoublonPersistant();
    void Chkp_TestDoublon();
    void ChkpPosArray_SmoothSort_up(long& a, long& b);
    void ChkpPosArray_SmoothSort_down(long& a, long& b);
    void ChkpPosArray_SmoothSort_swap(unsigned long* keys, long* a, long* b, long i, long j);
    long ChkpPosArray_SmoothSort_compare(unsigned long* keys, long* a, long* b, long i, long j);
    void ChkpPosArray_SmoothSort_sift(long a, long b, long c, unsigned long* keys, long* x, long* y);
    void ChkpPosArray_SmoothSort_trinkle(long a, long b, long c, long d, unsigned long* keys, long* x, long* y);
    void ChkpPosArray_SmoothSort_semitrinkle(long a, long b, long c, long d, unsigned long* keys, long* x, long* y);
    void ChkpPosArray_SmoothSort_smoothSort(unsigned long* keys, long* x, long* y, long n);
    long ChkpPosArray_Find(unsigned long* keys, unsigned long key, long n);
    long ChkPt_LoadCheckPointInfosForObject(unsigned long key, long* data);
    void ChkPt_SaveCheckPointInfosForObject(unsigned long key, long* data);
    void ChkPt_LoadingVerbose(object o, long v);
    static void StaticInit();
    void Init(SCR* scr);
    long m_chkUnk8;   // +0x8 (after the vptr; vptr placement follows the first virtual)
};

class Damage_LIB : public virtual SCR2CPP_Root {
public:
    Damage_LIB();
    virtual ~Damage_LIB();
    virtual void Actor_TakeDamage(S_DamageContext ctx);
    virtual void Actor_DamageContext_Reset(S_DamageContext& ctx);
    // non-virtual helpers (return types verified from asm)
    void Actor_TakeDamageValue(long value);
    static void StaticInit();
    void Init(SCR* scr);
    long m_dmgUnk8;   // +0x8 (after the vptr; vptr placement follows the first virtual)
};

class Quest_LIB : public virtual SCR2CPP_Root {
public:
    Quest_LIB();
    virtual ~Quest_LIB();
    virtual long QuestIngredient_ManageInputTrigger();
    virtual void QuestIngredient_Used(long);
    virtual void QuestIngredient_QuestCompleted();
    virtual void Quest_Lib_Init();
    virtual void Quest_Lib_Ingredients_CallTrigger(SCR_tt_Trigger_ trig, unsigned long, long);
    virtual void QuestIngredient_Do(long, long);
    virtual void QuestIngredient_DoAction(long, long);
    static void StaticInit();
    void Init(SCR* scr);
    long m_questUnk8;   // +0x8 (after the vptr; vptr placement follows the first virtual)
};

class Ingredient_LIB : public virtual SCR2CPP_Root {
public:
    Ingredient_LIB();
    virtual ~Ingredient_LIB();
    virtual void LibIngredient_PlaySnapSound();
    virtual void LibIngredient_Hit();
    virtual long LibIngredient_IsSnapNeeded();
    virtual long LibIngredient_IsNewSnapNeeded();
    virtual long LibIngredient_IsAutoSnapNeeded();
    virtual long LibIngredient_IsManualSnapAllowed();
    virtual long LibIngredient_IsSnapOnExitNeeded();
    virtual long LibIngredient_IsPosLockNeeded();
    virtual long LibIngredient_IsCamSnapNeeded();
    virtual long LibIngredient_IsCamLockNeeded();
    virtual long LibIngredient_IsSlashNeeded();
    virtual long LibIngredient_IsShootNeeded();
    virtual long LibIngredient_IsMagnumNeeded();
    virtual long LibIngredient_IsLiftNeeded();
    virtual long LibIngredient_GetWMPAnimType();
    virtual long LibIngredient_GetSide();
    virtual vector LibIngredient_GetSnapPos();
    virtual object LibIngredient_GetSnapObj();
    virtual vector LibIngredient_GetSnapSight();
    virtual long LibIngredient_IsComplete();
    virtual long LibIngredient_IsValidForExit();
    virtual void LibIngredient_MinigameStart();
    virtual void LibIngredient_MinigameStop();
    virtual void LibIngredient_MinigameEnter();
    virtual void LibIngredient_MinigameExit();
    virtual void LibIngredient_DisplayHint(long, long);
    virtual float LibIngredient_GetSnapSpeed();
    virtual long LibIngredient_IsAnimControllNeeded();
    // non-virtual helpers (return types verified from asm)
    long LibIngredient_IsMinigameExited();
    long LibIngredient_IsMinigameStarted();
    void LibIngredient_SetMinigameStarted(long v);
    void LibIngredient_SetMinigameExited(long v);
    static void StaticInit();
    void Init(SCR* scr);
    long m_ingrUnk8;   // +0x8 (after the vptr; vptr placement follows the first virtual)
};

#endif
