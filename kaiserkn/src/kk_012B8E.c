/* ROM 0x012B8E: check cancellation, play two sounds and choose attack by distance. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_012B8E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x012B92u: goto L_012B92;
    case 0x012BB2u: goto L_012BB2;
    case 0x012BC4u: goto L_012BC4;
    case 0x012BCCu: goto L_012BCC;
    case 0x012BD0u: goto L_012BD0;
    default: goto L_012B8E;
    }

L_012B8E:
    push_long(m, r, 0x012B92u);                                        /* 0x012B8E jsr $6a32.w */
    return leave(r, 0x006A32u);
L_012B92:
    if ((rd8(m, r->a[2] + 1u) & 0x20u) != 0u) {                        /* 0x012B92 btst.b #$5, $1(a2); 0x012B98 beq.b $12ba4 */
        wr8(m, r->a[2] + 1u, (uint8_t)(rd8(m, r->a[2] + 1u) & ~ 0x20u)); /* 0x012B9A bclr.b #$5, $1(a2) */
        return leave(r, 0x012384u);                                    /* 0x012BA0 bra.w $12384 */
    }
    push_long(m, r, r->d[0]);                                          /* 0x012BA4 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0xB2u);                                /* 0x012BA8 move.w #$b2, d0 */
    push_long(m, r, 0x012BB2u);                                        /* 0x012BAC jsr $7c16.l */
    return leave(r, 0x007C16u);
L_012BB2:
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x012BB2 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    push_long(m, r, r->d[0]);                                          /* 0x012BB6 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 6u);                                   /* 0x012BBA move.w #$6, d0 */
    push_long(m, r, 0x012BC4u);                                        /* 0x012BBE jsr $7c16.l */
    return leave(r, 0x007C16u);
L_012BC4:
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x012BC4 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    push_long(m, r, 0x012BCCu);                                        /* 0x012BC8 jsr $76f0.w */
    return leave(r, 0x0076F0u);
L_012BCC:
    push_long(m, r, 0x012BD0u);                                        /* 0x012BCC jsr $7722.w */
    return leave(r, 0x007722u);
L_012BD0:
    if ((int16_t)r->d[0] > 0x4D) {                                     /* 0x012BD0 cmpi.w #$4d, d0; 0x012BD4 ble.b $12be0 */
        wr16(m, r->a[2] + 0x5Au, 0x28u);                               /* 0x012BD6 move.w #$28, $5a(a2) */
        return leave(r, 0x005B7Au);                                    /* 0x012BDC jmp $5b7a.w */
    }
    wr16(m, r->a[2] + 0x5Au, 0x1Eu);                                   /* 0x012BE0 move.w #$1e, $5a(a2) */
    return leave(r, 0x005B7Au);                                        /* 0x012BE6 jmp $5b7a.w */
}
