/* ROM 0x097BAE: draw the "TIME" label via Pb_08A8A8 and 1- or 2-digit seconds countdown (D0 / 60) via Pb_002A70. */
#include "pb_auto.h"

static uint32_t divu16(uint32_t dividend, uint16_t divisor)
{
    uint32_t q;
    if (divisor == 0u)
        return dividend;
    q = dividend / divisor;
    if (q > 0xFFFFu)
        return dividend;
    return ((dividend % divisor) << 16) | q;
}

int Pb_097BAE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t d2 = (uint32_t)rd8(m, a5 + 0x308Au);    /* 0x097BAE-0x097BB0 moveq #0, d2 ; move.b $308a(a5), d2 */
    uint16_t d1w = rd16(m, 0x00097B76u + (uint32_t)(int32_t)(int16_t)(uint16_t)d2 * 4u); /* 0x097BB4-0x097BB8 */
    uint16_t d2w = (uint16_t)(rd16(m, 0x00097B78u + (uint32_t)(int32_t)(int16_t)(uint16_t)d2 * 4u) - 0x28u); /* 0x097BBC-0x097BC0 */

    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(d2, d2w);

    push_long(m, r, r->d[2]);                       /* 0x097BC4 movem.l d0-d2, -(a7) */
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    r->a[0] = 0x00097C6Cu;                          /* 0x097BC8 lea.l $97c6c.l, a0 */
    r->d[0] = set_word(r->d[0], d1w);               /* 0x097BCE move.w d1, d0 */
    r->d[1] = set_word(r->d[1], d2w);               /* 0x097BD0 move.w d2, d1 */
    r->d[2] = set_word(r->d[2], 0x01A0u);           /* 0x097BD2 move.w #$1a0, d2 */
    push_long(m, r, 0x00097BDCu);                   /* 0x097BD6 jsr $8a8a8.l */
    if (Pb_08A8A8(m, r) != 0)
        return -1;

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x097BDC movem.l (a7)+, d0-d2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    d0 = r->d[0];
    d1w = (uint16_t)(r->d[1] + 0x10u);              /* 0x097BE0 addi.w #$10, d1 */
    d2w = (uint16_t)(r->d[2] + 0x10u);              /* 0x097BE4 addi.w #$10, d2 */
    r->a[0] = 0x00097C44u;                          /* 0x097BE8 lea.l $97c44.l, a0 */
    d1w = (uint16_t)(d1w - 4u);                     /* 0x097BEE subq.w #$4, d1 */

    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;  /* 0x097BF0 ext.l d0 */
    d0 = divu16(d0, 0x003Cu);                       /* 0x097BF2 divu.w #$3c, d0 */
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;  /* 0x097BF6 ext.l d0 */
    d0 = divu16(d0, 0x000Au);                       /* 0x097BF8 divu.w #$a, d0 */

    if ((uint16_t)d0 != 0u) {                       /* 0x097BFC-0x097BFE tst.w d0 ; beq.b $97c22 */
        d1w = (uint16_t)(d1w - 4u);                 /* 0x097C00 subq.w #$4, d1 */
        r->d[0] = d0;
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);
        push_word(m, r, 0x0000u);                   /* 0x097C02 */
        push_word(m, r, 0x01A0u);                   /* 0x097C06 */
        push_word(m, r, d2w);                       /* 0x097C0A */
        push_word(m, r, d1w);                       /* 0x097C0C */
        push_word(m, r, 0x0000u);                   /* 0x097C0E */
        push_long(m, r, rd32(m, 0x00097C44u + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 4u)); /* 0x097C12 */
        push_long(m, r, 0x00097C1Cu);               /* 0x097C16 jsr $2a70.l */
        if (Pb_002A70(m, r) != 0)
            return -1;
        r->a[7] += 14u;                             /* 0x097C1C lea.l $e(a7), a7 */
        d1w = (uint16_t)(d1w + 8u);                 /* 0x097C20 addq.w #$8, d1 */
    }

    d0 = (d0 >> 16) | (d0 << 16);                   /* 0x097C22 swap d0 */
    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);

    push_word(m, r, 0x0000u);                       /* 0x097C24 */
    push_word(m, r, 0x01A0u);                       /* 0x097C28 */
    push_word(m, r, d2w);                           /* 0x097C2C */
    push_word(m, r, d1w);                           /* 0x097C2E */
    push_word(m, r, 0x0000u);                       /* 0x097C30 */
    push_long(m, r, rd32(m, 0x00097C44u + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 4u)); /* 0x097C34 */
    push_long(m, r, 0x00097C3Eu);                   /* 0x097C38 jsr $2a70.l */
    if (Pb_002A70(m, r) != 0)
        return -1;
    r->a[7] += 14u;                                 /* 0x097C3E lea.l $e(a7), a7 */

    r->a[7] += 4u;                                  /* 0x097C42 rts */
    return 0;
}
