/* ROM 0x0C216E: decide whether the object at A4 can walk the way its
 * A4+0x66 step points. It rejects a dead (+0x9C null), falling (+0x86
 * negative) or rising (+0x42 positive) object, offsets the surface height
 * A4+0xE2+A4+0xA0 by +-6 when bit 13 of the A4+0xAE record is set, probes the
 * floor with 0xBD8CE and the object/box list with 0xBD546, and when the way is
 * clear returns D2 = -1 with the step D3 negated, otherwise D2 = 0. */
#include "ea_auto.h"

/* bftst (a0){d0:1} at 0x0BD538: the bit offset is the column in D0 (dynamic), counted from the MSB of (a0). */
#define EA_MAP_BIT(m, a0, col) (rd8((m), (a0) + ((uint32_t)(uint16_t)(col) >> 3)) & (0x80u >> ((uint16_t)(col) & 7u)))

static int outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);
    return (int16_t)v < lo || (int16_t)v > hi;
}

static uint16_t asr16(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;
    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~s) >> n);
}

/* 0x0BD516: probe one tile: D0.b = 0xFF when bit 7 of the tile byte is set. */
static void h_BD516(const f3mem_t *m, uint32_t a5, uint32_t *d0p, uint32_t *d1p,
                    uint32_t *a0p)
{
    uint32_t d0 = *d0p, d1 = *d1p, a0 = *a0p;
    uint16_t v;

    v = (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u));
    v = asr16(v, 2);
    d0 = set_word(d0, v);
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu)) {           /* 0x0BD520 bcc */
        d0 = 0u;
        *d0p = d0; *d1p = d1; *a0p = a0;
        return;
    }
    v = (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x099Au));
    v = asr16(v, 1);
    d1 = set_word(d1, v);
    if ((uint16_t)d1 >= rd16(m, a5 + 0x099Eu)) {           /* 0x0BD52C bcc */
        d0 = 0u;
        *d0p = d0; *d1p = d1; *a0p = a0;
        return;
    }
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;         /* 0x0BD52E ext.l */
    a0 = rd32(m, a5 + 0x0994u);                            /* 0x0BD530 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d1 * 2u);
    /* 0x0BD538 bftst (a0){0:1} ; sne.b d0 ; ext.w d0 */
    d0 = set_word(d0, (EA_MAP_BIT(m, a0, d0)) ? 0xFFFFu : 0x0000u);

    *d0p = d0; *d1p = d1; *a0p = a0;
}

