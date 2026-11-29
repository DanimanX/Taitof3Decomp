/* ROM 0x004E38: initialise the F3 sprite list.  0x004F82 blanks both sprite
 * banks (0x600000/0x608000) and re-seeds the A5+0x1CE2 queue, then the list
 * headers at 0x600000/0x600010/0x600020 (and their 0x8000 mirrors) are
 * written, the header attribute word goes to A5+0x1CDE with the field bit
 * A5-0x7EC2 folded in, the 16-byte block at 0x603FF0 is zeroed except its two
 * attribute words (0x83FF/0x8BFF), and 0x00508A links the two queue slots.
 * D0/A0/A1 are saved and restored. */
#include "ea_auto.h"

/* The `move.w #imm,$8002(a0)` operands are 68020 full-format EAs whose base
 * displacement is the 32-bit 0x0000XXXX (bytes 31bc ffff 8170 0000 8002), so
 * the effective address is An + 0xXXXX: the second 0x8000 sprite bank. */

/* 0x00508A: drop the sprite list segment that 0x600310 heads - clamp the
 * A5+0x1CE4 ring counter, clear the +0xC attribute of the segment selected by
 * bit 15 of A5+0x1CE4, point that slot at A5+0x1CE2's long and re-arm both the
 * selected segment and the 0x600310 one. */
static void s_00508A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1, d0;

    d0 = rd16(m, a5 + 0x1CE4u);                     /* 0x00508A move.w $1ce4(a5),d0 */
    d0 = set_word(r->d[0], (uint16_t)((uint16_t)d0 & 0x7FF0u)); /* 0x00508E */
    r->d[0] = d0;
    if ((uint16_t)d0 > 0x3FF0u) {                   /* 0x005092 cmpi.w #$3ff0 ; bls */
        wr16(m, a5 + 0x1CE4u,                            /* 0x00509A andi.w #$8000 */
             (uint16_t)(rd16(m, a5 + 0x1CE4u) & 0x8000u));
        wr16(m, a5 + 0x1CE4u,                            /* 0x0050A0 ori.w #$3ff0 */
             (uint16_t)(rd16(m, a5 + 0x1CE4u) | 0x3FF0u));
    }
    /* 0x0050A6 bfextu $1ce2(a5){16:1},d0: bit 0 of the byte at A5+0x1CE4 */
    d0 = (rd8(m, a5 + 0x1CE4u) & 0x80u) ? 1u : 0u;
    r->d[0] = d0;
    a0 = a5 + 0x1CE6u + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4); /* 0x0050AC */
    r->a[0] = a0;
    a1 = rd32(m, a0);                               /* 0x0050B2 movea.l (a0),a1 */
    r->a[1] = a1;
    wr16(m, a1 + 0x000Cu, 0u);                      /* 0x0050B4 clr.w $c(a1) */
    a1 = rd32(m, a5 + 0x1CE2u);                     /* 0x0050B8 movea.l $1ce2(a5),a1 */
    r->a[1] = a1;
    wr32(m, a0, a1);                                /* 0x0050BC move.l a1,(a0) */
    wr16(m, a1, 0u);                                /* 0x0050BE clr.w (a1) */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 >> 13 | (uint16_t)d0 << 3)); /* 0x0050C0 ror.w #5 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | 0x83FFu)); /* 0x0050C2 ori.w #$83ff */
    r->d[0] = d0;
    wr16(m, a1 + 0x000Cu, (uint16_t)d0);            /* 0x0050C6 move.w d0,$c(a1) */
    d0 = rd32(m, a5 + 0x1CE2u);                     /* 0x0050CA move.l $1ce2(a5),d0 */
    d0 &= 0xFFFF8000u;                              /* 0x0050CE andi.l #$ffff8000 */
    d0 |= 0x3FF0u;                                  /* 0x0050D4 ori.w #$3ff0 */
    r->d[0] = d0;
    a1 = d0;                                        /* 0x0050D8 movea.l d0,a1 */
    r->a[1] = a1;
    wr16(m, a1, 0u);                                /* 0x0050DA clr.w (a1) */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 >> 4)); /* 0x0050DC lsr.w #4 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | 0x8000u)); /* 0x0050DE ori.w #$8000 */
    r->d[0] = d0;
    wr16(m, a1 + 0x000Cu, (uint16_t)d0);            /* 0x0050E2 move.w d0,$c(a1) */
    r->a[7] += 4u;                                  /* 0x0050E6 rts */
}

