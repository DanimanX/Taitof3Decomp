/* ROM 0x05CADE: task state starting at 05CADE (05CAEA is the displacement word 0x3080 inside 0x05CAE8 lea.l $3080(a5), a0); cycles selection A5+0x3080[A5+0x3070] every 4 frames, draws cursors via Pb_05CB68, and transitions to 0x13E4DA when timer A4+0x2A expires on choice 4. */
#include "pb_auto.h"

int Pb_05CAEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w, timer;
    int rc;

    switch (r->pc) {
    case 0x0005CAE8u:
        goto L_05CAE8;
    case 0x0005CADEu:
    default:
        break;
    }

    d0w = rd16(m, a4 + 0x2Au);                      /* 0x05CADE move.w $2a(a4), d0 */
    d0w &= 3u;                                      /* 0x05CAE2 andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {                                /* 0x05CAE6 bne.b $5cb0c */
        goto L_05CB0C;
    }

L_05CAE8:
    r->a[0] = a5 + 0x3080u;                         /* 0x05CAE8 lea.l $3080(a5), a0 (05CAEA is the 0x3080 displacement word) */
    d0w = rd16(m, a5 + 0x3070u);                    /* 0x05CAEC move.w $3070(a5), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    d1w = rd16(m, r->a[0] + (uint32_t)((int32_t)(int16_t)d0w * 2)); /* 0x05CAF0 move.w (a0, d0.w * 2), d1 */
    d1w = (uint16_t)(d1w + 1u);                     /* 0x05CAF4 addq.w #$1, d1 */
    d1w &= 7u;                                      /* 0x05CAF6 andi.w #$7, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    wr16(m, r->a[0] + (uint32_t)((int32_t)(int16_t)d0w * 2), d1w); /* 0x05CAFA move.w d1, (a0, d0.w * 2) */
    push_word(m, r, 0x001Eu);                       /* 0x05CAFE move.w #$1e, -(a7) */
    push_long(m, r, 0x0005CB08u);                   /* 0x05CB02 jsr $3d04.l */
    rc = Pb_003D04(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 2u;                                  /* 0x05CB08 lea.l $2(a7), a7 */

L_05CB0C:
    push_long(m, r, 0x0005CB10u);                   /* 0x05CB0C bsr.w $5cb68 */
    rc = Pb_05CB68(m, r);
    if (rc < 0) {
        return rc;
    }
    if (r->pc != 0x0005CB10u) {
        return 0;
    }

    timer = (uint16_t)(rd16(m, a4 + 0x2Au) - 1u);   /* 0x05CB10 subq.w #$1, $2a(a4) */
    wr16(m, a4 + 0x2Au, timer);
    if ((int16_t)timer >= 0) {                      /* 0x05CB14 bpl.b $5cad6 */
        r->pc = 0x0005CAD6u;
        return 0;
    }

    r->a[0] = a5 + 0x3080u;                         /* 0x05CB16 lea.l $3080(a5), a0 */
    d0w = rd16(m, a5 + 0x3070u);                    /* 0x05CB1A move.w $3070(a5), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (rd16(m, r->a[0] + (uint32_t)((int32_t)(int16_t)d0w * 2)) != 4u) { /* 0x05CB1E cmpi.w #$4, (a0, d0.w * 2) */
        r->pc = 0x0005CAD6u;                        /* 0x05CB24 bne.b $5cad6 */
        return 0;
    }

    d0w = rd16(m, a5 + 0x3070u);                    /* 0x05CB26 move.w $3070(a5), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr8(m, a4 + 0x28u, (uint8_t)(rd8(m, a4 + 0x28u) | (1u << (d0w & 7u)))); /* 0x05CB2A bset.b d0, $28(a4) */
    push_word(m, r, 0x0076u);                       /* 0x05CB2E move.w #$76, -(a7) */
    push_long(m, r, 0x0005CB38u);                   /* 0x05CB32 jsr $3d04.l */
    rc = Pb_003D04(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 2u;                                  /* 0x05CB38 lea.l $2(a7), a7 */
    wr16(m, a4 + 0x2Au, 0x003Bu);                   /* 0x05CB3C move.w #$3b, $2a(a4) */
    wr32(m, r->a[6], 0x0013E4DAu);                  /* 0x05CB42 move.l #$13e4da, (a6) */
    r->pc = rd32(m, r->a[7]);                       /* 0x05CB48 rts */
    r->a[7] += 4u;
    return 0;
}
