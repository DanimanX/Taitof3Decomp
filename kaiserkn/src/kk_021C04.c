/* ROM 0x021C04: Projectile task (spawned with object pointer on stack); initializes velocity/animation table, runs Kk_0220B6 loop, spawns effect 0x44, yields and exits via 0x000CFE. */
#include "kk_auto.h"

int Kk_021C04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2, a3, a4;
    uint16_t d0w;

    switch (r->pc) {
    case 0x021C04u: goto L_021C04;
    case 0x021CDCu: goto L_021CDC;
    default: return -1;
    }

L_021C04:
    a2 = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x021C04 movea.l (a7)+,a2 */
    a3 = rd32(m, a2 + 0x2Cu);                                      /* 0x021C06 movea.l $2c(a2),a3 */
    r->a[2] = a2;
    r->a[3] = a3;
    d0w = rd16(m, a2 + 0x56u);                                     /* 0x021C0A move.w $56(a2),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr32(m, a2 + 0x34u, rd32(m, 0x000215ECu + (uint32_t)(int32_t)(int16_t)d0w * 4u)); /* 0x021C0E move.l $f9dc(pc,d0.w*4),$34(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x021C16 clr.l $3c(a2) */
    wr16(m, a2 + 0x12u, (uint16_t)(rd16(m, a2 + 0x12u) + 4u));     /* 0x021C1A addq.w #$4,$12(a2) */
    wr16(m, a2 + 0x16u, 0x0625u);                                  /* 0x021C1E move.w #$625,$16(a2) */
    wr16(m, a2 + 0x0Eu, 0u);                                       /* 0x021C24 clr.w $e(a2) */
    wr16(m, a2 + 0x08u, 0u);                                       /* 0x021C28 clr.w $8(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x021C2C clr.l $38(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x021C30 clr.l $40(a2) */
    wr16(m, a2 + 0x58u, 0u);                                       /* 0x021C34 clr.w $58(a2) */
    wr16(m, a2 + 0x1Cu, 0x0010u);                                  /* 0x021C38 move.w #$10,$1c(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x021C3E clr.w $54(a2) */
    wr16(m, a2 + 0x6Au, 0u);                                       /* 0x021C42 clr.w $6a(a2) */
    r->d[7] = 0xFFFFFFFFu;                                         /* 0x021C46 moveq #$ff,d7 */
    if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                         /* 0x021C48..0x021C4E btst.b #$0,$c(a2) ; beq.b $21c54 */
        wr32(m, a2 + 0x34u, (uint32_t)(-(int32_t)rd32(m, a2 + 0x34u))); /* 0x021C50 neg.l $34(a2) */
    }
    d0w = rd16(m, a2 + 0x04u);                                     /* 0x021C54 move.w $4(a2),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, 0x00021C5Eu);                                  /* 0x021C58 jsr $4f858.l */
    if (Kk_04F858(m, r) < 0) {
        return -1;
    }
    d0w = (uint16_t)r->d[0];
    if (d0w == 2u) {                                               /* 0x021C5E..0x021C64 beq.b $21c8a ; cmpi.w #$2,d0 ; bne.b $21c8a */
        /* 0x021C66..0x021C88 (no capture reaches it yet, not counted) */
        a4 = 0x00022AC4u;
        wr16(m, a2 + 0x12u, 0x003Au);
        if ((int16_t)rd16(m, a2 + 0x56u) >= 2) {
            a4 = 0x00022CECu;
            if ((int16_t)rd16(m, a2 + 0x56u) >= 4) {
                a4 = 0x00022F62u;
            }
        }
    } else {
        a4 = 0x000229D4u;                                          /* 0x021C8A lea.l $229d4(pc),a4 */
        if ((int16_t)rd16(m, a2 + 0x56u) >= 2) {                   /* 0x021C8E..0x021C94 cmpi.w #$2,$56(a2) ; blt.b $21ca6 */
            a4 = 0x00022BC8u;                                      /* 0x021C96 lea.l $22bc8(pc),a4 */
            if ((int16_t)rd16(m, a2 + 0x56u) >= 4) {               /* 0x021C9A..0x021CA0 cmpi.w #$4,$56(a2) ; blt.b $21ca6 */
                a4 = 0x00022E24u;                                  /* 0x021CA2 lea.l $22e24(pc),a4 */
            }
        }
    }
    r->a[4] = a4;

    if (rd16(m, a2 + 0x54u) == 0u) {                               /* 0x021CA6..0x021CAA tst.w $54(a2) ; bne.b $21cb2 */
        push_long(m, r, 0x00021CB0u);                              /* 0x021CAC jsr $220b6(pc) */
        r->pc = 0x000220B6u;
        return Kk_0220B6(m, r);
    }

    /* 0x021CB2..0x021CD8 (no capture reaches it yet, not counted) */
    wr16(m, a2 + 0x12u, 0x0014u);
    if (rd16(m, r->a[3] + 0x14u) != 6u) {
        wr16(m, a2 + 0x12u, (uint16_t)(rd16(m, a2 + 0x12u) + 2u));
    }
    push_long(m, r, a2);
    push_word(m, r, 0x0044u);
    push_long(m, r, 0x00021CCEu);
    if (Kk_000CC4(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;
    push_word(m, r, 1u);
    push_long(m, r, 0x00021CDCu);
    r->pc = 0x000A86u;
    return 0;

L_021CDC:
    r->a[7] += 2u;                                                 /* 0x021CDC addq.l #$2,a7 */
    push_long(m, r, 0x00021CE2u);                                  /* 0x021CDE jsr $2218a(pc) */
    if (Kk_02218A(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00021CE6u);                                  /* 0x021CE2 jsr $cfe.w */
    r->a[6] = rd32(m, 0x0040E162u);                                /* 0x000CFE movea.l $40e162.l,a6 */
    wr16(m, r->a[6] - 2u, 0u);                                     /* 0x000D04 clr.w -$2(a6) */
    r->pc = 0x000A92u;                                             /* 0x000D08 bra.w $a92 */
    return 0;
}
