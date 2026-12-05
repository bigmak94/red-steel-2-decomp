// Script registration: SCR keyword / native tables, 0x800DE4A4-0x800E8728 (packet D0507). Whole TU.
#pragma opt_usedef_mem_limit 481
#include "LyN/lyn.h"

struct SCR { char pad[0xA]; unsigned short id; void RegisterScript(); };   // u16 id at +0xA
struct SCR_Rec { void* fn; unsigned long val; unsigned long zero; };   // 12-byte stack record
typedef void (*SCR_Fn)();

extern char lbl_804B2904[0x28];                             // bss registry object, 0x28 bytes
extern "C" void* memset(void*, int, unsigned long);
extern "C" void fn_80025B18(void*, unsigned long, void*);
extern "C" void SCR_CallTrigger__FPUl();
extern "C" void SCR_eval_KEYWORD_affect44__FPUl();
extern "C" void SCR_eval_KEYWORD_affect4__FPUl();
extern "C" void SCR_eval_KEYWORD_affectX__FPUl();
extern "C" void SCR_eval_KEYWORD_andop__FPUl();
extern "C" void SCR_eval_KEYWORD_andop_cst__FPUl();
extern "C" void SCR_eval_KEYWORD_andopaffect__FPUl();
extern "C" void SCR_eval_KEYWORD_andopaffect_cst__FPUl();
extern "C" void SCR_eval_KEYWORD_call__FPUl();
extern "C" void SCR_eval_KEYWORD_cfloat__FPUl();
extern "C" void SCR_eval_KEYWORD_csignal__FPUl();
extern "C" void SCR_eval_KEYWORD_cvector000__FPUl();
extern "C" void SCR_eval_KEYWORD_cvector001__FPUl();
extern "C" void SCR_eval_KEYWORD_cvector4__FPUl();
extern "C" void SCR_eval_KEYWORD_cvector__FPUl();
extern "C" void SCR_eval_KEYWORD_during__FPUl();
extern "C" void SCR_eval_KEYWORD_duringinit__FPUl();
extern "C" void SCR_eval_KEYWORD_dynarray_clear__FPUl();
extern "C" void SCR_eval_KEYWORD_dynarray_free__FPUl();
extern "C" void SCR_eval_KEYWORD_dynarray_getat__FPUl();
extern "C" void SCR_eval_KEYWORD_dynarray_getnum__FPUl();
extern "C" void SCR_eval_KEYWORD_dynarray_removeat__FPUl();
extern "C" void SCR_eval_KEYWORD_dynarray_setgran__FPUl();
extern "C" void SCR_eval_KEYWORD_exectrack__FPUl();
extern "C" void SCR_eval_KEYWORD_exectracksuper__FPUl();
extern "C" void SCR_eval_KEYWORD_fctvar__FPUl();
extern "C" void SCR_eval_KEYWORD_fctvar_a1__FPUl();
extern "C" void SCR_eval_KEYWORD_fctvar_a2__FPUl();
extern "C" void SCR_eval_KEYWORD_fctvar_a3__FPUl();
extern "C" void SCR_eval_KEYWORD_field__FPUl();
extern "C" void SCR_eval_KEYWORD_field_a1__FPUl();
extern "C" void SCR_eval_KEYWORD_field_a2__FPUl();
extern "C" void SCR_eval_KEYWORD_field_a3__FPUl();
extern "C" void SCR_eval_KEYWORD_floatdecaffect__FPUl();
extern "C" void SCR_eval_KEYWORD_floatdiv__FPUl();
extern "C" void SCR_eval_KEYWORD_floatdivaffect__FPUl();
extern "C" void SCR_eval_KEYWORD_floatincaffect__FPUl();
extern "C" void SCR_eval_KEYWORD_floatminus__FPUl();
extern "C" void SCR_eval_KEYWORD_floatminus_cst__FPUl();
extern "C" void SCR_eval_KEYWORD_floatminusaffect__FPUl();
extern "C" void SCR_eval_KEYWORD_floatminusaffect_cst__FPUl();
extern "C" void SCR_eval_KEYWORD_floatmul__FPUl();
extern "C" void SCR_eval_KEYWORD_floatmul_cst__FPUl();
extern "C" void SCR_eval_KEYWORD_floatmulaffect__FPUl();
extern "C" void SCR_eval_KEYWORD_floatmulaffect_cst__FPUl();
extern "C" void SCR_eval_KEYWORD_floatneg__FPUl();
extern "C" void SCR_eval_KEYWORD_floatnot__FPUl();
extern "C" void SCR_eval_KEYWORD_floatplus__FPUl();
extern "C" void SCR_eval_KEYWORD_floatplus_cst__FPUl();
extern "C" void SCR_eval_KEYWORD_floatplusaffect__FPUl();
extern "C" void SCR_eval_KEYWORD_floatplusaffect_cst__FPUl();
extern "C" void SCR_eval_KEYWORD_globalvarEX__FPUl();
extern "C" void SCR_eval_KEYWORD_globalvar_a3__FPUl();
extern "C" void SCR_eval_KEYWORD_inprocstack__FPUl();
extern "C" void SCR_eval_KEYWORD_intdecaffect__FPUl();
extern "C" void SCR_eval_KEYWORD_intdifferent__FPUl();
extern "C" void SCR_eval_KEYWORD_intdiv__FPUl();
extern "C" void SCR_eval_KEYWORD_intdivaffect__FPUl();
extern "C" void SCR_eval_KEYWORD_intgreat__FPUl();
extern "C" void SCR_eval_KEYWORD_intgreateq__FPUl();
extern "C" void SCR_eval_KEYWORD_intincaffect__FPUl();
extern "C" void SCR_eval_KEYWORD_intless__FPUl();
extern "C" void SCR_eval_KEYWORD_intlesseq__FPUl();
extern "C" void SCR_eval_KEYWORD_intminus__FPUl();
extern "C" void SCR_eval_KEYWORD_intminus_cst__FPUl();
extern "C" void SCR_eval_KEYWORD_intminusaffect__FPUl();
extern "C" void SCR_eval_KEYWORD_intminusaffect_cst__FPUl();
extern "C" void SCR_eval_KEYWORD_intmul__FPUl();
extern "C" void SCR_eval_KEYWORD_intmul_cst__FPUl();
extern "C" void SCR_eval_KEYWORD_intmulaffect__FPUl();
extern "C" void SCR_eval_KEYWORD_intmulaffect_cst__FPUl();
extern "C" void SCR_eval_KEYWORD_intneg__FPUl();
extern "C" void SCR_eval_KEYWORD_intnot__FPUl();
extern "C" void SCR_eval_KEYWORD_intplus__FPUl();
extern "C" void SCR_eval_KEYWORD_intplus_cst__FPUl();
extern "C" void SCR_eval_KEYWORD_intplusaffect__FPUl();
extern "C" void SCR_eval_KEYWORD_intplusaffect_cst__FPUl();
extern "C" void SCR_eval_KEYWORD_invert__FPUl();
extern "C" void SCR_eval_KEYWORD_jump__FPUl();
extern "C" void SCR_eval_KEYWORD_jumpand__FPUl();
extern "C" void SCR_eval_KEYWORD_jumpfalse__FPUl();
extern "C" void SCR_eval_KEYWORD_jumpfalsesp__FPUl();
extern "C" void SCR_eval_KEYWORD_jumpff__FPUl();
extern "C" void SCR_eval_KEYWORD_jumpor__FPUl();
extern "C" void SCR_eval_KEYWORD_jumptestend__FPUl();
extern "C" void SCR_eval_KEYWORD_jumptrue__FPUl();
extern "C" void SCR_eval_KEYWORD_jumptruesp__FPUl();
extern "C" void SCR_eval_KEYWORD_localvar__FPUl();
extern "C" void SCR_eval_KEYWORD_localvar_a1__FPUl();
extern "C" void SCR_eval_KEYWORD_localvar_a2__FPUl();
extern "C" void SCR_eval_KEYWORD_localvar_a3__FPUl();
extern "C" void SCR_eval_KEYWORD_localvar_intdecaffect__FPUl();
extern "C" void SCR_eval_KEYWORD_localvar_intincaffect__FPUl();
extern "C" void SCR_eval_KEYWORD_m44affect__FPUl();
extern "C" void SCR_eval_KEYWORD_makeaddress__FPUl();
extern "C" void SCR_eval_KEYWORD_mcall__FPUl();
extern "C" void SCR_eval_KEYWORD_meta__FPUl();
extern "C" void SCR_eval_KEYWORD_mmcall__FPUl();
extern "C" void SCR_eval_KEYWORD_moduloaffect__FPUl();
extern "C" void SCR_eval_KEYWORD_moduloaffect_cst__FPUl();
extern "C" void SCR_eval_KEYWORD_moduloop__FPUl();
extern "C" void SCR_eval_KEYWORD_moduloop_cst__FPUl();
extern "C" void SCR_eval_KEYWORD_orop__FPUl();
extern "C" void SCR_eval_KEYWORD_orop_cst__FPUl();
extern "C" void SCR_eval_KEYWORD_oropaffect__FPUl();
extern "C" void SCR_eval_KEYWORD_oropaffect_cst__FPUl();
extern "C" void SCR_eval_KEYWORD_outprocstack__FPUl();
extern "C" void SCR_eval_KEYWORD_pfloat_add__FPUl();
extern "C" void SCR_eval_KEYWORD_pfloat_get__FPUl();
extern "C" void SCR_eval_KEYWORD_pfloat_set__FPUl();
extern "C" void SCR_eval_KEYWORD_pint16_add__FPUl();
extern "C" void SCR_eval_KEYWORD_pint16_get__FPUl();
extern "C" void SCR_eval_KEYWORD_pint16_set__FPUl();
extern "C" void SCR_eval_KEYWORD_pint_add__FPUl();
extern "C" void SCR_eval_KEYWORD_pint_get__FPUl();
extern "C" void SCR_eval_KEYWORD_pint_set__FPUl();
extern "C" void SCR_eval_KEYWORD_poppproc__FPUl();
extern "C" void SCR_eval_KEYWORD_popproc__FPUl();
extern "C" void SCR_eval_KEYWORD_returnpp__FPUl();
extern "C" void SCR_eval_KEYWORD_sleft__FPUl();
extern "C" void SCR_eval_KEYWORD_sleft_cst__FPUl();
extern "C" void SCR_eval_KEYWORD_sleftaffect__FPUl();
extern "C" void SCR_eval_KEYWORD_sleftaffect_cst__FPUl();
extern "C" void SCR_eval_KEYWORD_sright__FPUl();
extern "C" void SCR_eval_KEYWORD_sright_cst__FPUl();
extern "C" void SCR_eval_KEYWORD_srightaffect__FPUl();
extern "C" void SCR_eval_KEYWORD_srightaffect_cst__FPUl();
extern "C" void SCR_eval_KEYWORD_switch__FPUl();
extern "C" void SCR_eval_KEYWORD_ultramdfglobal__FPUl();
extern "C" void SCR_eval_KEYWORD_ultramdflocal__FPUl();
extern "C" void SCR_eval_KEYWORD_ultraobjglobal__FPUl();
extern "C" void SCR_eval_KEYWORD_ultraobjlocal__FPUl();
extern "C" void SCR_eval_KEYWORD_ultras1__FPUl();
extern "C" void SCR_eval_KEYWORD_ultras2__FPUl();
extern "C" void SCR_eval_KEYWORD_ultras3__FPUl();
extern "C" void SCR_eval_KEYWORD_ultras__FPUl();
extern "C" void SCR_eval_KEYWORD_ultrauniv__FPUl();
extern "C" void SCR_eval_KEYWORD_vcall__FPUl();
extern "C" void SCR_eval_KEYWORD_vecaffect__FPUl();
extern "C" void SCR_eval_KEYWORD_vecdifferent__FPUl();
extern "C" void SCR_eval_KEYWORD_vecdiv__FPUl();
extern "C" void SCR_eval_KEYWORD_vecdivaffect__FPUl();
extern "C" void SCR_eval_KEYWORD_vecequal__FPUl();
extern "C" void SCR_eval_KEYWORD_vecminus__FPUl();
extern "C" void SCR_eval_KEYWORD_vecminusaffect__FPUl();
extern "C" void SCR_eval_KEYWORD_vecmul1__FPUl();
extern "C" void SCR_eval_KEYWORD_vecmul2__FPUl();
extern "C" void SCR_eval_KEYWORD_vecmul3__FPUl();
extern "C" void SCR_eval_KEYWORD_vecmulaffect__FPUl();
extern "C" void SCR_eval_KEYWORD_vecneg__FPUl();
extern "C" void SCR_eval_KEYWORD_vecplus__FPUl();
extern "C" void SCR_eval_KEYWORD_vecplusaffect__FPUl();
extern "C" void SCR_eval_KEYWORD_wait__FPUl();
extern "C" void SCR_eval_KEYWORD_xoraffect__FPUl();
extern "C" void SCR_eval_KEYWORD_xoraffect_cst__FPUl();
extern "C" void SCR_eval_KEYWORD_xorop__FPUl();
extern "C" void SCR_eval_KEYWORD_xorop_cst__FPUl();
extern "C" void TIME_GetDT__FPUl();
extern "C" void fn_800CC42C();
extern "C" void fn_800CC560();
extern "C" void fn_800CC730();
extern "C" void fn_800CC950();
extern "C" void fn_800CCA98();
extern "C" void fn_800CCBE4();
extern "C" void fn_800CCD2C();
extern "C" void fn_800CCE5C();
extern "C" void fn_800CCF3C();
extern "C" void fn_800CD028();
extern "C" void fn_800D0284();
extern "C" void fn_800D23B0();
extern "C" void fn_800D23EC();
extern "C" void fn_800D290C();
extern "C" void fn_800D2950();
extern "C" void fn_800D2958();
extern "C" void fn_800D2BF0();
extern "C" void fn_800D4750();
extern "C" void fn_800D47AC();
extern "C" void fn_800D4818();
extern "C" void fn_800D4888();
extern "C" void fn_800D48F8();
extern "C" void fn_800D4964();
extern "C" void fn_800D49D4();
extern "C" void fn_800D5414();
extern "C" void fn_800D5534();
extern "C" void fn_800D566C();
extern "C" void fn_800D57BC();
extern "C" void fn_800D589C();
extern "C" void fn_800D5994();
extern "C" void fn_800D5AA4();
extern "C" void fn_800D5BCC();
extern "C" void fn_800D5CA8();
extern "C" void fn_800D5D98();
extern "C" void fn_800D5EA0();
extern "C" void fn_800D5FC0();
extern "C" void fn_800D609C();
extern "C" void fn_800D618C();
extern "C" void fn_800D73D4();
extern "C" void fn_800D749C();
extern "C" void fn_800D7590();
extern "C" void fn_800DC74C();
extern "C" void fn_800DC7C0();
extern "C" void fn_800DC7F4();
extern "C" void fn_800DC854();
extern "C" void fn_800DC928();
extern "C" void fn_800DC95C();
extern "C" void fn_800DC998();
extern "C" void fn_800DC9D0();
extern "C" void fn_800DCA18();
extern "C" void fn_800DCA60();
extern "C" void fn_800DCB20();
extern "C" void fn_800DCB60();
extern "C" void fn_800DCBA4();
extern "C" void fn_800DCBDC();
extern "C" void fn_800DCC1C();
extern "C" void fn_800DCDF4();
extern "C" void fn_800DCE68();
extern "C" void fn_800DCEC0();
extern "C" void fn_800DCF10();
extern "C" void fn_800DCF68();
extern "C" void fn_800DCFD8();
extern "C" void fn_800DD08C();
extern "C" void fn_800DD13C();
extern "C" void fn_800E87A4();
extern "C" void fn_800E8830();
extern "C" void fn_800E88BC();
extern "C" void fn_800E8948();
extern "C" void fn_800E89D0();
extern "C" void fn_800E8AFC();
extern "C" void fn_800E8B84();
extern "C" void fn_800E8C04();
extern "C" void fn_800E8C48();
extern "C" void fn_800E8C78();
extern "C" void fn_800E8CCC();
extern "C" void fn_800E8D98();
extern "C" void fn_800E8E70();
extern "C" void fn_800E8EBC();
extern "C" void fn_800E8F00();
extern "C" void fn_800E8FB8();
extern "C" void fn_800E9078();
extern "C" void fn_800E913C();
extern "C" void fn_800E92CC();
extern "C" void fn_800E9304();
extern "C" void fn_800E9354();
extern "C" void fn_800E93C0();
extern "C" void fn_800E942C();
extern "C" void fn_800E946C();
extern "C" void fn_800E94D4();
extern "C" void fn_800E950C();
extern "C" void fn_800E9564();
extern "C" void fn_800E95F0();
extern "C" void fn_800E9698();
extern "C" void fn_800E9724();
extern "C" void fn_800E9770();
extern "C" void fn_800E97D8();
extern "C" void fn_800E9810();
extern "C" void fn_800E98EC();
extern "C" void fn_800E9978();
extern "C" void fn_800E9A14();
extern "C" void fn_800E9AA4();
extern "C" void fn_800E9B0C();
extern "C" void fn_800E9B4C();
extern "C" void fn_800E9BB4();
extern "C" void fn_800E9C1C();
extern "C" void fn_800E9C80();
extern "C" void fn_800E9CC4();
extern "C" void fn_800E9D0C();
extern "C" void fn_800E9D48();
extern "C" void fn_800E9DA8();
extern "C" void fn_800E9E34();
extern "C" void fn_800E9E68();
extern "C" void fn_800E9EB4();
extern "C" void fn_800E9F04();
extern "C" void fn_800E9F68();
extern "C" void fn_800E9FDC();
extern "C" void fn_800EA034();
extern "C" void fn_800EA0F8();
extern "C" void fn_800EA12C();
extern "C" void fn_800EA138();
extern "C" void fn_800EA168();
extern "C" void fn_800EA19C();
extern "C" void fn_800EA268();
extern "C" void fn_800EA338();
extern "C" void fn_800EA408();
extern "C" void fn_800EA4D8();
extern "C" void fn_800EA5A8();
extern "C" void fn_800EA678();
extern "C" void fn_800EA744();
extern "C" void fn_800EA778();
extern "C" void fn_800EA848();
extern "C" void fn_800EA918();
extern "C" void fn_800EA9E4();
extern "C" void fn_800EAA1C();
extern "C" void fn_800EAAEC();
extern "C" void fn_800EAC4C();
extern "C" void fn_800EAC80();
extern "C" void fn_800EACB4();
extern "C" void fn_800EACBC();
extern "C" void fn_800EAD8C();
extern "C" void fn_800EAE64();
extern "C" void fn_800EAF34();
extern "C" void fn_800EB008();
extern "C" void fn_800EB0E0();
extern "C" void fn_800EB1B8();
extern "C" void fn_800EB288();
extern "C" void fn_800EB360();
extern "C" void fn_800EB434();
extern "C" void fn_800EB50C();
extern "C" void fn_800EB5E0();
extern "C" void fn_800EB6A8();
extern "C" void fn_800EB77C();
extern "C" void fn_800EB878();
extern "C" void fn_800EB948();
extern "C" void fn_800EBA24();
extern "C" void fn_800EBA58();
extern "C" void fn_800EBA8C();
extern "C" void fn_800EBAC0();
extern "C" void fn_800EBAF8();
extern "C" void fn_800EBB2C();
extern "C" void fn_800EBB64();
extern "C" void fn_800EBC30();
extern "C" void fn_800EBD0C();
extern "C" void fn_800EBD6C();
extern "C" void fn_800EBE48();
extern "C" void fn_800EBF18();
extern "C" void fn_800EC020();
extern "C" void fn_800EC07C();
extern "C" void fn_800EC0FC();
extern "C" void fn_800EC14C();
extern "C" void fn_800EC1A4();
extern "C" void fn_800EC1F0();
extern "C" void fn_800EC228();
extern "C" void fn_800EC2AC();
extern "C" void fn_800EC2EC();
extern "C" void fn_800EC32C();
extern "C" void fn_800EC3E4();
extern "C" void fn_800EC468();
extern "C" void fn_800EC4C8();
extern "C" void fn_800EC514();
extern "C" void fn_800EC564();
extern "C" void fn_800EC63C();
extern "C" void fn_800EC6A0();
extern "C" void fn_800EC728();
extern "C" void fn_800EC7E0();
extern "C" void fn_800EC858();
extern "C" void fn_800EC900();
extern "C" void fn_800EC964();
extern "C" void fn_800ECA9C();
extern "C" void fn_800ECB0C();
extern "C" void fn_800ECB80();
extern "C" void fn_800ECBB8();
extern "C" void fn_800ECBFC();
extern "C" void fn_800ECCA4();
extern "C" void fn_800ECDAC();
extern "C" void fn_800ECF78();
extern "C" void fn_800ECFC0();
extern "C" void fn_800ED078();
extern "C" void fn_800ED100();
extern "C" void fn_800ED188();
extern "C" void fn_800ED1D4();
extern "C" void fn_800ED260();
extern "C" void fn_800ED2D4();
extern "C" void fn_800ED35C();
extern "C" void fn_800ED49C();
extern "C" void fn_800ED4D4();
extern "C" void fn_800ED54C();
extern "C" void fn_800ED5C4();
extern "C" void fn_800ED630();
extern "C" void fn_800ED6B0();
extern "C" void fn_800ED710();
extern "C" void fn_800ED74C();
extern "C" void fn_800ED7AC();
extern "C" void fn_800ED80C();
extern "C" void fn_800ED854();
extern "C" void fn_800ED8D8();
extern "C" void fn_800ED938();
extern "C" void fn_800EDA14();
extern "C" void fn_800EDA64();
extern "C" void fn_800EDAD4();
extern "C" void fn_800EDB40();
extern "C" void fn_800EDBE4();
extern "C" void fn_800EDC48();
extern "C" void fn_800EDD18();
extern "C" void fn_800EDDF4();
extern "C" void fn_800EDE74();
extern "C" void fn_800EDEB4();
extern "C" void fn_800EDEF8();
extern "C" void fn_800EDF4C();
extern "C" void fn_800EDF8C();
extern "C" void fn_800EDFD8();
extern "C" void fn_800EE038();
extern "C" void fn_800EE094();
extern "C" void fn_800EE0DC();
extern "C" void fn_800EE120();
extern "C" void fn_800EE164();
extern "C" void fn_800EE1A8();
extern "C" void fn_800EE1EC();
extern "C" void fn_800EE230();
extern "C" void fn_800EE274();
extern "C" void fn_800EE2B4();
extern "C" void fn_800EE2F4();
extern "C" void fn_800EE334();
extern "C" void fn_800EE378();
extern "C" void fn_800EE3C4();
extern "C" void fn_800EE410();
extern "C" void fn_800EE478();
extern "C" void fn_800EE4F8();
extern "C" void fn_800EE548();
extern "C" void fn_800EE598();
extern "C" void fn_800EE5E8();
extern "C" void fn_800EE634();
extern "C" void fn_800EE680();
extern "C" void fn_800EE6DC();
extern "C" void fn_800EE710();
extern "C" void fn_800EE7BC();
extern "C" void fn_800EE818();
extern "C" void fn_800EE870();
extern "C" void fn_800EE8C8();
extern "C" void fn_800EE910();
extern "C" void fn_800EE964();
extern "C" void fn_800EE9A4();
extern "C" void fn_800EEA3C();
extern "C" void fn_800EEAC4();
extern "C" void fn_800EEB50();
extern "C" void fn_800EEBA0();
extern "C" void fn_800EEC2C();
extern "C" void fn_800EEC9C();
extern "C" void fn_800EECF0();
extern "C" void fn_800EED44();
extern "C" void fn_800EED98();
extern "C" void fn_800EEDEC();
extern "C" void fn_800EEE40();
extern "C" void fn_800EEEE0();
extern "C" void fn_800EEF74();
extern "C" void fn_800EF020();
extern "C" void fn_800EF06C();
extern "C" void fn_800EF0D4();
extern "C" void fn_800EF154();
extern "C" void fn_800EF1E8();
extern "C" void fn_800EF254();
extern "C" void fn_800EF310();
extern "C" void fn_800EF370();
extern "C" void fn_800EF3D8();
extern "C" void fn_800EF438();
extern "C" void fn_800EF4F4();
extern "C" void fn_800EF554();
extern "C" void fn_800EF5BC();
extern "C" void fn_800EF798();
extern "C" void fn_800EF7D8();
extern "C" void fn_800EF81C();
extern "C" void fn_800EFA88();
extern "C" void fn_800EFABC();
extern "C" void fn_800EFAF4();
extern "C" void fn_800EFB24();
extern "C" void fn_800EFB58();
extern "C" void fn_800EFB98();
extern "C" void fn_800EFBF4();
extern "C" void fn_800EFC4C();
extern "C" void fn_800EFC9C();
extern "C" void fn_800EFCF4();
extern "C" void fn_800EFD50();
extern "C" void fn_800EFDA4();
extern "C" void fn_800EFDF0();
extern "C" void fn_800EFE34();
extern "C" void fn_800EFE7C();
extern "C" void fn_800EFEBC();
extern "C" void fn_800EFF00();
extern "C" void fn_800EFFE0();
extern "C" void fn_800F0048();
extern "C" void fn_800F007C();
extern "C" void fn_800F00F4();
extern "C" void fn_800F013C();
extern "C" void fn_800F0190();
extern "C" void fn_800F01DC();
extern "C" void fn_800F0238();
extern "C" void fn_800F026C();
extern "C" void fn_800F0328();
extern "C" void fn_800F038C();
extern "C" void fn_800F03C4();
extern "C" void fn_800F03F8();
extern "C" void fn_800F042C();
extern "C" void fn_800F045C();
extern "C" void fn_800F0490();
extern "C" void fn_800F04C0();
extern "C" void fn_800F04F4();
extern "C" void fn_800F0528();
extern "C" void fn_800F055C();
extern "C" void fn_800F059C();
extern "C" void fn_800F05D4();
extern "C" void fn_800F0604();
extern "C" void fn_800F0634();
extern "C" void fn_800F0758();
extern "C" void fn_800F081C();
extern "C" void fn_800F08EC();
extern "C" void fn_800F0938();
extern "C" void fn_800F0994();
extern "C" void fn_800F09EC();
extern "C" void fn_800F0A8C();
extern "C" void fn_800F0AE8();
extern "C" void fn_800F0B50();
extern "C" void fn_800F0BBC();
extern "C" void fn_800F0BFC();
extern "C" void fn_800F0C48();
extern "C" void fn_800F0C98();
extern "C" void fn_800F0D00();
extern "C" void fn_800F0D58();
extern "C" void fn_800F0D9C();
extern "C" void fn_800F0DD8();
extern "C" void fn_800F0EE8();
extern "C" void fn_800F107C();
extern "C" void fn_800F1150();
extern "C" void fn_800F1250();
extern "C" void fn_800F1328();
extern "C" void fn_800F13EC();
extern "C" void fn_800F1428();
extern "C" void fn_800F1508();
extern "C" void fn_800F160C();
extern "C" void fn_800F16F0();
extern "C" void fn_800F17CC();
extern "C" void fn_800F18CC();
extern "C" void fn_800F19DC();
extern "C" void fn_800F1AA8();
extern "C" void fn_800F1C00();
extern "C" void fn_800F1D3C();
extern "C" void fn_800F1E2C();
extern "C" void fn_800F1F24();
extern "C" void fn_800F2050();
extern "C" void fn_800F212C();
extern "C" void fn_800F2200();
extern "C" void fn_800F22C4();
extern "C" void fn_800F2354();
extern "C" void fn_800F2394();
extern "C" void fn_800F23EC();
extern "C" void fn_800F2484();
extern "C" void fn_800F254C();
extern "C" void fn_800F2594();
extern "C" void fn_800F25CC();
extern "C" void fn_800F2608();
extern "C" void fn_800F2704();
extern "C" void fn_800F2748();
extern "C" void fn_800F277C();
extern "C" void fn_800F27BC();
extern "C" void fn_800F2810();
extern "C" void fn_800F285C();
extern "C" void fn_800F28E4();
extern "C" void fn_800F2988();
extern "C" void fn_800F2A34();
extern "C" void fn_800F2AE0();
extern "C" void fn_800F2B40();
extern "C" void fn_800F2B9C();
extern "C" void fn_800F2C04();
extern "C" void fn_800F2C38();
extern "C" void fn_800F2C84();
extern "C" void fn_800F2D9C();
extern "C" void fn_800F2DE0();
extern "C" void fn_800F2E1C();
extern "C" void fn_800F2E68();
extern "C" void fn_800F2EB4();
extern "C" void fn_800F2EF0();
extern "C" void fn_800F2F7C();
extern "C" void fn_800F3034();
extern "C" void fn_800F30F4();
extern "C" void fn_800F31B4();
extern "C" void fn_800F3254();
extern "C" void fn_800F3300();
extern "C" void fn_800F3364();
extern "C" void fn_800F339C();
extern "C" void fn_800F33D8();
extern "C" void fn_800F34E8();
extern "C" void fn_800F3C70();
extern "C" void fn_800F3E54();
extern "C" void fn_800F4038();
extern "C" void fn_800F4238();
extern "C" void fn_800F4340();
extern "C" void fn_800F43B0();
extern "C" void fn_800F43F0();
extern "C" void fn_800F4434();
extern "C" void fn_800F447C();
extern "C" void fn_800F44BC();
extern "C" void fn_800F4634();
extern "C" void fn_800F46B8();
extern "C" void fn_800F4700();
extern "C" void fn_800F47D0();
extern "C" void fn_800F48B4();
extern "C" void fn_800F4954();
extern "C" void fn_800F49C0();
extern "C" void fn_800F4A18();
extern "C" void fn_800F4A54();
extern "C" void fn_800F4A8C();
extern "C" void fn_800F4AC4();
extern "C" void fn_800F4B5C();
extern "C" void fn_800F4BB0();
extern "C" void fn_800F4C40();
extern "C" void fn_800F4CC0();
extern "C" void fn_800F4D24();
extern "C" void fn_800F4D70();
extern "C" void fn_800F4DA4();
extern "C" void fn_800F4E18();
extern "C" void fn_800F4E54();
extern "C" void fn_800F4EAC();
extern "C" void fn_800F4F08();
extern "C" void fn_800F4F64();
extern "C" void fn_800F4FC0();
extern "C" void fn_800F501C();
extern "C" void fn_800F5078();
extern "C" void fn_800F50E8();
extern "C" void fn_800F5124();
extern "C" void fn_800F5160();
extern "C" void fn_800F51C4();
extern "C" void fn_800F5204();
extern "C" void fn_800F5A28();
extern "C" void fn_800F6858();
extern "C" void fn_800F69A8();
extern "C" void fn_800F69DC();
extern "C" void fn_800F6A3C();
extern "C" void fn_800F6B18();
extern "C" void fn_800F6BEC();
extern "C" void fn_800F6CC0();
extern "C" void fn_800F6D98();
extern "C" void fn_800F6E6C();
extern "C" void fn_800F6F54();
extern "C" void fn_800F7054();
extern "C" void fn_800F7124();
extern "C" void fn_800F71FC();
extern "C" void fn_800F72CC();
extern "C" void fn_800F73CC();
extern "C" void fn_800F74A8();
extern "C" void fn_800F7590();
extern "C" void fn_800F76A8();
extern "C" void fn_800F77A8();
extern "C" void fn_800F7890();
extern "C" void fn_800F7960();
extern "C" void fn_800F7A3C();
extern "C" void fn_800F7B10();
extern "C" void fn_800F7C04();
extern "C" void fn_800F7D50();
extern "C" void fn_800F7E34();
extern "C" void fn_800F7F04();
extern "C" void fn_800F7FE4();
extern "C" void fn_80129A48();
extern "C" void fn_80129ADC();
extern "C" void fn_80129B4C();
extern "C" void fn_80129BC8();
extern "C" void fn_80129C40();
extern "C" void fn_80129CBC();
extern "C" void fn_80129D34();
extern "C" void fn_80129D94();
extern "C" void fn_80129DE0();
extern "C" void fn_80129E78();
extern "C" void fn_80129F2C();
extern "C" void fn_8012A01C();
extern "C" void fn_8012A0E0();
extern "C" void fn_8012A19C();
extern "C" void fn_8012A1E8();
extern "C" void fn_8012A250();
extern "C" void fn_8012A2A0();
extern "C" void fn_8012A2D8();
extern "C" void fn_8012A31C();
extern "C" void fn_8012A3F4();
extern "C" void fn_8012A470();
extern "C" void fn_8012A4B0();
extern "C" void fn_8012A4E4();
extern "C" void fn_8012A51C();
extern "C" void fn_8012A590();
extern "C" void fn_8012A5D0();
extern "C" void fn_8012A678();
extern "C" void fn_8012A728();
extern "C" void fn_801A8918();
extern "C" void fn_801A89B4();
extern "C" void fn_801A8A64();
extern "C" void fn_801A8B48();
extern "C" void fn_801A8BEC();
extern "C" void fn_801A8CB0();
extern "C" void fn_801A8D78();
extern "C" void fn_801A8E4C();
extern "C" void fn_801A8F1C();
extern "C" void fn_801A8FC0();
extern "C" void fn_801A9084();
extern "C" void fn_801A9130();
extern "C" void fn_801A9188();
extern "C" void fn_801A91B8();
extern "C" void fn_801A91E8();
extern "C" void fn_801A9220();
extern "C" void fn_801A9270();
extern "C" void fn_801A9300();
extern "C" void fn_801A9364();
extern "C" void fn_801A940C();
extern "C" void fn_801A94E8();
extern "C" void fn_801A952C();
extern "C" void fn_801A9604();
extern "C" void fn_801A9660();
extern "C" void fn_801A973C();
extern "C" void fn_801A97F4();
extern "C" void fn_801A9834();
extern "C" void fn_801A98C4();
extern "C" void fn_801A9AF8();
extern "C" void fn_801A9B30();
extern "C" void fn_801AA038();
extern "C" void fn_801AA10C();
extern "C" void fn_801AA91C();
extern "C" void fn_801AA9F4();
extern "C" void fn_801AAA78();
extern "C" void fn_801AAB30();
extern "C" void fn_801AABC4();
extern "C" void fn_801AAC74();
extern "C" void fn_801AAE64();
extern "C" void fn_801AAFC8();
extern "C" void fn_801AB020();
extern "C" void fn_801B26E0();
extern "C" void fn_801B2760();
extern "C" void fn_801B2804();
extern "C" void fn_801B28C0();
extern "C" void fn_801B29B4();
extern "C" void fn_801B2A64();
extern "C" void fn_801B2B34();
extern "C" void fn_801B2BF8();
extern "C" void fn_801B2CA8();
extern "C" void fn_801B2D8C();
extern "C" void fn_801B2E54();
extern "C" void fn_801B2F3C();
extern "C" void fn_801B2F98();
extern "C" void fn_801B2FE0();
extern "C" void fn_801B3020();
extern "C" void fn_801B3070();
extern "C" void fn_801B3100();
extern "C" void fn_801B3164();
extern "C" void fn_801B320C();
extern "C" void fn_801B32E8();
extern "C" void fn_801B332C();
extern "C" void fn_801B3480();
extern "C" void fn_801B354C();
extern "C" void fn_801B361C();
extern "C" void fn_801B36EC();

