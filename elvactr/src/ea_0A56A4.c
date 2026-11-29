/* ROM 0x0A56A4: stage-start task body (never reached in play). It spawns two
 * tasks through this ROM's TRAP #1 handler (slot 9 -> 0x0A57E0, slot 0xB ->
 * 0x14D85C), resets the level word A5-0x6104 and the A5-0x610E/A5-0x6108
 * scroll-step pair, runs the 0x0C53FA reset of the two 0x0C5446 camera blocks,
 * loads D0 = 0x4AF and the first pair of ROM words from 0x0A6166/0x0A6192, and
 * then yields at the `trap #5` on 0x0A56FA inside its 0x4AF-frame wait loop.
 * The loop, the 0x0A7302/0x0A58E6/0x0A5968 calls and the 0x003200/0x004E38/
 * 0x006D96 teardown after it run over many frames, so this is an ABORT capture
 * (F3_EXIT=0A56FA) and the translation stops at the trap.
 */
#include "ea_auto.h"

/* ROM 0x000C272C: copy the camera Y from A5+0x4EB4 into A4+0x50. */
static void sub_0C272C(const f3mem_t *m, uint32_t a5, uint32_t a4)
{
    wr16(m, a4 + 0x50u, rd16(m, a5 + 0x4EB4u));      /* 0x0C272C */
}

/* ROM 0x000C3904: A4+0x14C/0x14E/0x108/0x10A = 0xFFFF and the 0x30 stride-0x20
 * words at A4+0x214 cleared. D0 and A0 are saved. */
static void sub_0C3904(const f3mem_t *m, uint32_t a4)
{
    unsigned i;

    wr16(m, a4 + 0x14Cu, 0xFFFFu);                   /* 0x0C3904..0x0C3916 */
    wr16(m, a4 + 0x14Eu, 0xFFFFu);
    wr16(m, a4 + 0x108u, 0xFFFFu);
    wr16(m, a4 + 0x10Au, 0xFFFFu);
    for (i = 0u; i <= 0x2Fu; i++)                    /* 0x0C391A move.w #$2f,d0 */
        wr16(m, a4 + 0x214u + (uint32_t)i * 0x20u, 0u); /* 0x0C3922 clr.w (a0) */
}

/* ROM 0x000C5446: reset one camera/sprite block at A4. */
static void sub_0C5446(const f3mem_t *m, f3regs_t *r, uint32_t a5, uint32_t a4)
{
    uint32_t d0;

    wr32(m, a4 + 0x08u, 0u);                         /* 0x0C5446 */
    wr16(m, a4 + 0x00u, 0u);                         /* 0x0C544A */
    wr16(m, a4 + 0x02u, 0u);                         /* 0x0C544C */
    wr16(m, a4 + 0x06u, 0u);                         /* 0x0C5450 */
    wr32(m, a4 + 0x5Eu, 0u);                         /* 0x0C5454 */
    wr16(m, a4 + 0x6Au, 0u);                         /* 0x0C5458 */
    wr16(m, a4 + 0x84u, 0u);                         /* 0x0C545C */
    wr16(m, a4 + 0x3Cu, 0xABCDu);                    /* 0x0C5460 */
    wr32(m, a4 + 0x72u, 0u);                         /* 0x0C5466 */
    wr32(m, a4 + 0x52u, 0u);                         /* 0x0C546A */
    wr32(m, a4 + 0x56u, 0u);                         /* 0x0C546E */
    d0 = (a4 == 0x004077BEu) ? 0u : 1u;              /* 0x0C5472..0x0C547A */
    wr16(m, a4 + 0x04u, (uint16_t)d0);               /* 0x0C547E */
    sub_0C272C(m, a5, a4);                           /* 0x0C5482 jsr $c272c */
    d0 = (uint16_t)(((uint16_t)d0 << 1) | 0x0040u);  /* 0x0C5488/0x0C548A */
    wr16(m, a4 + 0x9Au, (uint16_t)d0);               /* 0x0C548E */
    wr16(m, a4 + 0x858u, 0u);                        /* 0x0C5492 */
    wr32(m, a4 + 0x9Cu, 0u);                         /* 0x0C5496 */
    wr16(m, a4 + 0xB2u, 0u);                         /* 0x0C549A */
    wr16(m, a4 + 0xB4u, 0u);                         /* 0x0C549E */
    wr16(m, a4 + 0xB6u, 0u);                         /* 0x0C54A2 */
    wr16(m, a4 + 0xB8u, 0u);                         /* 0x0C54A6 */
    wr16(m, a4 + 0x106u, rd16(m, a5 + 0x4EB6u));     /* 0x0C54AA */
    sub_0C3904(m, a4);                               /* 0x0C54B0 jsr $c3904 */
    wr32(m, a4 + 0x84Cu, 0xFFFFFFFFu);               /* 0x0C54B6 */
    wr16(m, a4 + 0x850u, 0xFFFFu);                   /* 0x0C54BE */
    wr16(m, a4 + 0x852u, 0xFFFFu);                   /* 0x0C54C4 */
    wr16(m, a4 + 0x854u, 0xFFFFu);                   /* 0x0C54CA */
    wr16(m, a4 + 0x856u, 0xFFFFu);                   /* 0x0C54D0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0; /* D0 keeps the 0x9A value */
}

