/* ROM 0x004B6E: per-object "arm/disarm" step that clears bit 7 of the
 * record's +0x10 flags, then dispatches on the mode word A5-0x6106:
 *   0/2 -> 0x4BF2 (set bit 3, fire 0x004A50)
 *   1   -> 0x4BE6 (clear bit 3, fire 0x004A50)
 *   3   -> score the two player slots: A1 == A5-0x800 with A5-0x7FC != 0
 *          adds 1, A1 == A5+0xDC with A5+0xE0 != 0 adds 2, and the sum picks
 *          one of the three handlers through the word table at 0x4BC6
 *          (0x0A -> both, 0x14 -> bclr only, 0x1A -> bset only). */
#include "ea_auto.h"

/* 0x4BE6: clear bit 3 of the record's +0x10 flags, then 0x004A50. */
static int s_4be6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) & ~0x08u)); /* 0x004BE6 bclr.b #$3 */
    push_long(m, r, 0x004BF0u);                    /* 0x004BEC bsr.w $4a50 */
    return Ea_004A50(m, r);
}

/* 0x4BF2: set bit 3 of the record's +0x10 flags, then 0x004A50. */
static int s_4bf2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x08u)); /* 0x004BF2 bset.b #$3 */
    push_long(m, r, 0x004BFCu);                    /* 0x004BF8 bsr.w $4a50 */
    return Ea_004A50(m, r);
}

int Ea_004B6E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0, a1 = r->a[1], d0, d1;
    uint16_t mode, off;

    a0 = rd32(m, r->a[4] + 0x04u);                 /* 0x004B6E movea.l $4(a4),a0 */
    r->a[0] = a0;
    wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) & ~0x80u)); /* 0x004B72 bclr.b #$7 */

    mode = (uint16_t)(rd16(m, a5 - 0x6106u) & 3u); /* 0x004B78 move.w -$6106(a5),d0 ; andi.w #$3 */
    if (mode == 3u) {                              /* 0x004B80 cmpi.w #$3 ; beq.b $4b98 */
        d0 = a1;                                   /* 0x004B9A move.l a1,d0 */
        r->d[0] = d0;
        d1 = (uint32_t)(((r->d[1] & 0xFFFF0000u)));  /* 0x004B98 clr.w d1 */
        if (a1 == rd32(m, a5 - 0x0800u) && rd16(m, a5 - 0x07FCu) != 0u)
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 1u)); /* 0x004BA8 addq.w #$1,d1 */
        if (a1 == rd32(m, a5 + 0x00DCu) && rd16(m, a5 + 0x00E0u) != 0u)
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 2u)); /* 0x004BB8 addq.w #$2,d1 */
        /* 0x004BBA move.w $4bc6(pc,d1.w),d1 */
        off = rd16(m, 0x004BC6u + (uint32_t)(uint16_t)d1 * 2u);
        d1 = set_word(d1, off);
        r->d[1] = d1;
        switch (0x004BC6u + (uint32_t)off) {       /* 0x004BC2 jmp $4bc6(pc,d1.w) */
        case 0x004BD0u:                            /* both: bclr then bset */
            s_4be6(m, r);
            s_4bf2(m, r);
            break;
        case 0x004BDAu:                            /* bclr only */
            s_4be6(m, r);
            break;
        case 0x004BE0u:                            /* bset only */
            s_4bf2(m, r);
            break;
        default:
            return -1;
        }
        r->a[7] += 4u;                             /* 0x004BCE/0x4BD8/0x4BE4 rts */
        return 0;
    }

    r->d[0] = set_word(r->d[0], mode);             /* 0x004B78..0x004B7C */
    if (mode == 1u) {                              /* 0x004B86 cmpi.w #$1 */
        s_4be6(m, r);                              /* 0x004B8C bsr.w $4be6 */
    } else {
        s_4bf2(m, r);                              /* 0x004B92 bsr.w $4bf2 */
    }
    r->a[7] += 4u;                                 /* 0x004BCE rts */
    return 0;
}
