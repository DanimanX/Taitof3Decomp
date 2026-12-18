/* ROM 0x03268C: wait for active projectile via Kk_032042, compute range threshold via 0x02ADD8, and return -1 in D0.w if 8-frame projected delta <= threshold. */
#include "kk_auto.h"

/* ROM 0x02ADD8: compute projectile range threshold from first active projectile A3+0x2C or A3+0x30 (0x7FFF if none). */
static void sKk_02ADD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a0 = rd32(m, a3 + 0x2Cu);                             /* 0x02ADD8 movea.l $2c(a3),a0 */
    uint32_t d0;

    if (rd8(m, a0 + 1u) == 0u) {                                   /* 0x02ADDC..0x02ADE0 tst.b $1(a0) ; bne.b $2adf2 */
        a0 = rd32(m, a3 + 0x30u);                                  /* 0x02ADE2 movea.l $30(a3),a0 */
        if (rd8(m, a0 + 1u) == 0u) {                               /* 0x02ADE6..0x02ADEA tst.b $1(a0) ; bne.b $2adf2 */
            /* 0x02ADEC (no capture reaches it yet, not counted) */
            r->a[0] = a0;
            r->d[0] = set_word(r->d[0], 0x7FFFu);
            r->a[7] += 4u;
            return;
        }
    }

    r->a[0] = a0;
    d0 = rd32(m, a0 + 0x34u);                                      /* 0x02ADF2 move.l $34(a0),d0 */
    if ((int32_t)d0 < 0) {                                         /* 0x02ADF6 bpl.b $2adfa */
        d0 = (uint32_t)(-(int32_t)d0);                             /* 0x02ADF8 neg.l d0 */
    }
    d0 <<= 4;                                                      /* 0x02ADFA lsl.l #$4,d0 */
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x02ADFC swap d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 0x0010u));         /* 0x02ADFE addi.w #$10,d0 */
    r->d[0] = d0;
    r->a[7] += 4u;                                                 /* 0x02AE02 rts */
}

int Kk_03268C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr16(m, a2 + 0x0132u, 0x0060u);                                /* 0x03268C move.w #$60,$132(a2) */
    push_long(m, r, 0x00032698u);                                  /* 0x032692 jsr $32042.l */
    if (Kk_032042(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] >= 0) {                         /* 0x032698 bmi.w $326b2 */
        /* 0x03269C..0x0326AE (no capture reaches it yet, not counted) -> 0x02A8A2 -> 0x000A86 */
        return -1;
    }

    push_long(m, r, 0x000326B8u);                                  /* 0x0326B2 jsr $2add8.l */
    sKk_02ADD8(m, r);
    wr16(m, a2 + 0x0132u, (uint16_t)r->d[0]);                      /* 0x0326B8 move.w d0,$132(a2) */

    push_long(m, r, 0x000326C2u);                                  /* 0x0326BC jsr $32042.l */
    if (Kk_032042(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x0326C2 beq.w $326ec */
        /* 0x0326EC (no capture reaches it yet, not counted) */
        r->d[0] = set_word(r->d[0], 0u);
        r->a[7] += 4u;
        return 0;
    }

    r->d[0] = set_word(r->d[0], 0x0008u);                          /* 0x0326C6 move.w #$8,d0 */
    push_long(m, r, 0x000326D0u);                                  /* 0x0326CA jsr $2ac72.l */
    if (Kk_02AC72(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] <= (int16_t)rd16(m, a2 + 0x0132u)) { /* 0x0326D0..0x0326D4 cmp.w $132(a2),d0 ; ble.w $326e6 */
        r->d[0] = set_word(r->d[0], 0xFFFFu);                      /* 0x0326E6 move.w #$ffff,d0 */
        r->a[7] += 4u;                                             /* 0x0326EA rts */
        return 0;
    }

    /* 0x0326D8..0x0326E2 (no capture reaches it yet, not counted) -> 0x02A8A2 -> 0x000A86 */
    return -1;
}
