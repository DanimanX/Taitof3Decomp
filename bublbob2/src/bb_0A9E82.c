/* ROM 0x0A9E82: award item/enemy pickup score *(0x0AA348 + 2 + d2*4) to player
 * Fixed (stack pass 2): 0x005FE6 movem.l d0-d1 frame written and popped.
 * d1 (0x005FE6) and spawn the score sparkle via 0x0A9E44 unless d3 == 4.
 * Modifies a2, d5, and (when d3 != 4) a1, a3. */
#include "bb_auto.h"

/* ROM 0x0A9E44: spawn a bonus sparkle via 0x0AFC24 at item A4's (x, y). */
static void h_0A9E44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4], a2 = r->a[2];
    int16_t d3 = (int16_t)(uint16_t)r->d[3], d2 = (int16_t)(uint16_t)r->d[2];
    uint16_t d5 = rd16(m, 0x000A9EB4u + (int32_t)d3 * 2); /* 0x0A9E44 */

    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
    r->a[7] -= 2u; wr16(m, r->a[7], d5);                  /* 0x0A9E4A */
    r->a[7] -= 2u; wr16(m, r->a[7], rd16(m, a4 + 6u));    /* 0x0A9E4C */
    r->a[7] -= 2u; wr16(m, r->a[7], rd16(m, a4 + 0x0Au)); /* 0x0A9E50 */
    push_long(m, r, 0x000A9E5Au);                         /* 0x0A9E54 jsr 0x0AFC24 */
    Bb_0AFC24(m, r);
    r->a[7] += 6u;                                        /* 0x0A9E5A */
    if (!(r->sr & 1u)) {                                  /* 0x0A9E5E bcs $a9e80 */
        uint32_t a3 = r->a[3], p_off = ((uint32_t)(uint16_t)r->d[1]) << 7;
        uint32_t a1 = a5 - 0x36B8u + p_off;               /* 0x0A9E66-0x0A9E70 */
        uint16_t pal = (uint16_t)(rd16(m, a1 + 0x6Eu) + rd16(m, a1 + 0x66u)); /* 0x0A9E72-0x0A9E76 */

        wr16(m, a3 + 4u, rd16(m, a2 + (int32_t)d2 * 4));  /* 0x0A9E60 */
        r->a[1] = a1;
        r->d[5] = (p_off & 0xFFFF0000u) | pal;
        wr8(m, a3 + 0x0Eu, rd8(m, 0x000A9EA4u + (int32_t)(int16_t)pal)); /* 0x0A9E7A */
    }
    r->a[7] += 4u;                                        /* 0x0A9E80 rts */
}

/* ROM 0x005FE6: add long SP+4 to player SP+8 score A5+0x230+4p during play. */
static void h_005FE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t p, d1;
    uint16_t d2;

    push_movem(m, r, 0x0003u);                 /* Whalefix: 0x005FE6 movem.l d0-d1,-(a7) */

    if (rd8(m, a5 - 0x326Bu) != 2u)            /* 0x005FEA */
        goto out;
    p = (uint32_t)(int32_t)(int16_t)rd16(m, sp + 8u); /* 0x005FF2 */
    d1 = rd32(m, a5 + 0x230u + p * 4u) + rd32(m, sp + 4u); /* 0x005FF6-0x005FFC */
    if (!((d1 - 0x05F5E0FFu) & 0x80000000u))   /* 0x006000 cmpi.l ; bmi */
        d1 = 0x05F5E0FFu;
    wr32(m, a5 + 0x230u + p * 4u, d1);         /* 0x00600E */
    if ((d1 - rd32(m, a5 + 0x220u)) & 0x80000000u) /* 0x006014 cmp.l ; bmi */
        goto out;
    if (d1 == rd32(m, a5 + 0x220u)) {          /* 0x00601A bne */
        d2 = rd16(m, a5 + 0x242u + p * 2u);    /* 0x00601C */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
        if ((uint16_t)(d2 - rd16(m, a5 + 0x240u)) & 0x8000u) /* 0x006022 cmp.w ; bmi */
            goto out;
    }
    wr32(m, a5 + 0x220u, d1);                  /* 0x006028 */
    wr16(m, a5 + 0x240u, rd16(m, a5 + 0x242u + p * 2u)); /* 0x00602C */
out:
    r->d[0] = rd32(m, r->a[7] + 0u);           /* 0x006034 movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                             /* 0x006038 rts */
}

int Bb_0A9E82(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d5;
    int16_t d2 = (int16_t)(uint16_t)r->d[2];

    r->a[2] = 0x000AA348u;                     /* 0x0A9E82 lea $aa348(pc),a2 */
    if ((uint16_t)r->d[3] != 4u) {             /* 0x0A9E86 cmpi.w #4,d3 ; beq */
        push_long(m, r, 0x000A9E8Eu);          /* 0x0A9E8C bsr.b 0x0A9E44 */
        h_0A9E44(m, r);
    }
    d5 = rd16(m, 0x000AA348u + 2u + (int32_t)d2 * 4); /* 0x0A9E8E-0x0A9E90 */
    r->d[5] = d5;
    r->a[7] -= 2u; wr16(m, r->a[7], (uint16_t)r->d[1]); /* 0x0A9E94 */
    r->a[7] -= 4u; wr32(m, r->a[7], d5);       /* 0x0A9E96 */
    push_long(m, r, 0x000A9E9Eu);              /* 0x0A9E98 jsr 0x005FE6 */
    h_005FE6(m, r);
    r->a[7] += 6u;                             /* 0x0A9E9E */
    r->a[7] += 4u;                             /* 0x0A9EA2 rts */
    return 0;
}
