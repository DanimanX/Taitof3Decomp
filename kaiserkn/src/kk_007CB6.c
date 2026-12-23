/* ROM 0x007CB6: test mode: load the font colours, print the title and the version of the region, and open the main menu (table 0x007D9C).
 * Entries: 0x007CB6, 0x007D06 (title of region 2), 0x007D66 (after the menu: cold boot). Exits: r->pc = 0x009264 (the menu), 0x0000F2 */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint32_t b) { return (reg & 0xFFFFFF00u) | (b & 0xFFu); }

/* ROM 0x0022B2: print the string after the jsr as words, backwards from A0, and return after it. */
static void print_inline(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = rd32(m, r->a[7]);
    do {
        r->d[6] = set_byte(r->d[6], rd8(m, r->a[1]));
        r->a[1] += 1u;
        if ((r->d[6] & 0xFFu) != 0u) {
            r->a[0] -= 2u;
            wr16(m, r->a[0], (uint16_t)r->d[6]);
        }
    } while ((r->d[6] & 0xFFu) != 0u);
    r->a[1] = (r->a[1] + 1u) & ~1u;
    wr32(m, r->a[7], r->a[1]);
    r->a[7] += 4u;
}

/* TRAP #10: format 0 frame on the supervisor stack (its handler 0x0000EC only replaces the stacked SR, so the
 * RTE stays in supervisor mode). `reset` only pulses the RESET line of the external devices. */
static int trap10(const f3mem_t *m, f3regs_t *r, uint32_t next)
{
    r->a[7] = rd32(m, 0x000000u) - 8u;
    wr32(m, r->a[7] + 2u, next);
    wr16(m, r->a[7] + 6u, 0x00A8u);
    if (Kk_0000EC(m, r) < 0) return -1;
    r->sr = rd16(m, r->a[7]);
    r->a[7] += 8u;
    return 0;
}

int Kk_007CB6(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x007D06u) goto L_007D06;
    if (r->pc == 0x007D66u) {
        if (trap10(m, r, 0x007D68u) < 0) return -1;                  /* 0x007D66 trap #$a */
        r->pc = 0x0000F2u;                                           /* 0x007D68 reset ; 0x007D6A jmp $f2.l */
        return 0;
    }
    push_long(m, r, 0x007CBCu);                                      /* 0x007CB6 jsr $96f9e.l */
    if (Kk_096F9E(m, r) < 0) return -1;
    push_long(m, r, 0x007CC2u);                                      /* 0x007CBC jsr $7c76.l */
    if (Kk_007C76(m, r) < 0) return -1;
    r->a[0] = 0x009442u;                                             /* 0x007CC2 lea.l $9442(pc), a0 */
    r->a[1] = 0x61E300u;                                             /* 0x007CC6 lea.l $61e300.l, a1 */
    r->d[0] = 0x3Fu;                                                 /* 0x007CCC moveq #$3f, d0 */
    do {
        wr32(m, r->a[1], rd32(m, r->a[0]));                          /* 0x007CCE move.l (a0)+, (a1)+ */
        r->a[0] += 4u;
        r->a[1] += 4u;
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));       /* 0x007CD0 dbra d0, $7cce */
    } while ((uint16_t)r->d[0] != 0xFFFFu);
    r->d[6] = set_word(r->d[6], 0x8900u);                            /* 0x007CD4 move.w #$8900, d6 */
    if (rd16(m, 0x1FFFFEu) != 2u) {                                  /* 0x007CD8 cmpi.w #$2, $1ffffe.l ; 0x007CE0 beq.b $7d06 */
        r->a[0] = 0x61C340u;                                         /* 0x007CE2 lea.l $61c340.l, a0 */
        push_long(m, r, 0x007CECu);                                  /* 0x007CE8 jsr $22b2.w ; 0x007D04 bra.b $7d28 */
        print_inline(m, r);
        /* DATA 0x007CEC-0x007D03: "KAISER KNUCKLE  VER 0.0", inline string of the jsr at 0x007CE8 */
    } else {
L_007D06:
        r->a[0] = 0x61C340u;                                         /* 0x007D06 lea.l $61c340.l, a0 */
        push_long(m, r, 0x007D10u);                                  /* 0x007D0C jsr $22b2.w */
        print_inline(m, r);
        /* DATA 0x007D10-0x007D27: "GLOBAL CHAMPION VER 0.0", inline string of the jsr at 0x007D0C */
    }
    r->d[0] = rd8(m, r->a[5] + 0x315Eu);                             /* 0x007D28 moveq #$0, d0 ; 0x007D2A move.b $315e(a5), d0 */
    wr16(m, r->a[0] + 4u, (uint16_t)(rd16(m, r->a[0] + 4u) + r->d[0])); /* 0x007D2E add.w d0, $4(a0) */
    r->d[0] = rd8(m, r->a[5] + 0x315Fu);                             /* 0x007D32 move.b $315f(a5), d0 */
    wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) + r->d[0]));        /* 0x007D36 add.w d0, (a0) */
    wr16(m, r->a[5] + 0x27DAu, 1u);                                  /* 0x007D38 move.w #$1, $27da(a5) */
    r->d[0] = set_word(r->d[0], rd16(m, 0x1FFFFEu));                 /* 0x007D3E move.w $1ffffe.l, d0 */
    r->d[6] = set_byte(r->d[6], rd8(m, 0x007D98u + (uint32_t)(int16_t)r->d[0])); /* 0x007D44 move.b $7d98(pc, d0.w), d6: " JAO" */
    r->a[0] -= 2u;                                                   /* 0x007D48 move.w d6, -(a0) */
    wr16(m, r->a[0], (uint16_t)r->d[6]);
    r->a[0] = 0x61C23Au;                                             /* 0x007D4A lea.l $61c23a.l, a0 */
    r->a[1] = 0x00C4C8u;                                             /* 0x007D50 lea.l $c4c8(pc), a1 */
    push_long(m, r, 0x007D58u);                                      /* 0x007D54 jsr $22ca.w */
    if (Kk_0022CA(m, r) < 0) return -1;
    r->a[0] = 0x61CEC6u;                                             /* 0x007D58 lea.l $61cec6.l, a0 */
    r->a[1] = 0x007D9Cu;                                             /* 0x007D5E lea.l $7d9c(pc), a1 */
    push_long(m, r, 0x007D66u);                                      /* 0x007D62 jsr $9264(pc) */
    r->pc = 0x009264u;
    return 0;
}
