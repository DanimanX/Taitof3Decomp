/* ROM 0x0A8074: when an object at A4 has moved at least 7 units along its
 * column (A4+0x4A) away from the tracked player's column (D1 from 0x00471A),
 * probe the object under its cell (0x0045B2/0x0BD546) and, on a hit, fire the
 * elevator command 0xFFFF with the movement direction D2 via 0x0CEDF6. */
#include "ea_auto.h"

/* bftst (a0){d0:1} at 0x0BD538: the bit offset is the column in D0 (dynamic), counted from the MSB of (a0). */
#define EA_MAP_BIT(m, a0, col) (rd8((m), (a0) + ((uint32_t)(uint16_t)(col) >> 3)) & (0x80u >> ((uint16_t)(col) & 7u)))

/* cmp2.w (ea),Dn: true when v is outside the signed word bounds {lo,hi}. */
static int outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);
    return (int16_t)v < lo || (int16_t)v > hi;
}

/* asr.w: arithmetic right shift of a 16-bit word (rounds towards -inf). */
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

/* 0x0045B2: probe the cell (A4+0x46, A4+0x4A+1); D0 = -1 no/off-tile,
 * 0 no object, 2 extra box, else the body-hit code. */
static void h_45B2(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t a5)
{
    uint32_t d0 = set_word(r->d[0], rd16(m, a4 + 0x0046u));  /* 0x0045B2 */
    uint32_t d1 = set_word(r->d[1], rd16(m, a4 + 0x004Au));  /* 0x0045B6 */
    uint32_t a0 = r->a[0];

    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 1u));        /* 0x0045BA addq.w */
    (void)h_BD546(m, a5, &d0, &d1, &a0);                     /* 0x0045BC */
    if ((int16_t)(uint16_t)d0 < 0)                           /* 0x0045C2 blt */
        d0 = set_word(d0, 0xFFFFu);                          /* 0x0045D6 */
    else if ((uint16_t)d0 == 0u)                             /* 0x0045C6 beq */
        d0 = set_word(d0, 0u);                               /* 0x0045DC */
    /* 0x0045CA cmpi.w #2,d0 / beq 0x45d4 / bra 0x45e0: leaves D0 unchanged. */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
}

int Ea_0A8074(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d1, d2;
    int32_t diff;

    push_long(m, r, 0x0A8078u);                    /* 0x0A8074 jsr $471a */
    Ea_00471A(m, r);                               /* D0 = floor, D1 = column */

    d2 = set_word(r->d[2], 1u);                    /* 0x0A8078 move.w #$1,d2 */
    d1 = r->d[1];
    diff = (int32_t)(int16_t)(uint16_t)d1
         - (int32_t)(int16_t)rd16(m, a4 + 0x004Au); /* 0x0A807C sub.w $4a(a4),d1 */
    d1 = set_word(d1, (uint16_t)diff);
    if (diff <= 0) {                               /* 0x0A8080 bgt */
        d2 = set_word(d2, (uint16_t)(0u - (uint16_t)d2)); /* 0x0A8082 neg.w d2 */
        d1 = set_word(d1, (uint16_t)(0u - (uint16_t)d1)); /* 0x0A8084 neg.w d1 */
    }
    r->d[1] = d1;
    r->d[2] = d2;
    if ((int16_t)(uint16_t)d1 < 7)                 /* 0x0A8086 cmpi.w #7,d1 */
        goto done;                                 /* 0x0A808A blt */

    h_45B2(m, r, a4, a5);                          /* 0x0A808C jsr $45b2 */
    if ((int16_t)(uint16_t)r->d[0] <= 0)           /* 0x0A8090 tst.w d0 */
        goto done;                                 /* 0x0A8092 ble */

    push_word(m, r, (uint16_t)r->d[2]);            /* 0x0A8094 move.w d2,-(a7) */
    push_word(m, r, 0xFFFFu);                      /* 0x0A8096 move.w #$ffff,-(a7) */
    push_long(m, r, 0x0A80A0u);                    /* 0x0A809A jsr $cedf6 */
    Ea_0CEDF6(m, r);
    r->a[7] += 4u;                                 /* 0x0A80A0 addq.w #$4,a7 */

done:
    r->a[7] += 4u;                                 /* 0x0A80A2 rts */
    return 0;
}
