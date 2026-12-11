/* ROM 0x007C76: print P2 "    TO START" or " TO CONTINUE" at 0x61C846 based on byte A5-0x5D18 via 0x007B1C and 0x001D58. */
#include "gl_auto.h"

/* ROM 0x001D58: print inline NUL-terminated string after jsr into tile RAM at A0 (stride 0x80) and advance return PC. */
static void sGl_001D58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                      /* 0x001D58 movea.l (a7), a1 */

    for (;;) {
        uint8_t ch = rd8(m, a1++);                      /* 0x001D5A move.b (a1)+, d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | ch;
        if (ch == 0u)                                   /* 0x001D5C beq.b $1d66 */
            break;
        wr16(m, r->a[0], (uint16_t)r->d[1]);            /* 0x001D5E move.w d1, (a0) */
        r->a[0] += 0x80u;                               /* 0x001D60..0x001D64 */
    }
    r->d[0] = (a1 + 1u) & ~1u;                          /* 0x001D66..0x001D6A */
    r->a[1] = a1;
    wr32(m, r->a[7], r->d[0]);                          /* 0x001D6E move.l d0, (a7) */
    r->a[7] += 4u;                                      /* 0x001D70 rts */
}

int Gl_007C76(const f3mem_t *m, f3regs_t *r)
{
    uint16_t w = rd16(m, r->a[5] - 0x5D18u);            /* 0x007C7C move.w -$5d18(a5), d0 */

    r->a[0] = 0x0061C846u;                              /* 0x007C76 lea.l $61c846.l, a0 */
    r->d[0] = set_word(r->d[0], w);

    if ((uint8_t)w != 0u) {                             /* 0x007B1C..0x007B1E tst.b d0 ; beq.b $7b36 (no capture reaches it yet, not counted) */
        push_long(m, r, 0x00007B26u);                   /* 0x007B20 jsr $1d58.l */
        sGl_001D58(m, r);
        r->a[7] += 4u;                                  /* 0x007B34 rts */
        return 0;
    }

    push_long(m, r, 0x00007B3Cu);                       /* 0x007B36 jsr $1d58.l */
    sGl_001D58(m, r);
    r->a[7] += 4u;                                      /* 0x007B4A rts */
    return 0;
}
