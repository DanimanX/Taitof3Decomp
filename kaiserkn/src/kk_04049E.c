/* ROM 0x04049E: initialize round-intro player flags/palettes and drive the intro sequence delays. */
#include "kk_auto.h"

static int yield_04049E(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x04353C: save D2/D3, record player palette args, and yield one frame before uploading palettes. */
static int sKk_04353C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[3]);                                       /* 0x04353C movem.l d2-d3,-(a7) */
    push_long(m, r, r->d[2]);
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]);                /* 0x043540 move.w d0,d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[1]);                /* 0x043542 move.w d1,d3 */
    return yield_04049E(m, r, 0x0001u, 0x0004354Cu);               /* 0x043544..0x043548 */
}

int Kk_04049E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];

    switch (r->pc) {
    case 0x04049Eu: goto L_04049E;
    case 0x04051Eu: goto L_04051E;
    case 0x04054Au: goto L_04054A;
    case 0x040564u: goto L_040564;
    case 0x040572u: goto L_040572;
    case 0x040582u: goto L_040582;
    case 0x04059Eu: goto L_04059E;
    case 0x0405AEu: goto L_0405AE;
    case 0x0405BCu: goto L_0405BC;
    case 0x0405D6u: goto L_0405D6;
    case 0x040612u: goto L_040612;
    case 0x040658u: goto L_040658;
    case 0x04068Eu: goto L_04068E;
    case 0x0406B4u: goto L_0406B4;
    case 0x0406E4u: goto L_0406E4;
    case 0x040742u: goto L_040742;
    case 0x04075Cu: goto L_04075C;
    case 0x040776u: goto L_040776;
    case 0x0407B8u: goto L_0407B8;
    case 0x0407E8u: goto L_0407E8;
    case 0x04081Eu: goto L_04081E;
    case 0x04082Eu: goto L_04082E;
    case 0x040850u: goto L_040850;
    case 0x04086Au: goto L_04086A;
    case 0x040884u: goto L_040884;
    case 0x04089Eu: goto L_04089E;
    default: return -1;
    }

L_04049E:
    {
        uint8_t b;
        b = ((rd8(m, a5 + 0x4558u) & 0x80u) != 0u) ? 0xFFu : 0x00u; /* 0x04049E..0x0404A2 */
        wr8(m, a2 + 0xE9u, b);
        b = ((rd8(m, a5 + 0x4559u) & 0x80u) != 0u) ? 0xFFu : 0x00u; /* 0x0404A6..0x0404AA */
        wr8(m, a3 + 0xE9u, b);

        b = ((rd8(m, a5 + 0x455Au) & 0x80u) != 0u) ? 0xFFu : 0x00u; /* 0x0404AE..0x0404B2 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x0001u)); /* 0x0404B4 andi.w #$1,d0 */
        wr16(m, a2 + 0xF0u, (uint16_t)r->d[0]);                     /* 0x0404B8 move.w d0,$f0(a2) */

        b = ((rd8(m, a5 + 0x455Bu) & 0x80u) != 0u) ? 0xFFu : 0x00u; /* 0x0404BC..0x0404C0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x0001u)); /* 0x0404C2 andi.w #$1,d0 */
        wr16(m, a3 + 0xF0u, (uint16_t)r->d[0]);                     /* 0x0404C6 move.w d0,$f0(a3) */

        r->d[0] = set_word(r->d[0], rd16(m, a2 + 0xF1u));           /* 0x0404CA move.w $f1(a2),d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0xE8u);     /* 0x0404CE move.b $e8(a2),d0 */
        r->d[1] = set_word(r->d[1], rd16(m, a3 + 0xF1u));           /* 0x0404D2 move.w $f1(a3),d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a3 + 0xE8u);     /* 0x0404D6 move.b $e8(a3),d1 */
    }
    push_long(m, r, 0x000404DEu);                                   /* 0x0404DA jsr $4353c(pc) */
    return sKk_04353C(m, r);

L_04051E:
    r->a[7] += 2u;                                                  /* 0x04051E addq.l #$2,a7 */
    wr8(m, a5 + 0x45B9u, 0x00u);                                    /* 0x040520 sf.b $45b9(a5) */
    {
        uint8_t v = (uint8_t)(rd8(m, a5 + 0x4558u) | rd8(m, a5 + 0x4559u)); /* 0x040524..0x040528 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | v;
        if ((v & 0x80u) != 0u && rd16(m, a5 + 0x13A6u) == 0x000Cu) { /* 0x04052C..0x040534 */
            /* 0x040536 (no capture reaches it yet, not counted) */
            return -1;
        }
    }
    return yield_04049E(m, r, 0x0028u, 0x0004059Eu);                /* 0x040596..0x04059A */

L_04054A:
    /* 0x04054A (no capture reaches it yet, not counted) */
    return -1;

L_040564:
    /* 0x040564 (no capture reaches it yet, not counted) */
    return -1;

L_040572:
    /* 0x040572 (no capture reaches it yet, not counted) */
    return -1;

L_040582:
    /* 0x040582 (no capture reaches it yet, not counted) */
    return -1;

L_04059E:
    r->a[7] += 2u;                                                  /* 0x04059E addq.l #$2,a7 */
    wr8(m, a5 + 0x4562u, 0x01u);                                    /* 0x0405A0 move.b #$1,$4562(a5) */
    return yield_04049E(m, r, 0x0014u, 0x000405AEu);                /* 0x0405A6..0x0405AA */

L_0405AE:
    r->a[7] += 2u;                                                  /* 0x0405AE addq.l #$2,a7 */
    wr8(m, a5 + 0x4564u, 0xFFu);                                    /* 0x0405B0 st.b $4564(a5) */
    return yield_04049E(m, r, 0x0009u, 0x000405BCu);                /* 0x0405B4..0x0405B8 */

L_0405BC:
L_0405D6:
L_040612:
L_040658:
L_04068E:
L_0406B4:
L_0406E4:
L_040742:
L_04075C:
L_040776:
L_0407B8:
L_0407E8:
L_04081E:
L_04082E:
L_040850:
L_04086A:
L_040884:
L_04089E:
    /* 0x0405BC..0x04089E (no capture reaches it yet, not counted) */
    return -1;
}
