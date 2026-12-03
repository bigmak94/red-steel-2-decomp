#ifndef AI2CPP_SCR2CPP_H
#define AI2CPP_SCR2CPP_H
// Core runtime types for the SCR2CPP-generated game script code (Ai2CppWiiFinal.rso).
// Only put things here that have been VERIFIED by a 100% match. Everything else
// should be declared locally in the .cpp that needs it.

// ---- Opaque engine handles (forward declarations only) ----
struct SCR;
struct OBJ;
struct ZDE;
struct SKL;
struct VIS;
struct K3D_material;

// ---- Math ----
struct MTH_tt_Vector3 {
    float x, y, z;
};

// Script-side vector. All methods are inline and emitted as weak functions.
class vector : public MTH_tt_Vector3 {
public:
    vector() {}
    vector(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    vector& operator=(const vector& o) { x = o.x; y = o.y; z = o.z; return *this; }
    vector operator+(const vector& o) const { return vector(x + o.x, y + o.y, z + o.z); }
    vector operator-(const vector& o) const { return vector(x - o.x, y - o.y, z - o.z); }
    vector operator-() const { return vector(-x, -y, -z); }
    vector& operator+=(const vector& o) { x += o.x; y += o.y; z += o.z; return *this; }
    vector& operator-=(const vector& o) { x -= o.x; y -= o.y; z -= o.z; return *this; }
    vector& operator*=(float f) { x *= f; y *= f; z *= f; return *this; }
    vector& operator/=(float f) { x /= f; y /= f; z /= f; return *this; }
    bool operator!=(const vector& o) { return o.x != x || o.y != y || o.z != z; }
};


// Script object handle (4 bytes, passed by value).
class object {
public:
    void* m_handle;
    object() { m_handle = 0; }
    // User-declared copy ctor: makes `object` non-POD so by-value returns use a hidden
    // pointer (r3 = return slot, r4 = this) like the original.
    object(const object& o) { m_handle = o.m_handle; }
};

// ---- Script context ----
struct SCR_tt_MemoContext_ {
    char pad[0xC];   // size verified: 0xC (0x10 and 0x8 match fewer functions)
};

struct ViD_tt_Stock_;

void SCR2CPP_PushContext(SCR_tt_MemoContext_& ctx, SCR* scr);
void SCR2CPP_PopContext(SCR_tt_MemoContext_& ctx);

// RAII guard placed at the top of nearly every generated script method.
class SCR2CPP_Context : public SCR_tt_MemoContext_ {
public:
    SCR2CPP_Context(SCR* scr) { SCR2CPP_PushContext(*this, scr); }
    ~SCR2CPP_Context() { SCR2CPP_PopContext(*this); }
};

OBJ* SCR_go_GetObject(SCR* scr);
void* SCR_go_GetVars(SCR* scr);
void* SCR_go_GetInitVars(SCR* scr);
void* SCR_go_GetStaticVars(SCR* scr, unsigned long idx);

// Virtual base shared by every generated class: holds the owning script and object.
// (Real name unknown.)
class SCR2CPP_Root {
public:
    SCR* m_scr;   // 0x0
    OBJ* m_obj;   // 0x4
    SCR2CPP_Root() { m_obj = 0; }
};

// Script "interfaces" that a model may implement (virtual bases of the model class).
class Quest_LIB;
class Ingredient_LIB;
class Message_LIB;
class CheckPoint_LIB;
class Damage_LIB;

#pragma push
#pragma warning off (10184)   // "return value expected": the base Cast_* are intentionally bare blr
class SCR2CPP_BaseModel : public virtual SCR2CPP_Root {
public:
    // Base versions are a bare blr: pointer return type but no return statement.
    // Overrides in a model class are `return this;` (implicit cast to the virtual base).
    // vtable order (from __vt__14RS2_Mover_libs): Damage, CheckPoint, Message, Ingredient, Quest
    virtual Damage_LIB* Cast_Damage_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Quest_LIB* Cast_Quest_LIB() {}
};
#pragma pop

#endif
