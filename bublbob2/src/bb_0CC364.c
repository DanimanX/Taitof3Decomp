/* ROM 0x0CC364: initialise the "round clear / bonus" object A6 and the global
 * block: reset the boss globals at A5+0x6EE0.., the object's
 * position/timers/sprites, select the direction from bit 1 of A6, install the
 * countdown from A5+0x6EEE, set enemy mode 4 through 0x01BE54, arm the
 * timer object when no round flag is up, spawn a sparkle (0x0AFC24, A3) and
 * queue the palette/effect block through Line-A 0xA01F. */
#include "bb_auto.h"

/* ROM 0x0D1768: arm the palette-fade state block at A5+0x6F0E. */
static int sub_0D1768(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, F3_A5 + 0x6F1Au, 5u);                /* 0x0D1768 */
    wr8(m, F3_A5 + 0x6F0Eu, 0u);                /* 0x0D176E */
    wr8(m, F3_A5 + 0x6F0Fu, 0u);                /* 0x0D1772 */
    wr32(m, F3_A5 + 0x6F10u, 0x00610108u);      /* 0x0D1776 */
    wr8(m, F3_A5 + 0x6F14u, 0u);                /* 0x0D177E */
    wr8(m, F3_A5 + 0x6F16u, 0u);                /* 0x0D1782 */
    r->a[7] += 4u;                              /* 0x0D1786 rts */
    return 0;
}

/* ROM 0x0CD5FE: load the round's three countdown globals from the table at
 * 0x0CD626 indexed by A5+0xF6 (value, value/2, value/4).
 * Fix (full-register check): the epilogue restores the movem but never popped
 * the bsr's return address (SP was left 4 too low). */
static int sub_0CD5FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], sv0 = r->d[0], sv1 = r->d[1];
    uint16_t d0, d1;

    wr32(m, sp - 8u, sv0);                      /* 0x0CD5FE movem.l d0-d1,-(a7) */
    wr32(m, sp - 4u, sv1);
    r->a[7] = sp - 8u;
    d0 = rd16(m, F3_A5 + 0xF6u);                /* 0x0CD602 moveq #0,d0 ; 0x0CD604 */
    r->d[0] = d0;
    d1 = rd16(m, 0x000CD626u + (uint32_t)(int32_t)(int16_t)d0 * 2u); /* 0x0CD608 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    wr16(m, F3_A5 + 0x6EEEu, d1);               /* 0x0CD610 */
    d1 = (uint16_t)(d1 >> 1);                   /* 0x0CD614 lsr.w */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    wr16(m, F3_A5 + 0x6EF2u, d1);               /* 0x0CD616 */
    d1 = (uint16_t)(d1 >> 1);                   /* 0x0CD61A lsr.w */
    wr16(m, F3_A5 + 0x6EF0u, d1);               /* 0x0CD61C */
    r->d[0] = sv0;                              /* 0x0CD620 movem.l (a7)+,d0-d1 */
    r->d[1] = sv1;
    r->a[7] = sp + 4u;                          /* 0x0CD624 rts: pop the return address too */
    return 0;
}

