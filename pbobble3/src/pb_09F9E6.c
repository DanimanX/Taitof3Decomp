/* ROM 0x09F9E6: update bouncing object X/velocity, tick animation and draw sprite; when A5-0x3EE is set, transition to launch script 0x9FB60 / state 0x9FA2A. */
#include "pb_auto.h"

/* ROM 0x09FA5E: draw object A4 sprite from active script frame with facing flip derived from A4+0x10. */
static int sub_09FA5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 + 0x30FEu) == 0u) {               /* 0x09FA5E tst.b $30fe(a5) ; 0x09FA62 bne.w $9faa2 */
        uint32_t a0 = rd32(m, a4 + 4u);             /* 0x09FA66 movea.l $4(a4), a0 */
        int16_t vx;
        uint32_t d0;
        uint16_t d1w, d2w;

        a0 = rd32(m, a0 + 4u);                      /* 0x09FA6A movea.l $4(a0), a0 */
        vx = (int16_t)rd16(m, a4 + 0x10u);          /* 0x09FA6E tst.w $10(a4) */
        d0 = (r->d[0] & 0xFFFFFF00u) | (vx >= 0 ? 0xFFu : 0x00u); /* 0x09FA72 spl.b d0 */
        d0 = set_word(d0, (uint16_t)(-(int16_t)(uint16_t)d0));    /* 0x09FA74 neg.w d0 */
        d1w = rd16(m, a4 + 8u);                     /* 0x09FA76 move.w $8(a4), d1 */
        d2w = rd16(m, a4 + 0x0Cu);                  /* 0x09FA7A move.w $c(a4), d2 */
        d1w = (uint16_t)(d1w - 8u);                 /* 0x09FA7E subq.w #$8, d1 */
        d2w = (uint16_t)(d2w - 0x10u);              /* 0x09FA80 subi.w #$10, d2 */

        push_word(m, r, 7u);                        /* 0x09FA84 move.w #$7, -(a7) */
        push_word(m, r, 0x01A2u);                   /* 0x09FA88 move.w #$1a2, -(a7) */
        push_word(m, r, (uint16_t)d0);              /* 0x09FA8C move.w d0, -(a7) */
        push_word(m, r, 0u);                        /* 0x09FA8E move.w #$0, -(a7) */
        push_word(m, r, d2w);                       /* 0x09FA92 move.w d2, -(a7) */
        push_word(m, r, d1w);                       /* 0x09FA94 move.w d1, -(a7) */
        push_long(m, r, rd32(m, a0));               /* 0x09FA96 move.l (a0), -(a7) */

        r->d[0] = d0;
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);
        r->a[0] = a0;

        push_long(m, r, 0x0009FA9Eu);               /* 0x09FA98 jsr $8a5e2.l */
        if (Pb_08A5E2(m, r) != 0) {
            return -1;
        }
        r->a[7] += 0x10u;                           /* 0x09FA9E lea.l $10(a7), a7 */
    }

    r->a[7] += 4u;                                  /* 0x09FAA2 rts */
    return 0;
}

int Pb_09F9E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];

    wr16(m, a4 + 0x10u, (uint16_t)r->d[1]);         /* 0x09F9E6 move.w d1, $10(a4) */
    wr16(m, a4 + 8u, (uint16_t)r->d[0]);            /* 0x09F9EA move.w d0, $8(a4) */

    push_long(m, r, a4);                            /* 0x09F9EE move.l a4, -(a7) */
    push_long(m, r, 0x0009F9F6u);                   /* 0x09F9F0 jsr $8a436.l */
    if (Pb_08A436(m, r) != 0) {
        return -1;
    }
    r->a[7] += 4u;                                  /* 0x09F9F6 addq.w #$4, a7 */

    push_long(m, r, 0x0009F9FCu);                   /* 0x09F9F8 bsr.w $9fa5e */
    if (sub_09FA5E(m, r) != 0) {
        return -1;
    }

    if (rd8(m, a5 - 0x3EEu) == 0u) {                /* 0x09F9FC tst.b -$3ee(a5) ; 0x09FA00 beq.b $9f9c4 */
        r->pc = 0x0009F9C4u;
        return 0;
    }

    wr16(m, a4 + 0x10u, 0u);                        /* 0x09FA02 clr.w $10(a4) */
    wr32(m, a4 + 0x14u, 0xFFFD8000u);               /* 0x09FA06 move.l #$fffd8000, $14(a4) */
    wr16(m, a4 + 0x0Eu, 0u);                        /* 0x09FA0E clr.w $e(a4) */
    push_long(m, r, a4);                            /* 0x09FA12 move.l a4, -(a7) */
    push_long(m, r, 0x0009FB60u);                   /* 0x09FA14 move.l #$9fb60, -(a7) */
    push_long(m, r, 0x0009FA20u);                   /* 0x09FA1A jsr $8a414.l */
    if (Pb_08A414(m, r) != 0) {
        return -1;
    }
    r->a[7] += 8u;                                  /* 0x09FA20 addq.w #$8, a7 */
    wr32(m, a6, 0x0009FA2Au);                       /* 0x09FA22 move.l #$9fa2a, (a6) */
    r->pc = rd32(m, r->a[7]);                       /* 0x09FA28 rts */
    r->a[7] += 4u;
    return 0;
}
