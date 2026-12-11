/* ROM 0x08281C: cooperative task cycling stage-6 boss palette animations via Gl_002C50 and yielding via Gl_0014F2. */
#include "gl_auto.h"

int Gl_08281C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1, a2, a3;
    uint32_t d3, d4, d5, d6;
    uint16_t d7w;

    for (;;) {
        a1 = 0x000828E2u;                                    /* 0x08281C lea $828e2(pc), a1 */
        a2 = 0x00082D1Au;                                    /* 0x082820 lea $82d1a(pc), a2 */
        d3 = 0u;                                             /* 0x082824 moveq #$0, d3 */
        d4 = 0u;                                             /* 0x082826 moveq #$0, d4 */
        d7w = 3u;                                            /* 0x082828 moveq #$3, d7 */
        a3 = 0x00413008u;                                    /* 0x08282A lea $413008.l, a3 */

        int found = 0;
        do {
            if (rd16(m, a3) == 6u) {                         /* 0x082830 cmpi.w #$6, (a3) ; beq.b $82842 */
                found = 1;
                break;
            }
            a3 += 0x300u;                                    /* 0x082836 adda.l #$300, a3 */
            d7w = (uint16_t)(d7w - 1u);                      /* 0x08283C dbra d7, $82830 */
        } while (d7w != 0xFFFFu);
        if (found)
            break;
        return -1;                                           /* 0x082840 (no capture reaches it yet, not counted) */
    }

    a1 = rd32(m, a3 + 0xC0u);                                /* 0x082842 movea.l $c0(a3), a1 */
    d6 = rd8(m, a3 + 0x78u);                                 /* 0x082846..0x082848 */
    d5 = 5u;                                                 /* 0x08284C moveq #$5, d5 */
    {
        uint16_t w = (uint16_t)(d5 - (uint16_t)d6);          /* 0x08284E sub.w d6, d5 */
        if ((int16_t)w < 0)                                  /* 0x082850 bpl.b $82854 */
            d5 = 0u;                                         /* 0x082852 moveq #$0, d5 */
        else
            d5 = set_word(d5, w);
    }

    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = set_word(0u, d7w);

    r->a[0] = r->a[2];                                       /* 0x082854 movea.l a2, a0 */
    r->d[0] = set_word(r->d[0], 0x46A0u);                    /* 0x082856 move.w #$46a0, d0 */
    r->d[1] = 2u;                                            /* 0x08285A moveq #$2, d1 */
    push_long(m, r, r->d[4]);                                /* 0x08285C movem.l d3-d4, -(a7) */
    push_long(m, r, r->d[3]);
    push_long(m, r, 0x00082866u);                            /* 0x082860 jsr $2c50.l */
    if (Gl_002C50(m, r) < 0)
        return -1;
    r->d[3] = rd32(m, r->a[7]); r->a[7] += 4u;               /* 0x082866 movem.l (a7)+, d3-d4 */
    r->d[4] = rd32(m, r->a[7]); r->a[7] += 4u;

    r->a[0] = r->a[1];                                       /* 0x08286A movea.l a1, a0 */
    r->d[0] = set_word(r->d[0], 0x4684u);                    /* 0x08286C move.w #$4684, d0 */
    r->d[1] = 6u;                                            /* 0x082870 moveq #$6, d1 */
    push_long(m, r, r->d[4]);                                /* 0x082872 movem.l d3-d4, -(a7) */
    push_long(m, r, r->d[3]);
    push_long(m, r, 0x0008287Cu);                            /* 0x082876 jsr $2c50.l */
    if (Gl_002C50(m, r) < 0)
        return -1;
    r->d[3] = rd32(m, r->a[7]); r->a[7] += 4u;               /* 0x08287C movem.l (a7)+, d3-d4 */
    r->d[4] = rd32(m, r->a[7]); r->a[7] += 4u;

    push_word(m, r, 1u);                                     /* 0x082880 move.w #$1, -(a7) */
    push_long(m, r, 0x0008288Au);                            /* 0x082884 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x0008288Au)
        return 0;

    /* 0x08288A.. (no capture reaches past yield, not counted) */
    return -1;
}