/* ROM 0x000C53FA: the two camera blocks (A5-0x842 and A5+0x9A) reset, with the
 * A5-0x7F4 and A5+0xE8 words set to 2. */
static void sub_0C53FA(const f3mem_t *m, f3regs_t *r, uint32_t a5)
{
    wr16(m, a5 - 0x7F4u, 0x0002u);                   /* 0x0C53FA */
    wr16(m, a5 + 0x0E8u, 0x0002u);                   /* 0x0C5400 */
    r->a[4] = a5 - 0x842u;                           /* 0x0C5406 lea.l -$842(a5),a4 */
    sub_0C5446(m, r, a5, r->a[4]);                   /* 0x0C540A bsr.w $c5446 */
    r->a[4] = a5 + 0x09Au;                           /* 0x0C540E lea.l $9a(a5),a4 */
    sub_0C5446(m, r, a5, r->a[4]);                   /* 0x0C5412 bsr.w $c5446 */
}

static void trap01_create(const f3mem_t *m, f3regs_t *r, uint32_t id, uint32_t entry)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint32_t d0 = id, d6, d7, a0, base;
    uint32_t mask = rd32(m, a5 - 0x7D0Cu);          /* 0x1428/0x142C */

    wr32(m, sp - 8u, entry);                        /* pea.l entry */
    wr32(m, sp - 4u, id);                           /* move.l #id,-(a7) */

    if (d0 == 0u) {                                 /* 0x1432 bne.b $1444 */
        for (;;) {                                  /* 0x1434 btst.l d0,d6 */
            if ((mask & (1u << (d0 & 31u))) == 0u)
                break;                              /* 0x1436 beq.b $1458 */
            d0 = (uint16_t)(d0 + 1u);               /* 0x1438 addq.w #$1,d0 */
            if ((uint16_t)d0 >= 0x10u) {            /* 0x143A/0x143E bcs */
                r->d[0] = 0u;                       /* 0x1440 moveq #$0,d0 */
                return;                             /* 0x1442 bra $14be */
            }
        }
    } else if ((uint16_t)d0 < 0x10u) {              /* 0x1444/0x1448 bcs */
        /* use the slot as asked */
    } else {                                        /* 0x144A moveq #$f,d0 */
        uint16_t d = 0x000Fu;
        while (mask & (1u << (d & 31u))) {          /* 0x144C btst.l d0,d6 */
            uint16_t prev = d;                      /* 0x1450 dbra d0,$144c */
            d = (uint16_t)(d - 1u);
            if (prev == 0u) {
                r->d[0] = 0u;                       /* 0x1454 moveq #$0,d0 */
                return;                             /* 0x1456 bra $14be */
            }
        }
        d0 = d;
    }

    /* 0x1458 move.w d0,d7 ; 0x145A bset.b d7,d6 ; 0x145C beq.b $1462 */
    d7 = (uint16_t)d0;
    if (mask & (1u << (d7 & 31u))) {                /* the bit was already set */
        r->d[0] = 0u;                               /* 0x145E moveq #$0,d0 */
        return;                                     /* 0x1460 bra $14be */
    }
    d6 = mask | (1u << (d7 & 31u));
    wr32(m, a5 - 0x7D0Cu, d6);                      /* 0x1462 move.l d6,(a1) */

    a0 = a5 - 0x7C80u;                              /* 0x1464 lea.l -$7c80(a5),a0 */
    d7 = (uint16_t)(d7 << 1);                       /* 0x1468 add.w d7,d7 */
    if ((uint16_t)d7 < 0x20u)                       /* 0x146A cmpi.w #$20,d7 */
        wr16(m, a0 + d7, 0xFFFFu);                  /* 0x1470 move.w #$ffff,(a0,d7.w) */
    d7 = (uint16_t)(d7 << 1);                       /* 0x1476 add.w d7,d7 */
    wr32(m, a5 - 0x7D00u + d7,                      /* 0x1478..0x1480 */
         (uint32_t)rd16(m, a5 - 0x7D0Eu) << 16);
    base = rd32(m, 0x1910u + d7);                   /* 0x1484/0x1488 table of stack tops */

    /* 0x148C..0x14B2: the context, built downward from the stack top */
    wr32(m, base - 4u, rd32(m, sp));                /* 0x148C the caller's stack argument */
    wr32(m, base - 8u, 0x000013F2u);                /* 0x1490 the TRAP #3 task exit */
    wr16(m, base - 10u, 0u);                        /* 0x1496 clr.w -(a1) */
    wr32(m, base - 14u, entry);                     /* 0x1498 the task entry point */
    wr16(m, base - 16u, 0x2000u);                   /* 0x149C move.w #$2000,-(a1) */
    wr32(m, base - 36u, r->a[2]);                   /* 0x14A0 movem.l a2-a6,-(a1) */
    wr32(m, base - 32u, r->a[3]);
    wr32(m, base - 28u, r->a[4]);
    wr32(m, base - 24u, r->a[5]);
    wr32(m, base - 20u, r->a[6]);
    wr32(m, base - 40u, r->a[1]);                   /* 0x14A4 move.l $c(a7),-(a1) */
    wr32(m, base - 44u, r->a[0]);                   /* 0x14A8 move.l $8(a7),-(a1) */
    wr32(m, base - 48u, r->d[7]);                   /* 0x14AC move.l $4(a7),-(a1) */
    wr32(m, base - 52u, r->d[6]);                   /* 0x14B0 move.l (a7),-(a1) */
    wr32(m, base - 76u, d0);                        /* 0x14B2 movem.l d0-d5,-(a1) */
    wr32(m, base - 72u, r->d[1]);
    wr32(m, base - 68u, r->d[2]);
    wr32(m, base - 64u, r->d[3]);
    wr32(m, base - 60u, r->d[4]);
    wr32(m, base - 56u, r->d[5]);
    wr32(m, a5 - 0x7D50u + d7, base - 76u);         /* 0x14B6/0x14BA move.l a1,(a0,d7.w) */

    r->d[0] = d0;                                   /* the slot id is left in D0 */
}

