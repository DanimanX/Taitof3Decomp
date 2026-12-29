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
/* END generated */
#endif
