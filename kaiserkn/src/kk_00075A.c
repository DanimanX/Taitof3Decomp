/* ROM 0x00075A: per-frame main step: bump the frame counter, poll inputs
 * (0x0008C0), credits (0x0005E4), run the task scheduler (0x000A46), flip the
 * sprite bank (0x60002A / 0x40815C), check the tilt switch (0x0009D2),
 * feed the serial queue (0x0976F2) and tick A5+0x13A8.
 *
 * Verified by segments (the scheduler runs every task in between):
 *   seg.py cap 00075A 00075A N=20 MAXF=300 STATES="P_play2500 A_attract1000"
 *          EXIT=000A70,000A84,000AE8,000AFC,000B54 F3_PORTS=1 F3_NOIRQ=1
 *   seg.py cap 00075A 00076A N=20 MAXF=300 STATES="P_play2500 A_attract1000"
 *          EXIT=0007B6 F3_PORTS=1 F3_NOIRQ=1
 * Segment 0x00075A ends where the scheduler leaves (task entry or its rts at
 * 0x000B54); segment 0x00076A (return from the scheduler) ends at the rts
 * 0x0007B6; the rts itself is run from r->pc = 0x0007B6. */
#include "kk_auto.h"

/* ROM 0x0009D2: tilt switch: with bit 0 of 0x4A0002 clear (pressed)
 * and the cabinet flag 0x411398 set, show TILT (never returns). */
static int sub_0009D2(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x4A0002u) & 0x01u) {              /* 0x0009D2 btst #0,$4a0002 ; bne $9d0 */
        r->a[7] += 4u;                             /* 0x0009D0 rts */
        return 0;
    }
    if (rd8(m, 0x411398u) == 0u) {                 /* 0x0009DC tst.b $411398 ; beq $9d0 */
        r->a[7] += 4u;                             /* 0x0009D0 rts */
        return 0;
    }
    r->pc = 0x0009DCu;
    return Kk_0009D2(m, r);                        /* tilt: stops the game, never returns (r->pc = 0x000A34) */
}

int Kk_00075A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5;

    switch (r->pc) {
    case 0x00075Au: goto L_75A;
    case 0x00076Au: goto L_76A;
    case 0x0007B6u:
        r->pc = rd32(m, r->a[7]);                                   /* 0x0007B6 rts: back to 0x00027C of the main loop */
        r->a[7] += 4u;
        return 0;
    default: return -1;
    }

L_75A:
    a5 = r->a[5];
    wr16(m, a5 - 0x7EF2u, (uint16_t)(rd16(m, a5 - 0x7EF2u) + 1u)); /* 0x00075A addq.w #1,-$7ef2(a5) */
    push_long(m, r, 0x000762u);                                     /* 0x00075E jsr $8c0 */
    if (Kk_0008C0(m, r) < 0) return -1;
    push_long(m, r, 0x000766u);                                     /* 0x000762 jsr $5e4 */
    if (Kk_0005E4(m, r) < 0) return -1;
    push_long(m, r, 0x00076Au);                                     /* 0x000766 jsr $a46 */
    r->pc = 0x000A46u;
    return Kk_000A46(m, r);   /* scheduler: leaves r->pc at its exit */

L_76A:
    r->a[5] = a5 = 0x410000u;                                       /* 0x00076A lea $410000,a5 */
    if (rd8(m, a5 - 0x7EA0u) == 0u) {                               /* 0x000770 tst.b -$7ea0(a5) ; 0x000774 bne $79a */
        wr16(m, 0x60002Au, (uint16_t)(rd16(m, 0x60002Au) ^ 1u));    /* 0x000776 eori.w #1,$60002a */
        r->a[0] = 0x608000u;                                        /* 0x00077E lea $608000,a0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (rd16(m, 0x60002Au) & 1u); /* 0x000784 move.w ; 0x00078A andi.w #1,d0 */
        if (r->d[0] & 0xFFFFu)                                      /* 0x00078E beq $794 */
            r->a[0] -= 0x8000u;                                     /* 0x000790 lea -$8000(a0),a0 */
        wr32(m, 0x40815Cu, r->a[0]);                                /* 0x000794 move.l a0,$40815c */
    }
    push_long(m, r, 0x00079Eu);                                     /* 0x00079A jsr $9d2 */
    if (sub_0009D2(m, r) < 0) return -1;
    if (r->pc == 0x000A34u) return 0;
    push_long(m, r, 0x0007A4u);                                     /* 0x00079E jsr $976f2 */
    if (Kk_0976F2(m, r) < 0) return -1;
    a5 = r->a[5];
    wr8(m, a5 + 0x3C25u, 0u);                                       /* 0x0007A4 sf.b $3c25(a5) */
    wr8(m, a5 + 0x3C24u, 0u);                                       /* 0x0007A8 sf.b $3c24(a5) */
    if (rd16(m, a5 + 0x13A8u) != 0u)                                /* 0x0007AC tst.w $13a8(a5) ; 0x0007B0 beq */
        wr16(m, a5 + 0x13A8u, (uint16_t)(rd16(m, a5 + 0x13A8u) - 1u)); /* 0x0007B2 subq.w #1 */
    r->pc = 0x0007B6u;                                              /* 0x0007B6 rts (segment exit) */
    return 0;
}