// ---- 0x800DE4A4
extern "C" void fn_800DE4A4(SCR* self) {
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D0284;
        unsigned long v = (unsigned long)self->id + 0x7D00000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D0284;
        unsigned long v = (unsigned long)self->id + 0x7D10000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D0284;
        unsigned long v = (unsigned long)self->id + 0x7D20000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_switch__FPUl;
        unsigned long v = (unsigned long)self->id + 0x7D30000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D0284;
        unsigned long v = (unsigned long)self->id + 0x7D40000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D0284;
        unsigned long v = (unsigned long)self->id + 0x7D50000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D0284;
        unsigned long v = (unsigned long)self->id + 0x7D60000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D0284;
        unsigned long v = (unsigned long)self->id + 0x7D70000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D0284;
        unsigned long v = (unsigned long)self->id + 0x7FF0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D0284;
        unsigned long v = (unsigned long)self->id + 0x8000000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D0284;
        unsigned long v = (unsigned long)self->id + 0x8010000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D0284;
        unsigned long v = (unsigned long)self->id + 0x8020000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D0284;
        unsigned long v = (unsigned long)self->id + 0x8030000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D0284;
        unsigned long v = (unsigned long)self->id + 0x8040000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D0284;
        unsigned long v = (unsigned long)self->id + 0x8050000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D0284;
        unsigned long v = (unsigned long)self->id + 0x8060000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D0284;
        unsigned long v = (unsigned long)self->id + 0x8070000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D0284;
        unsigned long v = (unsigned long)self->id + 0x8080000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D0284;
        unsigned long v = (unsigned long)self->id + 0x8090000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D0284;
        unsigned long v = (unsigned long)self->id + 0x80A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D0284;
        unsigned long v = (unsigned long)self->id + 0x80B0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D23B0;
        unsigned long v = (unsigned long)self->id + 0x80C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D23EC;
        unsigned long v = (unsigned long)self->id + 0x80D0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D23EC;
        unsigned long v = (unsigned long)self->id + 0x80E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_ultrauniv__FPUl;
        unsigned long v = (unsigned long)self->id + 0x80F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_ultras__FPUl;
        unsigned long v = (unsigned long)self->id + 0x8100000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_ultras__FPUl;
        unsigned long v = (unsigned long)self->id + 0x8110000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D0284;
        unsigned long v = (unsigned long)self->id + 0x8120000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D290C;
        unsigned long v = (unsigned long)self->id + 0x8160000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D2950;
        unsigned long v = (unsigned long)self->id + 0x8170000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D2958;
        unsigned long v = (unsigned long)self->id + 0x8180000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_meta__FPUl;
        unsigned long v = (unsigned long)self->id + 0x8190000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_duringinit__FPUl;
        unsigned long v = (unsigned long)self->id + 0x81A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_during__FPUl;
        unsigned long v = (unsigned long)self->id + 0x81B0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_wait__FPUl;
        unsigned long v = (unsigned long)self->id + 0x81C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_cfloat__FPUl;
        unsigned long v = (unsigned long)self->id + 0x81D0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D2BF0;
        unsigned long v = (unsigned long)self->id + 0x81E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_exectrack__FPUl;
        unsigned long v = (unsigned long)self->id + 0x81F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_cvector__FPUl;
        unsigned long v = (unsigned long)self->id + 0x8200000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_popproc__FPUl;
        unsigned long v = (unsigned long)self->id + 0x8210000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_call__FPUl;
        unsigned long v = (unsigned long)self->id + 0x8220000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_inprocstack__FPUl;
        unsigned long v = (unsigned long)self->id + 0x8230000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_outprocstack__FPUl;
        unsigned long v = (unsigned long)self->id + 0x8240000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0x8280000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field_a1__FPUl;
        unsigned long v = (unsigned long)self->id + 0x8290000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field_a2__FPUl;
        unsigned long v = (unsigned long)self->id + 0x82A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field_a3__FPUl;
        unsigned long v = (unsigned long)self->id + 0x82B0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_poppproc__FPUl;
        unsigned long v = (unsigned long)self->id + 0x82C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D0284;
        unsigned long v = (unsigned long)self->id + 0x82F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D0284;
        unsigned long v = (unsigned long)self->id + 0x8300000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_vcall__FPUl;
        unsigned long v = (unsigned long)self->id + 0x8310000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_mcall__FPUl;
        unsigned long v = (unsigned long)self->id + 0x8320000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_cvector4__FPUl;
        unsigned long v = (unsigned long)self->id + 0x8330000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_jumpfalsesp__FPUl;
        unsigned long v = (unsigned long)self->id + 0x8340000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_jump__FPUl;
        unsigned long v = (unsigned long)self->id + 0x8350000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_jumpfalse__FPUl;
        unsigned long v = (unsigned long)self->id + 0x8360000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_jumptrue__FPUl;
        unsigned long v = (unsigned long)self->id + 0x8370000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_jumpff__FPUl;
        unsigned long v = (unsigned long)self->id + 0x8380000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_jumptruesp__FPUl;
        unsigned long v = (unsigned long)self->id + 0x8390000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_sleft__FPUl;
        unsigned long v = (unsigned long)self->id + 0x9CE0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_sright__FPUl;
        unsigned long v = (unsigned long)self->id + 0x9CF0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_orop__FPUl;
        unsigned long v = (unsigned long)self->id + 0x9D00000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_andop__FPUl;
        unsigned long v = (unsigned long)self->id + 0x9D10000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_moduloop__FPUl;
        unsigned long v = (unsigned long)self->id + 0x9D20000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_xorop__FPUl;
        unsigned long v = (unsigned long)self->id + 0x9D30000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_invert__FPUl;
        unsigned long v = (unsigned long)self->id + 0x9D40000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_sleftaffect__FPUl;
        unsigned long v = (unsigned long)self->id + 0x9D50000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_srightaffect__FPUl;
        unsigned long v = (unsigned long)self->id + 0x9D60000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_oropaffect__FPUl;
        unsigned long v = (unsigned long)self->id + 0x9D70000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_andopaffect__FPUl;
        unsigned long v = (unsigned long)self->id + 0x9D80000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_moduloaffect__FPUl;
        unsigned long v = (unsigned long)self->id + 0x9D90000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_xoraffect__FPUl;
        unsigned long v = (unsigned long)self->id + 0x9DA0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_affect4__FPUl;
        unsigned long v = (unsigned long)self->id + 0x9F60000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_affectX__FPUl;
        unsigned long v = (unsigned long)self->id + 0x9F70000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_intminus__FPUl;
        unsigned long v = (unsigned long)self->id + 0xA280000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_intplus__FPUl;
        unsigned long v = (unsigned long)self->id + 0xA290000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_intmul__FPUl;
        unsigned long v = (unsigned long)self->id + 0xA2A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_intdiv__FPUl;
        unsigned long v = (unsigned long)self->id + 0xA2B0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_intnot__FPUl;
        unsigned long v = (unsigned long)self->id + 0xA2C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_intneg__FPUl;
        unsigned long v = (unsigned long)self->id + 0xA2D0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_intplusaffect__FPUl;
        unsigned long v = (unsigned long)self->id + 0xA2E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_intincaffect__FPUl;
        unsigned long v = (unsigned long)self->id + 0xA2F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_intminusaffect__FPUl;
        unsigned long v = (unsigned long)self->id + 0xA300000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_intdecaffect__FPUl;
        unsigned long v = (unsigned long)self->id + 0xA310000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_intmulaffect__FPUl;
        unsigned long v = (unsigned long)self->id + 0xA320000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_intdivaffect__FPUl;
        unsigned long v = (unsigned long)self->id + 0xA330000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_intdifferent__FPUl;
        unsigned long v = (unsigned long)self->id + 0xA460000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_intgreateq__FPUl;
        unsigned long v = (unsigned long)self->id + 0xA470000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_intgreat__FPUl;
        unsigned long v = (unsigned long)self->id + 0xA480000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_intlesseq__FPUl;
        unsigned long v = (unsigned long)self->id + 0xA490000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_intless__FPUl;
        unsigned long v = (unsigned long)self->id + 0xA4A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D4750;
        unsigned long v = (unsigned long)self->id + 0xA4B0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_floatminus__FPUl;
        unsigned long v = (unsigned long)self->id + 0xA8C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_floatplus__FPUl;
        unsigned long v = (unsigned long)self->id + 0xA8D0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_floatmul__FPUl;
        unsigned long v = (unsigned long)self->id + 0xA8E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_floatdiv__FPUl;
        unsigned long v = (unsigned long)self->id + 0xA8F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_floatnot__FPUl;
        unsigned long v = (unsigned long)self->id + 0xA900000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_floatneg__FPUl;
        unsigned long v = (unsigned long)self->id + 0xA910000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_floatplusaffect__FPUl;
        unsigned long v = (unsigned long)self->id + 0xA920000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_floatincaffect__FPUl;
        unsigned long v = (unsigned long)self->id + 0xA930000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_floatminusaffect__FPUl;
        unsigned long v = (unsigned long)self->id + 0xA940000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_floatdecaffect__FPUl;
        unsigned long v = (unsigned long)self->id + 0xA950000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_floatmulaffect__FPUl;
        unsigned long v = (unsigned long)self->id + 0xA960000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_floatdivaffect__FPUl;
        unsigned long v = (unsigned long)self->id + 0xA970000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D47AC;
        unsigned long v = (unsigned long)self->id + 0xAAA0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D4818;
        unsigned long v = (unsigned long)self->id + 0xAAB0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D4888;
        unsigned long v = (unsigned long)self->id + 0xAAC0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D48F8;
        unsigned long v = (unsigned long)self->id + 0xAAD0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D4964;
        unsigned long v = (unsigned long)self->id + 0xAAE0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D49D4;
        unsigned long v = (unsigned long)self->id + 0xAAF0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_vecequal__FPUl;
        unsigned long v = (unsigned long)self->id + 0xAF00000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_vecdifferent__FPUl;
        unsigned long v = (unsigned long)self->id + 0xAF10000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_vecminus__FPUl;
        unsigned long v = (unsigned long)self->id + 0xAF20000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_vecplus__FPUl;
        unsigned long v = (unsigned long)self->id + 0xAF30000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_vecmul1__FPUl;
        unsigned long v = (unsigned long)self->id + 0xAF40000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_vecmul2__FPUl;
        unsigned long v = (unsigned long)self->id + 0xAF50000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_vecdiv__FPUl;
        unsigned long v = (unsigned long)self->id + 0xAF60000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_vecneg__FPUl;
        unsigned long v = (unsigned long)self->id + 0xAF70000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_vecaffect__FPUl;
        unsigned long v = (unsigned long)self->id + 0xAF80000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_vecplusaffect__FPUl;
        unsigned long v = (unsigned long)self->id + 0xAF90000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_vecminusaffect__FPUl;
        unsigned long v = (unsigned long)self->id + 0xAFA0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_vecmulaffect__FPUl;
        unsigned long v = (unsigned long)self->id + 0xAFB0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_vecdivaffect__FPUl;
        unsigned long v = (unsigned long)self->id + 0xAFC0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_mmcall__FPUl;
        unsigned long v = (unsigned long)self->id + 0xAFD0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_vecmul3__FPUl;
        unsigned long v = (unsigned long)self->id + 0xAFE0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_localvar__FPUl;
        unsigned long v = (unsigned long)self->id + 0xBBA0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_localvar_a1__FPUl;
        unsigned long v = (unsigned long)self->id + 0xBBB0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_localvar_a2__FPUl;
        unsigned long v = (unsigned long)self->id + 0xBBC0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_localvar_a3__FPUl;
        unsigned long v = (unsigned long)self->id + 0xBBD0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_fctvar__FPUl;
        unsigned long v = (unsigned long)self->id + 0xBEC0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_fctvar_a1__FPUl;
        unsigned long v = (unsigned long)self->id + 0xBED0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_fctvar_a2__FPUl;
        unsigned long v = (unsigned long)self->id + 0xBEE0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_fctvar_a3__FPUl;
        unsigned long v = (unsigned long)self->id + 0xBEF0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D5BCC;
        unsigned long v = (unsigned long)self->id + 0xBFE0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D5CA8;
        unsigned long v = (unsigned long)self->id + 0xBFF0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D5D98;
        unsigned long v = (unsigned long)self->id + 0xC000000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D5EA0;
        unsigned long v = (unsigned long)self->id + 0xC010000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D57BC;
        unsigned long v = (unsigned long)self->id + 0xC080000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D589C;
        unsigned long v = (unsigned long)self->id + 0xC090000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D5994;
        unsigned long v = (unsigned long)self->id + 0xC0A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D5AA4;
        unsigned long v = (unsigned long)self->id + 0xC0B0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D5FC0;
        unsigned long v = (unsigned long)self->id + 0xC1E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D609C;
        unsigned long v = (unsigned long)self->id + 0xC1F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D618C;
        unsigned long v = (unsigned long)self->id + 0xC200000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_globalvar_a3__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC210000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_globalvarEX__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC280000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D5414;
        unsigned long v = (unsigned long)self->id + 0xC290000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D5534;
        unsigned long v = (unsigned long)self->id + 0xC2A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D566C;
        unsigned long v = (unsigned long)self->id + 0xC2B0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D0284;
        unsigned long v = (unsigned long)self->id + 0xC2C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D0284;
        unsigned long v = (unsigned long)self->id + 0xC2D0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_csignal__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC2E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_m44affect__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC2F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_returnpp__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC300000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_cvector000__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC310000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_cvector001__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC320000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_affect44__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC330000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_intminus_cst__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC340000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_intplus_cst__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC350000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_intmul_cst__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC360000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_sleft_cst__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC370000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_sright_cst__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC380000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_orop_cst__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC390000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_andop_cst__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC3A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_moduloop_cst__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC3B0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_xorop_cst__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC3C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_floatminus_cst__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC3D0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_floatplus_cst__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC3E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_floatmul_cst__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC3F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_intminusaffect_cst__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC400000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_intplusaffect_cst__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC410000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_intmulaffect_cst__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC420000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_sleftaffect_cst__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC430000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_srightaffect_cst__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC440000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_oropaffect_cst__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC450000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_andopaffect_cst__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC460000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_moduloaffect_cst__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC470000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_xoraffect_cst__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC480000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_floatminusaffect_cst__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC490000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_floatplusaffect_cst__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC4A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_floatmulaffect_cst__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC4B0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_localvar_intincaffect__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC4C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_localvar_intdecaffect__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC4D0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_ultramdflocal__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC4E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_ultramdfglobal__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC4F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_ultraobjlocal__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC500000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_ultraobjglobal__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC510000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D0284;
        unsigned long v = (unsigned long)self->id + 0xC520000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_exectracksuper__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC530000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D0284;
        unsigned long v = (unsigned long)self->id + 0xC540000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_ultras1__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC580000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_ultras2__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC590000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_ultras3__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC5A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_jumpand__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC5B0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_jumpor__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC5C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_jumptestend__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC5D0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D0284;
        unsigned long v = (unsigned long)self->id + 0xC5E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_dynarray_clear__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC600000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_dynarray_free__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC610000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D73D4;
        unsigned long v = (unsigned long)self->id + 0xC620000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_dynarray_getnum__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC630000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_dynarray_getat__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC640000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_dynarray_setgran__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC650000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_dynarray_removeat__FPUl;
        unsigned long v = (unsigned long)self->id + 0xC660000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D749C;
        unsigned long v = (unsigned long)self->id + 0xC670000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D7590;
        unsigned long v = (unsigned long)self->id + 0xC680000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800D0284;
        unsigned long v = (unsigned long)self->id + 0xC800000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_makeaddress__FPUl;
        unsigned long v = (unsigned long)self->id + 0xCB10000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_pint_set__FPUl;
        unsigned long v = (unsigned long)self->id + 0xCB20000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_pint_get__FPUl;
        unsigned long v = (unsigned long)self->id + 0xCB30000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_pint_add__FPUl;
        unsigned long v = (unsigned long)self->id + 0xCB40000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_pfloat_set__FPUl;
        unsigned long v = (unsigned long)self->id + 0xCBC0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_pfloat_get__FPUl;
        unsigned long v = (unsigned long)self->id + 0xCBD0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_pfloat_add__FPUl;
        unsigned long v = (unsigned long)self->id + 0xCBE0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_pint16_set__FPUl;
        unsigned long v = (unsigned long)self->id + 0xCBF0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_pint16_get__FPUl;
        unsigned long v = (unsigned long)self->id + 0xCC00000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_pint16_add__FPUl;
        unsigned long v = (unsigned long)self->id + 0xCC10000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
}

