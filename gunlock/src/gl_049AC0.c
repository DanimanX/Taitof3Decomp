/* ROM 0x049AC0: spawn a type-3 object from the free-object lists (0x3A51A),
 * set its script pointer from A0, aim it at the point A0 points to (relative
 * position into A1+$70), derive its facing/size from D5, scale the frame
 * vector with 0x4B638 using the frame-dependent speed word at 0x49AA0 and play
 * sound 0x1F.  Returns 0xFF when spawned, 0 when the spawn was not allowed. */
#include "gl_auto.h"

/* ROM 0x009E4E / 0x009E5E: D0 = sign-extended word of the table TBL via D0.b */
static void tbl_9e4e(const f3mem_t *m, f3regs_t *r, uint32_t tbl, uint32_t rts_addr)
{
    push_long(m, r, rts_addr);
    r->a[0] = tbl;                                  /* lea.l $9ef6(pc), a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, tbl + (r->d[0] & 0xFFu) * 2u);
    r->a[7] += 4u;
}

/* ROM 0x04B638: D1 = sin[D0.b]*D1.w, D0 = sin[D0.b+0x40]*D3.w (fixed point) */
static void rom_4b638(const f3mem_t *m, f3regs_t *r, uint32_t rts_addr)
{
    push_long(m, r, rts_addr);                      /* jsr $4b638 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (r->d[0] & 0xFFu); /* 0x04B638 move.b d0, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[1]);        /* 0x04B63A move.w d1, d3 */
    tbl_9e4e(m, r, 0x00009EF6u, 0x0004B642u);              /* 0x04B63C jsr $9e4e.l */
    r->d[1] = (uint32_t)((int32_t)(int16_t)(r->d[1] & 0xFFFFu)
                         * (int32_t)(int16_t)(r->d[0] & 0xFFFFu)); /* 0x04B642 muls.w d0,d1 */
    r->d[1] = r->d[1] << 2;                                /* 0x04B644 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);           /* 0x04B646 swap */
    r->d[1] = (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu); /* 0x04B648 ext.l */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[2] & 0xFFu); /* 0x04B64A move.b d2, d0 */
    tbl_9e4e(m, r, 0x00009F76u, 0x0004B652u);              /* 0x04B64C jsr $9e5e.l */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu)
                         * (int32_t)(int16_t)(r->d[3] & 0xFFFFu)); /* 0x04B652 muls.w d3,d0 */
    r->d[0] = r->d[0] << 2;                                /* 0x04B654 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);           /* 0x04B656 swap */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu); /* 0x04B658 ext.l */
    r->a[7] += 4u;                                         /* 0x04B65A rts */
}

/* ROM 0x03A51A: take the next free object slot of type D3, alternating the
 * scan direction on the flip byte A5+0x620A; returns the slot in A1 (0 = full). */
static void rom_3a51a(const f3mem_t *m, f3regs_t *r, uint32_t rts_addr)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d7;
    uint8_t b;
    int found = 0;

    push_long(m, r, rts_addr);                      /* jsr $3a51a */
    push_long(m, r, r->d[7]);                       /* 0x03A51A move.l d7, -(a7) */
    b = (uint8_t)(~rd8(m, a5 + 0x620Au));           /* 0x03A51C not.b $620a(a5) */
    wr8(m, a5 + 0x620Au, b);
    if ((int8_t)b >= 0) {
        /* 0x03A522 lea.l $418a08.l, a1 ; 0x03A528 move.w #$1f, d7 */
        a1 = 0x00418A08u;
        d7 = 0x001Fu;
        for (;;) {
            /* 0x03A52C tst.w (a1) ; 0x03A52E beq.b $3a55e */
            if (rd16(m, a1) == 0u) {
                found = 1;
                break;
            }
            a1 += 0x80u;                            /* 0x03A530 lea.l $80(a1), a1 */
            d7--;                                   /* 0x03A534 dbra d7, $3a52c */
            if ((int16_t)d7 < 0) {
                break;
            }
        }
    } else {
        /* 0x03A540 lea.l $419a08.l, a1 ; 0x03A546 move.w #$1f, d7 */
        a1 = 0x00419A08u;
        d7 = 0x001Fu;
        for (;;) {
            a1 -= 0x80u;                            /* 0x03A54A lea.l -$80(a1), a1 */
            /* 0x03A54E tst.w (a1) ; 0x03A550 beq.b $3a55e */
            if (rd16(m, a1) == 0u) {
                found = 1;
                break;
            }
            d7--;                                   /* 0x03A552 dbra d7, $3a54a */
            if ((int16_t)d7 < 0) {
                break;
            }
        }
    }

    r->d[7] = set_word(r->d[7], d7);

    if (!found) {
        /* 0x03A538 / 0x03A556 move.l (a7)+, d7 ; 0x03A53A suba.l a1, a1 */
        r->d[7] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->a[1] = 0u;                               /* suba.l a1, a1 */
        r->a[7] += 4u;                              /* 0x03A53E rts */
        return;
    }

    /* 0x03A55E move.w d3, (a1) */
    wr16(m, a1, (uint16_t)r->d[3]);
    /* 0x03A560 move.l $eed2(a16,d3.w*4), $4(a1) (long table at 0x39434) */
    wr32(m, a1 + 4u, rd32(m, 0x00039434u
                             + (uint32_t)(int32_t)(int16_t)(r->d[3] & 0xFFFFu) * 4u));
    /* 0x03A568 movem.l d0-d2, $8(a1) */
    wr32(m, a1 + 8u, r->d[0]);
    wr32(m, a1 + 0xCu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    /* 0x03A56E move.l d4, $40(a1) ; 0x03A572 clr.l $3c(a1) */
    wr32(m, a1 + 0x40u, r->d[4]);
    wr32(m, a1 + 0x3Cu, 0u);
    /* 0x03A576 clr.w $34(a1) ; 0x03A57A clr.w $3a(a1) */
    wr16(m, a1 + 0x34u, 0u);
    wr16(m, a1 + 0x3Au, 0u);
    /* 0x03A57E move.w #$7ff, $24(a1) ; 0x03A584 move.w #$7ff, $26(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);
    wr16(m, a1 + 0x26u, 0x07FFu);
    /* 0x03A58A move.l (a7)+, d7 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x03A58E rts */
}

