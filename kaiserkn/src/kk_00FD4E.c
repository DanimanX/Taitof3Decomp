/* ROM 0x00FD4E: throw/grab move loop body; exits to 0x005D4A when A2+0x5E is non-zero, otherwise updates grabbed opponent/effects/position and yields into 0x0066DE.
 * ROM 0x00FD5C: Ghidra's separate entry for the displacement word of clr.w $5e(a2) at 0x00FD5A (mid-instruction, covered by this translation). */
#include "kk_auto.h"

/* ROM 0x007C68: add D0.w to A3+0xEA. */
static void sKk_007C68(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[3] + 0xEAu;
    wr16(m, addr, (uint16_t)(rd16(m, addr) + (uint16_t)r->d[0])); /* 0x007C68 add.w d0, $ea(a3) */
    r->a[7] += 4u;                                                 /* 0x007C6C rts */
}

/* ROM 0x000C34: deactivate matching task slots via 0x000B56, then allocate a task slot via 0x000C3E. */
static int sKk_000C34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_word(m, r, rd16(m, sp + 4u));                             /* 0x000C34 move.w $4(a7), -(a7) */
    push_long(m, r, 0x00000C3Cu);                                  /* 0x000C38 jsr $b56(pc) */
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x000C3C addq.l #$2, a7 */
    return Kk_000C3E(m, r);                                        /* 0x000C3E fall into 0x000C3E */
}

int Kk_00FD4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    switch (r->pc) {
    case 0x0000FD4Eu:
        goto L_00FD4E;
    default:
        return -1;
    }

