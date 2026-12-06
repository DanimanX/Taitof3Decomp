/* ROM 0x0DD212: move horizontally and set the action flag when the timer expires. 
 * Fixed: restore the bsr $dd368 return address on the stack (0x0DD216).
 */
#include "bb_auto.h"

/* ROM 0x0DD368: move along the current heading and reverse at the corresponding wall. */
static void move_horizontally(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    uint32_t x = rd32(m, obj + 6u);

    if (rd8(m, obj + 0x62u) == 0u) {            /* 0x0DD368-0x0DD36C */
        wr32(m, obj + 6u, x + r->d[5]);        /* 0x0DD36E */
        wr8(m, obj + 3u, rd8(m, obj + 3u) & ~1u); /* 0x0DD372 */
        if (rd8(m, obj + 1u) & 4u) {           /* 0x0DD378-0x0DD37E */
            wr8(m, obj + 0x62u, 1u);           /* 0x0DD380 */
            wr8(m, obj + 3u, rd8(m, obj + 3u) | 1u); /* 0x0DD386-0x0DD38C */
        }
    } else {
        wr32(m, obj + 6u, x - r->d[5]);        /* 0x0DD38E */
        wr8(m, obj + 3u, rd8(m, obj + 3u) | 1u); /* 0x0DD392 */
        if (rd8(m, obj + 1u) & 8u) {           /* 0x0DD398-0x0DD39E */
            wr8(m, obj + 0x62u, 0u);           /* 0x0DD3A0 */
            wr8(m, obj + 3u, rd8(m, obj + 3u) & ~1u); /* 0x0DD3A4 */
        }
    }                                           /* 0x0DD3AA */
    r->a[7] += 4u;                              /* 0x0DD3AA rts */
}

int Bb_0DD212(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    uint16_t timer;

    push_long(m, r, 0x0DD216u);                 /* 0x0DD212 bsr.w $dd368 */
    move_horizontally(m, r);
    timer = (uint16_t)(rd16(m, obj + 0x64u) - 1u);
    wr16(m, obj + 0x64u, timer);                /* 0x0DD216 */
    if (timer & 0x8000u) {                      /* 0x0DD21A */
        timer = rd16(m, obj + 0x78u);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | timer; /* 0x0DD21E */
        wr16(m, obj + 0x64u, timer);            /* 0x0DD222 */
        wr8(m, obj + 0x76u, rd8(m, obj + 0x76u) | 0x40u); /* 0x0DD226 */
    }
    r->a[7] += 4u;                             /* 0x0DD22C */
    return 0;
}
