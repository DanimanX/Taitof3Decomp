/* ROM 0x0C9380: run the round/hud/hurry-up update sequence: 0x0C9392,
 * 0x0C960C, the four 0x0BFD14 slots at A5-0x43B8 (0x0C9720), and the hurry-up
 * timer/music trigger (0x0C9A3A).
 * Stack fix: h_0C9720 omitted the 0x0C9720 movem.l d0-d5/a0-a4/a6,-(a7) save. */
#include "bb_auto.h"

#define SX(x) ((uint32_t)(int32_t)(int16_t)(uint16_t)(x))

/* ROM 0x0C9720: tick up to 4 active objects at A5-0x43B8 (0x40 apart) via 0x0BFD14. */
static int h_0C9720(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a0 = r->a[5] - 0x43B8u; /* 0x0C9720-0x0C9724 */
    int i;

    push_movem(m, r, 0x5F3Fu);                 /* 0x0C9720 movem.l d0-d5/a0-a4/a6,-(a7) */
    for (i = 3; i >= 0; i--) {                 /* 0x0C972E moveq #3,d0 ... dbra */
        if (rd8(m, a0) & 0x80u) {              /* 0x0C9730 btst #7,(a0) */
            /* 0x0C9736 (no capture reaches it yet, not counted) */
            return -1;
        }
        a0 += 0x40u;                           /* 0x0C9742 */
    }
    r->d[0] = rd32(m, r->a[7] + 0u);           /* 0x0C974A movem.l (a7)+,d0-d5/a0-a4/a6 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    r->a[0] = rd32(m, r->a[7] + 0x18u);
    r->a[1] = rd32(m, r->a[7] + 0x1Cu);
    r->a[2] = rd32(m, r->a[7] + 0x20u);
    r->a[3] = rd32(m, r->a[7] + 0x24u);
    r->a[4] = rd32(m, r->a[7] + 0x28u);
    r->a[6] = rd32(m, r->a[7] + 0x2Cu);
    r->a[7] = sp + 4u;                         /* 0x0C974E-0x0C9750 rts */
    return 0;
}

/* ROM 0x0C9A3A: hurry-up / round-timer music & prompt trigger. */
static int h_0C9A3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7], sv0 = r->d[0];
    uint16_t d0, t;

    wr32(m, sp - 4u, sv0);                     /* 0x0C9A3A movem.l d0,-(a7) */
    r->a[7] = sp - 4u;
    if (rd8(m, a5 + 0x6CF3u) != 0u)            /* 0x0C9A3E */
        goto L_0C9B16;
    if (!(rd8(m, a5 + 0x6EC5u) & 0x01u))       /* 0x0C9A46 */
        goto L_0C9B26;
    t = (uint16_t)(rd16(m, a5 + 0x6EC6u) - 1u); /* 0x0C9A50 subq.w #1 */
    wr16(m, a5 + 0x6EC6u, t);
    if (!(t & 0x8000u))                        /* 0x0C9A54 bpl */
        goto L_0C9B26;

    /* 0x0C9A58 (no capture reaches it yet, not counted) */
    d0 = rd16(m, a5 + 0x00F8u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (d0 != rd16(m, a5 + 0x01E2u)) {
        if (rd8(m, a5 + 0x6ED5u) == 0u) {
            if (rd8(m, a5 + 0x021Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u) {
                wr16(m, a5 + 0x20C8u, rd16(m, a5 + 0x01E6u));
                push_long(m, r, 0x000C9B0Au);
                if (Bb_045B5C(m, r) < 0) return -1;
            }
            wr16(m, a5 + 0x2286u, 4u);
            wr16(m, a5 + 0x2284u, rd16(m, a5 + 0x01EAu));
        }
        goto L_0C9B16;
    }

    d0 = rd16(m, a5 + 0x00F6u);
    d0 = rd16(m, 0x000C9B2Cu + SX(d0) * 2u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (rd8(m, a5 + 0x021Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u) {
        wr16(m, a5 + 0x20C8u, 0xFFFFu);
        push_long(m, r, 0x000C9A8Au);
        if (Bb_045B5C(m, r) < 0) return -1;
    }
    if (rd16(m, a5 + 0x6ED8u) == 0u) {
        if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x021Cu) == 0u ||
            rd8(m, a5 - 0x326Bu) == 2u || d0 == 0x8Bu) {
            wr16(m, a5 - 0x32B4u, d0);
            push_word(m, r, d0);
            push_long(m, r, 0x000C9ABCu);
            if (Bb_0F42E6(m, r) < 0) return -1;
            r->a[7] += 2u;
        }
        wr16(m, a5 + 0x20C4u, rd16(m, a5 + 0x21D8u));
    } else if (rd16(m, a5 + 0x00F6u) != 0x10u) {
        if (rd8(m, a5 + 0x021Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u) {
            wr16(m, a5 + 0x20C8u, 0x9Cu);
            push_long(m, r, 0x000C9AE8u);
            if (Bb_045B5C(m, r) < 0) return -1;
        }
    }

L_0C9B16:
    wr8(m, a5 + 0x6ED5u, 0u);                  /* 0x0C9B16 */
    wr16(m, a5 + 0x6EC6u, 0x00F0u);            /* 0x0C9B1A */
    wr8(m, a5 + 0x6EC5u, (uint8_t)(rd8(m, a5 + 0x6EC5u) & ~0x01u)); /* 0x0C9B20 */
L_0C9B26:
    r->d[0] = sv0;                             /* 0x0C9B26 movem.l (a7)+,d0 */
    r->a[7] = sp + 4u;                         /* 0x0C9B2A rts */
    return 0;
}

int Bb_0C9380(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000C9384u);              /* 0x0C9380 bsr.w 0x0C9392 */
    if (Bb_0C9392(m, r) < 0) return -1;
    push_long(m, r, 0x000C9388u);              /* 0x0C9384 bsr.w 0x0C960C */
    if (Bb_0C960C(m, r) < 0) return -1;
    push_long(m, r, 0x000C938Cu);              /* 0x0C9388 bsr.w 0x0C9720 */
    if (h_0C9720(m, r) < 0) return -1;
    push_long(m, r, 0x000C9390u);              /* 0x0C938C bsr.w 0x0C9A3A */
    if (h_0C9A3A(m, r) < 0) return -1;
    r->a[7] += 4u;                             /* 0x0C9390 rts */
    return 0;
}
