/* ROM 0x018E32: start player respawn/warp-in: set flags, switch action to 7
 * via 0x01B308, pick step speed (+0x64 = 0..3) from squared distance to spawn
 * point (0x01A9C0[p*8]), set state (A4) = 0x018EB0, and fall through into
 * 0x018EB0 to step X/Y (+6/+0xA) toward the spawn point clamped by 0x018F4A[+0x64*8]. */
#include "bb_auto.h"

int Bb_018E32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a4 = r->a[4], a0;
    uint16_t d0, d7;
    uint32_t d1, d2, d3 = r->d[3], step;
    int32_t dx, dy, diff;
    uint8_t s2, s3;

    wr8(m, a6 + 2u, rd8(m, a6 + 2u) | 0x40u);  /* 0x018E32 bset #6,$2(a6) */
    wr8(m, a6 + 1u, rd8(m, a6 + 1u) | 0x80u);  /* 0x018E38 bset #7,$1(a6) */
    r->a[7] -= 6u;                              /* 0x018E3E pea (a6); 0x018E40 move.w #7,-(a7) */
    wr32(m, r->a[7] + 2u, a6);
    wr16(m, r->a[7], 7u);
    push_long(m, r, 0x00018E4Au);               /* 0x018E44 jsr $1b308.l */
    Bb_01B308(m, r);
    r->a[7] += 6u;                              /* 0x018E4A adda.w #6,a7 */

    d0 = rd16(m, a6 + 0x7Au);                   /* 0x018E4E move.w $7a(a6),d0 */
    d1 = rd32(m, 0x0001A9C0u + (uint32_t)(int16_t)d0 * 8u); /* 0x018E52 move.l $1b6c(pc,d0.w*8),d1 */
    d1 -= rd32(m, a6 + 6u);                     /* 0x018E58 sub.l $6(a6),d1 */
    d1 = (d1 >> 16) | (d1 << 16);               /* 0x018E5C swap d1 */
    d1 = (uint32_t)((int32_t)(int16_t)d1 * (int32_t)(int16_t)d1); /* 0x018E5E muls.w d1,d1 */

    d2 = rd32(m, 0x0001A9C4u + (uint32_t)(int16_t)d0 * 8u); /* 0x018E60 move.l $1b62(pc,d0.w*8),d2 */
    d2 -= rd32(m, a6 + 0xAu);                   /* 0x018E66 sub.l $a(a6),d2 */
    d2 = (d2 >> 16) | (d2 << 16);               /* 0x018E6A swap d2 */
    d2 = (uint32_t)((int32_t)(int16_t)d2 * (int32_t)(int16_t)d2); /* 0x018E6C muls.w d2,d2 */
    d1 += d2;                                   /* 0x018E6E add.l d2,d1 */
    wr32(m, a6 + 0x60u, d1);                    /* 0x018E70 move.l d1,$60(a6) */

    if ((int32_t)(d1 - 0x3100u) < 0)            /* 0x018E74 cmpi.l #$3100,d1; 0x018E7A bpl */
        wr16(m, a6 + 0x64u, 0u);                /* 0x018E7C move.w #0,$64(a6) */
    else if ((int32_t)(d1 - 0x6400u) < 0)       /* 0x018E84 cmpi.l #$6400,d1; 0x018E8A bpl */
        wr16(m, a6 + 0x64u, 1u);                /* 0x018E8C move.w #1,$64(a6) */
    else if ((int32_t)(d1 - 0xC400u) < 0)       /* 0x018E94 cmpi.l #$c400,d1; 0x018E9A bpl */
        wr16(m, a6 + 0x64u, 2u);                /* 0x018E9C move.w #2,$64(a6) */
    else
        wr16(m, a6 + 0x64u, 3u);                /* 0x018EA4 move.w #3,$64(a6) */

    wr32(m, a4, 0x00018EB0u);                   /* 0x018EAA move.l #$18eb0,(a4) */

    /* 0x018EB0: step X and Y toward spawn point */
    d0 = rd16(m, a6 + 0x64u);                   /* 0x018EB0 move.w $64(a6),d0 */
    a0 = 0x00018F4Au + (uint32_t)(int16_t)d0 * 8u; /* 0x018EB4 lea $94(pc,d0.w*8),a0 */
    d7 = rd16(m, a6 + 0x7Au);                   /* 0x018EBA move.w $7a(a6),d7 */

    dx = (int32_t)(rd32(m, 0x0001A9C0u + (uint32_t)(int16_t)d7 * 8u) - rd32(m, a6 + 6u)); /* 0x018EBE..0x018EC4 */
    if (dx != 0) {                              /* 0x018EC8 beq */
        s2 = (dx < 0) ? 0xFFu : 0x00u;          /* 0x018ECA smi d2 */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)s2; /* 0x018ECC ext.w d2 */
        step = rd32(m, a0 + (int16_t)d2 * 4);
        diff = dx - (int32_t)step;              /* 0x018ECE..0x018ED0 */
        d1 = (uint32_t)diff;
        s3 = (diff < 0) ? 0xFFu : 0x00u;        /* 0x018ED4 smi d3 */
        s3 ^= s2;                               /* 0x018ED6 eor.b d2,d3 */
        d3 = (d3 & 0xFFFFFF00u) | s3;
        if (s3 == 0u)                           /* 0x018ED8 bne */
            dx = (int32_t)step;                 /* 0x018EDA move.l (a0,d2.w*4),d0 */
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) + (uint32_t)dx); /* 0x018EDE add.l d0,$6(a6) */
    }

    dy = (int32_t)(rd32(m, 0x0001A9C4u + (uint32_t)(int16_t)d7 * 8u) - rd32(m, a6 + 0xAu)); /* 0x018EE2..0x018EE8 */
    if (dy != 0) {                              /* 0x018EEC beq */
        s2 = (dy < 0) ? 0xFFu : 0x00u;          /* 0x018EEE smi d2 */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)s2; /* 0x018EF0 ext.w d2 */
        step = rd32(m, a0 + (int16_t)d2 * 4);
        diff = dy - (int32_t)step;              /* 0x018EF2..0x018EF4 */
        d1 = (uint32_t)diff;
        s3 = (diff < 0) ? 0xFFu : 0x00u;        /* 0x018EF8 smi d3 */
        s3 ^= s2;                               /* 0x018EFA eor.b d2,d3 */
        d3 = (d3 & 0xFFFFFF00u) | s3;
        if (s3 == 0u)                           /* 0x018EFC bne */
            dy = (int32_t)step;                 /* 0x018EFE move.l (a0,d2.w*4),d0 */
        wr32(m, a6 + 0xAu, rd32(m, a6 + 0xAu) + (uint32_t)dy); /* 0x018F02 add.l d0,$a(a6) */
    }

    r->d[0] = (uint32_t)dy;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    r->a[0] = a0;
    r->a[7] += 4u;                              /* 0x018F06 rts */
    return 0;
}
