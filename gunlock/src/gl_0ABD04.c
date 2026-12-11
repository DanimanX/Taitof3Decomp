/* ROM 0x0ABD04: Draw Japanese copyright text lines to tilemap at 0x61C10A and 0x61C286 via 0x001D58. */
#include "gl_auto.h"

/* ROM 0x001D58: Write inline null-terminated string at return address to tilemap A0 (step 0x80) and advance return address past string (even-aligned). */
static int sGl_001D58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                 /* 0x001D58 movea.l (a7), a1 */
    uint32_t a0 = r->a[0];
    uint32_t d0;

    for (;;) {
        uint8_t ch = rd8(m, a1++);                  /* 0x001D5A move.b (a1)+, d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | ch;
        if (ch == 0u)                               /* 0x001D5C beq.b $1d66 */
            break;
        wr16(m, a0, (uint16_t)r->d[1]);             /* 0x001D5E move.w d1, (a0) */
        a0 += 0x80u;                                /* 0x001D60 lea.l $80(a0), a0 */
    }

    d0 = (a1 + 1u) & ~1u;                           /* 0x001D66..0x001D6A move.l a1,d0 ; addq.l #1,d0 ; bclr #0,d0 */
    wr32(m, r->a[7], d0);                           /* 0x001D6E move.l d0, (a7) */
    r->d[0] = d0;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x001D70 rts */
    return 0;
}

int Gl_0ABD04(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x0061C10Au;                          /* 0x0ABD04 lea.l $61c10a.l, a0 */
    push_long(m, r, 0x000ABD10u);                   /* 0x0ABD0A jsr $1d58.l */
    sGl_001D58(m, r);

    /* Fall through to 0x0ABD2A */
    r->a[0] = 0x0061C286u;                          /* 0x0ABD2A lea.l $61c286.l, a0 */
    push_long(m, r, 0x000ABD36u);                   /* 0x0ABD30 jsr $1d58.l */
    sGl_001D58(m, r);

    r->a[7] += 4u;                                  /* 0x0ABD4A rts */
    return 0;
}
