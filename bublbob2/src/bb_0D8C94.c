/* ROM 0x0D8C94: the animation/parameter table Ghidra takes for the entry of
 * the third "bubble burst" init 0x0D8CFC (word/count pairs ending
 * 0x0000/0xFFFF). Executed as code it toggles one bit of eight bytes reached
 * through A0-A7 (post-increment, then pre-decrement for the second half, so
 * only A5 keeps a delta: -1) and leaves D0 = 0xFF, then falls through into
 * 0x0D8CFC, which does the real work (palette 0, animation fields, 0x0C95AA,
 * hand-off to 0x01BE54). Capture: abort at the 0x0D8DB8 rts (the (A7)+ toggle
 * corrupts the return address). */
#include "bb_auto.h"

static uint8_t tog(const f3mem_t *m, uint32_t a, unsigned bit)
{
    uint8_t v = (uint8_t)(rd8(m, a) ^ (uint8_t)(1u << (bit & 7u)));

    wr8(m, a, v);
    return v;
}

int Bb_0D8C94(const f3mem_t *m, f3regs_t *r)
{
    tog(m, r->a[4], 8);                                  /* 0x0D8C94 bchg.b #$8,(a4) */
    tog(m, r->a[5], 8);                                  /* 0x0D8C98 */
    tog(m, r->a[6], 8);                                  /* 0x0D8C9C */
    tog(m, r->a[7], 8);                                  /* 0x0D8CA0 */
    tog(m, r->a[0], 8);                                  /* 0x0D8CA4 (a0)+ */
    r->a[0] += 1u;
    tog(m, r->a[1], 8);                                  /* 0x0D8CA8 (a1)+ */
    r->a[1] += 1u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x000000FFu;     /* 0x0D8CAC ori.b #$ff,d0 */
    tog(m, r->a[4], 8);                                  /* 0x0D8CB0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x000000FFu;     /* 0x0D8CB4 */
    tog(m, r->a[2], 3);                                  /* 0x0D8CB8 (a2)+ */
    r->a[2] += 1u;
    tog(m, r->a[3], 3);                                  /* 0x0D8CBC (a3)+ */
    r->a[3] += 1u;
    tog(m, r->a[4], 3);                                  /* 0x0D8CC0 (a4)+ */
    r->a[4] += 1u;
    tog(m, r->a[5], 3);                                  /* 0x0D8CC4 (a5)+ */
    r->a[5] += 1u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x000000FFu;     /* 0x0D8CC8 */
    r->a[4] -= 1u;                                       /* 0x0D8CCC bchg.b #$a,-(a4) */
    tog(m, r->a[4], 10);
    r->a[5] -= 1u;                                       /* 0x0D8CD0 -(a5) */
    tog(m, r->a[5], 10);
    r->a[6] -= 1u;                                       /* 0x0D8CD4 -(a6) */
    tog(m, r->a[6], 10);
    r->a[5] -= 1u;                                       /* 0x0D8CD8 -(a5) */
    tog(m, r->a[5], 10);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x000000FFu;     /* 0x0D8CDC */
    tog(m, r->a[6], 6);                                  /* 0x0D8CE0 (a6)+ */
    r->a[6] += 1u;
    tog(m, r->a[7], 6);                                  /* 0x0D8CE4 (a7)+ */
    r->a[7] += 2u;   /* byte (a7)+ advances A7 by 2 (captured: pre+2 at 0x0D8CE8) */
    r->a[0] -= 1u;                                       /* 0x0D8CE8 -(a0) */
    tog(m, r->a[0], 6);
    r->a[1] -= 1u;                                       /* 0x0D8CEC -(a1) */
    tog(m, r->a[1], 6);
    r->a[2] -= 1u;                                       /* 0x0D8CF0 -(a2) */
    tog(m, r->a[2], 6);
    r->a[3] -= 1u;                                       /* 0x0D8CF4 -(a3) */
    tog(m, r->a[3], 6);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x000000FFu;     /* 0x0D8CF8 */

    /* 0x0D8CFC movem.l d0,-(a7): Bb_0D8CFC keeps the saved D0 in a C local,
     * but here A7 is odd, so this frame straddles the harness' [SP-0x100,SP)
     * window and the write is compared: store it like the ROM does. */
    wr32(m, r->a[7] - 4u, r->d[0]);

    /* 0x0D8CFC: the real init; the captured pair stops on its rts. */
    if (Bb_0D8CFC(m, r) < 0)
        return -1;
    r->a[7] -= 4u;
    return 0;
}
