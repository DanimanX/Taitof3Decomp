/* ROM 0x00120C: (continuation inside 0x001200 RAM test) when Z=1 (SR bit 2), run fill/verify passes at A2 of D0 bytes with 0x5555, 0xAAAA, and 0x0000, then jmp (A1). */
#include "kk_auto.h"

static int ram_test_pass_00120C(const f3mem_t *m, f3regs_t *r, uint16_t pattern, uint32_t next_a6)
{
    uint32_t a2, a4, d0, d5;

    r->d[1] = set_word(r->d[1], pattern);                          /* 0x001210/0x00121E/0x00122C move.w #pattern,d1 */
    r->a[6] = next_a6;                                             /* 0x001214/0x001222/0x001230 lea.l next(pc),a6 */

    a4 = r->a[2];                                                  /* 0x001238 movea.l a2,a4 */
    a2 = a4;
    r->a[4] = a4;
    d5 = r->d[0];                                                  /* 0x00123A move.l d0,d5 */
    d0 = (d5 >> 1) - 1u;                                           /* 0x00123C..0x00123E lsr.l #$1,d0 ; subq.l #$1,d0 */

    for (;;) {
        uint16_t d0w;
        wr16(m, a2, pattern);                                      /* 0x001240 move.w d1,(a2) */
        if (rd16(m, a2) != pattern) {                              /* 0x001242..0x001244 cmp.w (a2)+,d1 ; bne.w $1258 */
            /* 0x001244 (not run in this copy, not counted here: validated in another file) */
            r->a[2] = a2 + 2u;
            r->d[0] = d0;
            r->d[5] = d5;
            return 0;                                              /* 0x001258 jmp (a6) -> bne.w $1236 -> jmp (a1) */
        }
        a2 += 2u;
        /* 0x001248 move.w d0,$4a0000.l (watchdog poke, unmapped in harness) */
        d0w = (uint16_t)((uint16_t)d0 - 1u);                       /* 0x00124E dbra d0,$1240 */
        d0 = set_word(d0, d0w);
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->a[2] = a4;                                                  /* 0x001252 movea.l a4,a2 */
    r->d[0] = d5;                                                  /* 0x001254 move.l d5,d0 */
    r->d[5] = d5 & 0xFFFFFF00u;                                    /* 0x001256 clr.b d5 */
    return 1;                                                      /* 0x001258 jmp (a6) with Z=1 */
}

/* ROM 0x001200: the same RAM test as a subroutine (jsr, not the lea.l $11f4(pc),a1 of 0x0011EC), with the 0xFFFF pass first.
 * No branch, jsr or pointer of the ROM goes to it (dead code, the capture enters there by injection). */
static int sKk_001200(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = rd32(m, r->a[7]);                                    /* 0x001200 movea.l (a7)+, a1 */
    r->a[7] += 4u;
    r->pc = r->a[1];                                               /* every way out ends in 0x001236 jmp (a1) */
    return ram_test_pass_00120C(m, r, 0xFFFFu, 0x0000120Cu);       /* 0x001202 move.w #$ffff, d1 ; 0x001206 lea.l $120c(pc), a6 ; 0x00120A bra.b $1238 */
}

int Kk_00120C(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00001200u) {
        if (!sKk_001200(m, r)) return 0;
        r->sr |= 4u;                                               /* 0x001256 clr.b d5: Z set for the bne.w at 0x00120C */
    }
    r->pc = r->a[1];                                               /* every way out ends in 0x001236 jmp (a1) */
    if ((r->sr & 4u) == 0u) {                                      /* 0x00120C bne.w $1236 */
        return 0;                                                  /* 0x001236 jmp (a1) (stack untouched) */
    }
    if (!ram_test_pass_00120C(m, r, 0x5555u, 0x0000121Au)) {       /* 0x001210..0x001218 */
        return 0;                                                  /* 0x00121A bne.w $1236 -> jmp (a1) */
    }
    if (!ram_test_pass_00120C(m, r, 0xAAAAu, 0x00001228u)) {       /* 0x00121E..0x001226 */
        return 0;                                                  /* 0x001228 bne.w $1236 -> jmp (a1) */
    }
    (void)ram_test_pass_00120C(m, r, 0x0000u, 0x00001236u);        /* 0x00122C..0x001234 */
    return 0;                                                      /* 0x001236 jmp (a1) (stack untouched) */
}
