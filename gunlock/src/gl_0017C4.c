/* ROM 0x0017C4: boot RAM test of Work RAM (0x400000..0x41FFFF word) and Palette RAM (0x440000..0x447FFF long), resetting SP to 0x41FFFC and returning via jmp (A0). */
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

/* ROM 0x0017FE: word-wide RAM pattern test (0xFFFF, 0x5555, 0xAAAA, 0x0000) over D0 bytes at A2, returning via jmp (A1). */
static int sGl_0017FE(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t patterns[4] = { 0xFFFFu, 0x5555u, 0xAAAAu, 0x0000u };
    static const uint32_t ret_pcs[4] = { 0x00001808u, 0x00001816u, 0x00001824u, 0x00001832u };
    int i;

    for (i = 0; i < 4; i++) {
        r->d[1] = set_word(r->d[1], patterns[i]); /* 0x0017FE / 0x00180C / 0x00181A / 0x001828 */
        if (!sGl_001870(m, r, ret_pcs[i])) {      /* 0x001802..0x001830 */
            r->pc = r->a[1];                      /* 0x001832 jmp (a1) (no capture reaches it yet, not counted) */
            return 0;
        }
    }
    r->pc = r->a[1];                              /* 0x001832 jmp (a1) */
    return 1;
}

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

/* ROM 0x001836: long-wide RAM pattern test (0x00FFFFFF, 0x00555555, 0x00AAAAAA, 0x00000000) over D0 bytes at A2, returning via jmp (A1). */
static int sGl_001836(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t patterns[4] = { 0x00FFFFFFu, 0x00555555u, 0x00AAAAAAu, 0x00000000u };
    static const uint32_t ret_pcs[4] = { 0x00001842u, 0x00001852u, 0x00001862u, 0x0000186Eu };
    int i;

    for (i = 0; i < 4; i++) {
        r->d[1] = patterns[i];                 /* 0x001836 / 0x001846 / 0x001856 / 0x001866 */
        if (!sGl_001892(m, r, ret_pcs[i])) {   /* 0x00183C..0x00186C */
            r->pc = r->a[1];                   /* 0x00186E jmp (a1) (no capture reaches it yet, not counted) */
            return 0;
        }
    }
    r->pc = r->a[1];                           /* 0x00186E jmp (a1) */
    return 1;
}

int Gl_0017C4(const f3mem_t *m, f3regs_t *r)
{
    r->a[2] = 0x00400000u;                     /* 0x0017C4 lea.l $400000.l, a2 */
    r->d[0] = 0x00020000u;                     /* 0x0017CA move.l #$20000, d0 */
    r->a[1] = 0x000017D8u;                     /* 0x0017D0 lea.l $17d8(pc), a1 */
    if (!sGl_0017FE(m, r)) {                   /* 0x0017D4 bra.w $17fe */
        return -1;                             /* 0x0017D8 bne.w $18b2 (halt loop, no capture reaches it yet, not counted) */
    }

    r->a[7] = 0x0041FFFCu;                     /* 0x0017DC lea.l $41fffc.l, a7 */
    r->a[2] = 0x00440000u;                     /* 0x0017E2 lea.l $440000.l, a2 */
    r->d[0] = 0x00008000u;                     /* 0x0017E8 move.l #$8000, d0 */
    r->a[1] = 0x000017F6u;                     /* 0x0017EE lea.l $17f6(pc), a1 */
    if (!sGl_001836(m, r)) {                   /* 0x0017F2 bra.w $1836 */
        return -1;                             /* 0x0017F6 bne.w $18da (halt loop, no capture reaches it yet, not counted) */
    }

    r->pc = r->a[0];                           /* 0x0017FA jmp (a0) */
    return 0;
}
