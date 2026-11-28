/* Elevator Action Returns (elvactr) register-level routines. Same convention
 * as dariusg's src/auto (fn_auto.h): each Ea_<ADDR> takes the 68k register
 * file with A7 at the return address and leaves it as the ROM does after its
 * rts; a return < 0 means the call reached a path not decompiled yet.
 * Accepted only bit-exact against a MAME capture (elvactr/tests/fn_auto.inc,
 * make test-elvactr). */
#ifndef EA_AUTO_H
#define EA_AUTO_H
#include "../../src/common/f3mem.h"
#include "../../src/common/f3regs.h"
#include "../../src/auto/fn_call_frames.h"   /* push_long, push_word, set_word */
/* BEGIN generated */
int Ea_001338(const f3mem_t *m, f3regs_t *r); /* ROM 0x001338 */
int Ea_002E8C(const f3mem_t *m, f3regs_t *r); /* ROM 0x002E8C */
int Ea_000AD6(const f3mem_t *m, f3regs_t *r); /* ROM 0x000AD6 */
int Ea_0069F4(const f3mem_t *m, f3regs_t *r); /* ROM 0x0069F4 */
int Ea_003B96(const f3mem_t *m, f3regs_t *r); /* ROM 0x003B96 */
int Ea_003FF0(const f3mem_t *m, f3regs_t *r); /* ROM 0x003FF0 */
int Ea_001044(const f3mem_t *m, f3regs_t *r); /* ROM 0x001044 */
int Ea_0A485C(const f3mem_t *m, f3regs_t *r); /* ROM 0x0A485C */
int Ea_0BEB9A(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BEB9A */
int Ea_0BF622(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BF622 */
int Ea_0C019E(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C019E */
int Ea_1316B4(const f3mem_t *m, f3regs_t *r); /* ROM 0x1316B4 */
int Ea_0A4B32(const f3mem_t *m, f3regs_t *r); /* ROM 0x0A4B32 */
int Ea_0A8BA4(const f3mem_t *m, f3regs_t *r); /* ROM 0x0A8BA4 */
int Ea_0BDB38(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BDB38 */
int Ea_0BDD0E(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BDD0E */
int Ea_0BFC56(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BFC56 */
int Ea_0C05A2(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C05A2 */
int Ea_0C07D6(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C07D6 */
int Ea_0C0E92(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C0E92 */
int Ea_0C18F2(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C18F2 */
int Ea_0C25A6(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C25A6 */
int Ea_0C3F44(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C3F44 */
int Ea_0C42A0(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C42A0 */
int Ea_0C44CA(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C44CA */
int Ea_0D0EC2(const f3mem_t *m, f3regs_t *r); /* ROM 0x0D0EC2 */
int Ea_12FF6C(const f3mem_t *m, f3regs_t *r); /* ROM 0x12FF6C */
int Ea_1321DE(const f3mem_t *m, f3regs_t *r); /* ROM 0x1321DE */
int Ea_137584(const f3mem_t *m, f3regs_t *r); /* ROM 0x137584 */
int Ea_15655C(const f3mem_t *m, f3regs_t *r); /* ROM 0x15655C */
int Ea_0039E0(const f3mem_t *m, f3regs_t *r); /* ROM 0x0039E0 */
int Ea_003DC4(const f3mem_t *m, f3regs_t *r); /* ROM 0x003DC4 */
int Ea_00311E(const f3mem_t *m, f3regs_t *r); /* ROM 0x00311E */
int Ea_0008EC(const f3mem_t *m, f3regs_t *r); /* ROM 0x0008EC */
int Ea_00123E(const f3mem_t *m, f3regs_t *r); /* ROM 0x00123E */
int Ea_003AAC(const f3mem_t *m, f3regs_t *r); /* ROM 0x003AAC */
int Ea_0A8A7A(const f3mem_t *m, f3regs_t *r); /* ROM 0x0A8A7A */
int Ea_0BD8CE(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BD8CE */
int Ea_0BD9F2(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BD9F2 */
int Ea_0BE53A(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BE53A */
int Ea_0BEF1A(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BEF1A */
int Ea_0C00A2(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C00A2 */
int Ea_0C177A(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C177A */
int Ea_0C1BDC(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C1BDC */
int Ea_0C57F0(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C57F0 */
int Ea_0CE834(const f3mem_t *m, f3regs_t *r); /* ROM 0x0CE834 */
int Ea_0CFB96(const f3mem_t *m, f3regs_t *r); /* ROM 0x0CFB96 */
int Ea_0D0D0E(const f3mem_t *m, f3regs_t *r); /* ROM 0x0D0D0E */
int Ea_13190C(const f3mem_t *m, f3regs_t *r); /* ROM 0x13190C */
int Ea_131ACA(const f3mem_t *m, f3regs_t *r); /* ROM 0x131ACA */
int Ea_132724(const f3mem_t *m, f3regs_t *r); /* ROM 0x132724 */
int Ea_1332BA(const f3mem_t *m, f3regs_t *r); /* ROM 0x1332BA */
int Ea_134FCE(const f3mem_t *m, f3regs_t *r); /* ROM 0x134FCE */
int Ea_13807A(const f3mem_t *m, f3regs_t *r); /* ROM 0x13807A */
int Ea_14E8A8(const f3mem_t *m, f3regs_t *r); /* ROM 0x14E8A8 */
int Ea_1550F4(const f3mem_t *m, f3regs_t *r); /* ROM 0x1550F4 */
int Ea_158724(const f3mem_t *m, f3regs_t *r); /* ROM 0x158724 */
int Ea_0B9F90(const f3mem_t *m, f3regs_t *r); /* ROM 0x0B9F90 */
int Ea_0A8056(const f3mem_t *m, f3regs_t *r); /* ROM 0x0A8056 */
int Ea_0A83D0(const f3mem_t *m, f3regs_t *r); /* ROM 0x0A83D0 */
int Ea_0AED62(const f3mem_t *m, f3regs_t *r); /* ROM 0x0AED62 */
int Ea_0B0044(const f3mem_t *m, f3regs_t *r); /* ROM 0x0B0044 */
int Ea_0A86A8(const f3mem_t *m, f3regs_t *r); /* ROM 0x0A86A8 */
int Ea_0B0BE0(const f3mem_t *m, f3regs_t *r); /* ROM 0x0B0BE0 */
int Ea_0BCB22(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BCB22 */
int Ea_0C1E20(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C1E20 */
int Ea_0C24D4(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C24D4 */
int Ea_0C2F22(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C2F22 */
int Ea_0C3010(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C3010 */
int Ea_0C32DA(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C32DA */
int Ea_0C35B6(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C35B6 */
int Ea_0C371C(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C371C */
int Ea_0C3DF8(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C3DF8 */
int Ea_0C5622(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C5622 */
int Ea_0C60FA(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C60FA */
int Ea_0C6590(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C6590 */
int Ea_0C69FE(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C69FE */
int Ea_0C6B0A(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C6B0A */
int Ea_0CEDF6(const f3mem_t *m, f3regs_t *r); /* ROM 0x0CEDF6 */
int Ea_0CFE4E(const f3mem_t *m, f3regs_t *r); /* ROM 0x0CFE4E */
int Ea_0D0C38(const f3mem_t *m, f3regs_t *r); /* ROM 0x0D0C38 */
int Ea_135BFC(const f3mem_t *m, f3regs_t *r); /* ROM 0x135BFC */
int Ea_1369B4(const f3mem_t *m, f3regs_t *r); /* ROM 0x1369B4 */
int Ea_1373DE(const f3mem_t *m, f3regs_t *r); /* ROM 0x1373DE */
int Ea_153BD2(const f3mem_t *m, f3regs_t *r); /* ROM 0x153BD2 */
int Ea_153FB2(const f3mem_t *m, f3regs_t *r); /* ROM 0x153FB2 */
int Ea_154E0C(const f3mem_t *m, f3regs_t *r); /* ROM 0x154E0C */
int Ea_155472(const f3mem_t *m, f3regs_t *r); /* ROM 0x155472 */
int Ea_15934C(const f3mem_t *m, f3regs_t *r); /* ROM 0x15934C */
int Ea_159A34(const f3mem_t *m, f3regs_t *r); /* ROM 0x159A34 */
int Ea_159E44(const f3mem_t *m, f3regs_t *r); /* ROM 0x159E44 */
/* END generated */
#endif
