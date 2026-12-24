/* ROM 0x00434A: entry branch into the round-start task at 0x0043A4; segment from the entry to its first yield at 0x00458E. */
#include "kk_auto.h"

static int call(const f3mem_t *m, f3regs_t *r, uint32_t ret,
                int (*routine)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, ret);
    return routine(m, r);
}

static int call_word(const f3mem_t *m, f3regs_t *r, uint16_t arg, uint32_t ret,
                     int (*routine)(const f3mem_t *, f3regs_t *))
{
    push_word(m, r, arg);
    int status = call(m, r, ret, routine);
    r->a[7] += 2u;
    return status;
}

int Kk_00434A(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc != 0x00434Au) {
        return -1;
    }
    const uint32_t a5 = r->a[5];                                   /* 0x00434A bra.b $43a4 */

    wr8(m, a5 + 0x139Au, 0u);                                      /* 0x0043A4 sf.b */
    wr16(m, a5 + 0x13A4u, 0u);                                     /* 0x0043A8 */
    r->a[0] = a5 + 0x31CCu;                                        /* 0x0043AC */
    r->a[1] = a5 + 0x33CCu;                                        /* 0x0043B0 */
    wr16(m, r->a[0] + 0xE4u, 0u);                                  /* 0x0043B4 */
    wr16(m, r->a[1] + 0xE4u, 0u);                                  /* 0x0043B8 */
    wr16(m, r->a[0] + 0xEAu, 0u);                                  /* 0x0043BC */
    wr16(m, r->a[1] + 0xEAu, 0u);                                  /* 0x0043C0 */
    wr16(m, r->a[0] + 0xECu, 0u);                                  /* 0x0043C4 */
    wr16(m, r->a[1] + 0xECu, 0u);                                  /* 0x0043C8 */

    push_word(m, r, 0u);                                           /* 0x0043CC */
    push_word(m, r, 0x60u);                                        /* 0x0043D0 */
    push_word(m, r, 0x28u);                                        /* 0x0043D4 */
    push_word(m, r, rd16(m, a5 + 0x13ACu));                        /* 0x0043D8 */
    push_long(m, r, 0x0043E2u);                                    /* 0x0043DC jsr $97068 */
    if (Kk_097068(m, r) < 0) return -1;
    r->a[7] += 8u;                                                 /* 0x0043E2 */

    wr16(m, a5 + 0x13A4u, (uint16_t)(rd16(m, a5 + 0x13A4u) + 1u)); /* 0x0043E4 */
    wr8(m, a5 + 0x13A2u, 0u);                                      /* 0x0043E8 */
    wr8(m, a5 - 0x7EA0u, 0u);                                      /* 0x0043EC */
    if (rd16(m, a5 + 0x13A4u) != 1u || rd8(m, a5 + 0x45B6u) != 0u) { /* 0x0043F0-0x0043FC */
        wr16(m, a5 + 0x13A8u, 0u);                                 /* 0x0043FE */
        r->d[0] = rd32(m, a5 + 0x13C2u);                           /* 0x004402 */
        wr16(m, a5 - 0x1E90u, (uint16_t)r->d[0]);                  /* 0x004406 */
        r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);               /* 0x00440A swap */
        wr16(m, a5 - 0x1E96u, (uint16_t)r->d[0]);                  /* 0x00440C */
    }
    if (rd16(m, a5 + 0x13A4u) != 1u)                               /* 0x004410 cmpi.w ; 0x004416 beq.w $4536 */
        return -1;                                                 /* 0x00441A (not counted: impossible, $13A4 was cleared and counted up to 1 above) */

    if (call_word(m, r, 0x3Eu, 0x00453Eu, Kk_000C4C) < 0)          /* 0x004536-0x00453E */
        return -1;
    if (call_word(m, r, 0x08u, 0x004548u, Kk_000C4C) < 0)          /* 0x004540-0x004548 */
        return -1;
    if (call_word(m, r, 0x4Bu, 0x004552u, Kk_000BEA) < 0)          /* 0x00454A-0x004552 */
        return -1;

    r->a[0] = a5 + 0x31CCu;                                        /* 0x004554 */
    if (rd8(m, r->a[0] + 0xE8u) != 7u)                             /* 0x004558 ; 0x00455E */
        r->a[0] = a5 + 0x33CCu;                                    /* 0x004560 */
    if (rd8(m, r->a[0] + 0xE8u) == 7u) {                           /* 0x004564 ; 0x00456A */
        if (call_word(m, r, 0x60u, 0x004574u, Kk_000CD2) < 0)      /* 0x00456C-0x004574 */
            return -1;
    }
    /* 0x004576 cmpi.w #1,$13a4(a5) ; 0x00457C bne.b $458a */
    if (rd16(m, a5 + 0x13A4u) == 1u) {
        if (call_word(m, r, rd16(m, a5 + 0x13ACu), 0x004588u, Kk_096ED4) < 0) /* 0x00457E-0x004588 */
            return -1;
    }
    push_word(m, r, 0x0Au);                                        /* 0x00458A */
    push_long(m, r, 0x004592u);                                    /* 0x00458E jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
