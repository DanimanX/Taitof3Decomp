/* ROM 0x017A66: initialize attack state 0x4B (D6=0), load animation (0x0066D0), play sounds 0x63 and 0xA7 (0x007C16), clear velocities/timers, face opponent (0x0076F0), set A3=0x017A58, and clear state/exit to 0x016B3E when A2+0x5E is non-zero. */
/* ROM 0x017B04: Ghidra's bogus entry inside the instruction at 0x017B02 (movea.l $2c(a2), a0) of this routine (covered by this translation).
 * 0x017AEA..0x017BB2: spawn the projectile object $2c(A2) (task 0x20 via 0x000C3E) on animation frame flag 1, sound 0xA7 on flag 2, update the hit box at $aa(A2)+0xA from table A3, and loop on 0x0066DE until A2+0x5E is set. */
#include "kk_auto.h"

int Kk_017A66(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc == 0x00017BAEu) goto L_017BAE;                       /* the task goes on here after the yield in 0x0066DE */
    switch (r->pc) {                                               /* one entry per strength; the default is the weakest */
    case 0x017A70u:
        r->d[6] = 1u;                                              /* 0x017A70 moveq #$1, d6 */
        wr16(m, a2 + 0x5Au, 0x004Cu);                              /* 0x017A72..0x017A78 move.w #$4c, $5a(a2) ; bra.b $17a96 */
        break;
    case 0x017A7Au:
        r->d[6] = 2u;                                              /* 0x017A7A moveq #$2, d6 */
        wr16(m, a2 + 0x5Au, 0x004Du);                              /* 0x017A7C..0x017A82 move.w #$4d, $5a(a2) ; bra.b $17a96 */
        break;
    case 0x017A84u:
        r->d[6] = 3u;                                              /* 0x017A84 moveq #$3, d6 */
        wr16(m, a2 + 0x5Au, 0x004Eu);                              /* 0x017A86..0x017A8C move.w #$4e, $5a(a2) ; bra.b $17a96 */
        break;
    case 0x017A8Eu:
        r->d[6] = 4u;                                              /* 0x017A8E moveq #$4, d6 */
        wr16(m, a2 + 0x5Au, 0x004Fu);                              /* 0x017A90 move.w #$4f, $5a(a2) */
        break;
    default:
        r->d[6] = 0u;                                              /* 0x017A66 moveq #$0, d6 */
        wr16(m, a2 + 0x5Au, 0x004Bu);                              /* 0x017A68 move.w #$4b, $5a(a2) */
        break;
    }

    push_long(m, r, 0x00017A9Au);                                  /* 0x017A6E bra.b $17a96 ; 0x017A96 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, r->d[0]);                                      /* 0x017A9A movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x0063u);                          /* 0x017A9E move.w #$63, d0 */
    push_long(m, r, 0x00017AA8u);                                  /* 0x017AA2 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x017AA8 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    push_long(m, r, r->d[0]);                                      /* 0x017AAC movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x00A7u);                          /* 0x017AB0 move.w #$a7, d0 */
    push_long(m, r, 0x00017ABAu);                                  /* 0x017AB4 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x017ABA movem.l (a7)+, d0 */
    r->a[7] += 4u;

    wr32(m, a2 + 0x34u, 0u);                                       /* 0x017ABE clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x017AC2 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x017AC6 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x017ACA clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 1u);                                       /* 0x017ACE move.w #$1, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x017AD4 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                       /* 0x017AD8 clr.w $9a(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x017ADC move.w #$b, $10(a2) */

    push_long(m, r, 0x00017AE6u);                                  /* 0x017AE2 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    r->a[3] = 0x00017A58u;                                         /* 0x017AE6 lea.l $17a58(pc), a3 */

    for (;;) {
        uint32_t a0;
        uint16_t w;

        if (rd16(m, a2 + 0x5Eu) != 0u) {                           /* 0x017AEA..0x017AEE tst.w $5e(a2) ; bne.w $17bb6 */
            wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) & ~0x08u));  /* 0x017BB6 bclr.b #$3, $2(a2) */
            wr16(m, a2 + 0x5Cu, 0u);                               /* 0x017BBC clr.w $5c(a2) */
            wr16(m, a2 + 0x5Eu, 0u);                               /* 0x017BC0 clr.w $5e(a2) */
            r->pc = 0x016B3Eu;
            return 0;                                              /* 0x017BC4 bra.w $16b3e (tail jump, stack untouched) */
        }

        if ((rd8(m, a2 + 2u) & 0x08u) == 0u                        /* 0x017AF2..0x017AF8 btst.b #$3, $2(a2) ; bne.b $17b50 */
            && rd8(m, r->a[4] + 6u) == 0x01u) {                    /* 0x017AFA..0x017B00 cmpi.b #$1, $6(a4) ; bne.b $17b50 */
            a0 = rd32(m, a2 + 0x2Cu);                              /* 0x017B02 movea.l $2c(a2), a0 */
            r->a[0] = a0;
            wr32(m, a0 + 0x2Cu, a2);                               /* 0x017B06 move.l a2, $2c(a0) */
            wr8(m, a0 + 1u, 0x80u);                                /* 0x017B0A move.b #$80, $1(a0) */
            if (rd16(m, a2 + 0x14u) != 0x0006u) {                  /* 0x017B10..0x017B16 cmpi.w #$6, $14(a2) ; beq.b $17b1e */
                wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) | 0x40u)); /* 0x017B18 bset.b #$6, $1(a0) */
            }
            wr16(m, a0 + 4u, rd16(m, a2 + 4u));                    /* 0x017B1E move.w $4(a2), $4(a0) */
            wr16(m, a0 + 0x0Cu, rd16(m, a2 + 0x0Cu));              /* 0x017B24 move.w $c(a2), $c(a0) */
            wr16(m, a0 + 0x12u, rd16(m, a2 + 0x12u));              /* 0x017B2A move.w $12(a2), $12(a0) */
            wr16(m, a0 + 0x56u, (uint16_t)r->d[6]);                /* 0x017B30 move.w d6, $56(a0) */
            wr16(m, a0 + 0x14u, 0x0020u);                          /* 0x017B34 move.w #$20, $14(a0) */
            wr16(m, a0 + 0x1Au, 0u);                               /* 0x017B3A clr.w $1a(a0) */
            push_long(m, r, a0);                                   /* 0x017B3E move.l a0, -(a7) */
            push_word(m, r, 0x0020u);                              /* 0x017B40 move.w #$20, -(a7) */
            push_long(m, r, 0x00017B48u);                          /* 0x017B44 jsr $c3e.w */
            if (Kk_000C3E(m, r) < 0) {
                return -1;
            }
            r->a[7] += 6u;                                         /* 0x017B48 addq.l #$6, a7 */
            wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) | 0x08u));   /* 0x017B4A bset.b #$3, $2(a2) */
        }

        if (rd8(m, r->a[4] + 6u) == 0x02u) {                       /* 0x017B50..0x017B56 cmpi.b #$2, $6(a4) ; bne.w $17b6c */
            push_long(m, r, r->d[0]);                              /* 0x017B5A movem.l d0, -(a7) */
            r->d[0] = set_word(r->d[0], 0x00A7u);                  /* 0x017B5E move.w #$a7, d0 */
            push_long(m, r, 0x00017B68u);                          /* 0x017B62 jsr $7c16.l */
            if (Kk_007C16(m, r) < 0) {
                return -1;
            }
            r->d[0] = rd32(m, r->a[7]);                            /* 0x017B68 movem.l (a7)+, d0 */
            r->a[7] += 4u;
        }

        if ((int16_t)rd16(m, r->a[3]) >= 0) {                      /* 0x017B6C..0x017B6E tst.w (a3) ; bmi.b $17ba6 */
            w = rd16(m, r->a[4]);                                  /* 0x017B70 move.w $0(a4), d0 */
            r->d[0] = set_word(r->d[0], w);
            if (w == rd16(m, a2 + 0x62u)) {                        /* 0x017B74..0x017B78 cmp.w $62(a2), d0 ; bne.b $17b7c */
                r->a[3] += 2u;                                     /* 0x017B7A addq.w #$2, a3 */
            }
            a0 = rd32(m, a2 + 0xAAu) + 0x0Au;                      /* 0x017B7C movea.l $aa(a2), a0 ; 0x017B80 adda.w #$a, a0 */
            w = rd16(m, r->a[3]);                                  /* 0x017B84 move.w (a3), d0 */
            r->d[0] = set_word(r->d[0], w);
            if ((int16_t)w > 0) {                                  /* 0x017B86 ble.b $17ba6 */
                w = (uint16_t)(w + rd16(m, a2 + 0x16u));           /* 0x017B88 add.w $16(a2), d0 */
                wr16(m, a0, w);                                    /* 0x017B8C move.w d0, (a0)+ */
                wr16(m, a0 + 2u, 0u);                              /* 0x017B8E move.w #$0, (a0)+ */
                wr16(m, a0 + 4u, 0u);                              /* 0x017B92 move.w #$0, (a0)+ */
                wr16(m, a0 + 6u, 0x000Bu);                         /* 0x017B96 move.w #$b, (a0)+ */
                a0 += 8u;
                w = (uint16_t)(rd16(m, a2 + 0x12u) + 4u);          /* 0x017B9A move.w $12(a2), d0 ; 0x017B9E addq.w #$4, d0 */
                w |= rd16(m, a2 + 0x0Cu);                          /* 0x017BA0 or.w $c(a2), d0 */
                wr16(m, a0, w);                                    /* 0x017BA4 move.w d0, (a0) */
                r->d[0] = set_word(r->d[0], w);
            }
            r->a[0] = a0;
        }

        push_long(m, r, r->a[3]);                                  /* 0x017BA6 movem.l d6/a3, -(a7) */
        push_long(m, r, r->d[6]);
        push_long(m, r, 0x00017BAEu);                              /* 0x017BAA jsr $66de.w */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) {
            return 0;                                              /* yielded: the task resumes at the return address */
        }
L_017BAE:
        r->d[6] = rd32(m, r->a[7]);                                /* 0x017BAE movem.l (a7)+, d6/a3 */
        r->a[3] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        continue;                                                  /* 0x017BB2 bra.w $17aea */
    }
}