/* ROM 0x0B562A: sound-command guard; when it falls through to 0x0B563E the
 * YM2612 driver body runs, which is not translated (the harness has no sound
 * hardware), so that path returns -1. */
static int rom_b562a(const f3mem_t *m, f3regs_t *r, uint32_t rts_addr)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, rts_addr);                      /* jsr $0b562a */
    /* 0x0B562A tst.b -$5d1c(a5) ; bmi.b $b563e */
    if ((int8_t)rd8(m, a5 - 0x5D1Cu) >= 0) {
        /* 0x0B562E tst.b -$5d50(a5) ; beq.b $b563c */
        if (rd8(m, a5 - 0x5D50u) == 0u) {
            r->a[7] += 4u;                          /* 0x0B563C rts */
            return 0;
        }
        /* 0x0B5636 tst.b -$5cf7(a5) ; bne.b $b563e */
        if (rd8(m, a5 - 0x5CF7u) == 0u) {
            r->a[7] += 4u;                          /* 0x0B563C rts */
            return 0;
        }
    }
    /* 0x0B563E tst.b -$7f5c(a5) ; bmi.b $b563c */
    if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {
        r->a[7] += 4u;                              /* 0x0B563C rts */
        return 0;
    }
    /* 0x0B5644..0x0B568C YM2612 command driver (not translated) */
    return -1;
}

int Gl_049AC0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t w;
    uint8_t b;

    /* 0x049AC0 tst.b -$34ef(a5) ; beq.b $49b1a */
    if (rd8(m, a5 - 0x34EFu) == 0u) {
        goto l_49b1a;
    }
    /* 0x049AC6 tst.b -$5ce4(a5) ; bne.b $49b1a */
    if (rd8(m, a5 - 0x5CE4u) != 0u) {
        goto l_49b1a;
    }
    /* 0x049ACC moveq #$3, d3 ; 0x049ACE jsr $3a51a.l */
    r->d[3] = 0x00000003u;
    rom_3a51a(m, r, 0x00049AD4u);
    /* 0x049AD4 beq.b $49b1a */
    if (r->a[1] == 0u) {
        goto l_49b1a;
    }

    /* 0x049AD6 move.l a0, $68(a1) */
    wr32(m, r->a[1] + 0x68u, r->a[0]);
    /* 0x049ADA sub.l (a0)+, d0 ; 0x049ADC sub.l (a0), d1 */
    r->d[0] -= rd32(m, r->a[0]);
    a0 = r->a[0] + 4u;
    r->a[0] = a0;
    r->d[1] -= rd32(m, a0);
    /* 0x049ADE movem.l d0-d1, $70(a1) */
    wr32(m, r->a[1] + 0x70u, r->d[0]);
    wr32(m, r->a[1] + 0x74u, r->d[1]);
    /* 0x049AE4 addi.b #$8, d5 ; 0x049AE8 andi.w #$f0, d5 */
    b = (uint8_t)((uint8_t)((uint8_t)r->d[5] + 8u) & 0xF0u);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | b;
    /* 0x049AEC move.b d5, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    /* 0x049AEE lsr.w #$4, d5 ; 0x049AF0 move.w d5, $38(a1) */
    r->d[5] = set_word(r->d[5], (uint16_t)(b >> 4));
    wr16(m, r->a[1] + 0x38u, (uint16_t)r->d[5]);
    /* 0x049AF4 move.w -$5cf0(a5), d1 ; 0x049AF8 move.w $ffa6(a16,d1.w*2), d1
     * (word table at 0x49AA0, negative displacement) */
    r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x5CF0u));
    w = rd16(m, 0x0049AA0u + (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu) * 2u);
    r->d[1] = set_word(r->d[1], w);
    /* 0x049AFE jsr $4b638.l */
    rom_4b638(m, r, 0x00049B04u);
    /* 0x049B04 movem.l d0-d1, $18(a1) */
    wr32(m, r->a[1] + 0x18u, r->d[0]);
    wr32(m, r->a[1] + 0x1Cu, r->d[1]);
    /* 0x049B0A move.w #$1f, -(a7) ; 0x049B0E jsr $b562a.l ; 0x049B14 addq.l #$2, a7 */
    push_word(m, r, 0x001Fu);
    if (rom_b562a(m, r, 0x00049B14u) < 0) {
        return -1;                                  /* 0x0B563E sound driver */
    }
    r->a[7] += 2u;
    /* 0x049B16 moveq #$ff, d0 */
    r->d[0] = 0x000000FFu;
    /* 0x049B18 rts */
    r->a[7] += 4u;
    return 0;

l_49b1a:
    /* 0x049B1A moveq #$0, d0 ; 0x049B1C rts */
    r->d[0] = 0x00000000u;
    r->a[7] += 4u;
    return 0;
}
