/* ROM 0x1729CA: one pass of the test-mode menu's per-row update. It reads the
 * pad byte 0x4000B8 through the scroll helper 0x172602, stores the result in
 * the frame's +0xC slot and, when the 0x14-tick counter at +0x4(a6) runs out,
 * plays the row sound (0x3136 and 0x2F3A) and reloads the counter with
 * 0xFFFF. It then bumps the 0x78-tick counter at +0x6(a6) (sound 0x0E and a
 * reset when it overflows) and prints the ">" marker string 0x1749F2 into the
 * text buffer at A2+0xD94 through 0x69F4. The captured exit is 0x172A54, the
 * start of the row-highlight block below it.
 *
 *   1729CA  btst.l d0,(a6)+ ; cmp.l d2,d4 ; bne.w 0x172A54
 *   1729D2  ... counter/sound/text block ...
 *   172A54  exit PC
 */
#include "ea_auto.h"

/* 0x172602: advance a word toward a limit by a step, `count` times, where
 * count is 1 or 10 depending on the tick at 0x40CEC8; bit 3 of the mode word
 * reverses the step and both bit 3 and 2 together clear the tick. */
static int h_172602(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];                       /* -> return address */
    uint32_t sv3 = r->d[3], sv4 = r->d[4], sv5 = r->d[5];
    uint32_t a0 = 0x0040CEC8u;
    uint16_t d5, d1, d0;
    uint32_t d3, d4;

    r->a[7] -= 12u;                              /* 0x172602 movem.l d3-d5 */
    r->a[0] = a0;                                /* 0x17260E movea.l #$40cec8 */
    d5 = rd16(m, r->a[7] + 0x10u);               /* 0x172606 move.w $10(a7),d5 */
    d1 = rd16(m, r->a[7] + 0x12u);               /* 0x17260A move.w $12(a7),d1 */

    if ((d5 & 0x0004u) != 0u && (d5 & 0x0008u) != 0u) {   /* 0x172616/0x172622 */
        wr16(m, a0, 0u);                         /* 0x172674 clr.w (a0) */
        goto out;
    }
    if (rd16(m, a0) != 0u && (int16_t)rd16(m, a0) <= 0x0014)  /* 0x172624/0x17262C */
        goto tick;
    d3 = ((int16_t)rd16(m, a0) >= (int16_t)0x012C) ? 0xAu : 1u;  /* 0x17262E */
    d4 = 0u;                                     /* 0x17263A moveq #0,d4 */
    while ((int32_t)d4 < (int32_t)d3) {          /* 0x172666 cmp.l d3,d4 ; blt */
        if ((d5 & 0x0008u) != 0u)                /* 0x17263E */
            d1 = (uint16_t)(d1 - rd16(m, r->a[7] + 0x18u));  /* 0x17264C */
        else
            d1 = (uint16_t)(d1 + rd16(m, r->a[7] + 0x18u));  /* 0x172646 */
        if ((int16_t)d1 > (int16_t)rd16(m, r->a[7] + 0x16u)) /* 0x172650 */
            d1 = rd16(m, r->a[7] + 0x16u);       /* 0x172656 */
        if ((int16_t)d1 < (int16_t)rd16(m, r->a[7] + 0x14u)) /* 0x17265A */
            d1 = rd16(m, r->a[7] + 0x14u);       /* 0x172660 */
        d4++;                                    /* 0x172664 addq.l #1,d4 */
    }
tick:
    if ((int16_t)rd16(m, a0) < (int16_t)0x012C)   /* 0x17266A */
        wr16(m, a0, (uint16_t)(rd16(m, a0) + 1u));
out:
    d0 = d1;                                     /* 0x172676 move.w d1,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->d[3] = sv3;
    r->d[4] = sv4;
    r->d[5] = sv5;
    r->a[7] = sp + 4u;                           /* 0x17267C rts */
    return 0;
}

/* 0x2E8C command block: first byte is the count, the rest the payload; the
 * callee copies it into the DPRAM ring at A1+D1. */
static void snd_blk(const f3mem_t *m, f3regs_t *r, uint32_t ret,
                    const uint8_t *bytes, unsigned n)
{
    uint32_t a2 = r->a[5] - 0x7E2Cu;

    for (unsigned i = 0; i < n; i++)
        wr8(m, a2 + i, bytes[i]);
    push_long(m, r, ret);
    Ea_002E8C(m, r);
}

