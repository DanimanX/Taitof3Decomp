/* ROM 0x04DA8E: unused: end the stage object A2 (handler 0x047AE0) and fill the 224 lines of the line table 0x628200 with 0x6D (0x04DA96: only the fill). No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_04DA8E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x04DA96u: goto L_04DA96;
    default: goto L_04DA8E;
    }
L_04DA8E:
    wr32(m, r->a[2] - 0xCu, 0x00047AE0u);                               /* 0x04DA8E move.l #$47ae0, -$c(a2) */
L_04DA96:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x6Du;                          /* 0x04DA96 move.b #$6d, d0 */
    r->a[0] = 0x00628200u;                                              /* 0x04DA9A lea.l $628200.l, a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u);  /* 0x04DAA0 adda.w -$7ef8(a5), a0 */
    r->d[1] = set_word(r->d[1], 0x00DFu);                               /* 0x04DAA4 move.w #$df, d1 */
L_04DAA8:
    wr8(m, r->a[0], (uint8_t)r->d[0]);                                  /* 0x04DAA8 move.b d0, (a0) */
    r->a[0] += 2u;                                                      /* 0x04DAAA addq.l #$2, a0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));              /* 0x04DAAC dbra d1, $4daa8 */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_04DAA8;
    return rts(m, r);                                                   /* 0x04DAB0 rts */
}