L_00FD4E:
    if (rd16(m, a2 + 0x5Eu) != 0u) {                               /* 0x00FD4E..0x00FD52 tst.w $5e(a2) ; beq.b $fd68 */
        wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & ~0x01u));/* 0x00FD54 bclr.b #$0, $3(a2) */
        wr16(m, a2 + 0x5Eu, 0u);                                   /* 0x00FD5A clr.w $5e(a2) */
        r->a[0] = rd32(m, a2 + 0xAAu);                             /* 0x00FD5E movea.l $aa(a2), a0 */
        wr16(m, r->a[0], 0u);                                      /* 0x00FD62 clr.w (a0) */
        r->pc = 0x00005D4Au;                                       /* 0x00FD64 jmp $5d4a.w */
        return 0;
    }

    if ((uint16_t)r->d[7] == 0u) {                                 /* 0x00FD68..0x00FD6A tst.w d7 ; bne.w $fe4a */
        if (rd8(m, a4 + 0x06u) == 0x01u) {                         /* 0x00FD6E..0x00FD74 cmpi.b #$1, $6(a4) ; bne.b $fdaa */
            wr32(m, a3 + 0x08u, rd32(m, a2 + 0x08u));              /* 0x00FD76 move.l $8(a2), $8(a3) */
            wr16(m, a3 + 0x1Au, 0x0010u);                          /* 0x00FD7C move.w #$10, $1a(a3) */
            r->d[0] = set_word(r->d[0], 0x0028u);                  /* 0x00FD82 move.w #$28, d0 */
            push_long(m, r, 0x0000FD8Au);                          /* 0x00FD86 jsr $7c68.w */
            sKk_007C68(m, r);
            r->d[0] = set_word(r->d[0], 0x003Cu);                  /* 0x00FD8A move.w #$3c, d0 */
            push_long(m, r, 0x0000FD92u);                          /* 0x00FD8E jsr $7c6e.w */
            if (Kk_007C6E(m, r) < 0) {
                return -1;
            }
            push_long(m, r, a3);                                   /* 0x00FD92 move.l a3, -(a7) */
            push_word(m, r, rd16(m, a3 + 0x14u));                  /* 0x00FD94 move.w $14(a3), -(a7) */
            push_long(m, r, 0x0000FD9Cu);                          /* 0x00FD98 jsr $c34.w */
            if (sKk_000C34(m, r) < 0) {
                return -1;
            }
            r->a[7] += 6u;                                         /* 0x00FD9C addq.l #$6, a7 */
            wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));              /* 0x00FD9E move.w $20(a2), $1e(a2) */
            r->d[7] = 0xFFFFFFFFu;                                 /* 0x00FDA4 moveq #$ff, d7 */
            wr8(m, a5 + 0x3C25u, 0xFFu);                           /* 0x00FDA6 st.b $3c25(a5) */
        }

        d0w = rd16(m, a4);                                         /* 0x00FDAA move.w $0(a4), d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == rd16(m, a2 + 0x62u)) {                          /* 0x00FDAE..0x00FDB2 cmp.w $62(a2), d0 ; bne.b $fdca */
            r->a[1] += 0x0Cu;                                      /* 0x00FDB4 lea.l $c(a1), a1 */
            d0w = rd16(m, r->a[1] + 0x0Au);                        /* 0x00FDB8 move.w $a(a1), d0 */
            if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) {              /* 0x00FDBC..0x00FDC2 btst.b #$0, $c(a2) ; beq.b $fdc6 */
                d0w = (uint16_t)(0u - d0w);                        /* 0x00FDC4 neg.w d0 */
            }
            r->d[0] = set_word(r->d[0], d0w);
            wr16(m, a2 + 0x04u, (uint16_t)(rd16(m, a2 + 0x04u) + d0w)); /* 0x00FDC6 add.w d0, $4(a2) */
        }

        r->a[0] = rd32(m, a2 + 0xAAu);                             /* 0x00FDCA movea.l $aa(a2), a0 */
        push_long(m, r, 0x0000FDD2u);                              /* 0x00FDCE jsr $75f8.w */
        if (Kk_0075F8(m, r) < 0) {
            return -1;
        }

        if ((rd8(m, a2 + 0x03u) & 0x01u) == 0u &&                  /* 0x00FDD2..0x00FDD8 btst.b #$0, $3(a2) ; bne.b $fe4a */
            rd8(m, a4 + 0x06u) == 0x02u) {                         /* 0x00FDDA..0x00FDE0 cmpi.b #$2, $6(a4) ; bne.b $fe4a */
            uint32_t d0;
            d0 = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x0Cu);     /* 0x00FDE2 move.b $c(a2), d0 */
            d0 = set_word(d0, (uint16_t)(d0 & 0x0001u));           /* 0x00FDE6 andi.w #$1, d0 */
            d0 = (d0 << 16) | (d0 >> 16);                          /* 0x00FDEA swap d0 */
            d0w = rd16(m, a3 + 0x14u);                             /* 0x00FDEC move.w $14(a3), d0 */
            d0w = (uint16_t)(d0w - 6u);                            /* 0x00FDF0 subq.w #$6, d0 */
            d0w = (uint16_t)(d0w + 0x000Eu);                       /* 0x00FDF2 addi.w #$e, d0 */
            d0 = set_word(d0, d0w);
            r->d[0] = d0;
            r->d[2] = set_word(r->d[2], rd16(m, a2 + 0xAEu));      /* 0x00FDF6 move.w $ae(a2), d2 */
            r->d[3] = 0x00000048u;                                 /* 0x00FDFA moveq #$48, d3 */
            push_long(m, r, r->a[1]);                              /* 0x00FDFC movem.l a1, -(a7) */
            push_long(m, r, 0x0000FE06u);                          /* 0x00FE00 jsr $3d3ee.l */
            if (Kk_03D3EE(m, r) < 0) {
                return -1;
            }
            /* Kk_03D3EE in kaiserkn/src keeps upper word of d1 via set_word instead of 0x03D414 moveq #$7, d1 */
            r->d[1] &= 0x0000FFFFu;
            r->a[1] = rd32(m, r->a[7]);                            /* 0x00FE06 movem.l (a7)+, a1 */
            r->a[7] += 4u;
            wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x01u)); /* 0x00FE0A bset.b #$0, $3(a2) */
            push_long(m, r, r->d[0]);                              /* 0x00FE10 movem.l d0, -(a7) */
            r->d[0] = set_word(r->d[0], 0x00D6u);                  /* 0x00FE14 move.w #$d6, d0 */
            push_long(m, r, 0x0000FE1Eu);                          /* 0x00FE18 jsr $7c16.l */
            if (Kk_007C16(m, r) < 0) {
                return -1;
            }
            r->d[0] = rd32(m, r->a[7]);                            /* 0x00FE1E movem.l (a7)+, d0 */
            r->a[7] += 4u;
            push_long(m, r, 0x0000FE26u);                          /* 0x00FE22 jsr $7bc2.w */
            if (Kk_007BC2(m, r) < 0) {
                return -1;
            }
            r->a[0] = a4;                                          /* 0x00FE26 movea.l a4, a0 */
            push_long(m, r, r->a[1]);                              /* 0x00FE28 movem.l a1, -(a7) */
            r->a[1] = rd32(m, a2 + 0x6Cu);                         /* 0x00FE2C movea.l $6c(a2), a1 */
            push_long(m, r, 0x0000FE36u);                          /* 0x00FE30 jsr $3cf3e.l */
            if (Kk_03CF3E(m, r) < 0) {
                return -1;
            }
            r->a[1] = rd32(m, r->a[7]);                            /* 0x00FE36 movem.l (a7)+, a1 */
            r->a[7] += 4u;
            if ((int16_t)rd16(m, a3 + 0x60u) < 0) {                /* 0x00FE3A..0x00FE3E tst.w $60(a3) ; bpl.b $fe4a */
                wr16(m, a2 + 0x64u, 0x001Eu);                      /* 0x00FE40 move.w #$1e, $64(a2) */
                wr8(m, a5 + 0x139Au, 0xFFu);                       /* 0x00FE46 st.b $139a(a5) */
            }
        }
    }

    if (rd16(m, a2 + 0x62u) == 0x0011u) {                          /* 0x00FE4A..0x00FE50 cmpi.w #$11, $62(a2) ; bne.b $fe64 */
        push_long(m, r, r->d[0]);                                  /* 0x00FE52 movem.l d0, -(a7) */
        r->d[0] = set_word(r->d[0], 0x0080u);                      /* 0x00FE56 move.w #$80, d0 */
        push_long(m, r, 0x0000FE60u);                              /* 0x00FE5A jsr $7c16.l */
        if (Kk_007C16(m, r) < 0) {
            return -1;
        }
        r->d[0] = rd32(m, r->a[7]);                                /* 0x00FE60 movem.l (a7)+, d0 */
        r->a[7] += 4u;
    }

    push_long(m, r, r->a[3]);                                      /* 0x00FE64 movem.l d6/a1/a3, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x0000FE6Cu);                                  /* 0x00FE68 jsr $66de.w */
    r->pc = 0x000066DEu;
    return 0;
}
