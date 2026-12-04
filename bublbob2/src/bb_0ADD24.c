/* ROM 0x0ADD24: per player (D0 = 1, 0) run the selector action stored in
 * A5-0x3280[D0] & 3 (select / clear / spawn), then if the four player flags
 * read 0x01010000 go to state 0x3F, else keep fading (0x0ADE28 + 0x0ADE60). */
#include "bb_auto.h"

/* ROM 0x0ADD70: clear the player flag A5+0x6CB8+D0.b. */
static void s0ADD70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = (uint32_t)(int32_t)(int16_t)r->d[0];
    wr8(m, r->a[5] + 0x6CB8u + d0, 0u);          /* 0x0ADD70 move.b #$0,$6cb8(a5,d0.w) */
    r->a[7] += 4u;                               /* 0x0ADD78 rts */
}

/* ROM 0x0ADD7A: spawn the confirm sparkle 0x145 of player D0's record unless
 * the flag is already set or the record's +0x3E word is clear; on success
 * store the record in A3+0x2C, then set the flag. */
static int s0ADD7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = (uint32_t)(int32_t)(int16_t)r->d[0];
    uint32_t a0;

    if (rd8(m, a5 + 0x6CB8u + d0) != 0u)         /* 0x0ADD7A tst.b ; 0x0ADD80 bne.b $addac */
        goto set_flag;
    a0 = rd32(m, 0x000AC7C0u + d0 * 4u);         /* 0x0ADD82 movea.l $aaaa(pc,d0.w*4),a0 */
    r->a[0] = a0;
    if (rd16(m, a0 + 0x3Eu) == 0u) {             /* 0x0ADD88 cmpi.w #0,$3e(a0) ; 0x0ADD8E beq */
        r->a[7] += 4u;                           /* 0x0ADDB4 rts */
        return 0;
    }
    push_word(m, r, 0x0145u);                    /* 0x0ADD90 move.w #$145,-(a7) */
    push_word(m, r, rd16(m, a0 + 6u));           /* 0x0ADD94 move.w $6(a0),-(a7) */
    push_word(m, r, rd16(m, a0 + 0x0Au));        /* 0x0ADD98 move.w $a(a0),-(a7) */
    push_long(m, r, 0x000ADDA2u);                /* 0x0ADD9C jsr $afc24 */
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;                               /* 0x0ADDA2 lea $6(a7),a7 */
    if (r->sr & 1u)                              /* 0x0ADDA6 bcs.b $addac */
        goto set_flag;
    wr32(m, r->a[3] + 0x2Cu, a0);                /* 0x0ADDA8 move.l a0,$2c(a3) */
set_flag:
    wr8(m, a5 + 0x6CB8u + d0, 1u);               /* 0x0ADDAC move.b #$1,$6cb8(a5,d0.w) */
    r->a[7] += 4u;                               /* 0x0ADDB4 rts */
    return 0;
}

/* ROM 0x0ADE28: step A5+0x6B9C by 0x10 and run 0x0431AE on A4 (its Line-A
 * 0xA037 palette call touches palette RAM only, see bb_0ADE28.c). */
static int s0ADE28(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t v = (uint16_t)(rd16(m, a5 + 0x6B9Cu) + 0x10u); /* 0x0ADE28 */

    if ((int16_t)v > 0x5FF)                      /* 0x0ADE2E / 0x0ADE34 / 0x0ADE36 */
        v = (uint16_t)(v - 0x5FFu);
    wr16(m, a5 + 0x6B9Cu, v);
    push_long(m, r, a4);                         /* 0x0ADE52 pea.l (a4) */
    push_long(m, r, 0x000ADE5Au);                /* 0x0ADE54 jsr $431ae */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                               /* 0x0ADE5A */
    r->a[7] += 4u;                               /* 0x0ADE5E rts */
    return 0;
}

int Bb_0ADD24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 1u;      /* 0x0ADD24 move.w #$1,d0 */
    for (;;) {
        uint16_t d0 = (uint16_t)r->d[0];
        uint32_t idx = (uint32_t)(rd8(m, a5 - 0x3280u + (uint32_t)(int32_t)(int16_t)d0) & 3u); /* 0x0ADD28-0x0ADD2E */

        switch (idx) {                           /* 0x0ADD32 jsr ([$addb6,pc,d5.w*4]) */
        case 0:
            push_long(m, r, 0x000ADD38u);
            if (Bb_0ADD62(m, r) < 0)
                return -1;
            break;
        case 1:
        case 3:
            push_long(m, r, 0x000ADD38u);
            s0ADD70(m, r);
            break;
        default:
            push_long(m, r, 0x000ADD38u);
            if (s0ADD7A(m, r) < 0)
                return -1;
            break;
        }
        d0--;                                    /* 0x0ADD38 dbra d0,$add28 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (d0 == 0xFFFFu)
            break;
    }
    if (rd32(m, a5 + 0x6CB8u) == 0x01010000u) {  /* 0x0ADD3C cmpi.l #$1010000 ; 0x0ADD44 beq */
        wr16(m, a4 + 0x26u, 0x00B3u);            /* 0x0ADD54 move.w #$b3,$26(a4) */
        wr8(m, a4 + 0x24u, 0x3Fu);               /* 0x0ADD5A move.b #$3f,$24(a4) */
        r->a[7] += 4u;                           /* 0x0ADD60 rts */
        return 0;
    }
    wr16(m, a4 + 0x26u, (uint16_t)(rd16(m, a4 + 0x26u) - 1u)); /* 0x0ADD46 subq.w #1,$26(a4) */
    push_long(m, r, 0x000ADD4Au);                /* 0x0ADD4A bsr.w $ade28 */
    if (s0ADE28(m, r) < 0)
        return -1;
    push_long(m, r, 0x000ADD4Eu);                /* 0x0ADD4E bsr.w $ade60 */
    if (Bb_0ADE60(m, r) < 0)
        return -1;
    r->a[7] += 4u;                               /* 0x0ADD52 rts */
    return 0;
}
