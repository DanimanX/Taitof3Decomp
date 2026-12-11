/* ROM 0x001836: long-wide RAM pattern test (0x00FFFFFF, 0x00555555, 0x00AAAAAA, 0x00000000) over D0 bytes at A2, returning via jmp (A1). */
#include "gl_auto.h"

/* ROM 0x001892: fill and verify D0 bytes at A2 with long pattern D1, strobing 0x4A0000, returning via jmp (A6). */
static int sGl_001892(const f3mem_t *m, f3regs_t *r, uint32_t ret_a6)
{
    uint32_t a2 = r->a[2];
    uint32_t a4 = a2;                          /* 0x001892 movea.l a2, a4 */
    uint32_t d5 = r->d[0];                     /* 0x001894 move.l d0, d5 */
    uint32_t d0 = (r->d[0] >> 2) - 1u;         /* 0x001896..0x001898 lsr.l #2, d0 ; subq.l #1, d0 */
    uint32_t d1 = r->d[1];
    int match = 1;

    for (;;) {
        wr32(m, a2, d1);                       /* 0x00189A move.l d1, (a2) */
        if (rd32(m, a2) != d1) {               /* 0x00189C cmp.l (a2)+, d1 */
            a2 += 4u;
            match = 0;
            break;                             /* 0x00189E bne.b $1890 */
        }
        a2 += 4u;
        wr16(m, 0x004A0000u, 0u);              /* 0x0018A0 clr.w $4a0000.l */
        uint16_t lo = (uint16_t)d0 - 1u;       /* 0x0018A6 dbra d0, $189a */
        d0 = set_word(d0, lo);
        if (lo == 0xFFFFu)
            break;
    }

    if (match) {
        a2 = a4;                               /* 0x0018AA movea.l a4, a2 */
        d0 = d5;                               /* 0x0018AC move.l d5, d0 */
        d5 &= 0xFFFFFF00u;                     /* 0x0018AE clr.b d5 */
    }
    r->a[2] = a2;
    r->a[4] = a4;
    r->a[6] = ret_a6;
    r->d[0] = d0;
    r->d[5] = d5;
    r->pc = ret_a6;                            /* 0x0018B0 jmp (a6) */
    return match;
}

int Gl_001836(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t patterns[4] = { 0x00FFFFFFu, 0x00555555u, 0x00AAAAAAu, 0x00000000u };
    static const uint32_t ret_pcs[4] = { 0x00001842u, 0x00001852u, 0x00001862u, 0x0000186Eu };
    int i;

    for (i = 0; i < 4; i++) {
        r->d[1] = patterns[i];                 /* 0x001836 / 0x001846 / 0x001856 / 0x001866 */
        if (!sGl_001892(m, r, ret_pcs[i])) {   /* 0x00183C..0x00186C */
            break;                             /* 0x001842 / 0x001852 / 0x001862 bne.w $186e (no capture reaches it yet, not counted) */
        }
    }
    r->pc = r->a[1];                           /* 0x00186E jmp (a1) */
    return 0;
}
