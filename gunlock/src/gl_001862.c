/* ROM 0x001862: tail of the long-wide RAM test (0x00000000 pattern) when Z=1 at entry, returning via jmp (A1). */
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
            /* 0x00189E bne.b $1890 (no capture reaches it yet, not counted) */
            a2 += 4u;
            match = 0;
            break;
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

int Gl_001862(const f3mem_t *m, f3regs_t *r)
{
    if ((r->sr & 4u) != 0u) {                  /* 0x001862 bne.w $186e */
        r->d[1] = 0u;                          /* 0x001866 moveq #$0, d1 */
        sGl_001892(m, r, 0x0000186Eu);         /* 0x001868..0x00186C lea.l $186e(pc), a6 ; bra.b $1892 */
    }
    r->pc = r->a[1];                           /* 0x00186E jmp (a1) */
    return 0;
}
