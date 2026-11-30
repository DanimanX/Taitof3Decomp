/* Bubble Bobble II (bublbob2) register-level routines. Same convention as
 * dariusg's src/auto (fn_auto.h) and elvactr's ea_auto.h: each Bb_<ADDR> takes
 * the 68k register file with A7 at the return address and leaves it as the
 * ROM does after its rts; a return < 0 means the call reached a path not
 * decompiled yet. Accepted only bit-exact against a MAME capture
 * (bublbob2/tests/fn_auto.inc, make test-bublbob2). */
#ifndef BB_AUTO_H
#define BB_AUTO_H
#include "../../src/common/f3mem.h"
#include "../../src/common/f3regs.h"
#include "../../src/auto/fn_call_frames.h"   /* push_long, push_word, set_word */
/* BEGIN generated */
int Bb_0F4FB4(const f3mem_t *m, f3regs_t *r); /* ROM 0x0F4FB4 */
int Bb_0F4238(const f3mem_t *m, f3regs_t *r); /* ROM 0x0F4238 */
int Bb_015AD2(const f3mem_t *m, f3regs_t *r); /* ROM 0x015AD2 */
int Bb_015AE2(const f3mem_t *m, f3regs_t *r); /* ROM 0x015AE2 */
/* END generated */
#endif
