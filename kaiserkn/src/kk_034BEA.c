/* ROM 0x034BEA: wait for active projectile via Kk_0347FC, compute range threshold via 0x02ADD8, and return -1 in D0.w if 4-frame projected delta <= threshold. */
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

int Kk_034BEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr16(m, a2 + 0x0132u, 0x0060u);                                /* 0x034BEA move.w #$60,$132(a2) */
    push_long(m, r, 0x00034BF6u);                                  /* 0x034BF0 jsr $347fc.l */
    if (Kk_0347FC(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] >= 0) {                         /* 0x034BF6 bmi.w $34c10 */
        /* 0x034BFA..0x034C0C (no capture reaches it yet, not counted) -> 0x02A8A2 -> 0x000A86 */
        return -1;
    }

    push_long(m, r, 0x00034C16u);                                  /* 0x034C10 jsr $2add8.l */
    sKk_02ADD8(m, r);
    wr16(m, a2 + 0x0132u, (uint16_t)r->d[0]);                      /* 0x034C16 move.w d0,$132(a2) */

    push_long(m, r, 0x00034C20u);                                  /* 0x034C1A jsr $347fc.l */
    if (Kk_0347FC(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x034C20 beq.w $34c4a */
        /* 0x034C4A (no capture reaches it yet, not counted) */
        r->d[0] = set_word(r->d[0], 0u);
        r->a[7] += 4u;
        return 0;
    }

    r->d[0] = set_word(r->d[0], 0x0004u);                          /* 0x034C24 move.w #$4,d0 */
    push_long(m, r, 0x00034C2Eu);                                  /* 0x034C28 jsr $2ac72.l */
    if (Kk_02AC72(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] <= (int16_t)rd16(m, a2 + 0x0132u)) { /* 0x034C2E..0x034C32 cmp.w $132(a2),d0 ; ble.w $34c44 */
        r->d[0] = set_word(r->d[0], 0xFFFFu);                      /* 0x034C44 move.w #$ffff,d0 */
        r->a[7] += 4u;                                             /* 0x034C48 rts */
        return 0;
    }

    /* 0x034C36..0x034C40 (no capture reaches it yet, not counted) -> 0x02A8A2 -> 0x000A86 */
    return -1;
}
