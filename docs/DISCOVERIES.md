# Shared discoveries (from agent reports; not all verified project-wide)

Read this before starting: it saves you time. Declare these locally in your file as needed.

## Struct layouts
- `S_DamageContext` (0x74 bytes, passed by value to Actor_TakeDamage): 12 words (0x00-0x2F),
  4 floats (0x30-0x3F), `vector` at 0x40 / 0x4C / 0x58, float 0x64, words 0x68 / 0x6C, `result` 0x70.
  In RS2_Actor_libs `m_initVars`: Out context at +0x24, In context at +0x98. (P0017)
- `RS2_Mover_vars` (RS2_Mover_libs::m_vars): keys[16] at 0x21C, act handle 0x368, counters 0x3A0/0x3A4/0x3A8,
  0x3B0, 0x3BC, 0x3C0, float speed 0x3C8, flag 0xE4. (P0005)

## Class layouts
- Interface virtual bases can be inherited through a parent `_libs` class (e.g. Damage_LIB via
  RS2_Actor_libs for RS2_Actor_Enhanced_libs): do not redeclare them in the derived class then.
- RS2_Action_Template_libs: non-virtual part 0x28 (vptr +4, data 0x8-0x27); Action `_libs` classes add
  0x10 of fields at 0x28-0x37; model classes own fields 0x38-0x40, Root at 0x44, sizeof 0x4C. (P0015)

## Techniques
- A helper function defined EARLIER in the same file gets inlined into later callers. If the original
  calls it (`bl`), define the helper AFTER its callers in the file.
- Keep functions in packet (address) order otherwise: it affects constant numbering/pooling.
- A Cast_*_LIB override keeps the base's pointer return type even when its body is a bare `blr`.
- Do NOT re-list a virtual base that a parent class already inherits (e.g. CheckPoint_LIB in both
  RS2_Tutorial_libs and RS2_Tutorial_Door_Dynamite_libs): CodeWarrior then adds a second vbptr and
  every offset shifts. Only list interfaces the class introduces itself (check with `vtable`). (P0018)
- Inheritance chain (from vtables): RS2_Actor_libs (Damage_LIB, own size 0x30) -> RS2_Actor (Message_LIB)
  -> RS2_Trigger_Base_libs -> RS2_Trigger_Base -> RS2_Trigger_Receiver_libs (CheckPoint_LIB)
  -> RS2_Trigger_Receiver (sizeof 0xB0). Model classes usually derive from their _libs, which derive from
  another script's model class. (P0008)
- `SCR_tt_Trigger_` is a 0xE0-byte record (interfaces.h only forward-declares it). (P0008)
- vtable pointer = address of the vtable symbol; first virtual function at +8. (P0008)

## Interface return types (verified, already in interfaces.h)
- Actor_CheckpointPersistancy / Actor_GetValidKey / QuestIngredient_ManageInputTrigger return long;
  MSGLIB_ParseMessage returns void. Overrides must use the same return type.
