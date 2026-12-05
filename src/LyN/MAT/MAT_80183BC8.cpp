// MAT material-animation script API, 0x80183BC8-0x8018416C: MATANIM_* _C functions and their
// script-VM natives (fn_...). The _C functions forward to K3D_material_atomic members.
// Pops are right to left in the natives; the natives push nothing when the target has no result.

extern "C" long fn_8007E2C0();                           // pop long
extern "C" float fn_8007F238();                          // pop float
extern "C" void fn_8007E434(long v);                     // push long
extern "C" void fn_8007F298(float v);                    // push float

extern "C" float fn_8022F7BC(long mat, long a, long b);
extern "C" float fn_8022FC10(long mat, long a, long b, long c);
extern "C" void fn_8022FAD4(long mat, long a, long b, float f1, float f2, float f3, float f4);
extern "C" void fn_8022FF2C(long mat, long a, long b, long c);
extern "C" float fn_80183C88(long mat, long a, long b);
extern "C" float fn_80183E84(long mat, long a, long b, long c);

class K3D_material_atomic {
public:
    void SetVarInt(unsigned long, unsigned long, unsigned long);
    void SetVarFloat(unsigned long, unsigned long, float);
    void SetVarFloat2(unsigned long, unsigned long, float, float);
    long i32_GetSubTexVarInt(unsigned long, unsigned long, unsigned long);
    void SetSubTexVarInt(unsigned long, unsigned long, unsigned long, unsigned long);
    void SetSubTexVarFloat(unsigned long, unsigned long, unsigned long, float);
    void SetSubTexVarFloat2(unsigned long, unsigned long, unsigned long, float, float);
};

long MATANIM_GetInt_C(long mat, long a, long b);
long MATANIM_SUBTEX_GetInt_C(long mat, long a, long b, long c);

extern "C" char* fn_80183BC8(char* pc) {
    long c, b, a;
    c = fn_8007E2C0();
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    fn_8007E434(MATANIM_GetInt_C(a, b, c));
    return pc + 4;
}

void MATANIM_SetInt_C(long mat, long a, long b, long c) {
    if (mat == 0) return;
    ((K3D_material_atomic*)mat)->SetVarInt(a, b, c);
}

extern "C" char* fn_80183C28(char* pc) {
    long a, b, c, mat;
    a = fn_8007E2C0();
    b = fn_8007E2C0();
    c = fn_8007E2C0();
    mat = fn_8007E2C0();
    MATANIM_SetInt_C(mat, c, b, a);
    return pc + 4;
}

extern "C" char* fn_80183C9C(char* pc) {
    long c, b, a;
    c = fn_8007E2C0();
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    fn_8007F298(fn_80183C88(a, b, c));
    return pc + 4;
}

// Defined after its caller fn_80183C9C: the target calls it out of line (bl), it is not inlined.
extern "C" float fn_80183C88(long mat, long a, long b) {
    if (mat != 0) return fn_8022F7BC(mat, a, b);
    return -1.0f;
}

void MATANIM_SetFloat_C(long mat, long a, long b, float v) {
    if (mat == 0) return;
    ((K3D_material_atomic*)mat)->SetVarFloat(a, b, v);
}

extern "C" char* fn_80183CFC(char* pc) {
    float v;
    long a, b, mat;
    v = fn_8007F238();
    a = fn_8007E2C0();
    b = fn_8007E2C0();
    mat = fn_8007E2C0();
    MATANIM_SetFloat_C(mat, b, a, v);
    return pc + 4;
}

void MATANIM_SetFloat2_C(long mat, long a, long b, float x, float y) {
    if (mat == 0) return;
    ((K3D_material_atomic*)mat)->SetVarFloat2(a, b, x, y);
}

extern "C" char* fn_80183D74(char* pc) {
    float fa, fb;
    long a, b, mat;
    fa = fn_8007F238();
    fb = fn_8007F238();
    a = fn_8007E2C0();
    b = fn_8007E2C0();
    mat = fn_8007E2C0();
    MATANIM_SetFloat2_C(mat, b, a, fb, fa);
    return pc + 4;
}

