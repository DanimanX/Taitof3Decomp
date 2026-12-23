/* ROM 0x0009D2: tilt switch. While bit 0 of input port 0x4A0002 is low and the game has enabled the
 * check (0x411398), stop the game: TRAP #10 (supervisor mode, interrupts off), silence and clear
 * everything, print "TILT" and fall into the delay + RESET at 0x000A34.
 * Entries: 0x0009D2, and 0x0009DC (after the port test, used to capture the tilt path).
 * Also 0x000A3A: the end of the delay, then RESET and cold boot (exit r->pc = 0x0000F2).
 * Exits: rts, or r->pc = 0x000A34 (never returns). */
#include "kk_auto.h"

/* ROM 0x0022B2: print the string after the jsr as words, backwards from A0, and return after it. */
static void print_inline(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = rd32(m, r->a[7]);
    do {
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, r->a[1]);
        r->a[1] += 1u;
        if ((r->d[6] & 0xFFu) != 0u) {
            r->a[0] -= 2u;
            wr16(m, r->a[0], (uint16_t)r->d[6]);
        }
    } while ((r->d[6] & 0xFFu) != 0u);
    r->a[1] = (r->a[1] + 1u) & ~1u;
    wr32(m, r->a[7], r->a[1]);
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
}

/* ROM 0x00041A: line RAM setup (same routine as init_line_ram in kk_0001C8.c). */
static int init_line_ram(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x000488u;                          /* 0x00041A lea.l $488(pc), a0 */
    /* DATA 0x000488-0x0004C7: line RAM table, 8 rows of 4 words read by the four move.w (a0)+, d0 at 0x000436-0x000442 */
    r->a[1] = 0x624000u;
    r->d[3] = 7u;
    r->d[0] = rd8(m, r->a[5] - 0x7EFAu) ? 2u : 0x3Eu;
    r->a[1] += r->d[0];
    wr16(m, r->a[5] - 0x7EF8u, (uint16_t)r->d[0]);
    for (unsigned bank = 0; bank < 8u; ++bank) {
        for (unsigned i = 0; i < 4u; ++i) {
            r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));
            r->a[0] += 2u;
            push_long(m, r, 0x00043Au + 4u * i);
            if (Kk_000478(m, r) < 0) return -1;
        }
        r->a[1] += 0x800u;
    }
    r->a[1] = 0x620000u;
    r->d[0] = set_word(r->d[0], 0x100Fu);
    for (unsigned block = 0; block < 8u; ++block) {
        for (unsigned i = 0; i < 256u; ++i) {
            wr16(m, r->a[1], (uint16_t)r->d[0]);
            r->a[1] += 2u;
        }
        r->d[2] = (r->d[2] >> 4) | (r->d[2] << 28);
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x400u));
    }
    r->d[1] = set_word(r->d[1], 0xFFFFu);
    r->d[3] = 0xFFFFu;
    wr16(m, 0x626000u, 0x800u);
    r->a[7] += 4u;
    return 0;
}

int Kk_0009D2(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x000A34u) {
        r->d[0] = 0x007A1200u;                    /* 0x000A34 move.l #$7a1200, d0: length of the delay */
        r->pc = 0x000A3Au;
        return 0;
    }
    if (r->pc == 0x000A3Au) {
        do {
            r->d[0] -= 1u;                        /* 0x000A3A subq.l #$1, d0 */
        } while (r->d[0] != 0u);                  /* 0x000A3C bne.b $a3a */
        /* `reset` only pulses the RESET line of the external devices: no RAM or register changes */
        r->pc = 0x0000F2u;                        /* 0x000A3E reset ; 0x000A40 jmp $f2.l */
        return 0;
    }
    if (r->pc != 0x0009DCu) {
        if ((rd8(m, 0x4A0002u) & 1u) != 0u) {     /* 0x0009D2 btst.b #0,$4a0002 */
            r->a[7] += 4u;                        /* 0x0009DA bne $9d0 ; 0x0009D0 rts */
            return 0;
        }
    }
    if (rd8(m, 0x411398u) == 0u) {                /* 0x0009DC tst.b $411398 */
        r->pc = rd32(m, r->a[7]);
        r->a[7] += 4u;                            /* 0x0009E2 beq $9d0 ; rts */
        return 0;
    }
    /* TRAP #10: format 0 frame on the supervisor stack, which is empty here (reset SSP 0x417FFC);
     * its handler 0x0000EC only replaces the stacked SR, so the RTE stays in supervisor mode */
    r->a[7] = rd32(m, 0x000000u) - 8u;            /* 0x0009E4 trap #$a */
    wr32(m, r->a[7] + 2u, 0x0009E6u);
    wr16(m, r->a[7] + 6u, 0x00A8u);
    if (Kk_0000EC(m, r) < 0) return -1;
    r->sr = rd16(m, r->a[7]);
    r->a[7] += 8u;
    r->sr |= 0x0700u;                             /* 0x0009E6 ori.w #$700,sr */
    wr8(m, 0x4A0004u, 0u);                        /* 0x0009EA clr.b $4a0004 */
    wr8(m, 0x4A0014u, 0u);                        /* 0x0009F0 clr.b $4a0014 */
    push_long(m, r, 0x0009FAu);                   /* 0x0009F6 jsr $2640(pc): clear the playfields and the text layer */
    if (Kk_002640(m, r) < 0) return -1;
    push_long(m, r, 0x0009FEu);                   /* 0x0009FA jsr $26ba(pc) */
    if (Kk_0026BA(m, r) < 0) return -1;
    push_long(m, r, 0x000A04u);                   /* 0x0009FE jsr $9762c.l: tell the serial link */
    if (Kk_09762C(m, r) < 0) return -1;
    r->d[0] = 0xFu;                               /* 0x000A04 */
    r->d[1] = set_word(r->d[1], 0xFFF0u);         /* 0x000A06 */
    r->a[0] = 0x440020u;                          /* 0x000A0A: palette 1 */
    do {
        wr16(m, r->a[0], (uint16_t)r->d[1]);      /* 0x000A10 move.w d1,(a0)+ */
        r->a[0] += 2u;
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));
    } while ((uint16_t)r->d[0] != 0xFFFFu);       /* 0x000A12 dbra d0,$a10 */
    wr16(m, 0x440030u, 0u);                       /* 0x000A16 */
    push_long(m, r, 0x000A20u);                   /* 0x000A1C jsr $41a.w */
    if (init_line_ram(m, r) < 0) return -1;
    r->d[6] = set_word(r->d[6], 0x8300u);         /* 0x000A20 */
    r->a[0] = 0x61C7ACu;                          /* 0x000A24 */
    push_long(m, r, 0x000A2Eu);                   /* 0x000A2A jsr $22b2.w */
    print_inline(m, r);
    /* DATA 0x000A2E-0x000A33: "TILT\0" + pad byte FF, the inline string of the jsr $22b2 (bytes 54 49 4C 54 00 FF) */
    return 0;                                     /* r->pc = 0x000A34 */
}
