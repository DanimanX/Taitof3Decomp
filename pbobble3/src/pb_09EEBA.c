/* ROM 0x09EEBA: queue two players' selected character preview sprites via Pb_08A5E2 unless suppressed by A5+0x310E. */
#include "pb_auto.h"

static inline void set_w(uint32_t *reg, uint16_t v)
{
    *reg = (*reg & 0xFFFF0000u) | v;
}

int Pb_09EEBA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 + 0x310Eu) != 0u)                 /* 0x09EEBA..0x09EEBE tst.b $310e(a5) ; bne.w $9ef92 */
        goto L_09EF92;

    r->a[0] = 0x0009F27Eu;                          /* 0x09EEC2 lea.l $9f27e.l, a0 */
    r->a[1] = 0x0009F276u;                          /* 0x09EEC8 lea.l $9f276.l, a1 */
    r->a[2] = a5 + 0x310Au;                         /* 0x09EECE lea.l $310a(a5), a2 */
    r->d[7] = 0u;                                   /* 0x09EED2 moveq #$0, d7 */

    do {
        int rc;
        uint16_t idx;

        push_long(m, r, r->d[7]);                   /* 0x09EED4 movem.l d7, -(a7) */
        idx = rd16(m, r->a[2]);                     /* 0x09EED8 move.w (a2)+, d0 */
        set_w(&r->d[0], idx);
        r->a[2] += 2u;
        r->a[3] = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)idx * 4)); /* 0x09EEDA movea.l (a0, d0.w * 4), a3 */

        set_w(&r->d[0], rd16(m, r->a[1]));          /* 0x09EEDE move.w (a1)+, d0 */
        r->a[1] += 2u;
        set_w(&r->d[1], rd16(m, r->a[1]));          /* 0x09EEE0 move.w (a1)+, d1 */
        r->a[1] += 2u;

        r->d[4] = rd32(m, r->a[3]);                 /* 0x09EEE2 move.l (a3)+, d4 */
        r->a[3] += 4u;
        set_w(&r->d[5], rd16(m, r->a[3]));          /* 0x09EEE4 move.w (a3)+, d5 */
        r->a[3] += 2u;
        set_w(&r->d[6], rd16(m, r->a[3]));          /* 0x09EEE6 move.w (a3)+, d6 */
        r->a[3] += 2u;
        set_w(&r->d[2], rd16(m, r->a[3]));          /* 0x09EEE8 move.w (a3)+, d2 */
        r->a[3] += 2u;
        set_w(&r->d[3], rd16(m, r->a[3]));          /* 0x09EEEA move.w (a3)+, d3 */
        r->a[3] += 2u;

        if ((rd8(m, 0x0041F85Eu) & (1u << (r->d[7] & 7u))) != 0u) { /* 0x09EEEC..0x09EEF2 btst d7, $41f85e.l ; beq.b $9eef6 */
            set_w(&r->d[3], (uint16_t)(r->d[3] + r->d[7])); /* 0x09EEF4 add.w d7, d3 */
        }
        set_w(&r->d[2], (uint16_t)(r->d[2] ^ r->d[7])); /* 0x09EEF6 eor.w d7, d2 */
        if ((uint16_t)r->d[2] != 0u) {              /* 0x09EEF8..0x09EEFA tst.w d2 ; beq.w $9ef00 */
            set_w(&r->d[5], (uint16_t)(-(int16_t)(uint16_t)r->d[5])); /* 0x09EEFE neg.w d5 */
        }
        set_w(&r->d[0], (uint16_t)(r->d[0] + r->d[5])); /* 0x09EF00 add.w d5, d0 */
        set_w(&r->d[1], (uint16_t)(r->d[1] + r->d[6])); /* 0x09EF02 add.w d6, d1 */

        push_word(m, r, 0x000Bu);                   /* 0x09EF04 move.w #$b, -(a7) */
        push_word(m, r, (uint16_t)r->d[3]);         /* 0x09EF08 move.w d3, -(a7) */
        push_word(m, r, (uint16_t)r->d[2]);         /* 0x09EF0A move.w d2, -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x09EF0C move.w #$0, -(a7) */
        push_word(m, r, (uint16_t)r->d[1]);         /* 0x09EF10 move.w d1, -(a7) */
        push_word(m, r, (uint16_t)r->d[0]);         /* 0x09EF12 move.w d0, -(a7) */
        push_long(m, r, r->d[4]);                   /* 0x09EF14 move.l d4, -(a7) */
        push_long(m, r, 0x0009EF1Cu);               /* 0x09EF16 jsr $8a5e2.l */
        rc = Pb_08A5E2(m, r);
        r->a[7] += 16u;                             /* 0x09EF1C lea.l $10(a7), a7 */
        if (rc < 0)
            return rc;

        push_long(m, r, r->a[0]);                   /* 0x09EF20 movem.l a0, -(a7) */
        r->a[0] = r->d[4];                          /* 0x09EF24 movea.l d4, a0 */
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | rd8(m, r->a[0] + 1u); /* 0x09EF26 move.b $1(a0), d7 */
        set_w(&r->d[7], (uint16_t)(r->d[7] & 0x00FFu)); /* 0x09EF2A andi.w #$ff, d7 */
        set_w(&r->d[7], (uint16_t)(r->d[7] + 1u));  /* 0x09EF2E addq.w #$1, d7 */
        set_w(&r->d[7], (uint16_t)((uint16_t)r->d[7] << 4)); /* 0x09EF30 lsl.w #$4, d7 */
        r->a[0] = rd32(m, r->a[7]);                 /* 0x09EF32 movem.l (a7)+, a0 */
        r->a[7] += 4u;

        for (;;) {
            r->d[4] = rd32(m, r->a[3]);             /* 0x09EF36 move.l (a3)+, d4 */
            r->a[3] += 4u;
            if (r->d[4] == 0u)                      /* 0x09EF38 beq.w $9ef84 */
                break;

            set_w(&r->d[5], rd16(m, r->a[3]));      /* 0x09EF3C move.w (a3)+, d5 */
            r->a[3] += 2u;
            set_w(&r->d[6], rd16(m, r->a[3]));      /* 0x09EF3E move.w (a3)+, d6 */
            r->a[3] += 2u;

            if ((uint16_t)r->d[2] != 0u) {          /* 0x09EF40..0x09EF42 tst.w d2 ; beq.w $9ef62 */
                set_w(&r->d[5], (uint16_t)(-(int16_t)(uint16_t)r->d[5])); /* 0x09EF46 neg.w d5 */
                set_w(&r->d[5], (uint16_t)(r->d[5] + r->d[7])); /* 0x09EF48 add.w d7, d5 */
                push_long(m, r, r->a[0]);           /* 0x09EF4A movem.l d0/a0, -(a7) */
                push_long(m, r, r->d[0]);
                r->a[0] = r->d[4];                  /* 0x09EF4E movea.l d4, a0 */
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[0] + 1u); /* 0x09EF50 move.b $1(a0), d0 */
                set_w(&r->d[0], (uint16_t)(r->d[0] & 0x00FFu)); /* 0x09EF54 andi.w #$ff, d0 */
                set_w(&r->d[0], (uint16_t)(r->d[0] + 1u)); /* 0x09EF58 addq.w #$1, d0 */
                set_w(&r->d[0], (uint16_t)((uint16_t)r->d[0] << 4)); /* 0x09EF5A lsl.w #$4, d0 */
                set_w(&r->d[5], (uint16_t)(r->d[5] - r->d[0])); /* 0x09EF5C sub.w d0, d5 */
                r->d[0] = rd32(m, r->a[7]);         /* 0x09EF5E movem.l (a7)+, d0/a0 */
                r->a[7] += 4u;
                r->a[0] = rd32(m, r->a[7]);
                r->a[7] += 4u;
            }
            set_w(&r->d[5], (uint16_t)(r->d[5] + r->d[0])); /* 0x09EF62 add.w d0, d5 */
            set_w(&r->d[6], (uint16_t)(r->d[6] + r->d[1])); /* 0x09EF64 add.w d1, d6 */

            push_word(m, r, 0x000Bu);               /* 0x09EF66 move.w #$b, -(a7) */
            push_word(m, r, (uint16_t)r->d[3]);     /* 0x09EF6A move.w d3, -(a7) */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x09EF6C move.w d2, -(a7) */
            push_word(m, r, 0x0000u);               /* 0x09EF6E move.w #$0, -(a7) */
            push_word(m, r, (uint16_t)r->d[6]);     /* 0x09EF72 move.w d6, -(a7) */
            push_word(m, r, (uint16_t)r->d[5]);     /* 0x09EF74 move.w d5, -(a7) */
            push_long(m, r, r->d[4]);               /* 0x09EF76 move.l d4, -(a7) */
            push_long(m, r, 0x0009EF7Eu);           /* 0x09EF78 jsr $8a5e2.l */
            rc = Pb_08A5E2(m, r);
            r->a[7] += 16u;                         /* 0x09EF7E lea.l $10(a7), a7 */
            if (rc < 0)
                return rc;
            continue;                               /* 0x09EF82 bra.b $9ef36 */
        }

        r->d[7] = rd32(m, r->a[7]);                 /* 0x09EF84 movem.l (a7)+, d7 */
        r->a[7] += 4u;
        set_w(&r->d[7], (uint16_t)(r->d[7] + 1u));  /* 0x09EF88 addq.w #$1, d7 */
    } while ((int16_t)(uint16_t)r->d[7] < 2);       /* 0x09EF8A..0x09EF8E cmpi.w #$2, d7 ; blt.w $9eed4 */

L_09EF92:
    r->a[7] += 4u;                                  /* 0x09EF92 rts */
    return 0;
}
