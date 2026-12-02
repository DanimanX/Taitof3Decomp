/* ROM 0x0B6244: update name-entry state for both players (d7 = 1, 0) if active
 * (A5+0x6DC8+d7 != 0), dispatching state A5+0x6DBE+2*d7 & 3 via 0x0B6274. */
#include "bb_auto.h"

/* ROM 0x0B6490: item/letter blink & advance timer for player d7. */
static int h_0B6490(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], d7 = (uint16_t)r->d[7];
    uint16_t t = (uint16_t)(rd16(m, a5 + 0x6DC2u + d7 * 2u) - 1u);
    uint16_t d5, d3;
    uint32_t slot;

    wr16(m, a5 + 0x6DC2u + d7 * 2u, t);        /* 0x0B6490 subq.w #1 */
    if (!(t & 0x8000u)) {                      /* 0x0B6496 bmi */
        r->a[7] += 4u;                         /* 0x0B6498 rts */
        return 0;
    }
    wr16(m, a5 + 0x6DBEu + d7 * 2u, 0u);       /* 0x0B649A */
    slot = a5 + 0x6DCCu + (uint32_t)(int32_t)(int16_t)r->d[3];
    wr8(m, slot, (uint8_t)(rd8(m, slot) - 0x20u)); /* 0x0B64A0 subi.b #$20 */
    d5 = (uint8_t)(rd8(m, a5 + 0x6DCAu + d7) + 1u); /* 0x0B64A8-0x0B64B0 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
    if ((int16_t)d5 >= (int16_t)rd16(m, a5 + 0x6DBCu)) { /* 0x0B64B2-0x0B64B6 cmp.w ; bge */
        /* 0x0B64D8 (no capture reaches it yet, not counted) */
        return -1;
    }
    wr8(m, a5 + 0x6DCAu + d7, (uint8_t)d5);    /* 0x0B64B8 */
    d3 = (uint16_t)((uint16_t)r->d[3] + 1u);   /* 0x0B64BE */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    slot = a5 + 0x6DCCu + (uint32_t)(int32_t)(int16_t)d3;
    wr8(m, slot, rd8(m, slot - 1u));           /* 0x0B64C0 */
    wr8(m, slot, (uint8_t)(rd8(m, slot) + 0x20u)); /* 0x0B64CA */
    r->a[0] = rd32(m, 0x000B670Cu + (uint32_t)(int32_t)(int16_t)r->d[6] * 4u); /* 0x0B62B0 */
    r->a[2] = a5 + 0x6DCCu + (uint32_t)(int32_t)(int16_t)r->d[6] * 8u; /* 0x0B62B6 */
    r->d[0] = rd32(m, a5 + 0x6D6Cu + (uint32_t)(int32_t)(int16_t)r->d[6] * 4u); /* 0x0B62BC */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a5 + 0x6DFCu + (uint32_t)(int32_t)(int16_t)r->d[6]); /* 0x0B62C2 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (r->d[1] & 7u); /* 0x0B62C8 */
    push_long(m, r, 0x000B62D0u);              /* 0x0B62CC bsr.w 0x0B67D0 */
    Bb_0B67D0_draw(m, r);
    r->a[7] += 4u;                             /* 0x0B62D0 rts */
    return 0;
}

int Bb_0B6244(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int i;

    for (i = 1; i >= 0; i--) {                 /* 0x0B6244 move.w #1,d7 ... dbra */
        uint32_t d6;

        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)i;
        d6 = rd8(m, a5 + 0x6DC8u + (uint32_t)i); /* 0x0B6248 bfextu */
        r->d[6] = d6;
        if (d6 != 0u) {                        /* 0x0B6250 beq */
            uint16_t d3w, d5;

            d6 = (d6 & 0xFFFF0000u) | (uint16_t)(d6 - 1u); /* 0x0B6252 subq.w #1,d6 */
            r->d[6] = d6;
            d3w = (uint16_t)((uint16_t)d6 << 3); /* 0x0B6254-0x0B6256 */
            r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;
            r->d[3] = (r->d[3] & 0xFFFFFF00u) |
                (uint8_t)(d3w + rd8(m, a5 + 0x6DCAu + (uint32_t)i)); /* 0x0B6258 add.b */
            d5 = rd16(m, a5 + 0x6DBEu + (uint32_t)i * 2u) & 3u; /* 0x0B625E-0x0B6264 */
            r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
            push_long(m, r, 0x000B626Eu);      /* 0x0B6268 jsr ([$b6274,pc,d5.w*4]) */
            switch (d5) {
            case 0u:
                if (Bb_0B6284(m, r) < 0) return -1;
                break;
            case 1u:
                if (h_0B6490(m, r) < 0) return -1;
                break;
            default:
                /* 0x0B64E6 / 0x0B6524 (no capture reaches it yet, not counted) */
                return -1;
            }
        }
    }
    r->d[7] = (r->d[7] & 0xFFFF0000u) | 0xFFFFu; /* 0x0B626E dbra end */
    r->a[7] += 4u;                             /* 0x0B6272 rts */
    return 0;
}
