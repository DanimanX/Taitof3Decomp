/* ROM 0x0245CA: other entry (bra) of the companion task loop 0x02418E: turn to face the opponent with 0x02449E when it is on the wrong side, clear the speeds and go on in 0x0241DC (Kk_0241DC); a branch back to 0x02418E stays in here. */
#include "kk_auto.h"

/* 0x02449E: turn-around animation (6 frames) when the facings of A2 and A3 differ; yields if it runs */
static int sKk_02449E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint16_t d0w = rd16(m, a2 + 0x0Cu);                           /* 0x02449E move.w $c(a2),d0 */
    uint16_t d1w = rd16(m, a3 + 0x0Cu);                           /* 0x0244A2 move.w $c(a3),d1 */
    d0w ^= d1w;                                                   /* 0x0244A6 eor.w d1,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    if (d0w == 0u) {                                              /* 0x0244A8 beq.b $244e0 */
        r->a[7] += 4u;                                            /* 0x0244E0 rts */
        return 0;
    }

    r->a[4] = 0x00024BCAu;                                        /* 0x0244B8 lea.l $24bca(pc),a4 */
    wr32(m, a2 + 0x34u, 0u);                                      /* 0x0244BC clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                      /* 0x0244C0 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                      /* 0x0244C4 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                      /* 0x0244C8 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                      /* 0x0244CC clr.w $62(a2) */
    r->d[7] = 5u;                                                 /* 0x0244D0 moveq #$5,d7 */
    push_long(m, r, 0x000244D6u);                                 /* 0x0244D2 jsr $24688(pc) */
    return (r->pc = 0x024688u, Kk_023A9E(m, r));
}

int Kk_0245CA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];
    const uint32_t a3 = r->a[3];
    int16_t d0, cmp_x;

    if (r->pc == 0x0002418Eu) goto L_02418E;         /* the restart jump of the other parts of this task */
    if (r->pc != 0x000245CAu) return -1;

    /* 0x0245CA  bra.w $2418e */
L_02418E:
    /* 0x02418E  move.w $4(a3), d0 */
    d0 = (int16_t)rd16(m, a3 + 4u);
    /* 0x024192  sub.w ([$6c, a3], $4), d0 */
    d0 = (int16_t)((uint16_t)d0 - rd16(m, rd32(m, a3 + 0x6Cu) + 4u));
    r->d[0] = set_word(r->d[0], (uint16_t)d0);
    /* 0x02419A  bmi.b $241ac */
    if (d0 >= 0) {
        /* 0x02419C  move.w $4(a3), d0 ; 0x0241A0  addi.w #$20, d0 */
        d0 = (int16_t)(rd16(m, a3 + 4u) + 0x20u);
        r->d[0] = set_word(r->d[0], (uint16_t)d0);
        /* 0x0241A4  cmp.w $4(a2), d0 ; 0x0241A8  bgt.b $241be */
        cmp_x = (int16_t)rd16(m, a2 + 4u);
        if (d0 > cmp_x)
            goto L_0241BE;
        /* 0x0241AA  bra.b $241ba */
    } else {
        /* 0x0241AC  move.w $4(a3), d0 ; 0x0241B0  subi.w #$20, d0 */
        d0 = (int16_t)(rd16(m, a3 + 4u) - 0x20u);
        r->d[0] = set_word(r->d[0], (uint16_t)d0);
        /* 0x0241B4  cmp.w $4(a2), d0 ; 0x0241B8  blt.b $241be */
        cmp_x = (int16_t)rd16(m, a2 + 4u);
        if (d0 < cmp_x)
            goto L_0241BE;
    }
    /* 0x0241BA  jsr $2449e(pc) */
    push_long(m, r, 0x000241BEu);
    if (sKk_02449E(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;              /* it waits in the middle of the turn */

L_0241BE:
    /* 0x0241BE  lea.l $24a4e(pc), a4 */
    r->a[4] = 0x00024A4Eu;
    /* 0x0241C2  clr.l $34(a2) */
    wr32(m, a2 + 0x34u, 0u);
    /* 0x0241C6  clr.l $38(a2) */
    wr32(m, a2 + 0x38u, 0u);
    /* 0x0241CA  clr.l $3c(a2) */
    wr32(m, a2 + 0x3Cu, 0u);
    /* 0x0241CE  clr.l $40(a2) */
    wr32(m, a2 + 0x40u, 0u);
    /* 0x0241D2  clr.w $62(a2) */
    wr16(m, a2 + 0x62u, 0u);
    /* 0x0241D6  move.w #$f, $10(a2) */
    wr16(m, a2 + 0x10u, 0x000Fu);
    r->pc = 0x000241DCu;
    if (Kk_0241DC(m, r) < 0) return -1;
    if (r->pc == 0x0002418Eu) goto L_02418E;         /* 0x02431A, 0x02437C, 0x02441E, 0x024482, 0x02467E bra.w $2418e */
    return 0;
}
