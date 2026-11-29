/* ROM 0x13283C: stage-3 "how to play" screen bootstrap. It clears the 0x34FA
 * scratch block, runs the 0x13379C reset chain (task sync + 8 KiB of text RAM
 * cleared at 0x61C000 + the ROM block copy into 0x61EFE0 + 0x133908's playfield
 * fills). 0x133908 ends on a TRAP #5 suspension, so this entry never returns to
 * its caller: the capture stops at 0x1343D6 with the 0x13379C bsr return
 * address still on the stack (SP = entry SP - 8). */
#include "ea_auto.h"

/* ROM 0x12D824: copy-list walker. (A0) points at a list of {src.l,dst.l}
 * pairs terminated by a zero long; each pair copies 8 longs. */
static void h_12D824(const f3mem_t *m, uint32_t list)
{
    uint32_t a0 = list, a1 = list, a2 = 0u;
    int i;

    while (rd32(m, a0) != 0u) {                          /* 0x12D830 tst.l */
        a1 = rd32(m, a0);                                /* 0x12D836 movea.l (a0)+ */
        a2 = rd32(m, a0 + 4u);                           /* 0x12D838 */
        a0 += 8u;
        for (i = 0; i < 7; i++) {                        /* 0x12D83A..0x12D846 */
            wr32(m, a2 + (uint32_t)i * 4u, rd32(m, a1 + (uint32_t)i * 4u));
        }
        wr32(m, a2 + 28u, rd32(m, a1 + 28u));            /* 0x12D848 */
    }
    (void)a0; (void)a1; (void)a2;   /* 0x12D84C movem restores A0-A2 */
}

/* ROM 0x006C0E: clear text RAM 0x61C000..0x61DFFF and four A5 words/longs. */
static void h_006C0E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0 = 0x0061C000u;
    uint32_t d0 = 0x7FFu;

    do {                                                 /* 0x006C1E move.l d1,(a0)+ */
        wr32(m, a0, 0u);
        a0 += 4u;
        d0 = (d0 - 1u) & 0xFFFFu;                        /* 0x006C20 dbra d0 */
    } while (d0 != 0xFFFFu);
    wr16(m, a5 - 0x7EF2u, 0u);                           /* 0x006C24 */
    wr16(m, a5 - 0x7EEEu, 0u);                           /* 0x006C28 */
    wr32(m, a5 - 0x7ECAu, 0u);                           /* 0x006C2C */
    wr16(m, a5 - 0x7EC6u, 0u);                           /* 0x006C30 */
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], 0x7FFu);
    r->d[1] = set_word(r->d[1], 0u);
}

/* ROM 0x1337C6: optional one-shot sound, id from the 8-byte record table at
 * 0x133818 indexed by (A5-0x6104)&7. */
static void h_1337C6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0;

    if ((rd8(m, a5 - 0x7854u) & 1u) == 0u)               /* 0x1337CA btst/beq */
        return;
    d0 = (uint32_t)(rd16(m, a5 - 0x6104u) & 7u);         /* 0x1337D4/0x1337D8 */
    if (d0 == 0u)                                        /* 0x1337DC beq */
        return;
    /* 0x1337E0 move.w $133818(pc,D0.w*8),d1 */
    {
        uint16_t id = rd16(m, 0x00133818u + d0 * 8u);

        r->d[1] = set_word(r->d[1], id);
        if (id == 0u)                                    /* 0x1337E8 beq */
            return;
        push_word(m, r, id);                             /* 0x133804 */
        push_long(m, r, 0x0013380Cu);                    /* 0x133806 jsr */
        Ea_002F3A(m, r);
        r->a[7] += 2u;                                   /* 0x13380C addq.l #2 */
    }
}

/* ROM 0x13379C: the reset chain; 0x133908 suspends on TRAP #5. */
static void h_13379C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;

    push_long(m, r, 0x001337A0u);                        /* 0x13379C bsr */
    h_1337C6(m, r);
    push_long(m, r, 0x001338DCu);                        /* 0x1337A0 move.l #..,-(a7) */
    push_long(m, r, 0x001337ACu);                        /* 0x1337A6 jsr */
    a0 = rd32(m, r->a[7] + 4u);                          /* the list pointer arg */
    h_12D824(m, a0);
    r->a[7] += 4u;                                       /* 0x1337AC addq.w #4,a7 */
    push_long(m, r, 0x001337B4u);                        /* 0x1337AE jsr $6c0e */
    h_006C0E(m, r);
    push_long(m, r, 0x001337B8u);                        /* 0x1337B4 bsr $133908 */
    Ea_133908(m, r);                                     /* suspends at 0x1343D6 */
    r->a[7] += 4u;                                       /* 0x1337C4 is never reached */
}

int Ea_13283C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp0 = r->a[7];
    const uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x34FAu, 0u);                           /* 0x13283C */
    wr16(m, a5 + 0x34FCu, 0u);
    wr16(m, a5 + 0x34FEu, 0u);
    wr16(m, a5 + 0x3500u, 0u);
    wr32(m, a5 + 0x3502u, 0u);
    wr32(m, a5 + 0x3506u, 0u);
    wr32(m, a5 + 0x360Au, 0u);
    wr32(m, a5 + 0x360Eu, 0u);
    wr16(m, a5 + 0x3612u, 0u);
    wr16(m, a5 + 0x3614u, 0u);
    wr16(m, a5 + 0x3616u, 0u);
    wr16(m, a5 + 0x3618u, 0u);
    wr32(m, a5 + 0x361Au, 0u);
    wr32(m, a5 + 0x361Eu, 0u);
    wr32(m, a5 + 0x3622u, 0u);

    push_long(m, r, 0x00132878u);                        /* 0x132878 bsr $13379c */
    h_13379C(m, r);

    /* The task is suspended inside 0x133908: leave the bsr's return address on
     * the stack, exactly as the ROM's TRAP #5 state shows. */
    r->a[7] = sp0 - 8u;
    return 0;
}
