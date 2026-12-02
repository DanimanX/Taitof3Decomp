/* ROM 0x01D332: bubble-chain bonus of both players (records A5-0x36B8, 0x80
 * apart): when the "chain running" byte A5+0x228+p drops (A5+0x224+p clear
 * while A5+0x228+p is set) the chain length A5+0x22C+p (cleared) pays off:
 * 2 or more spawn the bonus sparkle 0x0A9F54 (length-2) at the player,
 * 3 or more play the chain sound 0x11/0x31 and add length-2 (one more with
 * both players at state 0x202) to the extend counter A5+0x48F; a single
 * pop (not 0) plays 0x03/0x23. A5+0x228+p takes A5+0x224+p afterwards. */
#include "bb_auto.h"

static int sound(const f3mem_t *m, f3regs_t *r, uint16_t n, uint32_t ret)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 + 0x21Cu) != 0u && rd8(m, a5 - 0x326Bu) != 2u)
        return 0;
    r->a[7] -= 2u; wr16(m, r->a[7], n);
    push_long(m, r, ret);                      /* jsr 0x0F42E6 */
    Bb_0F42E6(m, r);
    r->a[7] += 2u;
    return 1;
}

int Bb_01D332(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = a5 + 0x224u, a1 = a5 + 0x228u, a2 = a5 + 0x22Cu, a6 = a5 - 0x36B8u;
    int p;

    r->d[0] = 0u;                              /* 0x01D342 */
    for (p = 1; p >= 0; p--) {                 /* 0x01D344 moveq #1,d1 ... dbra */
        r->d[1] = (uint32_t)p;                 /* moveq clears the high word */
        r->a[6] = a6;
        if (rd8(m, a0) == 0u && rd8(m, a1) != 0u) { /* 0x01D346 / 0x01D34C */
            uint8_t d0 = rd8(m, a2), d2 = d0;  /* 0x01D352-0x01D358 */

            wr8(m, a2, 0u);                    /* 0x01D354 */
            r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
            d0 = (uint8_t)(d0 - 2u);           /* 0x01D35A subq.b #2 ; bmi */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
            if (!(d0 & 0x80u)) {
                r->a[0] = a0; r->a[1] = a1; r->a[2] = a2;
                r->a[7] -= 2u; wr16(m, r->a[7], rd16(m, a6 + 0x7Au)); /* 0x01D35E */
                r->a[7] -= 2u; wr16(m, r->a[7], (uint16_t)r->d[0]);   /* 0x01D362 */
                r->a[7] -= 2u; wr16(m, r->a[7], rd16(m, a6 + 6u));    /* 0x01D364 */
                r->a[7] -= 2u; wr16(m, r->a[7], rd16(m, a6 + 0x0Au)); /* 0x01D368 */
                push_long(m, r, 0x0001D372u);  /* 0x01D36C jsr 0x0A9F54 */
                if (Bb_0A9F54(m, r) < 0)
                    return -1;
                r->a[7] += 8u;                 /* 0x01D372 */
            }
            d2 = (uint8_t)r->d[2];
            if (!((uint8_t)(d2 - 3u) & 0x80u)) { /* 0x01D376 subq.b #3 ; bmi */
                uint32_t v = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(d2 - 3u);

                r->d[2] = v;
                sound(m, r, rd16(m, a6 + 0x7Au) == 0u ? 0x11u : 0x31u,
                      0x0001D39Eu);    /* 0x01D37A-0x01D39E */
                if (rd16(m, a5 - 0x3280u) == 0x0202u) /* 0x01D3A0 */
                    v += 1u;                   /* 0x01D3A8 addq.l #1 */
                v += 1u;                       /* 0x01D3AA */
                r->d[2] = v;
                wr8(m, a5 + 0x48Fu, (uint8_t)(rd8(m, a5 + 0x48Fu) + (uint8_t)v)); /* 0x01D3AC */
            } else {
                r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(d2 - 3u);
                if ((uint8_t)(d2 - 3u) != 0xFDu) /* 0x01D3B2 */
                    sound(m, r, rd16(m, a6 + 0x7Au) == 0u ? 0x03u : 0x23u, 0x0001D3DCu); /* 0x01D3B8-0x01D3DC */
            }
        }
        a2 += 1u;                              /* 0x01D3DE */
        wr8(m, a1, rd8(m, a0)); a1++; a0++;    /* 0x01D3E2 move.b (a0)+,(a1)+ */
        a6 += 0x80u;                           /* 0x01D3E4 */
    }
    r->d[1] = 0x0000FFFFu;
    r->a[0] = a0; r->a[1] = a1; r->a[2] = a2; r->a[6] = a6;
    r->a[7] += 4u;                             /* 0x01D3EC rts */
    return 0;
}

/* 0x0A9F54 (no capture reaches it yet, not counted): chain bonus sparkle;
 * not translated yet */
int Bb_0A9F54(const f3mem_t *m, f3regs_t *r)
{
    (void)m; (void)r;
    return -1;
}