extern "C" char* fn_80183DF0(char* pc) {
    float f1, f2, f3, f4;
    long a, b, mat;
    f1 = fn_8007F238();
    f2 = fn_8007F238();
    f3 = fn_8007F238();
    f4 = fn_8007F238();
    a = fn_8007E2C0();
    b = fn_8007E2C0();
    mat = fn_8007E2C0();
    if (mat != 0) fn_8022FAD4(mat, b, a, f4, f3, f2, f1);
    return pc + 4;
}

extern "C" char* fn_80183E98(char* pc) {
    long a, b, c, mat;
    a = fn_8007E2C0();
    b = fn_8007E2C0();
    c = fn_8007E2C0();
    mat = fn_8007E2C0();
    fn_8007F298(fn_80183E84(mat, c, b, a));
    return pc + 4;
}

// Defined after its caller fn_80183E98: the target calls it out of line (bl), it is not inlined.
extern "C" float fn_80183E84(long mat, long a, long b, long c) {
    if (mat != 0) return fn_8022FC10(mat, a, b, c);
    return -1.0f;
}

void MATANIM_SUBTEX_SetFloat_C(long mat, long a, long b, long c, float v) {
    if (mat == 0) return;
    ((K3D_material_atomic*)mat)->SetSubTexVarFloat(a, b, c, v);
}

extern "C" char* fn_80183F04(char* pc) {
    float v;
    long a, b, c, mat;
    v = fn_8007F238();
    a = fn_8007E2C0();
    b = fn_8007E2C0();
    c = fn_8007E2C0();
    mat = fn_8007E2C0();
    MATANIM_SUBTEX_SetFloat_C(mat, c, b, a, v);
    return pc + 4;
}

void MATANIM_SUBTEX_SetFloat2_C(long mat, long a, long b, long c, float x, float y) {
    if (mat == 0) return;
    ((K3D_material_atomic*)mat)->SetSubTexVarFloat2(a, b, c, x, y);
}

extern "C" char* fn_80183F88(char* pc) {
    float fa, fb;
    long a, b, c, mat;
    fa = fn_8007F238();
    fb = fn_8007F238();
    a = fn_8007E2C0();
    b = fn_8007E2C0();
    c = fn_8007E2C0();
    mat = fn_8007E2C0();
    MATANIM_SUBTEX_SetFloat2_C(mat, c, b, a, fb, fa);
    return pc + 4;
}

extern "C" char* fn_80184024(char* pc) {
    long a, b, c, mat;
    a = fn_8007E2C0();
    b = fn_8007E2C0();
    c = fn_8007E2C0();
    mat = fn_8007E2C0();
    fn_8007E434(MATANIM_SUBTEX_GetInt_C(mat, c, b, a));
    return pc + 4;
}

// Defined after its caller fn_80184024: the target calls it out of line (bl), it is not inlined.
long MATANIM_SUBTEX_GetInt_C(long mat, long a, long b, long c) {
    if (mat != 0) return ((K3D_material_atomic*)mat)->i32_GetSubTexVarInt(a, b, c);
    return -1;
}

void MATANIM_SUBTEX_SetInt_C(long mat, long a, long b, long c, long d) {
    if (mat == 0) return;
    ((K3D_material_atomic*)mat)->SetSubTexVarInt(a, b, c, d);
}

extern "C" char* fn_80184090(char* pc) {
    long a, b, c, d, mat;
    a = fn_8007E2C0();
    b = fn_8007E2C0();
    c = fn_8007E2C0();
    d = fn_8007E2C0();
    mat = fn_8007E2C0();
    MATANIM_SUBTEX_SetInt_C(mat, d, c, b, a);
    return pc + 4;
}

void MATANIM_SUBTEX_Reinit_C(long mat, long a, long b, long c) {
    if (mat == 0) return;
    fn_8022FF2C(mat, a, b, c);
}

extern "C" char* fn_8018410C(char* pc) {
    long a, b, c, mat;
    a = fn_8007E2C0();
    b = fn_8007E2C0();
    c = fn_8007E2C0();
    mat = fn_8007E2C0();
    MATANIM_SUBTEX_Reinit_C(mat, c, b, a);
    return pc + 4;
}