// ---- 0x800E0FF4
extern "C" void fn_800E0FF4(SCR* self) {
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0xFD20000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0xFD30000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0xFD40000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0xFD50000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0xFD60000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0xFD70000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0xFD80000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0xFD90000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0xFDA0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0xFDB0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0xFDC0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0xFDD0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0xFDE0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0xFDF0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0xFE00000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0xFE60000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0xFE70000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0xFE80000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0xFE90000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0xFEA0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0xFEB0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0xFEC0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0xFED0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0xFEE0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0xFEF0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0x10040000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0x10050000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0x10060000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0x10070000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0x10080000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0x10090000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0x100A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0x100E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0x100F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0x10100000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0x10120000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0x10130000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0x10140000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0x10150000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0x10160000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0x10170000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0x10180000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0x10190000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0x101A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0x101B0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_eval_KEYWORD_field__FPUl;
        unsigned long v = (unsigned long)self->id + 0x101C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
}

// ---- 0x800E1810
extern "C" void fn_800E1810(SCR* self) {
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EA19C;
        unsigned long v = (unsigned long)self->id + 0x17710000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EA338;
        unsigned long v = (unsigned long)self->id + 0x17720000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EA408;
        unsigned long v = (unsigned long)self->id + 0x17730000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EA5A8;
        unsigned long v = (unsigned long)self->id + 0x17740000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EA678;
        unsigned long v = (unsigned long)self->id + 0x17750000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EA778;
        unsigned long v = (unsigned long)self->id + 0x17760000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EAA1C;
        unsigned long v = (unsigned long)self->id + 0x17770000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EAC4C;
        unsigned long v = (unsigned long)self->id + 0x17780000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EACB4;
        unsigned long v = (unsigned long)self->id + 0x17790000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EAE64;
        unsigned long v = (unsigned long)self->id + 0x177A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EB008;
        unsigned long v = (unsigned long)self->id + 0x177B0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EAC80;
        unsigned long v = (unsigned long)self->id + 0x177C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EB1B8;
        unsigned long v = (unsigned long)self->id + 0x177D0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EB6A8;
        unsigned long v = (unsigned long)self->id + 0x177E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EB878;
        unsigned long v = (unsigned long)self->id + 0x177F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EA918;
        unsigned long v = (unsigned long)self->id + 0x17800000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EB288;
        unsigned long v = (unsigned long)self->id + 0x17810000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EB360;
        unsigned long v = (unsigned long)self->id + 0x17820000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EB5E0;
        unsigned long v = (unsigned long)self->id + 0x17830000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EB434;
        unsigned long v = (unsigned long)self->id + 0x17840000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EBB64;
        unsigned long v = (unsigned long)self->id + 0x17850000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EBC30;
        unsigned long v = (unsigned long)self->id + 0x17860000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EA744;
        unsigned long v = (unsigned long)self->id + 0x17870000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EB0E0;
        unsigned long v = (unsigned long)self->id + 0x17880000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EAAEC;
        unsigned long v = (unsigned long)self->id + 0x17890000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EA168;
        unsigned long v = (unsigned long)self->id + 0x178A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EA138;
        unsigned long v = (unsigned long)self->id + 0x178B0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EB50C;
        unsigned long v = (unsigned long)self->id + 0x178C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EA12C;
        unsigned long v = (unsigned long)self->id + 0x178D0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EA268;
        unsigned long v = (unsigned long)self->id + 0x178E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EBD0C;
        unsigned long v = (unsigned long)self->id + 0x178F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EA4D8;
        unsigned long v = (unsigned long)self->id + 0x17900000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EACBC;
        unsigned long v = (unsigned long)self->id + 0x17910000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EAD8C;
        unsigned long v = (unsigned long)self->id + 0x17920000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EA9E4;
        unsigned long v = (unsigned long)self->id + 0x17930000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EBD6C;
        unsigned long v = (unsigned long)self->id + 0x17940000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EA848;
        unsigned long v = (unsigned long)self->id + 0x17950000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EBE48;
        unsigned long v = (unsigned long)self->id + 0x17960000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EBF18;
        unsigned long v = (unsigned long)self->id + 0x17970000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EA034;
        unsigned long v = (unsigned long)self->id + 0x17980000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EB77C;
        unsigned long v = (unsigned long)self->id + 0x17990000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EA0F8;
        unsigned long v = (unsigned long)self->id + 0x179A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EAF34;
        unsigned long v = (unsigned long)self->id + 0x179B0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EC020;
        unsigned long v = (unsigned long)self->id + 0x179C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EB948;
        unsigned long v = (unsigned long)self->id + 0x17A20000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EBA24;
        unsigned long v = (unsigned long)self->id + 0x17A30000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EBA58;
        unsigned long v = (unsigned long)self->id + 0x17A40000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EBA8C;
        unsigned long v = (unsigned long)self->id + 0x17A50000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EBAC0;
        unsigned long v = (unsigned long)self->id + 0x17A60000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EBAF8;
        unsigned long v = (unsigned long)self->id + 0x17A70000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EBB2C;
        unsigned long v = (unsigned long)self->id + 0x17A80000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_8012A2A0;
        unsigned long v = (unsigned long)self->id + 0x17AC0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_8012A2D8;
        unsigned long v = (unsigned long)self->id + 0x17AD0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_8012A31C;
        unsigned long v = (unsigned long)self->id + 0x17AE0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_80129A48;
        unsigned long v = (unsigned long)self->id + 0x17B60000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_80129B4C;
        unsigned long v = (unsigned long)self->id + 0x17B70000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_80129C40;
        unsigned long v = (unsigned long)self->id + 0x17B80000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_80129D34;
        unsigned long v = (unsigned long)self->id + 0x17B90000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_80129E78;
        unsigned long v = (unsigned long)self->id + 0x17BA0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_80129F2C;
        unsigned long v = (unsigned long)self->id + 0x17BB0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_8012A01C;
        unsigned long v = (unsigned long)self->id + 0x17BC0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_8012A0E0;
        unsigned long v = (unsigned long)self->id + 0x17BD0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_8012A19C;
        unsigned long v = (unsigned long)self->id + 0x17BE0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_8012A250;
        unsigned long v = (unsigned long)self->id + 0x17BF0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_8012A3F4;
        unsigned long v = (unsigned long)self->id + 0x17C00000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_8012A470;
        unsigned long v = (unsigned long)self->id + 0x17C10000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_8012A51C;
        unsigned long v = (unsigned long)self->id + 0x17C20000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_8012A4B0;
        unsigned long v = (unsigned long)self->id + 0x17C30000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_80129DE0;
        unsigned long v = (unsigned long)self->id + 0x17C40000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_8012A590;
        unsigned long v = (unsigned long)self->id + 0x17C50000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_8012A1E8;
        unsigned long v = (unsigned long)self->id + 0x17C60000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_8012A5D0;
        unsigned long v = (unsigned long)self->id + 0x17CA0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_8012A678;
        unsigned long v = (unsigned long)self->id + 0x17CB0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_80129ADC;
        unsigned long v = (unsigned long)self->id + 0x17CC0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_80129BC8;
        unsigned long v = (unsigned long)self->id + 0x17CD0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_80129CBC;
        unsigned long v = (unsigned long)self->id + 0x17CE0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_80129D94;
        unsigned long v = (unsigned long)self->id + 0x17CF0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_8012A728;
        unsigned long v = (unsigned long)self->id + 0x17D00000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_8012A4E4;
        unsigned long v = (unsigned long)self->id + 0x17D10000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F50E8;
        unsigned long v = (unsigned long)self->id + 0x17D40000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F5124;
        unsigned long v = (unsigned long)self->id + 0x17D50000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F5160;
        unsigned long v = (unsigned long)self->id + 0x17D60000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F51C4;
        unsigned long v = (unsigned long)self->id + 0x17D70000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F5204;
        unsigned long v = (unsigned long)self->id + 0x17D80000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F081C;
        unsigned long v = (unsigned long)self->id + 0x1BBC0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F08EC;
        unsigned long v = (unsigned long)self->id + 0x1BBD0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F0A8C;
        unsigned long v = (unsigned long)self->id + 0x1BBE0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F0B50;
        unsigned long v = (unsigned long)self->id + 0x1BBF0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F0BBC;
        unsigned long v = (unsigned long)self->id + 0x1BC00000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F0BFC;
        unsigned long v = (unsigned long)self->id + 0x1BC10000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F0C48;
        unsigned long v = (unsigned long)self->id + 0x1BC20000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F0AE8;
        unsigned long v = (unsigned long)self->id + 0x1BC30000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F0C98;
        unsigned long v = (unsigned long)self->id + 0x1BC50000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F0D00;
        unsigned long v = (unsigned long)self->id + 0x1BC60000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F0D58;
        unsigned long v = (unsigned long)self->id + 0x1BC70000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F107C;
        unsigned long v = (unsigned long)self->id + 0x1BC80000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F1328;
        unsigned long v = (unsigned long)self->id + 0x1BC90000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F1428;
        unsigned long v = (unsigned long)self->id + 0x1BCA0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F1508;
        unsigned long v = (unsigned long)self->id + 0x1BCB0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F160C;
        unsigned long v = (unsigned long)self->id + 0x1BCC0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F16F0;
        unsigned long v = (unsigned long)self->id + 0x1BCD0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F17CC;
        unsigned long v = (unsigned long)self->id + 0x1BCE0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F18CC;
        unsigned long v = (unsigned long)self->id + 0x1BCF0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F19DC;
        unsigned long v = (unsigned long)self->id + 0x1BD00000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F4434;
        unsigned long v = (unsigned long)self->id + 0x1BD10000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F0938;
        unsigned long v = (unsigned long)self->id + 0x1BD20000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F43F0;
        unsigned long v = (unsigned long)self->id + 0x1BD30000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F2354;
        unsigned long v = (unsigned long)self->id + 0x1BD90000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F1AA8;
        unsigned long v = (unsigned long)self->id + 0x1BDA0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F1C00;
        unsigned long v = (unsigned long)self->id + 0x1BDB0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F1E2C;
        unsigned long v = (unsigned long)self->id + 0x1BDC0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F2050;
        unsigned long v = (unsigned long)self->id + 0x1BDD0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)SCR_CallTrigger__FPUl;
        unsigned long v = (unsigned long)self->id + 0x1BDE0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F254C;
        unsigned long v = (unsigned long)self->id + 0x1BDF0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F0994;
        unsigned long v = (unsigned long)self->id + 0x1BE00000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F1D3C;
        unsigned long v = (unsigned long)self->id + 0x1BE10000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F212C;
        unsigned long v = (unsigned long)self->id + 0x1BE20000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F2394;
        unsigned long v = (unsigned long)self->id + 0x1BE30000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F2484;
        unsigned long v = (unsigned long)self->id + 0x1BE40000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F23EC;
        unsigned long v = (unsigned long)self->id + 0x1BE50000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F1150;
        unsigned long v = (unsigned long)self->id + 0x1BE60000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F22C4;
        unsigned long v = (unsigned long)self->id + 0x1BE70000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F2200;
        unsigned long v = (unsigned long)self->id + 0x1BE80000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F2608;
        unsigned long v = (unsigned long)self->id + 0x1BE90000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F1F24;
        unsigned long v = (unsigned long)self->id + 0x1BEA0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F0EE8;
        unsigned long v = (unsigned long)self->id + 0x1BEB0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F09EC;
        unsigned long v = (unsigned long)self->id + 0x1BEC0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F0D9C;
        unsigned long v = (unsigned long)self->id + 0x1BED0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F4BB0;
        unsigned long v = (unsigned long)self->id + 0x1BEE0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)TIME_GetDT__FPUl;
        unsigned long v = (unsigned long)self->id + 0x1BEF0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F4D24;
        unsigned long v = (unsigned long)self->id + 0x1BF00000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F4D70;
        unsigned long v = (unsigned long)self->id + 0x1BF10000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F4DA4;
        unsigned long v = (unsigned long)self->id + 0x1BF20000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F4E18;
        unsigned long v = (unsigned long)self->id + 0x1BF30000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F4E54;
        unsigned long v = (unsigned long)self->id + 0x1BF40000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F4C40;
        unsigned long v = (unsigned long)self->id + 0x1BF50000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F4CC0;
        unsigned long v = (unsigned long)self->id + 0x1BF60000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F4AC4;
        unsigned long v = (unsigned long)self->id + 0x1BF70000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F4B5C;
        unsigned long v = (unsigned long)self->id + 0x1BF80000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F4EAC;
        unsigned long v = (unsigned long)self->id + 0x1BF90000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F4F08;
        unsigned long v = (unsigned long)self->id + 0x1BFA0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F4F64;
        unsigned long v = (unsigned long)self->id + 0x1BFB0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F4FC0;
        unsigned long v = (unsigned long)self->id + 0x1BFC0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F501C;
        unsigned long v = (unsigned long)self->id + 0x1BFD0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F5078;
        unsigned long v = (unsigned long)self->id + 0x1BFE0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F2594;
        unsigned long v = (unsigned long)self->id + 0x1C020000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F25CC;
        unsigned long v = (unsigned long)self->id + 0x1C030000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F0DD8;
        unsigned long v = (unsigned long)self->id + 0x1C040000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F4A8C;
        unsigned long v = (unsigned long)self->id + 0x1C1B0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F0758;
        unsigned long v = (unsigned long)self->id + 0x1C1C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F4A54;
        unsigned long v = (unsigned long)self->id + 0x1C1D0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F13EC;
        unsigned long v = (unsigned long)self->id + 0x1C1E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F1250;
        unsigned long v = (unsigned long)self->id + 0x1C1F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E9C1C;
        unsigned long v = (unsigned long)self->id + 0x1C200000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E9C80;
        unsigned long v = (unsigned long)self->id + 0x1C210000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E9CC4;
        unsigned long v = (unsigned long)self->id + 0x1C220000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E9D0C;
        unsigned long v = (unsigned long)self->id + 0x1C230000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E9D48;
        unsigned long v = (unsigned long)self->id + 0x1C240000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E9DA8;
        unsigned long v = (unsigned long)self->id + 0x1C250000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E9E34;
        unsigned long v = (unsigned long)self->id + 0x1C260000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E9E68;
        unsigned long v = (unsigned long)self->id + 0x1C270000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E87A4;
        unsigned long v = (unsigned long)self->id + 0x1C840000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E8B84;
        unsigned long v = (unsigned long)self->id + 0x1C850000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E8AFC;
        unsigned long v = (unsigned long)self->id + 0x1C870000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E8D98;
        unsigned long v = (unsigned long)self->id + 0x1C880000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E8E70;
        unsigned long v = (unsigned long)self->id + 0x1C890000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E8F00;
        unsigned long v = (unsigned long)self->id + 0x1C8A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E8EBC;
        unsigned long v = (unsigned long)self->id + 0x1C8B0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E88BC;
        unsigned long v = (unsigned long)self->id + 0x1C8D0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E8948;
        unsigned long v = (unsigned long)self->id + 0x1C8E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E89D0;
        unsigned long v = (unsigned long)self->id + 0x1C8F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E8FB8;
        unsigned long v = (unsigned long)self->id + 0x1C900000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E913C;
        unsigned long v = (unsigned long)self->id + 0x1C910000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E8830;
        unsigned long v = (unsigned long)self->id + 0x1C920000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E8C04;
        unsigned long v = (unsigned long)self->id + 0x1C940000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E8C78;
        unsigned long v = (unsigned long)self->id + 0x1C950000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E8CCC;
        unsigned long v = (unsigned long)self->id + 0x1C960000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E8C48;
        unsigned long v = (unsigned long)self->id + 0x1C970000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E9078;
        unsigned long v = (unsigned long)self->id + 0x1C980000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E92CC;
        unsigned long v = (unsigned long)self->id + 0x1CE80000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E9304;
        unsigned long v = (unsigned long)self->id + 0x1CE90000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E9354;
        unsigned long v = (unsigned long)self->id + 0x1CEA0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E93C0;
        unsigned long v = (unsigned long)self->id + 0x1CEB0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E942C;
        unsigned long v = (unsigned long)self->id + 0x1CEC0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E946C;
        unsigned long v = (unsigned long)self->id + 0x1CED0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E94D4;
        unsigned long v = (unsigned long)self->id + 0x1CEE0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E950C;
        unsigned long v = (unsigned long)self->id + 0x1CEF0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E9564;
        unsigned long v = (unsigned long)self->id + 0x1CF00000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E95F0;
        unsigned long v = (unsigned long)self->id + 0x1CF10000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E9698;
        unsigned long v = (unsigned long)self->id + 0x1CF20000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E9724;
        unsigned long v = (unsigned long)self->id + 0x1CF30000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E9770;
        unsigned long v = (unsigned long)self->id + 0x1CF40000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E97D8;
        unsigned long v = (unsigned long)self->id + 0x1CF50000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E9810;
        unsigned long v = (unsigned long)self->id + 0x1CF60000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E98EC;
        unsigned long v = (unsigned long)self->id + 0x1CF70000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E9978;
        unsigned long v = (unsigned long)self->id + 0x1CF80000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E9A14;
        unsigned long v = (unsigned long)self->id + 0x1CF90000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E9AA4;
        unsigned long v = (unsigned long)self->id + 0x1CFA0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E9B0C;
        unsigned long v = (unsigned long)self->id + 0x1CFB0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E9B4C;
        unsigned long v = (unsigned long)self->id + 0x1CFC0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E9BB4;
        unsigned long v = (unsigned long)self->id + 0x1CFD0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EF310;
        unsigned long v = (unsigned long)self->id + 0x1E140000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EF4F4;
        unsigned long v = (unsigned long)self->id + 0x1E150000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EF81C;
        unsigned long v = (unsigned long)self->id + 0x1E160000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EFA88;
        unsigned long v = (unsigned long)self->id + 0x1E170000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EFAF4;
        unsigned long v = (unsigned long)self->id + 0x1E180000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EFBF4;
        unsigned long v = (unsigned long)self->id + 0x1E190000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EFC4C;
        unsigned long v = (unsigned long)self->id + 0x1E1A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EFD50;
        unsigned long v = (unsigned long)self->id + 0x1E1B0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EFE7C;
        unsigned long v = (unsigned long)self->id + 0x1E1C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EF254;
        unsigned long v = (unsigned long)self->id + 0x1E1D0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EF438;
        unsigned long v = (unsigned long)self->id + 0x1E1E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EF7D8;
        unsigned long v = (unsigned long)self->id + 0x1E1F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EFB98;
        unsigned long v = (unsigned long)self->id + 0x1E200000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EFC9C;
        unsigned long v = (unsigned long)self->id + 0x1E210000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EFCF4;
        unsigned long v = (unsigned long)self->id + 0x1E220000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EFE34;
        unsigned long v = (unsigned long)self->id + 0x1E230000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EFFE0;
        unsigned long v = (unsigned long)self->id + 0x1E240000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F0048;
        unsigned long v = (unsigned long)self->id + 0x1E250000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F0238;
        unsigned long v = (unsigned long)self->id + 0x1E260000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F0328;
        unsigned long v = (unsigned long)self->id + 0x1E270000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F026C;
        unsigned long v = (unsigned long)self->id + 0x1E280000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F038C;
        unsigned long v = (unsigned long)self->id + 0x1E290000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F03C4;
        unsigned long v = (unsigned long)self->id + 0x1E2A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EFABC;
        unsigned long v = (unsigned long)self->id + 0x1E2B0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F03F8;
        unsigned long v = (unsigned long)self->id + 0x1E2C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EF798;
        unsigned long v = (unsigned long)self->id + 0x1E2D0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F042C;
        unsigned long v = (unsigned long)self->id + 0x1E2E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EFDF0;
        unsigned long v = (unsigned long)self->id + 0x1E2F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EFF00;
        unsigned long v = (unsigned long)self->id + 0x1E300000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EFDA4;
        unsigned long v = (unsigned long)self->id + 0x1E310000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EFEBC;
        unsigned long v = (unsigned long)self->id + 0x1E320000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F00F4;
        unsigned long v = (unsigned long)self->id + 0x1E330000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F0190;
        unsigned long v = (unsigned long)self->id + 0x1E340000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F007C;
        unsigned long v = (unsigned long)self->id + 0x1E350000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F013C;
        unsigned long v = (unsigned long)self->id + 0x1E360000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F0490;
        unsigned long v = (unsigned long)self->id + 0x1E370000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EFB24;
        unsigned long v = (unsigned long)self->id + 0x1E380000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F01DC;
        unsigned long v = (unsigned long)self->id + 0x1E390000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EF5BC;
        unsigned long v = (unsigned long)self->id + 0x1E3A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EF554;
        unsigned long v = (unsigned long)self->id + 0x1E3B0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F045C;
        unsigned long v = (unsigned long)self->id + 0x1E3C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F04C0;
        unsigned long v = (unsigned long)self->id + 0x1E3D0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F04F4;
        unsigned long v = (unsigned long)self->id + 0x1E3E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F055C;
        unsigned long v = (unsigned long)self->id + 0x1E3F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F059C;
        unsigned long v = (unsigned long)self->id + 0x1E400000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F0528;
        unsigned long v = (unsigned long)self->id + 0x1E410000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EF3D8;
        unsigned long v = (unsigned long)self->id + 0x1E420000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EF370;
        unsigned long v = (unsigned long)self->id + 0x1E430000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F0634;
        unsigned long v = (unsigned long)self->id + 0x1E440000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EFB58;
        unsigned long v = (unsigned long)self->id + 0x1E450000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F05D4;
        unsigned long v = (unsigned long)self->id + 0x1E460000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F0604;
        unsigned long v = (unsigned long)self->id + 0x1E470000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800CC42C;
        unsigned long v = (unsigned long)self->id + 0x1E780000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800CC560;
        unsigned long v = (unsigned long)self->id + 0x1E790000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800CCA98;
        unsigned long v = (unsigned long)self->id + 0x1E7A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800CC950;
        unsigned long v = (unsigned long)self->id + 0x1E7B0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800CCF3C;
        unsigned long v = (unsigned long)self->id + 0x1E7C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800CD028;
        unsigned long v = (unsigned long)self->id + 0x1E7E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800CC730;
        unsigned long v = (unsigned long)self->id + 0x1E7F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800CCE5C;
        unsigned long v = (unsigned long)self->id + 0x1E800000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800CCD2C;
        unsigned long v = (unsigned long)self->id + 0x1E810000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800CCBE4;
        unsigned long v = (unsigned long)self->id + 0x1E820000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F6858;
        unsigned long v = (unsigned long)self->id + 0x1EAA0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F6B18;
        unsigned long v = (unsigned long)self->id + 0x1EAB0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F7124;
        unsigned long v = (unsigned long)self->id + 0x1EAC0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F71FC;
        unsigned long v = (unsigned long)self->id + 0x1EAD0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F7054;
        unsigned long v = (unsigned long)self->id + 0x1EAF0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F69A8;
        unsigned long v = (unsigned long)self->id + 0x1EB00000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F6BEC;
        unsigned long v = (unsigned long)self->id + 0x1EB10000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F6E6C;
        unsigned long v = (unsigned long)self->id + 0x1EB20000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F6F54;
        unsigned long v = (unsigned long)self->id + 0x1EB30000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F72CC;
        unsigned long v = (unsigned long)self->id + 0x1EB40000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F73CC;
        unsigned long v = (unsigned long)self->id + 0x1EB50000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F74A8;
        unsigned long v = (unsigned long)self->id + 0x1EB60000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F7590;
        unsigned long v = (unsigned long)self->id + 0x1EB70000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F76A8;
        unsigned long v = (unsigned long)self->id + 0x1EB80000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F6D98;
        unsigned long v = (unsigned long)self->id + 0x1EB90000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F6CC0;
        unsigned long v = (unsigned long)self->id + 0x1EBA0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F5A28;
        unsigned long v = (unsigned long)self->id + 0x1EBB0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F6A3C;
        unsigned long v = (unsigned long)self->id + 0x1EBC0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F77A8;
        unsigned long v = (unsigned long)self->id + 0x1EBD0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F7890;
        unsigned long v = (unsigned long)self->id + 0x1EBE0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F69DC;
        unsigned long v = (unsigned long)self->id + 0x1EBF0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F7960;
        unsigned long v = (unsigned long)self->id + 0x1EC00000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F7A3C;
        unsigned long v = (unsigned long)self->id + 0x1EC10000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F7B10;
        unsigned long v = (unsigned long)self->id + 0x1EC20000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F7C04;
        unsigned long v = (unsigned long)self->id + 0x1EC30000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F7D50;
        unsigned long v = (unsigned long)self->id + 0x1EC40000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F7E34;
        unsigned long v = (unsigned long)self->id + 0x1EC50000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F7FE4;
        unsigned long v = (unsigned long)self->id + 0x1EC60000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F7F04;
        unsigned long v = (unsigned long)self->id + 0x1EC70000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EC07C;
        unsigned long v = (unsigned long)self->id + 0x1FD60000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EC0FC;
        unsigned long v = (unsigned long)self->id + 0x1FD70000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EC14C;
        unsigned long v = (unsigned long)self->id + 0x1FD80000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EC1A4;
        unsigned long v = (unsigned long)self->id + 0x1FD90000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EC1F0;
        unsigned long v = (unsigned long)self->id + 0x1FDA0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EC228;
        unsigned long v = (unsigned long)self->id + 0x1FDB0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EC2AC;
        unsigned long v = (unsigned long)self->id + 0x1FDC0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EC468;
        unsigned long v = (unsigned long)self->id + 0x1FDD0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EC4C8;
        unsigned long v = (unsigned long)self->id + 0x1FDE0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EC63C;
        unsigned long v = (unsigned long)self->id + 0x1FDF0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EC728;
        unsigned long v = (unsigned long)self->id + 0x1FE00000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EC900;
        unsigned long v = (unsigned long)self->id + 0x1FE10000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800ECA9C;
        unsigned long v = (unsigned long)self->id + 0x1FE20000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800ECB80;
        unsigned long v = (unsigned long)self->id + 0x1FE30000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800ECBFC;
        unsigned long v = (unsigned long)self->id + 0x1FE40000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800ECCA4;
        unsigned long v = (unsigned long)self->id + 0x1FE50000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800ECDAC;
        unsigned long v = (unsigned long)self->id + 0x1FE60000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800ECF78;
        unsigned long v = (unsigned long)self->id + 0x1FE70000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800ECFC0;
        unsigned long v = (unsigned long)self->id + 0x1FE80000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800ED078;
        unsigned long v = (unsigned long)self->id + 0x1FE90000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EC514;
        unsigned long v = (unsigned long)self->id + 0x1FEA0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EC564;
        unsigned long v = (unsigned long)self->id + 0x1FEB0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EC2EC;
        unsigned long v = (unsigned long)self->id + 0x1FEC0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EC32C;
        unsigned long v = (unsigned long)self->id + 0x1FED0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EC3E4;
        unsigned long v = (unsigned long)self->id + 0x1FEE0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800ECBB8;
        unsigned long v = (unsigned long)self->id + 0x1FEF0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EC6A0;
        unsigned long v = (unsigned long)self->id + 0x1FF00000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EC7E0;
        unsigned long v = (unsigned long)self->id + 0x1FF10000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EC858;
        unsigned long v = (unsigned long)self->id + 0x1FF20000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EF06C;
        unsigned long v = (unsigned long)self->id + 0x1FF30000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EF0D4;
        unsigned long v = (unsigned long)self->id + 0x1FF40000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EF154;
        unsigned long v = (unsigned long)self->id + 0x1FF50000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EF1E8;
        unsigned long v = (unsigned long)self->id + 0x1FF60000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800ED100;
        unsigned long v = (unsigned long)self->id + 0x1FF70000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EC964;
        unsigned long v = (unsigned long)self->id + 0x1FF80000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800ECB0C;
        unsigned long v = (unsigned long)self->id + 0x1FF90000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800ED2D4;
        unsigned long v = (unsigned long)self->id + 0x20070000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800ED35C;
        unsigned long v = (unsigned long)self->id + 0x20080000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800ED49C;
        unsigned long v = (unsigned long)self->id + 0x20090000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800ED80C;
        unsigned long v = (unsigned long)self->id + 0x200A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800ED854;
        unsigned long v = (unsigned long)self->id + 0x200B0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800ED8D8;
        unsigned long v = (unsigned long)self->id + 0x200C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800ED938;
        unsigned long v = (unsigned long)self->id + 0x200D0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EDA14;
        unsigned long v = (unsigned long)self->id + 0x200E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EDAD4;
        unsigned long v = (unsigned long)self->id + 0x200F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EDB40;
        unsigned long v = (unsigned long)self->id + 0x20100000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EDBE4;
        unsigned long v = (unsigned long)self->id + 0x20110000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EDA64;
        unsigned long v = (unsigned long)self->id + 0x201B0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EDC48;
        unsigned long v = (unsigned long)self->id + 0x201C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800ED4D4;
        unsigned long v = (unsigned long)self->id + 0x201D0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800ED54C;
        unsigned long v = (unsigned long)self->id + 0x201E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800ED5C4;
        unsigned long v = (unsigned long)self->id + 0x201F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800ED6B0;
        unsigned long v = (unsigned long)self->id + 0x20200000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800ED710;
        unsigned long v = (unsigned long)self->id + 0x20210000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800ED74C;
        unsigned long v = (unsigned long)self->id + 0x20220000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800ED7AC;
        unsigned long v = (unsigned long)self->id + 0x20230000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EE634;
        unsigned long v = (unsigned long)self->id + 0x20240000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800ED260;
        unsigned long v = (unsigned long)self->id + 0x20250000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EDD18;
        unsigned long v = (unsigned long)self->id + 0x20260000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EE598;
        unsigned long v = (unsigned long)self->id + 0x20270000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EE5E8;
        unsigned long v = (unsigned long)self->id + 0x20280000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EE4F8;
        unsigned long v = (unsigned long)self->id + 0x20290000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EE548;
        unsigned long v = (unsigned long)self->id + 0x202A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800ED188;
        unsigned long v = (unsigned long)self->id + 0x202B0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800ED1D4;
        unsigned long v = (unsigned long)self->id + 0x202C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EE7BC;
        unsigned long v = (unsigned long)self->id + 0x202D0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EE6DC;
        unsigned long v = (unsigned long)self->id + 0x202E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EE680;
        unsigned long v = (unsigned long)self->id + 0x202F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EDDF4;
        unsigned long v = (unsigned long)self->id + 0x20300000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800ED630;
        unsigned long v = (unsigned long)self->id + 0x20310000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EE710;
        unsigned long v = (unsigned long)self->id + 0x20320000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EDEF8;
        unsigned long v = (unsigned long)self->id + 0x203A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EDF4C;
        unsigned long v = (unsigned long)self->id + 0x203B0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EDFD8;
        unsigned long v = (unsigned long)self->id + 0x203C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EE038;
        unsigned long v = (unsigned long)self->id + 0x203D0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EDF8C;
        unsigned long v = (unsigned long)self->id + 0x203E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EE094;
        unsigned long v = (unsigned long)self->id + 0x203F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EDEB4;
        unsigned long v = (unsigned long)self->id + 0x20400000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EDE74;
        unsigned long v = (unsigned long)self->id + 0x20410000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EE274;
        unsigned long v = (unsigned long)self->id + 0x206C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EE2B4;
        unsigned long v = (unsigned long)self->id + 0x206D0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EE2F4;
        unsigned long v = (unsigned long)self->id + 0x206E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EE334;
        unsigned long v = (unsigned long)self->id + 0x206F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EE378;
        unsigned long v = (unsigned long)self->id + 0x20700000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EE3C4;
        unsigned long v = (unsigned long)self->id + 0x20710000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EE410;
        unsigned long v = (unsigned long)self->id + 0x20720000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EE478;
        unsigned long v = (unsigned long)self->id + 0x20730000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EE0DC;
        unsigned long v = (unsigned long)self->id + 0x20740000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EE120;
        unsigned long v = (unsigned long)self->id + 0x20750000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EE164;
        unsigned long v = (unsigned long)self->id + 0x20760000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EE1A8;
        unsigned long v = (unsigned long)self->id + 0x20770000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EE1EC;
        unsigned long v = (unsigned long)self->id + 0x20780000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EE230;
        unsigned long v = (unsigned long)self->id + 0x20790000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EE818;
        unsigned long v = (unsigned long)self->id + 0x209E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EE870;
        unsigned long v = (unsigned long)self->id + 0x209F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EE8C8;
        unsigned long v = (unsigned long)self->id + 0x20A00000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EE910;
        unsigned long v = (unsigned long)self->id + 0x20A10000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EE964;
        unsigned long v = (unsigned long)self->id + 0x20A20000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EE9A4;
        unsigned long v = (unsigned long)self->id + 0x20A30000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EEA3C;
        unsigned long v = (unsigned long)self->id + 0x20A40000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EEAC4;
        unsigned long v = (unsigned long)self->id + 0x20A50000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EEB50;
        unsigned long v = (unsigned long)self->id + 0x20A60000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EEBA0;
        unsigned long v = (unsigned long)self->id + 0x20A70000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EEC2C;
        unsigned long v = (unsigned long)self->id + 0x20A80000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EEC9C;
        unsigned long v = (unsigned long)self->id + 0x20A90000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EED44;
        unsigned long v = (unsigned long)self->id + 0x20AA0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EEDEC;
        unsigned long v = (unsigned long)self->id + 0x20AB0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EECF0;
        unsigned long v = (unsigned long)self->id + 0x20AC0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EED98;
        unsigned long v = (unsigned long)self->id + 0x20AD0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EEE40;
        unsigned long v = (unsigned long)self->id + 0x20AE0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EEEE0;
        unsigned long v = (unsigned long)self->id + 0x20AF0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EEF74;
        unsigned long v = (unsigned long)self->id + 0x20B00000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800EF020;
        unsigned long v = (unsigned long)self->id + 0x20B10000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800DC74C;
        unsigned long v = (unsigned long)self->id + 0x20D00000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800DC7C0;
        unsigned long v = (unsigned long)self->id + 0x20D10000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800DC7F4;
        unsigned long v = (unsigned long)self->id + 0x20D20000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800DC95C;
        unsigned long v = (unsigned long)self->id + 0x20D30000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800DC9D0;
        unsigned long v = (unsigned long)self->id + 0x20D40000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800DCA18;
        unsigned long v = (unsigned long)self->id + 0x20D50000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800DCA60;
        unsigned long v = (unsigned long)self->id + 0x20D60000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800DCB20;
        unsigned long v = (unsigned long)self->id + 0x20D70000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800DCB60;
        unsigned long v = (unsigned long)self->id + 0x20D80000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800DCC1C;
        unsigned long v = (unsigned long)self->id + 0x20D90000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800DCBA4;
        unsigned long v = (unsigned long)self->id + 0x20DA0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800DCBDC;
        unsigned long v = (unsigned long)self->id + 0x20DB0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800DC854;
        unsigned long v = (unsigned long)self->id + 0x20DC0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800DC928;
        unsigned long v = (unsigned long)self->id + 0x20DD0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800DC998;
        unsigned long v = (unsigned long)self->id + 0x20DE0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800DCDF4;
        unsigned long v = (unsigned long)self->id + 0x20EE0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800DCE68;
        unsigned long v = (unsigned long)self->id + 0x20EF0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800DCEC0;
        unsigned long v = (unsigned long)self->id + 0x20F00000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800DCF10;
        unsigned long v = (unsigned long)self->id + 0x20F10000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800DCF68;
        unsigned long v = (unsigned long)self->id + 0x20F20000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800DCFD8;
        unsigned long v = (unsigned long)self->id + 0x20F30000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800DD08C;
        unsigned long v = (unsigned long)self->id + 0x20F40000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800DD13C;
        unsigned long v = (unsigned long)self->id + 0x20F50000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E9EB4;
        unsigned long v = (unsigned long)self->id + 0x21340000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E9F04;
        unsigned long v = (unsigned long)self->id + 0x21350000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E9F68;
        unsigned long v = (unsigned long)self->id + 0x21360000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800E9FDC;
        unsigned long v = (unsigned long)self->id + 0x21370000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F2810;
        unsigned long v = (unsigned long)self->id + 0x21980000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F28E4;
        unsigned long v = (unsigned long)self->id + 0x21990000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F285C;
        unsigned long v = (unsigned long)self->id + 0x219A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F27BC;
        unsigned long v = (unsigned long)self->id + 0x219B0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F2B40;
        unsigned long v = (unsigned long)self->id + 0x219C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F2B9C;
        unsigned long v = (unsigned long)self->id + 0x219D0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F2C04;
        unsigned long v = (unsigned long)self->id + 0x219E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F2988;
        unsigned long v = (unsigned long)self->id + 0x219F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F2A34;
        unsigned long v = (unsigned long)self->id + 0x21A00000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F2AE0;
        unsigned long v = (unsigned long)self->id + 0x21A10000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F2748;
        unsigned long v = (unsigned long)self->id + 0x21A20000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F2704;
        unsigned long v = (unsigned long)self->id + 0x21A30000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F277C;
        unsigned long v = (unsigned long)self->id + 0x21A40000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F2E68;
        unsigned long v = (unsigned long)self->id + 0x21CA0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F2F7C;
        unsigned long v = (unsigned long)self->id + 0x21CB0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F2EB4;
        unsigned long v = (unsigned long)self->id + 0x21CC0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F2E1C;
        unsigned long v = (unsigned long)self->id + 0x21CD0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F3254;
        unsigned long v = (unsigned long)self->id + 0x21CE0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F3300;
        unsigned long v = (unsigned long)self->id + 0x21CF0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F3364;
        unsigned long v = (unsigned long)self->id + 0x21D00000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F3034;
        unsigned long v = (unsigned long)self->id + 0x21D10000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F30F4;
        unsigned long v = (unsigned long)self->id + 0x21D20000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F31B4;
        unsigned long v = (unsigned long)self->id + 0x21D30000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F2DE0;
        unsigned long v = (unsigned long)self->id + 0x21D40000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F2D9C;
        unsigned long v = (unsigned long)self->id + 0x21D50000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F339C;
        unsigned long v = (unsigned long)self->id + 0x21D60000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F33D8;
        unsigned long v = (unsigned long)self->id + 0x21D70000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F2C38;
        unsigned long v = (unsigned long)self->id + 0x21D80000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F2C84;
        unsigned long v = (unsigned long)self->id + 0x21D90000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F2EF0;
        unsigned long v = (unsigned long)self->id + 0x21DA0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F34E8;
        unsigned long v = (unsigned long)self->id + 0x21FC0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F3C70;
        unsigned long v = (unsigned long)self->id + 0x21FD0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F3E54;
        unsigned long v = (unsigned long)self->id + 0x21FE0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F4238;
        unsigned long v = (unsigned long)self->id + 0x21FF0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F4340;
        unsigned long v = (unsigned long)self->id + 0x22000000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F4038;
        unsigned long v = (unsigned long)self->id + 0x22010000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F43B0;
        unsigned long v = (unsigned long)self->id + 0x22020000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F447C;
        unsigned long v = (unsigned long)self->id + 0x222E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F4634;
        unsigned long v = (unsigned long)self->id + 0x222F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F46B8;
        unsigned long v = (unsigned long)self->id + 0x22300000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F44BC;
        unsigned long v = (unsigned long)self->id + 0x22310000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F4700;
        unsigned long v = (unsigned long)self->id + 0x22600000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F47D0;
        unsigned long v = (unsigned long)self->id + 0x22610000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F48B4;
        unsigned long v = (unsigned long)self->id + 0x226A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F4954;
        unsigned long v = (unsigned long)self->id + 0x226B0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F49C0;
        unsigned long v = (unsigned long)self->id + 0x226C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_800F4A18;
        unsigned long v = (unsigned long)self->id + 0x226D0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801A8918;
        unsigned long v = (unsigned long)self->id + 0x22920000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801A9188;
        unsigned long v = (unsigned long)self->id + 0x22930000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801A89B4;
        unsigned long v = (unsigned long)self->id + 0x22940000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801A8A64;
        unsigned long v = (unsigned long)self->id + 0x22950000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801A8B48;
        unsigned long v = (unsigned long)self->id + 0x22960000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801A8BEC;
        unsigned long v = (unsigned long)self->id + 0x22970000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801A8CB0;
        unsigned long v = (unsigned long)self->id + 0x22980000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801A8F1C;
        unsigned long v = (unsigned long)self->id + 0x22990000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801A8FC0;
        unsigned long v = (unsigned long)self->id + 0x229A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801A9084;
        unsigned long v = (unsigned long)self->id + 0x229C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801A9130;
        unsigned long v = (unsigned long)self->id + 0x229D0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801A9604;
        unsigned long v = (unsigned long)self->id + 0x229E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801A973C;
        unsigned long v = (unsigned long)self->id + 0x229F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801A97F4;
        unsigned long v = (unsigned long)self->id + 0x22A00000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801A8D78;
        unsigned long v = (unsigned long)self->id + 0x22A10000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801A9834;
        unsigned long v = (unsigned long)self->id + 0x23060000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801A91B8;
        unsigned long v = (unsigned long)self->id + 0x22A50000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801A9220;
        unsigned long v = (unsigned long)self->id + 0x22A60000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801A9270;
        unsigned long v = (unsigned long)self->id + 0x22A70000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801A9300;
        unsigned long v = (unsigned long)self->id + 0x22A80000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801A9364;
        unsigned long v = (unsigned long)self->id + 0x22A90000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801A940C;
        unsigned long v = (unsigned long)self->id + 0x22AA0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801A94E8;
        unsigned long v = (unsigned long)self->id + 0x22AB0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801A952C;
        unsigned long v = (unsigned long)self->id + 0x22AC0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801A98C4;
        unsigned long v = (unsigned long)self->id + 0x22AD0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801A91E8;
        unsigned long v = (unsigned long)self->id + 0x22AE0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801A9660;
        unsigned long v = (unsigned long)self->id + 0x22AF0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801A8E4C;
        unsigned long v = (unsigned long)self->id + 0x22B00000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801A9AF8;
        unsigned long v = (unsigned long)self->id + 0x22C40000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801AAE64;
        unsigned long v = (unsigned long)self->id + 0x22C50000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801AAFC8;
        unsigned long v = (unsigned long)self->id + 0x22C60000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801AA038;
        unsigned long v = (unsigned long)self->id + 0x22C70000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801AA9F4;
        unsigned long v = (unsigned long)self->id + 0x22C80000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801A9B30;
        unsigned long v = (unsigned long)self->id + 0x22C90000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801AABC4;
        unsigned long v = (unsigned long)self->id + 0x22CA0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801AAC74;
        unsigned long v = (unsigned long)self->id + 0x22CB0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801AA10C;
        unsigned long v = (unsigned long)self->id + 0x22CC0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801AAA78;
        unsigned long v = (unsigned long)self->id + 0x22CD0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801AAB30;
        unsigned long v = (unsigned long)self->id + 0x22CE0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801AB020;
        unsigned long v = (unsigned long)self->id + 0x22CF0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801AA91C;
        unsigned long v = (unsigned long)self->id + 0x22D00000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801B26E0;
        unsigned long v = (unsigned long)self->id + 0x22F60000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801B2760;
        unsigned long v = (unsigned long)self->id + 0x22F70000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801B2804;
        unsigned long v = (unsigned long)self->id + 0x22F80000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801B28C0;
        unsigned long v = (unsigned long)self->id + 0x22F90000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801B29B4;
        unsigned long v = (unsigned long)self->id + 0x22FA0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801B2A64;
        unsigned long v = (unsigned long)self->id + 0x22FB0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801B2B34;
        unsigned long v = (unsigned long)self->id + 0x22FC0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801B2BF8;
        unsigned long v = (unsigned long)self->id + 0x22FD0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801B2CA8;
        unsigned long v = (unsigned long)self->id + 0x22FE0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801B2E54;
        unsigned long v = (unsigned long)self->id + 0x23000000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801B2F3C;
        unsigned long v = (unsigned long)self->id + 0x23010000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801B354C;
        unsigned long v = (unsigned long)self->id + 0x23020000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801B361C;
        unsigned long v = (unsigned long)self->id + 0x23030000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801B3020;
        unsigned long v = (unsigned long)self->id + 0x230A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801B3070;
        unsigned long v = (unsigned long)self->id + 0x230B0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801B3100;
        unsigned long v = (unsigned long)self->id + 0x230C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801B3164;
        unsigned long v = (unsigned long)self->id + 0x230D0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801B320C;
        unsigned long v = (unsigned long)self->id + 0x230E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801B32E8;
        unsigned long v = (unsigned long)self->id + 0x230F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801B332C;
        unsigned long v = (unsigned long)self->id + 0x23100000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801B2F98;
        unsigned long v = (unsigned long)self->id + 0x23110000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801B2FE0;
        unsigned long v = (unsigned long)self->id + 0x23120000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801B2D8C;
        unsigned long v = (unsigned long)self->id + 0x23130000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801B3480;
        unsigned long v = (unsigned long)self->id + 0x23140000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        SCR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = (SCR_Fn)fn_801B36EC;
        unsigned long v = (unsigned long)self->id + 0x23150000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
}

// ---- 0x800E86F0
void SCR::RegisterScript() {
    fn_800DE4A4(this);
    fn_800E0FF4(this);
    fn_800E1810(this);
}
