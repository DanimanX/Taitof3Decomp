/* ROM 0x0109FE: airborne fighter command/throw check (bit 7 of A2+0): check AI via Kk_0074EE, cancel to 0x0103D4 if bit 5 of A2+1 is set, else check range/input (0x007722/0x0077E4/0x007B0C -> 0x0121A6) or play sound 0xB2 via Kk_007C16, pick animation 0x36 (A2+0x34 == 0) or 0x40 (!= 0), and tail-jump to 0x005CC0. */
#include "kk_auto.h"

/* ROM 0x005CD6: initialize airborne attack state A2 via Kk_0066D0 and wait in Kk_0066DE. */
static int sKk_005CD6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    push_long(m, r, 0x00005CDAu);                                  /* 0x005CD6 jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x04u));          /* 0x005CDA bclr.b #$2, $3(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x005CE0 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x005CE4 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x005CEA clr.w $54(a2) */
    push_long(m, r, 0x005D0Au);                                    /* 0x005CEE bra.b $5d06 ; 0x005D06 jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at 0x005D0A */
    return Kk_01558E(m, r);                                        /* the script is finished: the loop goes on at 0x005D0A, in 01558E */
}

int Kk_0109FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int8_t)rd8(m, a2) >= 0) {                                 /* 0x0109FE..0x010A00 tst.b (a2) ; bpl.w $106f2 */
        r->pc = 0x0106F2u;
        return 0;
    }

    push_long(m, r, 0x00010A08u);                                  /* 0x010A04 jsr $74ee.w */
    if (Kk_0074EE(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x010A08..0x010A0E btst.b #$5, $1(a2) ; beq.b $10a1a */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x010A10 bclr.b #$5, $1(a2) */
        r->pc = 0x0103D4u; return 0;                                                  /* 0x010A16 bra.w $103d4 (F3_EXIT=0103D4, stack untouched) */
    }

    push_long(m, r, 0x00010A1Eu);                                  /* 0x010A1A jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    if ((int16_t)(uint16_t)r->d[0] <= 0x48) {                      /* 0x010A1E..0x010A22 cmpi.w #$48, d0 ; bgt.b $10a5c */
        uint32_t opp = rd32(m, a2 + 0x6Cu);                            /* 0x010A24 move.w ([$6c, a2], $8), d0 */
        uint16_t dy = (uint16_t)(rd16(m, opp + 8u) - rd16(m, a2 + 8u)); /* 0x010A2C sub.w $8(a2), d0 */
        r->d[0] = set_word(r->d[0], dy);
        if ((int16_t)dy >= -0x10 && (int16_t)dy <= 0x30) {         /* 0x010A30..0x010A3A cmpi.w #$fff0,d0 ; blt ; cmpi.w #$30,d0 ; bgt */
            r->a[0] = 0x00010B1Cu;                                 /* 0x010A3C lea.l $10b1c(pc), a0 */
            r->a[1] = 0x00010B20u;                                 /* 0x010A40 lea.l $10b20(pc), a1 */
            /* DATA 0x010B1C-0x010B23: two command strings (joystick directions, 0xFF ends) read by 0x0077E4 */
            push_long(m, r, 0x00010A48u);                          /* 0x010A44 jsr $77e4.w */
            if (Kk_0077E4(m, r) < 0) {
                return -1;
            }
            if ((int16_t)(uint16_t)r->d[0] >= 0) {                 /* 0x010A48..0x010A4A tst.w d0 ; bmi.b $10a5c */
                r->d[0] = set_word(r->d[0], 0x001Du);              /* 0x010A4C move.w #$1d, d0 */
                r->d[1] = 2u;                                      /* 0x010A50 moveq #$2, d1 */
                push_long(m, r, 0x00010A56u);                      /* 0x010A52 jsr $7b0c.w */
                if (Kk_007B0C(m, r) < 0) {
                    return -1;
                }
                if ((int16_t)(uint16_t)r->d[0] >= 0) {             /* 0x010A56..0x010A58 tst.w d0 ; bpl.w $121a6 */
                    r->pc = 0x000121A6u;
                    return 0;
                }
            }
        }
    }

    push_long(m, r, r->d[0]);                                      /* 0x010A5C movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x00B2u);                          /* 0x010A60 move.w #$b2, d0 */
    push_long(m, r, 0x00010A6Au);                                  /* 0x010A64 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x010A6A movem.l (a7)+, d0 */
    r->a[7] += 4u;

    if (rd32(m, a2 + 0x34u) == 0u) {                               /* 0x010A6E..0x010A72 tst.l $34(a2) ; bne.b $10a7e */
        wr16(m, a2 + 0x5Au, 0x0036u);                                  /* 0x010A74..0x010A7A move.w #$36, $5a(a2) ; jmp $5cc0.w */
    } else {
        wr16(m, a2 + 0x5Au, 0x0040u);                                  /* 0x010A7E..0x010A84 move.w #$40, $5a(a2) ; jmp $5cc0.w */
    }

    if ((rd8(m, a2) & 0x80u) != 0u) {                              /* 0x005CC0..0x005CC6 btst.b #$7, $0(a2) ; beq.w $5b76 */
        return sKk_005CD6(m, r);                                   /* 0x005CCA bra.w $5cd6 */
    }
    /* 0x005B76 (not counted: impossible, bit 7 of (A2) was tested as set at the entry and nothing clears it) */
    return -1;
}