/* 0x3178: voice on/off pair off the record byte (A0)&0x7F. */
static void h_31_78(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint8_t d0 = (uint8_t)(rd8(m, a0) & 0x7Fu);
    uint8_t d2 = rd8(m, a5 - 0x7EACu + d0);

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    if (d2 == 0u)                                /* 0x31788 beq */
        return;
    wr8(m, a5 - 0x7EACu + d0, 0u);               /* 0x318A clr.b */
    {
        const uint8_t b1[4] = { 0x04u, 0x86u, d2, 0x00u };  /* 0x3192 */
        snd_blk(m, r, 0x0031A0u, b1, 4u);
    }
    {
        const uint8_t b2[3] = { 0x03u, 0x82u, d2 };         /* 0x31A4 */
        snd_blk(m, r, 0x0031AEu, b2, 3u);
    }
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
}

/* 0x31B0: note off for the channel record; clears the 0x9EAE word and the
 * 0x9E8F byte and queues a 0x58F block. */
static void h_31_B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint16_t d0 = (uint16_t)(((uint16_t)(rd8(m, a0) - 1u)) << 3); /* 0x31B4/0x31B8 */
    uint32_t idx;
    uint32_t a3, a2;

    d0 = (uint16_t)((d0 & 0xFF00u) | (uint8_t)(d0 + rd8(m, a0 + 2u))); /* 0x31BA add.b */
    idx = (uint32_t)(int32_t)(int16_t)d0;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;

    a3 = a5 + 0x9EAEu + idx * 2u;                /* 0x31BE */
    if (rd16(m, a3) == 0u)                       /* 0x31C4 tst.w ; beq */
        return;
    a2 = a5 + 0x9E8Fu + idx;                     /* 0x31C8 */
    d0 = (uint16_t)rd8(m, a2);
    if (d0 == 0u)                                /* 0x31D0 beq */
        return;
    wr16(m, a3, 0u);                             /* 0x31D2 clr.w */
    wr8(m, a2, 0u);                              /* 0x31D4 clr.b */
    {
        const uint8_t b[5] = { 0x05u, 0x8Fu, rd8(m, a0), rd8(m, a0 + 2u),
                               (uint8_t)d0 };   /* 0x31DA..0x31E4 */
        snd_blk(m, r, 0x0031EAu, b, 5u);
    }
}

/* 0x3136: the same DPRAM ring as 0x2F3A but its own handler table at 0x316E
 * (offsets 0x0A voice pair, 0x42 channel off, 0x7E bare rts). */
static int h_3136(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2];
    uint32_t sv_a0 = r->a[0], sv_a1 = r->a[1], sv_a2 = r->a[2], sv_a3 = r->a[3];
    uint32_t a1 = 0x00C00000u;
    uint16_t id, d1, off;
    uint32_t a0;

    r->a[7] -= 28u;                              /* 0x3136 movem.l d0-d2/a0-a3 */
    id = rd16(m, r->a[7] + 0x20u);               /* 0x313A move.w $20(a7),d0 */
    d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);  /* 0x3144 */
    a0 = rd32(m, rd32(m, a5 - 0x7EB4u)
                 + (uint32_t)((int32_t)(int16_t)id * 4));  /* 0x314A */
    off = (uint16_t)rd8(m, a0);                  /* 0x3152 moveq #0,d0/move.b (a0)+ */
    a0 += 1u;
    off = rd16(m, 0x316Eu + (uint32_t)off * 2u); /* 0x3156 */
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | off;

    switch (off) {
    case 0x000Au: h_31_78(m, r); break;
    case 0x0042u: h_31_B0(m, r); break;
    case 0x007Eu: break;                         /* 0x31EC bare rts */
    default:
        r->d[0] = sv_d0; r->d[1] = sv_d1; r->d[2] = sv_d2;
        r->a[0] = sv_a0; r->a[1] = sv_a1; r->a[2] = sv_a2; r->a[3] = sv_a3;
        r->a[7] += 28u + 4u;
        return -1;
    }
    /* 0x3162 add.w d1,d1 ; 0x3164 move.w d1,$480(a1) */
    d1 = (uint16_t)(rd16(m, r->a[1] + 0x480u));
    d1 = (uint16_t)(d1 + d1);
    wr16(m, r->a[1] + 0x480u, d1);

    r->d[0] = sv_d0; r->d[1] = sv_d1; r->d[2] = sv_d2;
    r->a[0] = sv_a0; r->a[1] = sv_a1; r->a[2] = sv_a2; r->a[3] = sv_a3;
    r->a[7] += 28u + 4u;                         /* 0x316C rts */
    return 0;
}