int Ea_0A56A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a2, a3;

    /* 0x0A56A4 move.l #$9,-(a7) ; 0x0A56AA pea.l $a57e0(pc) ; 0x0A56B0 trap #1 */
    trap01_create(m, r, 9u, 0x000A57E0u);            /* 0x0A56B2 addq.l #$8,a7
                                                     * is a no-op: the helper
                                                     * only writes the pushed
                                                     * argument words */

    /* 0x0A56B4..0x0A56C2: level word and scroll step */
    wr16(m, a5 - 0x6104u, 0u);
    wr32(m, a5 - 0x610Eu, 0x00040000u);
    wr32(m, a5 - 0x6108u, 1u);

    /* 0x0A56CA jsr $c53fa.l */
    sub_0C53FA(m, r, a5);

    /* 0x0A56D0..0x0A56DE: the second task (slot 0xB, entry 0x14D85C) */
    trap01_create(m, r, 0xBu, 0x0014D85Cu);          /* 0x0A56DE addq.l #$8,a7 */

    /* 0x0A56E0 move.l #$4af,d0 */
    r->d[0] = 0x000004AFu;

    /* 0x0A56E6/0x0A56EC lea.l $a6166(pc),a2 ; lea.l $a6192(pc),a3 */
    a2 = 0x000A6166u;
    a3 = 0x000A6192u;

    /* 0x0A56F2..0x0A56F8 move.w (a2)+,d3 ; (a2)+,d2 ; (a3)+,d5 ; (a3)+,d4 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a2);
    a2 += 2u;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a2);
    a2 += 2u;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a3);
    a3 += 2u;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, a3);
    a3 += 2u;
    r->a[2] = a2;
    r->a[3] = a3;

    /* 0x0A56FA trap #5: the first yield of the 0x4AF-iteration wait loop; the
     * ABORT capture stops here and A7 is the entry value. */
    r->a[7] = sp;
    return 0;
}
