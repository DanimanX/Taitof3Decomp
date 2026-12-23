/* ROM 0x010B24: check AI via Kk_006A32, branch to 0x0103D4 if bit 5 of A2+1 is set, else play sound 0xAF via Kk_007C16, pick animation 0x24 (> 0x36) or 0x1A (<= 0x36) from X-distance via Kk_0076F0/Kk_007722, and tail-jump to 0x005BF0. */
#include "kk_auto.h"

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
            if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                 /* 0x005C44..0x005C4A btst.b #$5,$1(a2) ; beq.b $5c6e */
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
            r->d[0] = rd32(m, a2 + 0x66u) & 0x70700707u;           /* 0x005C86..0x005C8A */
            if (r->d[0] == r->d[7]) {                              /* 0x005C90..0x005C92 cmp.l d0,d7 ; bne.b $5c20 */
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

int Kk_010B24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    push_long(m, r, 0x00010B28u);                                  /* 0x010B24 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x010B28..0x010B2E btst.b #$5,$1(a2) ; beq.b $10b3a */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x010B30 bclr.b #$5,$1(a2) */
        { r->pc = 0x0103D4u; return 0; }                                                  /* 0x010B36 bra.w $103d4 (dispatcher, stack untouched) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x010B3A movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00AFu);                          /* 0x010B3E move.w #$af,d0 */
    push_long(m, r, 0x00010B48u);                                  /* 0x010B42 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x010B48 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x00010B50u);                                  /* 0x010B4C jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00010B54u);                                  /* 0x010B50 jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    if ((int16_t)(uint16_t)r->d[0] > 0x36) {                       /* 0x010B54..0x010B58 cmpi.w #$36,d0 ; ble.b $10b64 */
        wr16(m, a2 + 0x5Au, 0x0024u);                              /* 0x010B5A move.w #$24,$5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x001Au);                              /* 0x010B64 move.w #$1a,$5a(a2) */
    }
    return sKk_005BF0(m, r);                                       /* 0x010B60/0x010B6A jmp $5bf0.w */
}