int Ea_1729CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint32_t a2 = r->a[2];
    uint32_t d3 = r->d[3], d4 = r->d[4], d6 = r->d[6];

    /* 0x1729CA btst.l d0,(a6)+ : flags only, A6 post-increments (the frame
     * slots below are addressed off the incremented A6). */
    (void)rd8(m, a6);
    a6 += 1u;
    r->a[6] = a6;

    /* 0x1729CC cmp.l d2,d4 ; bne.w 0x172A54 (the row-highlight block) */
    if (d4 != r->d[2])
        return 0;                                /* exit PC 0x172A54 */

    /* 0x1729D2 move.l d6,-$c(a6) */
    wr32(m, a6 - 0x0Cu, d6);

    /* 0x1729D6..0x1729EA: 0x172602(1, 0x40, 0, d6, byte 0x4000B8) */
    push_word(m, r, 0x0001u);
    push_word(m, r, 0x0040u);
    push_word(m, r, 0x0000u);
    push_word(m, r, (uint16_t)d6);
    r->d[0] = (r->d[0] & 0xFFFF0000u)
              | (uint32_t)rd8(m, 0x4000B8u);     /* 0x1729E2 moveq/move.b */
    push_word(m, r, (uint16_t)r->d[0]);
    push_long(m, r, 0x1729F0u);
    if (h_172602(m, r) < 0)
        return -1;
    r->a[7] += 10u;                              /* 0x1729F0 lea $a(a7),a7 */

    /* 0x1729F4 ext.l d0 ; move.l d0,d6 */
    r->d[6] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];
    d6 = r->d[6];

    /* 0x1729F8 cmp.l -$c(a6),d6 ; beq ; move.w #$14,-$4(a6) */
    if (d6 != rd32(m, a6 - 0x0Cu))
        wr16(m, a6 - 4u, 0x0014u);
    wr16(m, a6 - 4u, (uint16_t)(rd16(m, a6 - 4u) - 1u));  /* 0x172A04 */
    if (rd16(m, a6 - 4u) == 0u) {                /* 0x172A08 bne */
        push_word(m, r, (uint16_t)d3);           /* 0x172A0A */
        push_long(m, r, 0x172A12u);
        if (h_3136(m, r) < 0)
            return -1;                           /* 0x172A0C jsr $3136 */
        push_word(m, r, (uint16_t)d3);           /* 0x172A12 */
        push_long(m, r, 0x172A1Au);
        if (Ea_002F3A(m, r) < 0)
            return -1;                           /* 0x172A14 jsr $2f3a */
        r->a[7] += 4u;                           /* 0x172A1A addq.l #$4,a7 */
        wr16(m, a6 - 4u, 0xFFFFu);               /* 0x172A1C */
    }

    /* 0x172A22 addq.w #1,-$6(a6) ; move.w -$6(a6),d0 ; cmpi.w #$78,d0 */
    wr16(m, a6 - 6u, (uint16_t)(rd16(m, a6 - 6u) + 1u));
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a6 - 6u);
    if ((int16_t)(uint16_t)r->d[0] > 0x0078) {   /* 0x172A2E ble */
        push_word(m, r, 0x000Eu);                /* 0x172A30 */
        push_long(m, r, 0x172A3Cu);
        if (Ea_002F3A(m, r) < 0)
            return -1;
        r->a[7] += 2u;                           /* 0x172A3A */
        wr16(m, a6 - 6u, 0u);                    /* 0x172A3C */
    }

    /* 0x172A40..0x172A50: draw string 0x1749F2 into A2+0xD94, colour 5 */
    push_word(m, r, 0x0005u);
    push_long(m, r, a2 + 0x0D94u);
    push_long(m, r, 0x1749F2u);
    push_long(m, r, 0x172A50u);
    if (Ea_0069F4(m, r) < 0)
        return -1;
    r->a[7] += 10u;                              /* 0x172A50 lea $a(a7),a7 */

    (void)a5; (void)d4;
    return 0;                                    /* exit PC 0x172A54 */
}
