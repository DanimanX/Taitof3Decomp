/* ROM 0x06AB12: end of a scene script: wait 60 frames, set the end flag (bit 2 of A5+0x67C2) and idle for ever.
 * ROM 0x06AB30: wait until bit 6 of A5+0x67C2 is clear. */
#include "kk_auto.h"

/* move.w #frames,-(a7) ; jsr $a86.w: end of the segment, the task goes on at resume */
static int yield(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x00000A86u;
    return 0;
}

int Kk_06AB12(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x06AB30u: goto L_06AB30;
    case 0x06AB1Au: goto L_06AB1A;
    case 0x06AB2Au: goto L_06AB2A;
    case 0x06AB38u: goto L_06AB38;
    default: goto L_06AB12;
    }

L_06AB12:
    return yield(m, r, 0x003Cu, 0x0006AB1Au);                       /* 0x06AB12..0x06AB16 move.w #$3c, -(a7) ; jsr $a86.w */
L_06AB1A:
    r->a[7] += 2u;                                                  /* 0x06AB1A addq.l #$2, a7 */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x04u));  /* 0x06AB1C bset.b #$2, $67c2(a5) */
L_06AB22:
    return yield(m, r, 0x0001u, 0x0006AB2Au);                       /* 0x06AB22..0x06AB26 move.w #$1, -(a7) ; jsr $a86.w */
L_06AB2A:
    r->a[7] += 2u; goto L_06AB22;                                   /* 0x06AB2A addq.l #$2, a7 ; 0x06AB2C bra.w $6ab22 */
L_06AB30:
    return yield(m, r, 0x0001u, 0x0006AB38u);                       /* 0x06AB30..0x06AB34 move.w #$1, -(a7) ; jsr $a86.w */
L_06AB38:
    r->a[7] += 2u;                                                  /* 0x06AB38 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x40u) != 0u) goto L_06AB30;        /* 0x06AB3A..0x06AB40 btst.b #$6, $67c2(a5) ; bne.b $6ab30 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;              /* 0x06AB42 rts */
}
