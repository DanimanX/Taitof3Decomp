/* Rayforce / Gunlock (gunlock) register-level routines. Same convention as
 * bublbob2's bb_auto.h: each Gl_<ADDR> takes the 68k register file with A7 at
 * the return address and leaves it as the ROM does after its rts; a return
 * < 0 means the call reached a path not decompiled yet. Accepted only
 * bit-exact against a MAME capture, comparing D0-D7, A0-A6, SP, all memory
 * and the stack below the entry SP (gunlock/tests/fn_auto.inc,
 * make test-gunlock). */
#ifndef GL_AUTO_H
#define GL_AUTO_H
#include "../../src/common/f3mem.h"
#include "../../src/common/f3regs.h"
#include "../../src/auto/fn_call_frames.h"   /* push_long, push_word, set_word */
/* BEGIN generated */
int Gl_00252A(const f3mem_t *m, f3regs_t *r); /* ROM 0x00252A */
int Gl_0027DE(const f3mem_t *m, f3regs_t *r); /* ROM 0x0027DE */
int Gl_0008D6(const f3mem_t *m, f3regs_t *r); /* ROM 0x0008D6 */
int Gl_000DA6(const f3mem_t *m, f3regs_t *r); /* ROM 0x000DA6 */
int Gl_000ED4(const f3mem_t *m, f3regs_t *r); /* ROM 0x000ED4 */
int Gl_00142C(const f3mem_t *m, f3regs_t *r); /* ROM 0x00142C */
/* END generated */
#endif