int Ea_004E38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0, a1, d0;

    /* 0x004E38 movem.l d0/a0-a1,-(a7): stores A1, A0, D0 */
    r->a[7] = sp - 12u;
    wr32(m, sp - 12u, r->a[1]);
    wr32(m, sp - 8u, r->a[0]);
    wr32(m, sp - 4u, r->d[0]);

    push_long(m, r, 0x004E40u);                     /* 0x004E3C bsr.w $4f82 */
    (void)Ea_004F82(m, r);

    a0 = 0x00600000u;                               /* 0x004E40 lea.l $600000.l,a0 */
    a1 = 0x00600010u;                               /* 0x004E46 lea.l $600010.l,a1 */
    r->a[0] = a0;
    r->a[1] = a1;
    wr16(m, a0 + 0x0002u, 0xFFFFu);                 /* 0x004E4C */
    wr16(m, a0 + 0x8002u, 0xFFFFu);                 /* 0x004E52 */
    wr16(m, a0 + 0x0006u, 0x8000u);                 /* 0x004E5C */
    wr16(m, a0 + 0x8006u, 0x8000u);                 /* 0x004E62 */
    wr16(m, a1 + 0x0002u, 0xFFFFu);                 /* 0x004E6C */
    wr16(m, a1 + 0x8002u, 0xFFFFu);                 /* 0x004E72 */

    /* 0x004E7C move.w -$7ec2(a5),d0 ; 0x004E80 andi.w #$1,d0 ; bne.b $4ea8 */
    d0 = set_word(r->d[0], rd16(m, a5 - 0x7EC2u));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 0x0001u));
    r->d[0] = d0;
    if ((uint16_t)d0 == 0u) {
        wr16(m, a1 + 0x0004u, 0xA02Eu);             /* 0x004E86 */
        wr16(m, a1 + 0x8004u, 0xA02Eu);             /* 0x004E8C */
        wr16(m, a1 + 0x0006u, 0x0018u);             /* 0x004E96 */
        wr16(m, a1 + 0x8006u, 0x0018u);             /* 0x004E9C */
    } else {
        wr16(m, a1 + 0x0004u, 0xA092u);             /* 0x004EA8 */
        wr16(m, a1 + 0x8004u, 0xA092u);             /* 0x004EAE */
        wr16(m, a1 + 0x0006u, 0x0000u);             /* 0x004EB8 */
        wr16(m, a1 + 0x8006u, 0x0000u);             /* 0x004EBE */
    }

    /* 0x004EC8 ror.w #$3,d0 ; 0x004ECA ori.w #$100,d0 */
    d0 = set_word(d0, (uint16_t)(((uint16_t)d0 >> 3) | ((uint16_t)d0 << 13)));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | 0x0100u));
    r->d[0] = d0;
    wr16(m, a0 + 0x000Au, (uint16_t)d0);            /* 0x004ECE */
    wr16(m, a0 + 0x800Au, (uint16_t)d0);            /* 0x004ED2 */
    wr16(m, a5 + 0x1CDEu, (uint16_t)d0);            /* 0x004EDA */

    a0 = 0x00600020u;                               /* 0x004EDE lea.l $600020.l,a0 */
    r->a[0] = a0;
    wr16(m, a0 + 0x0002u, 0xFFFFu);                 /* 0x004EE4 */
    wr16(m, a0 + 0x8002u, 0xFFFFu);                 /* 0x004EEA */
    wr16(m, a0 + 0x0004u, 0x5000u);                 /* 0x004EF4 */
    wr16(m, a0 + 0x8004u, 0x5000u);                 /* 0x004EFA */

    a0 = 0x00603FF0u;                               /* 0x004F04 lea.l $603ff0.l,a0 */
    r->a[0] = a0;
    wr16(m, a0 + 0x0000u, 0u);                      /* 0x004F0A */
    wr16(m, a0 + 0x8000u, 0u);                      /* 0x004F0E */
    wr16(m, a0 + 0x0004u, 0u);                      /* 0x004F18 */
    wr16(m, a0 + 0x8004u, 0u);                      /* 0x004F1E */
    wr16(m, a0 + 0x0006u, 0u);                      /* 0x004F28 */
    wr16(m, a0 + 0x8006u, 0u);                      /* 0x004F2E */
    wr16(m, a0 + 0x0008u, 0u);                      /* 0x004F38 */
    wr16(m, a0 + 0x8008u, 0u);                      /* 0x004F3E */
    wr16(m, a0 + 0x000Au, 0u);                      /* 0x004F48 */
    wr16(m, a0 + 0x800Au, 0u);                      /* 0x004F4E */
    wr16(m, a0 + 0x000Cu, 0x83FFu);                 /* 0x004F58 */
    wr16(m, a0 + 0x800Cu, 0x8BFFu);                 /* 0x004F5E */
    wr16(m, a0 + 0x000Eu, 0u);                      /* 0x004F68 */
    wr16(m, a0 + 0x800Eu, 0u);                      /* 0x004F6E */

    push_long(m, r, 0x004F7Cu);                     /* 0x004F78 bsr.w $508a */
    s_00508A(m, r);

    /* 0x004F7C movem.l (a7)+,d0/a0-a1 */
    r->a[1] = rd32(m, sp - 12u);
    r->a[0] = rd32(m, sp - 8u);
    r->d[0] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                              /* 0x004F80 rts */
    return 0;
}
