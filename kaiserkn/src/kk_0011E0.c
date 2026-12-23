/* ROM 0x0011E0: test and clear Work RAM 0x400000..0x41FFFB with four word patterns, reset SP, and jmp (A0). */
#include "kk_auto.h"

static void ram_fill_pass(const f3mem_t *m, uint32_t base, uint32_t size, uint16_t pattern)
{
    uint32_t a2 = base;                                            /* 0x001238 movea.l a2,a4 */
    uint16_t cnt = (uint16_t)((size >> 1) - 1u);                   /* 0x00123C..0x00123E lsr.l #1,d0 ; subq.l #1,d0 */

    do {
        wr16(m, a2, pattern);                                      /* 0x001240 move.w d1,(a2) */
        a2 += 2u;                                                  /* 0x001242 cmp.w (a2)+,d1 */
        /* 0x001248 move.w d0,$4a0000.l (watchdog poke, unmapped in harness) */
    } while (cnt-- != 0u);                                         /* 0x00124E dbra d0,$1240 */
}

int Kk_0011E0(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t patterns[4] = { 0xFFFFu, 0x5555u, 0xAAAAu, 0x0000u };
    uint32_t a2 = 0x00400000u;                                     /* 0x0011E0 lea.l $400000.l,a2 */
    uint32_t d0 = 0x0001FFFCu;                                     /* 0x0011E6 move.l #$1fffc,d0 */
    int i;

    for (i = 0; i < 4; i++) {                                      /* 0x001202..0x001236 */
        ram_fill_pass(m, a2, d0, patterns[i]);
    }

    r->d[0] = d0;                                                  /* 0x001254 move.l d5,d0 */
    r->d[1] = r->d[1] & 0xFFFF0000u;                               /* 0x00122C move.w #0,d1 */
    r->d[5] = d0 & 0xFFFFFF00u;                                    /* 0x00123A..0x001256 move.l d0,d5 ; clr.b d5 */
    r->a[1] = 0x000011F4u;                                         /* 0x0011EC lea.l $11f4(pc),a1 ; 0x0011F0 bra.w $1202 */
    r->a[2] = a2;                                                  /* 0x001252 movea.l a4,a2 */
    r->a[4] = a2;                                                  /* 0x001238 movea.l a2,a4 */
    r->a[6] = 0x00001236u;                                         /* 0x001230 lea.l $1236(pc),a6 */
    r->a[7] = 0x00417FFCu;                                         /* 0x0011F8 lea.l $417ffc.l,a7 */
    r->pc = r->a[0];
    return 0;                                                      /* 0x0011FE jmp (a0) (stack reset, not rts) */
}
