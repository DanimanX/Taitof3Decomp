/* ROM 0x0159F2: check charge inputs via 0x007864 and Kk_00786A, else play sound 0xAB via Kk_007C16, pick animation 0x24 or 0x1A by range (Kk_007722), and tail-jump to 0x005BF0. */
#include "kk_auto.h"

/* ROM 0x007864: check down-up charge input in fighter A2 input history buffer (A2+0x70). */
static void sKk_007864(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a0;
    uint32_t d3 = r->d[3];
    uint32_t d4 = r->d[4];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d4w;

    r->d[1] = 1u;                                                  /* 0x007864 moveq #$1,d1 */
    r->d[2] = 0u;                                                  /* 0x007866 moveq #$0,d2 */

    if ((rd8(m, a2 + 2u) & 0x80u) != 0u) {                         /* 0x007882..0x007888 btst.b #$7,$2(a2) ; bne.b $78bc */
        /* 0x0078BC (no capture reaches it yet, not counted) */
        r->d[0] = 0xFFFFFFFFu;
        r->a[7] += 4u;
        return;
    }

    d4w = 7u;                                                      /* 0x00788A move.w #$7,d4 */
    a0 = rd32(m, a2 + 0x70u);                                      /* 0x00788E movea.l $70(a2),a0 */

    for (;;) {
        uint8_t inv = (uint8_t)~rd8(m, a0);                        /* 0x007892..0x007894 move.b (a0),d3 ; not.b d3 */
        d3 = (d3 & 0xFFFFFF00u) | inv;
        if ((d3 & 1u) != 0u) {                                     /* 0x007896..0x007898 btst.l d2,d3 ; bne.b $78a2 */
            break;
        }
        a0 += 1u;                                                  /* 0x00789A addq.w #$1,a0 */
        d4w = (uint16_t)(d4w - 1u);                                /* 0x00789C dbra d4,$7892 */
        if (d4w == 0xFFFFu) {
            r->d[0] = 0xFFFFFFFFu;                                 /* 0x0078BC moveq #$ff,d0 */
            r->d[3] = d3;
            r->d[4] = set_word(d4, d4w);
            r->a[0] = a0;
            r->a[7] += 4u;                                         /* 0x0078BE rts */
            return;
        }
    }

    /* 0x0078A2 (no capture reaches it yet, not counted) */
    a0 += 0x0Au;
    d0w = (uint16_t)(d0w - 0x0Au);
    for (;;) {
        uint8_t inv = (uint8_t)~rd8(m, a0);
        d3 = (d3 & 0xFFFFFF00u) | inv;
        if ((d3 & 2u) == 0u) {
            r->d[0] = 0xFFFFFFFFu;
            r->d[3] = d3;
            r->d[4] = set_word(d4, d4w);
            r->a[0] = a0;
            r->a[7] += 4u;
            return;
        }
        a0 += 1u;
        d0w = (uint16_t)(d0w - 1u);
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = 1u;
    r->d[3] = d3;
    r->d[4] = set_word(d4, d4w);
    r->a[0] = a0;
    r->a[7] += 4u;
}

/* ROM 0x005BF0: initialize fighter special/hold state A2 and loop until cancelled/released, exiting via jmp ($78(A2)). */
static int sKk_005BF0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x00005BF4u);                                  /* 0x005BF0 jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x00005BF8u);                                  /* 0x005BF4 jsr $76f0(pc) */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    wr32(m, a2 + 0x34u, 0u);                                       /* 0x005BF8 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x005BFC clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x005C00 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x005C04 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x005C08 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x005C0C move.w #$b,$10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x005C12 clr.w $54(a2) */
    r->d[7] = rd32(m, a2 + 0x66u) & 0x70700707u;                   /* 0x005C16..0x005C1A move.l $66(a2),d7 ; andi.l #$70700707,d7 */

    for (;;) {
        if (rd16(m, a2 + 0x5Eu) != 0u) {                           /* 0x005C20..0x005C24 tst.w $5e(a2) ; bne.b $5c4c */
            break;
        }
        if ((uint16_t)r->d[6] == 0u &&                             /* 0x005C26..0x005C36 */
            rd32(m, r->a[4] + 0x0Cu) == 0u &&
            (int16_t)rd16(m, a2 + 0x62u) < 2) {
            push_long(m, r, r->d[7]);                              /* 0x005C38 movem.l d7,-(a7) */
            push_long(m, r, 0x00005C40u);                          /* 0x005C3C jsr $6a32(pc) */
            if (Kk_006A32(m, r) < 0) {
                return -1;
            }
            r->d[7] = rd32(m, r->a[7]);                            /* 0x005C40 movem.l (a7)+,d7 */
            r->a[7] += 4u;
            if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                 /* 0x005C44..0x005C4A */
                break;
            }
        }
        push_long(m, r, 0x00005C72u);                              /* 0x005C6E jsr $66de(pc) */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x005C72 */
        if (rd8(m, a5 + 0x139Au) == 0u && rd8(m, r->a[4] + 6u) != 0u) { /* 0x005C72..0x005C7C */
            if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                 /* 0x005C7E..0x005C84 */
                break;
            }
            r->d[0] = rd32(m, a2 + 0x66u) & 0x70700707u;           /* 0x005C86..0x005C92 */
            if (r->d[0] == r->d[7]) {
                r->a[0] = rd32(m, a2 + 0x78u);                     /* 0x005C94 movea.l $78(a2),a0 */
                { r->pc = r->a[0]; return 0; }                                          /* 0x005C98 jmp (a0) (stack untouched) */
            }
        }
    }

    wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));          /* 0x005C4C bclr.b #$5,$1(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                       /* 0x005C52 clr.w $9a(a2) */
    if ((rd8(m, a2) & 0x40u) != 0u) {                              /* 0x005C56..0x005C5C btst.b #$6,$0(a2) ; beq.b $5c64 */
        wr16(m, a2 + 0x9Au, 0x0032u);                              /* 0x005C5E move.w #$32,$9a(a2) */
    }
    wr16(m, a2 + 0x5Eu, 0u);                                       /* 0x005C64 clr.w $5e(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                 /* 0x005C68 movea.l $78(a2),a0 */
    { r->pc = r->a[0]; return 0; }                                                      /* 0x005C6C jmp (a0) (stack untouched) */
}

