/* Puzzle Bobble 3 (pbobble3) register-level routines. Same convention as
 * gunlock's gl_auto.h: each Pb_<ADDR> takes the 68k register file with A7 at
 * the return address and leaves it as the ROM does after its rts; a return
 * < 0 means the call reached a path not decompiled yet. Accepted only
 * bit-exact against a MAME capture, comparing D0-D7, A0-A6, SP, all memory
 * and the stack below the entry SP (pbobble3/tests/fn_auto.inc,
 * make test-pbobble3). A5 = 0x408000 in this game. */
#ifndef PB_AUTO_H
#define PB_AUTO_H
#include "../../src/common/f3mem.h"
#include "../../src/common/f3regs.h"
#include "../../src/auto/fn_call_frames.h"   /* push_long, push_word, set_word */
/* BEGIN generated */
int Pb_002DC2(const f3mem_t *m, f3regs_t *r); /* ROM 0x002DC2 */
int Pb_0029DE(const f3mem_t *m, f3regs_t *r); /* ROM 0x0029DE */
int Pb_002A14(const f3mem_t *m, f3regs_t *r); /* ROM 0x002A14 */
int Pb_002A70(const f3mem_t *m, f3regs_t *r); /* ROM 0x002A70 */
int Pb_002ACA(const f3mem_t *m, f3regs_t *r); /* ROM 0x002ACA */
int Pb_002AFA(const f3mem_t *m, f3regs_t *r); /* ROM 0x002AFA */
int Pb_002B98(const f3mem_t *m, f3regs_t *r); /* ROM 0x002B98 */
int Pb_002C7E(const f3mem_t *m, f3regs_t *r); /* ROM 0x002C7E */
int Pb_002C9C(const f3mem_t *m, f3regs_t *r); /* ROM 0x002C9C */
int Pb_0016C2(const f3mem_t *m, f3regs_t *r); /* ROM 0x0016C2 */
int Pb_0017C4(const f3mem_t *m, f3regs_t *r); /* ROM 0x0017C4 */
int Pb_00210E(const f3mem_t *m, f3regs_t *r); /* ROM 0x00210E */
int Pb_0022C4(const f3mem_t *m, f3regs_t *r); /* ROM 0x0022C4 */
int Pb_0023F4(const f3mem_t *m, f3regs_t *r); /* ROM 0x0023F4 */
int Pb_00242E(const f3mem_t *m, f3regs_t *r); /* ROM 0x00242E */
int Pb_002488(const f3mem_t *m, f3regs_t *r); /* ROM 0x002488 */
int Pb_0024B2(const f3mem_t *m, f3regs_t *r); /* ROM 0x0024B2 */
int Pb_0025EE(const f3mem_t *m, f3regs_t *r); /* ROM 0x0025EE */
int Pb_0026C2(const f3mem_t *m, f3regs_t *r); /* ROM 0x0026C2 */
int Pb_0026FE(const f3mem_t *m, f3regs_t *r); /* ROM 0x0026FE */
int Pb_0027A4(const f3mem_t *m, f3regs_t *r); /* ROM 0x0027A4 */
int Pb_0027E2(const f3mem_t *m, f3regs_t *r); /* ROM 0x0027E2 */
int Pb_0029A0(const f3mem_t *m, f3regs_t *r); /* ROM 0x0029A0 */
int Pb_003020(const f3mem_t *m, f3regs_t *r); /* ROM 0x003020 */
int Pb_003C32(const f3mem_t *m, f3regs_t *r); /* ROM 0x003C32 */
int Pb_003C72(const f3mem_t *m, f3regs_t *r); /* ROM 0x003C72 */
int Pb_003CC6(const f3mem_t *m, f3regs_t *r); /* ROM 0x003CC6 */
int Pb_003D7C(const f3mem_t *m, f3regs_t *r); /* ROM 0x003D7C */
int Pb_004378(const f3mem_t *m, f3regs_t *r); /* ROM 0x004378 */
int Pb_0043CE(const f3mem_t *m, f3regs_t *r); /* ROM 0x0043CE */
int Pb_005188(const f3mem_t *m, f3regs_t *r); /* ROM 0x005188 */
int Pb_002E0E(const f3mem_t *m, f3regs_t *r); /* ROM 0x002E0E */
int Pb_002E5C(const f3mem_t *m, f3regs_t *r); /* ROM 0x002E5C */
int Pb_002E7E(const f3mem_t *m, f3regs_t *r); /* ROM 0x002E7E */
int Pb_002EA6(const f3mem_t *m, f3regs_t *r); /* ROM 0x002EA6 */
int Pb_002F00(const f3mem_t *m, f3regs_t *r); /* ROM 0x002F00 */
int Pb_002F36(const f3mem_t *m, f3regs_t *r); /* ROM 0x002F36 */
int Pb_002F56(const f3mem_t *m, f3regs_t *r); /* ROM 0x002F56 */
int Pb_002FC8(const f3mem_t *m, f3regs_t *r); /* ROM 0x002FC8 */
int Pb_0058B0(const f3mem_t *m, f3regs_t *r); /* ROM 0x0058B0 */
int Pb_0058DA(const f3mem_t *m, f3regs_t *r); /* ROM 0x0058DA */
int Pb_0803D6(const f3mem_t *m, f3regs_t *r); /* ROM 0x0803D6 */
int Pb_0051AA(const f3mem_t *m, f3regs_t *r); /* ROM 0x0051AA */
int Pb_0053A0(const f3mem_t *m, f3regs_t *r); /* ROM 0x0053A0 */
int Pb_0054EE(const f3mem_t *m, f3regs_t *r); /* ROM 0x0054EE */
int Pb_005688(const f3mem_t *m, f3regs_t *r); /* ROM 0x005688 */
int Pb_0056B2(const f3mem_t *m, f3regs_t *r); /* ROM 0x0056B2 */
int Pb_00580C(const f3mem_t *m, f3regs_t *r); /* ROM 0x00580C */
int Pb_00585C(const f3mem_t *m, f3regs_t *r); /* ROM 0x00585C */
int Pb_005886(const f3mem_t *m, f3regs_t *r); /* ROM 0x005886 */
int Pb_08AB8C(const f3mem_t *m, f3regs_t *r); /* ROM 0x08AB8C */
int Pb_08BD66(const f3mem_t *m, f3regs_t *r); /* ROM 0x08BD66 */
int Pb_08BDB8(const f3mem_t *m, f3regs_t *r); /* ROM 0x08BDB8 */
int Pb_080A4C(const f3mem_t *m, f3regs_t *r); /* ROM 0x080A4C */
int Pb_080B30(const f3mem_t *m, f3regs_t *r); /* ROM 0x080B30 */
int Pb_080C06(const f3mem_t *m, f3regs_t *r); /* ROM 0x080C06 */
int Pb_080C7A(const f3mem_t *m, f3regs_t *r); /* ROM 0x080C7A */
int Pb_080CE8(const f3mem_t *m, f3regs_t *r); /* ROM 0x080CE8 */
int Pb_080D16(const f3mem_t *m, f3regs_t *r); /* ROM 0x080D16 */
int Pb_08A414(const f3mem_t *m, f3regs_t *r); /* ROM 0x08A414 */
int Pb_08A436(const f3mem_t *m, f3regs_t *r); /* ROM 0x08A436 */
int Pb_08E4BA(const f3mem_t *m, f3regs_t *r); /* ROM 0x08E4BA */
int Pb_08E506(const f3mem_t *m, f3regs_t *r); /* ROM 0x08E506 */
int Pb_08A49C(const f3mem_t *m, f3regs_t *r); /* ROM 0x08A49C */
int Pb_08A4E2(const f3mem_t *m, f3regs_t *r); /* ROM 0x08A4E2 */
int Pb_08A51C(const f3mem_t *m, f3regs_t *r); /* ROM 0x08A51C */
int Pb_08A574(const f3mem_t *m, f3regs_t *r); /* ROM 0x08A574 */
int Pb_08A5E2(const f3mem_t *m, f3regs_t *r); /* ROM 0x08A5E2 */
int Pb_08A6C0(const f3mem_t *m, f3regs_t *r); /* ROM 0x08A6C0 */
int Pb_08A8A8(const f3mem_t *m, f3regs_t *r); /* ROM 0x08A8A8 */
int Pb_08A8FA(const f3mem_t *m, f3regs_t *r); /* ROM 0x08A8FA */
int Pb_08D1D2(const f3mem_t *m, f3regs_t *r); /* ROM 0x08D1D2 */
int Pb_08D24A(const f3mem_t *m, f3regs_t *r); /* ROM 0x08D24A */
int Pb_08D282(const f3mem_t *m, f3regs_t *r); /* ROM 0x08D282 */
int Pb_08D798(const f3mem_t *m, f3regs_t *r); /* ROM 0x08D798 */
int Pb_08D7C0(const f3mem_t *m, f3regs_t *r); /* ROM 0x08D7C0 */
int Pb_08E274(const f3mem_t *m, f3regs_t *r); /* ROM 0x08E274 */
int Pb_08E432(const f3mem_t *m, f3regs_t *r); /* ROM 0x08E432 */
int Pb_08E476(const f3mem_t *m, f3regs_t *r); /* ROM 0x08E476 */
int Pb_08CB44(const f3mem_t *m, f3regs_t *r); /* ROM 0x08CB44 */
int Pb_08CBA6(const f3mem_t *m, f3regs_t *r); /* ROM 0x08CBA6 */
int Pb_08CC2A(const f3mem_t *m, f3regs_t *r); /* ROM 0x08CC2A */
int Pb_08CDC4(const f3mem_t *m, f3regs_t *r); /* ROM 0x08CDC4 */
int Pb_08CF2A(const f3mem_t *m, f3regs_t *r); /* ROM 0x08CF2A */
int Pb_08CF74(const f3mem_t *m, f3regs_t *r); /* ROM 0x08CF74 */
int Pb_08D01A(const f3mem_t *m, f3regs_t *r); /* ROM 0x08D01A */
int Pb_08D05E(const f3mem_t *m, f3regs_t *r); /* ROM 0x08D05E */
int Pb_08EDF6(const f3mem_t *m, f3regs_t *r); /* ROM 0x08EDF6 */
int Pb_08E4D4(const f3mem_t *m, f3regs_t *r); /* ROM 0x08E4D4 */
int Pb_08E562(const f3mem_t *m, f3regs_t *r); /* ROM 0x08E562 */
int Pb_08E57A(const f3mem_t *m, f3regs_t *r); /* ROM 0x08E57A */
int Pb_08E592(const f3mem_t *m, f3regs_t *r); /* ROM 0x08E592 */
int Pb_08E5AA(const f3mem_t *m, f3regs_t *r); /* ROM 0x08E5AA */
int Pb_08E5C2(const f3mem_t *m, f3regs_t *r); /* ROM 0x08E5C2 */
int Pb_08E604(const f3mem_t *m, f3regs_t *r); /* ROM 0x08E604 */
int Pb_08E83C(const f3mem_t *m, f3regs_t *r); /* ROM 0x08E83C */
int Pb_08E85E(const f3mem_t *m, f3regs_t *r); /* ROM 0x08E85E */
int Pb_08E87E(const f3mem_t *m, f3regs_t *r); /* ROM 0x08E87E */
int Pb_08E8A0(const f3mem_t *m, f3regs_t *r); /* ROM 0x08E8A0 */
int Pb_08E8D8(const f3mem_t *m, f3regs_t *r); /* ROM 0x08E8D8 */
int Pb_08EA90(const f3mem_t *m, f3regs_t *r); /* ROM 0x08EA90 */
int Pb_08EAAA(const f3mem_t *m, f3regs_t *r); /* ROM 0x08EAAA */
int Pb_08EAD4(const f3mem_t *m, f3regs_t *r); /* ROM 0x08EAD4 */
int Pb_08ECD4(const f3mem_t *m, f3regs_t *r); /* ROM 0x08ECD4 */
int Pb_090568(const f3mem_t *m, f3regs_t *r); /* ROM 0x090568 */
int Pb_0905CA(const f3mem_t *m, f3regs_t *r); /* ROM 0x0905CA */
int Pb_090640(const f3mem_t *m, f3regs_t *r); /* ROM 0x090640 */
int Pb_0906AE(const f3mem_t *m, f3regs_t *r); /* ROM 0x0906AE */
int Pb_0906F6(const f3mem_t *m, f3regs_t *r); /* ROM 0x0906F6 */
int Pb_090752(const f3mem_t *m, f3regs_t *r); /* ROM 0x090752 */
int Pb_08EF26(const f3mem_t *m, f3regs_t *r); /* ROM 0x08EF26 */
int Pb_08EF98(const f3mem_t *m, f3regs_t *r); /* ROM 0x08EF98 */
int Pb_08EFC8(const f3mem_t *m, f3regs_t *r); /* ROM 0x08EFC8 */
int Pb_08F014(const f3mem_t *m, f3regs_t *r); /* ROM 0x08F014 */
int Pb_08F102(const f3mem_t *m, f3regs_t *r); /* ROM 0x08F102 */
int Pb_08F75E(const f3mem_t *m, f3regs_t *r); /* ROM 0x08F75E */
int Pb_08F7FE(const f3mem_t *m, f3regs_t *r); /* ROM 0x08F7FE */
int Pb_08F8FA(const f3mem_t *m, f3regs_t *r); /* ROM 0x08F8FA */
/* END generated */
#endif
