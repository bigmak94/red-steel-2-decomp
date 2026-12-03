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
};

// ---- Script context ----
struct SCR_tt_MemoContext_ {
    char pad[0x10];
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

class SCR2CPP_BaseModel : public virtual SCR2CPP_Root {
public:
    virtual void Cast_Quest_LIB() {}
    virtual void Cast_Ingredient_LIB() {}
    virtual void Cast_Message_LIB() {}
    virtual void Cast_CheckPoint_LIB() {}
    virtual void Cast_Damage_LIB() {}
};

#endif
