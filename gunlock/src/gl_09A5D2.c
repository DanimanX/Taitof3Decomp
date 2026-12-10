/* ROM 0x09A5D2: wrap a 16-bit ring offset: d0 = (d0 - (d2<<4)) & 0x3FFF, or
 * (d0 + (d2<<4)) & 0x3FFF, or half the distance to d1, chosen by the signed
 * distance tests; d3 is the scratch distance.  All .w ops touch only the low
 * word of the data registers, so the high halves of D0/D2/D3 survive. */
#include "gl_auto.h"

/* put the low word w into v, leaving v's high word untouched (.w op on a Dn) */
static inline uint32_t putw(uint32_t v, uint32_t w)
{
    return (v & 0xFFFF0000u) | (w & 0xFFFFu);
}

/* low word of v as a signed 16-bit value (for the cmpi/Bcc senses) */
static inline int32_t sw16(uint32_t v)
{
    return (int32_t)(int16_t)(uint16_t)v;
}

int Gl_09A5D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];

    (void)m;

    /* 09A5D2  lsl.w #$4,d2 */
    d2 = putw(d2, d2 << 4);
    /* 09A5D4  move.w d2,d3 */
    d3 = putw(d3, d2);
    /* 09A5D6  sub.w d0,d3 */
    d3 = putw(d3, d3 - d0);
    /* 09A5D8  andi.w #$3fff,d3 */
    d3 = putw(d3, d3 & 0x3FFFu);
    /* 09A5DC  cmpi.w #$2000,d3 ; 09A5E0 blt.b $9a606 */
    if (sw16(d3) < 0x2000) {
        /* ---- 09A606 ---- */
        /* 09A606  cmpi.w #$1,d3 ; 09A60A ble.b $9a622 */
        if (sw16(d3) <= 1) {
            /* 09A622  move.w d2,d0 ; 09A624 rts */
            d0 = putw(d0, d2);
        } else {
            /* 09A60C  lsr.w #$1,d3 */
            d3 = putw(d3, (d3 & 0xFFFFu) >> 1);
            /* 09A60E  cmp.w d1,d3 ; 09A610 bls.b $9a61a (unsigned) */
            if ((d3 & 0xFFFFu) <= (d1 & 0xFFFFu)) {
                /* 09A61A  add.w d3,d0 */
                d0 = putw(d0, d0 + d3);
            } else {
                /* 09A612  add.w d1,d0 */
                d0 = putw(d0, d0 + d1);
            }
            /* 09A61C  andi.w #$3fff,d0 ; 09A620 rts */
            d0 = putw(d0, d0 & 0x3FFFu);
        }
    } else {
        /* ---- 09A5E2 ---- */
        /* 09A5E2  move.w d0,d3 */
        d3 = putw(d3, d0);
        /* 09A5E4  sub.w d2,d3 */
        d3 = putw(d3, d3 - d2);
        /* 09A5E6  andi.w #$3fff,d3 */
        d3 = putw(d3, d3 & 0x3FFFu);
        /* 09A5EA  cmpi.w #$1,d3 ; 09A5EE ble.b $9a622 */
        if (sw16(d3) <= 1) {
            /* 09A622  move.w d2,d0 ; 09A624 rts */
            d0 = putw(d0, d2);
        } else {
            /* 09A5F0  lsr.w #$1,d3 */
            d3 = putw(d3, (d3 & 0xFFFFu) >> 1);
            /* 09A5F2  cmp.w d1,d3 ; 09A5F4 bls.b $9a5fe (unsigned) */
            if ((d3 & 0xFFFFu) <= (d1 & 0xFFFFu)) {
                /* 09A5FE  sub.w d3,d0 */
                d0 = putw(d0, d0 - d3);
            } else {
                /* 09A5F6  sub.w d1,d0 */
                d0 = putw(d0, d0 - d1);
            }
            /* 09A600  andi.w #$3fff,d0 ; 09A604 rts */
            d0 = putw(d0, d0 & 0x3FFFu);
        }
    }

    r->d[0] = d0;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[7] = sp + 4u;                              /* the rts pops the caller's PC */
    return 0;
}
