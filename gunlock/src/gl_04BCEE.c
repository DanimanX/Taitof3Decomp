/* ROM 0x04BCEE: advance explosion animation frame timer +0x60/+0x62, update Z depth +0x10, and draw via 0x029BD8. */
#include "gl_auto.h"

int Gl_04BCEE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    w = (uint16_t)(rd16(m, a4 + 0x60u) - 1u);                           /* 0x04BCEE subq.w #$1, $60(a4) */
    wr16(m, a4 + 0x60u, w);
    if ((int16_t)w < 0) {                                               /* 0x04BCF2 bpl.b $4bd0c */
        r->a[0] = rd32(m, a4 + 0x68u);                                  /* 0x04BCF4 movea.l $68(a4), a0 */
        w = (uint16_t)(rd16(m, a4 + 0x62u) + 1u);                       /* 0x04BCF8..0x04BCFC */
        r->d[0] = set_word(r->d[0], w);
        if (w > rd16(m, r->a[0])) {                                     /* 0x04BCFE cmp.w (a0), d0 ; 0x04BD00 bhi.b $4bd46 */
            wr16(m, a4, 0u);                                            /* 0x04BD46 clr.w (a4) */
            r->a[7] += 4u;                                              /* 0x04BD48 rts */
            return 0;
        }
        wr16(m, a4 + 0x62u, w);                                         /* 0x04BD02 */
        wr16(m, a4 + 0x60u, rd16(m, r->a[0] + (uint32_t)((int32_t)(int16_t)w * 2))); /* 0x04BD06 */
    }

    r->d[0] = rd32(m, a4 + 0x08u);                                      /* 0x04BD0C movem.l $8(a4), d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[1] -= rd32(m, r->a[5] - 0x2964u);                              /* 0x04BD12 sub.l -$2964(a5), d1 */
    if (r->d[2] != 0x0001DF00u) {                                       /* 0x04BD16..0x04BD1C */
        r->d[2] += rd32(m, r->a[5] - 0x3CFCu);                          /* 0x04BD1E */
        if (r->d[2] > 0x0001DF00u)                                      /* 0x04BD22..0x04BD28 */
            r->d[2] = 0x0001DF00u;                                      /* 0x04BD2A */
        wr32(m, a4 + 0x10u, r->d[2]);                                   /* 0x04BD30 */
    }

    r->d[3] = 0x0000000Au;                                              /* 0x04BD34 moveq #$a, d3 */
    w = (uint16_t)(rd16(m, a4 + 0x62u) - 1u);                           /* 0x04BD36..0x04BD3A */
    r->d[5] = set_word(r->d[5], w);
    r->a[0] = rd32(m, a4 + 0x64u);                                      /* 0x04BD3C movea.l $64(a4), a0 */
    return Gl_029BD8(m, r);                                             /* 0x04BD40 jmp $29bd8.l */
}
