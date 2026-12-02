/* ROM 0x0ABA22: initialize an item object A4 from its item kind +0x22 via
 * table 0x0AAA60 (8-byte entries: flag, arg, tile +4, handler index +6) and
 * dispatch to the setup handler in 0x0AC0AC. */
#include "bb_auto.h"

#define SX(x) ((uint32_t)(int32_t)(int16_t)(uint16_t)(x))

/* ROM 0x0ABB4E: setup item state 0x0D (timer 9, y += 5) and tile +4 = d2. */
static int h_0ABB4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a3 = r->a[3];
    uint16_t d0 = (uint16_t)r->d[0], d2 = (uint16_t)r->d[2];

    wr8(m, a4 + 0x24u, 0x0Du);                 /* 0x0ABB4E */
    wr8(m, a4 + 0x26u, 9u);                    /* 0x0ABB54 */
    wr8(m, a4 + 0x27u, 0u);                    /* 0x0ABB5A */
    wr16(m, a4 + 0x0Au, (uint16_t)(rd16(m, a4 + 0x0Au) + 5u)); /* 0x0ABB5E */
    if (rd16(m, a3 + SX(d0) * 8u) != 0u) {     /* 0x0ABBA6 */
        /* 0x0ABBAC (no capture reaches it yet, not counted) */
        return -1;
    }
    wr16(m, a4 + 4u, d2);                      /* 0x0ABBB2 */
    r->a[7] += 4u;                             /* 0x0ABBB6 rts */
    return 0;
}

/* ROM 0x0ABD1A: item A4 enters state 1: tile from 0x0AC304[+0x2C], score +0x12 += 0x788 + kind. */
static int h_0ABD1A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d2 = rd16(m, a4 + 0x2Cu);         /* 0x0ABD1A */

    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    wr16(m, a4 + 4u, rd16(m, 0x000AC304u + SX(d2) * 2u)); /* 0x0ABD1E */
    wr16(m, a4 + 0x12u, (uint16_t)(rd16(m, a4 + 0x12u) + 0x0788u)); /* 0x0ABD26 */
    wr16(m, a4 + 0x12u, (uint16_t)(rd16(m, a4 + 0x12u) + d2)); /* 0x0ABD2C */
    wr8(m, a4 + 1u, (uint8_t)(rd8(m, a4 + 1u) | 0x80u)); /* 0x0ABD30 */
    wr16(m, a4 + 0x18u, 0x1717u);              /* 0x0ABD36 */
    wr8(m, a4 + 0x24u, 1u);                    /* 0x0ABD3C */
    r->a[7] += 4u;                             /* 0x0ABD42 rts */
    return 0;
}

int Bb_0ABA22(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a3 = 0x000AAA60u;
    uint16_t d0, d1, d2;

    wr8(m, a4, (uint8_t)(rd8(m, a4) | 0x04u)); /* 0x0ABA22 bset #2,(a4) */
    r->a[3] = a3;                              /* 0x0ABA26 lea $aaa60(pc),a3 */
    d0 = rd16(m, a4 + 0x22u);                  /* 0x0ABA2A */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    d2 = rd16(m, a3 + 4u + SX(d0) * 8u);       /* 0x0ABA2E */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    wr16(m, a4 + 0x16u, 0u);                   /* 0x0ABA32 */
    wr8(m, a4 + 0x24u, 5u);                    /* 0x0ABA36 */
    wr16(m, a4 + 0x18u, 0x1717u);              /* 0x0ABA3C */
    d1 = rd16(m, a3 + 6u + SX(d0) * 8u);       /* 0x0ABA42 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    push_long(m, r, 0x000ABA4Cu);              /* 0x0ABA46 jsr ([$ac0ac,pc,d1.w*4]) */
    switch (rd32(m, 0x000AC0ACu + SX(d1) * 4u)) {
    case 0x000ABB4Eu:
        if (h_0ABB4E(m, r) < 0) return -1;
        break;
    case 0x000ABD1Au:
        if (h_0ABD1A(m, r) < 0) return -1;
        break;
    case 0x000ABD60u:
        if (Bb_0ABD60(m, r) < 0) return -1;
        break;
    case 0x000ABD68u:
        if (Bb_0ABD68(m, r) < 0) return -1;
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                             /* 0x0ABA4C rts */
    return 0;
}
