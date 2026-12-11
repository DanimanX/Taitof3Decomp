/* ROM 0x001816: tail half of the word-wide RAM test (0xAAAA and 0x0000 patterns) if Z=1 at entry, else branches to jmp (A1). */
#include "gl_auto.h"

/* ROM 0x001870: fill and verify D0 bytes at A2 with word pattern D1, strobing 0x4A0000, returning via jmp (A6). */
static int sGl_001870(const f3mem_t *m, f3regs_t *r, uint32_t ret_a6)
{
    uint32_t a2 = r->a[2];
    uint32_t a4 = a2;                          /* 0x001870 movea.l a2, a4 */
    uint32_t d5 = r->d[0];                     /* 0x001872 move.l d0, d5 */
    uint32_t d0 = (r->d[0] >> 1) - 1u;         /* 0x001874..0x001876 lsr.l #1, d0 ; subq.l #1, d0 */
    uint16_t d1 = (uint16_t)r->d[1];
    int match = 1;

    do {
        wr16(m, a2, d1);                       /* 0x001878 move.w d1, (a2) */
        if (rd16(m, a2) != d1) {               /* 0x00187A cmp.w (a2)+, d1 */
            a2 += 2u;
            match = 0;
            break;                             /* 0x00187C bne.w $1890 */
        }
        a2 += 2u;
        wr16(m, 0x004A0000u, 0u);              /* 0x001880 clr.w $4a0000.l */
        d0 -= 1u;                              /* 0x001886 subq.l #1, d0 */
    } while ((int32_t)d0 >= 0);                /* 0x001888 bpl.b $1878 */

    if (match) {
        a2 = a4;                               /* 0x00188A movea.l a4, a2 */
        d0 = d5;                               /* 0x00188C move.l d5, d0 */
        d5 &= 0xFFFFFF00u;                     /* 0x00188E clr.b d5 */
    }
    r->a[2] = a2;
    r->a[4] = a4;
    r->a[6] = ret_a6;
    r->d[0] = d0;
    r->d[5] = d5;
    r->pc = ret_a6;                            /* 0x001890 jmp (a6) */
    return match;
}

int Gl_001816(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t patterns[2] = { 0xAAAAu, 0x0000u };
    static const uint32_t ret_pcs[2] = { 0x00001824u, 0x00001832u };
    int i;

    if ((r->sr & 4u) != 0u) {                  /* 0x001816 bne.w $1832 */
        for (i = 0; i < 2; i++) {
            r->d[1] = set_word(r->d[1], patterns[i]); /* 0x00181A / 0x001828 */
            if (!sGl_001870(m, r, ret_pcs[i])) {      /* 0x00181E..0x001830 */
                break;                         /* 0x001824 bne.w $1832 (no capture reaches it yet, not counted) */
            }
        }
    }
    r->pc = r->a[1];                           /* 0x001832 jmp (a1) */
    return 0;
}
