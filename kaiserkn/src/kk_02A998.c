/* ROM 0x02A998: request a fighter action for up to eight frames, then wait
 * for the follow-up window and set bit 5 of A2+1 on success. */
#include "kk_auto.h"

/* ROM 0x02A8A2: yield one frame. The scheduler resumes inside the helper,
 * which returns to 0x02A9A8 or 0x02A9B6 after updating the fighter flags. */
static int wait_02A998(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                            /* 0x02A8A2 move.w #1,-(a7) */
    push_long(m, r, 0x02A8AAu);                     /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}

int Kk_02A998(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x02A998u: goto L_02A998;
    case 0x02A9A8u: goto L_02A9A8;
    case 0x02A9B6u: goto L_02A9B6;
    default: return -1;
    }

L_02A998:
    wr16(m, a2 + 0x58u, (uint16_t)r->d[0]);        /* 0x02A998 move.w d0,$58(a2) */
    r->d[1] = 8u;                                    /* 0x02A99C moveq #8,d1 */
L_02A99E:
    r->d[1] = set_word(r->d[1], r->d[1] - 1u);      /* 0x02A99E subq.w #1,d1 */
    if (r->d[1] & 0x8000u) goto fail;                /* 0x02A9A0 bmi.w $2a500 */
    push_long(m, r, 0x02A9A8u);                      /* 0x02A9A4 jsr $2a8a2(pc) */
    return wait_02A998(m, r);

L_02A9A8:
    if (!(r->d[7] & (1u << 29)))                     /* 0x02A9A8 btst #29,d7 */
        goto L_02A99E;                               /* 0x02A9AC beq.b $2a99e */
    wr16(m, a2 + 0x58u, 0u);                         /* 0x02A9AE clr.w $58(a2) */
L_02A9B2:
    push_long(m, r, 0x02A9B6u);                      /* 0x02A9B2 jsr $2a8a2(pc) */
    return wait_02A998(m, r);

L_02A9B6:
    if (!(r->d[7] & (1u << 29)))                     /* 0x02A9B6 btst #29,d7 */
        goto fail;                                   /* 0x02A9BA beq.w $2a500 */
    if (!(r->d[7] & (1u << 24))) goto L_02A9B2;      /* 0x02A9BE btst #24,d7 / 0x02A9C2 beq */
    if (!rd16(m, a2 + 0x54u)) goto L_02A9B2;         /* 0x02A9C4 tst.w / 0x02A9C8 beq */
    if (rd16(m, a2 + 0x64u)) goto L_02A9B2;          /* 0x02A9CA tst.w / 0x02A9CE bne */
    if (rd8(m, r->a[5] + 0x139Au)) goto L_02A9B2;   /* 0x02A9D0 tst.b / 0x02A9D4 bne */
    wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);        /* 0x02A9D6 bset #5,1(a2) */
    r->pc = rd32(m, r->a[7]);                        /* 0x02A518 rts */
    return Kk_02A516(m, r);                          /* 0x02A9DC bra.w $2a516 */

fail:
    r->pc = rd32(m, r->a[7]);                        /* 0x02A502 rts */
    return Kk_02A500(m, r);
}