/* 0x0BD546: find the object under (D0,D1); 0 none, 1 body hit, 2 extra box. */
static uint16_t h_BD546(const f3mem_t *m, uint32_t a5, uint32_t *d0p, uint32_t *d1p,
                        uint32_t *a0p)
{
    uint32_t d0 = *d0p, d1 = *d1p, a0 = *a0p;
    uint16_t sd0 = (uint16_t)d0, sd1 = (uint16_t)d1;
    uint32_t d2, a1;

    h_BD516(m, a5, &d0, &d1, &a0);
    if ((uint16_t)d0 != 0u) {                              /* 0x0BD550 bne */
        d0 = (d0 & 0xFFFF0000u) | sd0;
        d1 = (d1 & 0xFFFF0000u) | sd1;
        *d0p = d0; *d1p = d1; *a0p = a0;
        return (uint16_t)d0;
    }
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)(sd0);                         /* 0x0BD54C movem.w */
    d1 = (uint32_t)(int32_t)(int16_t)(uint16_t)(sd1);
    if ((int16_t)rd16(m, 0x41B818u) < 0) {                 /* 0x0BD558 bmi */
        d0 = 0u;
        *d0p = d0; *d1p = d1; *a0p = a0;
        return 0u;
    }
    d2 = rd16(m, 0x41B818u);
    a1 = 0x41B81Cu;
    for (;;) {
        a0 = rd32(m, a1);
        a1 += 4u;
        if (!outside(m, a0 + 0x34u, (uint16_t)d0)) {
            if (!outside(m, a0 + 0x3Cu, (uint16_t)d1)) {
                d0 = 1u;
                break;
            }
        }
        if (rd32(m, a0 + 0x24u) != 0u) {
            if (!outside(m, a0 + 0x24u, (uint16_t)d0)) {
                if (!outside(m, a0 + 0x2Cu, (uint16_t)d1)) {
                    d0 = 2u;
                    break;
                }
            }
        }
        if (d2 == 0u) {
            d0 = 0u;
            break;
        }
        d2--;
    }
    *d0p = d0; *d1p = d1; *a0p = a0;
    return (uint16_t)d0;
}
int Ea_0C216E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0 = r->a[0], ptr;

    if (rd32(m, a4 + 0x009Cu) == 0u)                   /* 0x0C216E beq.w */
        goto L_C21E8;
    if ((int16_t)rd16(m, a4 + 0x0086u) < 0)            /* 0x0C2176 bmi.w */
        goto L_C21E8;
    if ((int32_t)rd32(m, a4 + 0x0042u) > 0)            /* 0x0C217E bgt.w */
        goto L_C21E8;

    d2 = set_word(r->d[2], (uint16_t)(rd16(m, a4 + 0x00E2u) + rd16(m, a4 + 0x00A0u)));
    d3 = set_word(r->d[3], rd16(m, a4 + 0x0066u));     /* 0x0C218E */
    /* 0x0C2192 move.l ([$ae,a4],$c),d0: memory indirect + outer displacement */
    ptr = rd32(m, a4 + 0x00AEu);
    d0 = rd32(m, ptr + 0x000Cu);
    d0 &= 0x00002000u;                                 /* 0x0C219A andi.l #$2000 */
    if (d0 != 0u) {                                    /* 0x0C21A0 beq */
        if (rd16(m, a4 + 0x006Au) != 0u)               /* 0x0C21A6 bne */
            d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 6u)); /* 0x0C21AC */
        else
            d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 6u)); /* 0x0C21A8 */
    }

    d1 = set_word(r->d[1], (uint16_t)d3);              /* 0x0C21AE move.w d3,d1 */
    d0 = set_word(d0, (uint16_t)d2);                   /* 0x0C21B0 move.w d2,d0 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x000C21B8u);                      /* 0x0C21B2 jsr $bd8ce */
    Ea_0BD8CE(m, r);
    d0 = r->d[0];
    a0 = r->a[0];

    d1 = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x00EAu) + rd16(m, a4 + 0x00A4u))); /* 0x0C21B8 */
    if ((int16_t)(uint16_t)d1 > (int16_t)(uint16_t)d0) /* 0x0C21C0 bgt */
        goto L_C21E8;
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 - (uint16_t)d0)); /* 0x0C21C4 sub.w d0,d3 */
    d1 = set_word(d1, (uint16_t)d0);                   /* 0x0C21C6 move.w d0,d1 */
    d0 = set_word(d0, (uint16_t)d2);                   /* 0x0C21C8 move.w d2,d0 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x000C21D0u);                      /* 0x0C21CA jsr $bd546 */
    (void)h_BD546(m, a5, &d0, &d1, &a0);
    if ((int16_t)(uint16_t)d0 <= 0)                    /* 0x0C21D0 ble */
        goto L_C21E8;
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u));  /* 0x0C21D2 subq.w #$1,d0 */
    if ((uint16_t)d0 != 0u)                            /* 0x0C21D4 bne */
        goto L_C21E8;
    if (rd16(m, a0 + 0x0004u) == 0u)                   /* 0x0C21D6 beq */
        goto L_C21E8;
    if ((int16_t)rd16(m, a0 + 0x001Eu) <= 0)           /* 0x0C21DC ble */
        goto L_C21E8;
    d3 = set_word(d3, (uint16_t)(-(int16_t)(uint16_t)d3)); /* 0x0C21E2 neg.w d3 */
    d2 = 0xFFFFFFFFu;                                  /* 0x0C21E4 moveq #$ff,d2 */
    goto out;

L_C21E8:
    d2 = 0u;                                           /* 0x0C21E8 moveq #$0,d2 */
out:
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->sr = (uint16_t)((r->sr & ~0x000Fu) | (d2 ? 0x0008u : 0x0004u));
    r->a[7] = sp + 4u;
    return 0;
}