int Bb_0CC364(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    push_long(m, r, 0x0CC36Au);                 /* 0x0CC364 jsr $d1768.l */
    if (sub_0D1768(m, r) < 0)
        return -1;
    push_long(m, r, 0x0CC36Eu);                 /* 0x0CC36A bsr.w $cd5fe */
    if (sub_0CD5FE(m, r) < 0)
        return -1;

    wr16(m, F3_A5 + 0x6F0Cu, rd16(m, F3_A5 + 0x6EEEu)); /* 0x0CC36E */
    wr8(m, F3_A5 + 0x6F1Au, 0u);                /* 0x0CC374 */
    wr8(m, a6 + 0x1u, (uint8_t)(rd8(m, a6 + 0x1u) & (uint8_t)~0x80u)); /* 0x0CC37A bclr #7 */
    wr8(m, a6 + 0x2u, (uint8_t)(rd8(m, a6 + 0x2u) | 0x40u));  /* 0x0CC380 bset #6 */
    wr8(m, a6 + 0x3u, (uint8_t)(rd8(m, a6 + 0x3u) | 0x80u));  /* 0x0CC386 bset #7 */
    wr8(m, F3_A5 + 0x6EE1u, 0u);                /* 0x0CC38C */
    wr16(m, F3_A5 + 0x6EE2u, 0u);               /* 0x0CC390 */
    wr16(m, F3_A5 + 0x6EE4u, 0u);               /* 0x0CC394 */
    wr16(m, F3_A5 + 0x6EE8u, 0u);               /* 0x0CC398 */
    wr8(m, F3_A5 + 0x6EF6u, 0u);                /* 0x0CC39C */
    wr16(m, F3_A5 + 0x6EE6u, 0u);               /* 0x0CC3A0 */
    wr16(m, a6 + 0x60u, 0u);                    /* 0x0CC3A4 */
    wr8(m, a6 + 0x62u, 0u);                     /* 0x0CC3A8 */
    wr8(m, a6 + 0x63u, 0u);                     /* 0x0CC3AC */
    wr16(m, a6 + 0x64u, 0u);                    /* 0x0CC3B0 */
    wr16(m, a6 + 0x66u, 0u);                    /* 0x0CC3B4 */
    wr32(m, a6 + 0x68u, 0u);                    /* 0x0CC3B8 */
    wr32(m, a6 + 0x6Cu, 0u);                    /* 0x0CC3BC */
    wr8(m, a6 + 0x70u, 0u);                     /* 0x0CC3C0 */
    wr8(m, a6 + 0x71u, 0u);                     /* 0x0CC3C4 */
    wr8(m, a6 + 0x72u, 0u);                     /* 0x0CC3C8 */
    wr8(m, a6 + 0x73u, 0u);                     /* 0x0CC3CC */
    wr8(m, a6 + 0x76u, 0u);                     /* 0x0CC3D0 */
    wr8(m, a6 + 0x77u, 0u);                     /* 0x0CC3D4 */
    wr8(m, a6 + 0x74u, 0u);                     /* 0x0CC3D8 */
    wr8(m, F3_A5 + 0x1FBu, 1u);                 /* 0x0CC3DC */
    wr16(m, a6 + 0x4u, 0x0014u);                /* 0x0CC3E2 */
    wr16(m, a6 + 0x10u, 0x0000u);               /* 0x0CC3E8 */
    wr16(m, a6 + 0x12u, 0x0100u);               /* 0x0CC3EE */
    wr8(m, a6 + 0xEu, 0xAAu);                   /* 0x0CC3F4 */
    wr16(m, a6 + 0x18u, 0x3033u);               /* 0x0CC3FA */
    if (rd8(m, a6) & 0x02u) {                   /* 0x0CC400 btst #1,(a6) */
        wr8(m, a6 + 0x62u, 0x80u);              /* 0x0CC406 */
        wr8(m, a6 + 0x71u, 0u);                 /* 0x0CC40C */
    } else {
        wr8(m, a6 + 0x62u, 0u);                 /* 0x0CC412 */
        wr8(m, a6 + 0x71u, 1u);                 /* 0x0CC418 */
    }
    wr8(m, a6 + 0x63u, 0u);                     /* 0x0CC41E */
    wr16(m, a6 + 0x60u, rd16(m, F3_A5 + 0x6EEEu)); /* 0x0CC422 */
    wr16(m, a6 + 0x78u, 0x0140u);               /* 0x0CC428 */
    wr16(m, a6 + 0x64u, rd16(m, a6 + 0x78u));   /* 0x0CC42E */
    wr8(m, a6 + 0x70u, 0u);                     /* 0x0CC434 */
    wr8(m, a6 + 0x72u, 0u);                     /* 0x0CC438 */
    wr16(m, F3_A5 + 0x6EE2u, (uint16_t)(rd16(m, a6 + 0x60u) - 3u)); /* 0x0CC43C-0x0CC442 */
    push_long(m, r, a6);                        /* 0x0CC446 pea.l (a6) */
    push_word(m, r, 0x0004u);                   /* 0x0CC448 */
    push_long(m, r, 0x0CC452u);                 /* 0x0CC44C jsr $1be54.l */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                              /* 0x0CC452 adda.w #$6,a7 */
    wr16(m, a6 + 0x18u, 0x3033u);               /* 0x0CC456 */
    wr32(m, F3_A5 + 0x6EEAu, rd32(m, F3_A5 + 0x272u)); /* 0x0CC45C */
    wr8(m, F3_A5 + 0x6EF4u, 0x3Cu);             /* 0x0CC462 */
    if (rd8(m, F3_A5 - 0x7E62u) == 0u &&       /* 0x0CC468 tst.b/bne */
        rd8(m, F3_A5 + 0x21Cu) != 0u &&        /* 0x0CC46E tst.b/beq */
        rd8(m, F3_A5 - 0x326Bu) != 2u) {       /* 0x0CC474 cmpi.b #2/beq */
        push_word(m, r, 0x0059u);               /* 0x0CC47C */
        /* 0x0CC480 cmpi.w #$8b,(a7): 0x59 != 0x8b, so Z = 0 */
        r->a[7] += 2u;                          /* 0x0CC484 adda.w #$2,a7 */
        /* 0x0CC488 bne $cc49c: always taken */
    } else {
        wr16(m, F3_A5 - 0x32B4u, 0x0059u);      /* 0x0CC48A */
        push_word(m, r, 0x0059u);               /* 0x0CC490 */
        push_long(m, r, 0x0CC49Au);             /* 0x0CC494 jsr $f42e6.l */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                          /* 0x0CC49A addq.l #$2,a7 */
    }
    push_word(m, r, 0x014Cu);                   /* 0x0CC49C */
    push_word(m, r, 0x0000u);                   /* 0x0CC4A0 */
    push_word(m, r, 0x0000u);                   /* 0x0CC4A4 */
    push_long(m, r, 0x0CC4AEu);                 /* 0x0CC4A8 jsr $afc24.l */
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;                              /* 0x0CC4AE lea $6(a7),a7 */
    if ((r->sr & 1u) == 0u)                     /* 0x0CC4B2 bcs */
        wr16(m, r->a[3] + 0x2Cu, 0x0099u);      /* 0x0CC4B4 */
    push_long(m, r, 0x0CC4E0u);                 /* 0x0CC4BA pea.l $cc4e0(pc) */
    push_long(m, r, 0x446A80u);                 /* 0x0CC4C0 pea.l $446a80.l */
    push_word(m, r, 0x0060u);                   /* 0x0CC4C6 */
    push_word(m, r, 0x0004u);                   /* 0x0CC4CA */
    push_word(m, r, 0x0004u);                   /* 0x0CC4CE */
    push_word(m, r, 0x0004u);                   /* 0x0CC4D2 */
    /* 0x0CC4D6 dc.w $a01f: palette/effect queue, captured exit */
    return 0;
}