int Kk_0159F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    r->d[0] = set_word(r->d[0], 0x003Cu);                          /* 0x0159F2 move.w #$3c,d0 */
    push_long(m, r, 0x000159FAu);                                  /* 0x0159F6 jsr $7864.w */
    sKk_007864(m, r);
    if ((int16_t)(uint16_t)r->d[0] >= 0) {                         /* 0x0159FA..0x0159FC tst.w d0 ; bpl.w $16956 */
        r->pc = 0x016956u;                                     /* goes on in its own file (stack untouched) */
        return 0;
    }

    r->d[0] = set_word(r->d[0], 0x0050u);                          /* 0x015A00 move.w #$50,d0 */
    push_long(m, r, 0x00015A08u);                                  /* 0x015A04 jsr $786a.w */
    if (Kk_00786A(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] >= 0) {                         /* 0x015A08..0x015A0A tst.w d0 ; bpl.w $167b2 */
        r->pc = 0x0167B2u;                                     /* goes on in its own file (stack untouched) */
        return 0;
    }

    push_long(m, r, r->d[0]);                                      /* 0x015A0E movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00ABu);                          /* 0x015A12 move.w #$ab,d0 */
    push_long(m, r, 0x00015A1Cu);                                  /* 0x015A16 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x015A1C movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x00015A24u);                                  /* 0x015A20 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x00015A28u);                                  /* 0x015A24 jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    if ((int16_t)(uint16_t)r->d[0] > 0x0043) {                     /* 0x015A28..0x015A2C cmpi.w #$43,d0 ; ble.b $15a38 */
        wr16(m, a2 + 0x5Au, 0x0024u);                              /* 0x015A2E move.w #$24,$5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x001Au);                              /* 0x015A38 move.w #$1a,$5a(a2) */
    }
    return sKk_005BF0(m, r);                                       /* 0x015A34 / 0x015A3E jmp $5bf0.w */
}
