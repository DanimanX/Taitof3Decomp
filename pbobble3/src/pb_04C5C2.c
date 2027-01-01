/* ROM 0x04C5C2: clear bit 6 at A5+0x2E68 and call 0x12D482 twice (mid-routine segments via r->pc). */
#include "pb_auto.h"

int Pb_04C5C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp;
    uint32_t a0;
    uint16_t d0w, d1w;

    switch (r->pc) {
    case 0x0004C5F2u: goto L_04C5F2;
    case 0x0004C608u: goto L_04C608;
    default: break;
    }

    sp = r->a[7] - 12u;                             /* 0x04C5C2 movem.l d0-d1/a0, -(a7) */
    r->a[7] = sp;
    wr32(m, sp + 0u, r->d[0]);
    wr32(m, sp + 4u, r->d[1]);
    wr32(m, sp + 8u, r->a[0]);

    a0 = a5 + 0x2E68u;                              /* 0x04C5C6 lea.l $2e68(a5), a0 */
    push_word(m, r, 0x0006u);                       /* 0x04C5CA move.w #$6, -(a7) */
    d0w = rd16(m, r->a[7]);                         /* 0x04C5CE move.w (a7)+, d0 */
    r->a[7] += 2u;
    r->d[0] = set_word(r->d[0], d0w);
    d1w = d0w;                                      /* 0x04C5D0 move.w d0, d1 */
    d1w >>= 3;                                      /* 0x04C5D2 lsr.w #$3, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    a0 += (uint32_t)(int32_t)(int16_t)d1w;          /* 0x04C5D4 adda.w d1, a0 */
    d0w &= 0x0007u;                                 /* 0x04C5D6 andi.w #$7, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr8(m, a0, (uint8_t)(rd8(m, a0) & ~(uint8_t)(1u << (d0w & 7u)))); /* 0x04C5DA bclr.b d0, (a0) */

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x04C5DC movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    push_word(m, r, 0x00E7u);                       /* 0x04C5E0 move.w #$e7, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x04C5E4 move.w #$0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x04C5E8 move.w #$0, -(a7) */
    push_long(m, r, 0x0004C5F2u);                   /* 0x04C5EC jsr $12d482.l */
    r->pc = 0x0012D482u;                            /* 0x12D482 holds data table (034f 0650...) */
    return 0;

L_04C5F2:
    r->a[7] += 6u;                                  /* 0x04C5F2 lea.l $6(a7), a7 */
    push_word(m, r, 0x00E7u);                       /* 0x04C5F6 move.w #$e7, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x04C5FA move.w #$0, -(a7) */
    push_word(m, r, 0x0001u);                       /* 0x04C5FE move.w #$1, -(a7) */
    push_long(m, r, 0x0004C608u);                   /* 0x04C602 jsr $12d482.l */
    r->pc = 0x0012D482u;                            /* 0x12D482 holds data table (034f 0650...) */
    return 0;

L_04C608:
    r->a[7] += 6u;                                  /* 0x04C608 lea.l $6(a7), a7 */
    r->pc = rd32(m, r->a[7]);                       /* 0x04C60C rts */
    r->a[7] += 4u;
    return 0;
}
