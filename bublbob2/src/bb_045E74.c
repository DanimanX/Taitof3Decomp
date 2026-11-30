/* ROM 0x045E74: per-player attachment sprites: for both players (status byte
 * A5-0x3280+i >= 2 and the game state A5-0x326B >= 2) the six bit fields of
 * the long A5+0x28A+4i pick a handler for each of the six 0x20-byte sprite
 * records at A5-0x6E38 (bit 2 of each record byte is cleared first); the
 * player object is at A5-0x36B8+0x80i. */
#include "bb_auto.h"

/* N flag of cmpi.b #2,<v> */
static int lt2(uint8_t v) { return ((uint8_t)(v - 2u) & 0x80u) != 0u; }

/* common record set-up: 84, x/y copied from the player, tile, attr, link */
static void rec(const f3mem_t *m, uint32_t a3, uint32_t a4, uint16_t tile, uint8_t attr)
{
    wr8(m, a4, 0x84u);
    wr16(m, a4 + 6u, rd16(m, a3 + 6u));
    wr16(m, a4 + 0x0Au, rd16(m, a3 + 0x0Au));
    wr16(m, a4 + 4u, tile);
    wr8(m, a4 + 0x0Eu, attr);
}

static void link12(const f3mem_t *m, uint32_t a3, uint32_t a4)
{
    wr16(m, a4 + 0x12u, (uint16_t)(rd16(m, a3 + 0x12u) - 1u)); /* move.w $12(a3) ; subq.w #1 */
}

/* 0x04602C (no capture reaches it yet, not counted): bubble sprite (player state A5-0x3280+i == 2) swaying with
 * the frame counter through the sine table 0x005D16 */
static void h_04602C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3], a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, q, rem;
    int32_t p;

    if (rd8(m, a5 - 0x3280u + (uint32_t)(int32_t)(int16_t)r->d[6]) != 2u) /* 0x04602C */
        goto out;
    rec(m, a3, a4, 0x0D6Au, 0x10u);            /* 0x046038-0x046054 */
    wr16(m, a4 + 0x0Au, (uint16_t)(rd16(m, a4 + 0x0Au) - 0x16u)); /* 0x046048 */
    wr16(m, r->a[6] + 0x10u, 0x4000u);         /* 0x04605A */
    link12(m, a3, a4);                         /* 0x046060 */
    d0 = rd16(m, a5 - 0x7FFEu);                /* 0x04606A-0x04606E */
    q = d0 / 0x28u; rem = d0 % 0x28u;          /* 0x046072 divu.w #$28 */
    d0 = (q << 16) | rem;                      /* 0x046076 swap */
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0; /* 0x046078 ext.l */
    d0 <<= 8;                                  /* 0x04607A lsl.l #8 */
    q = d0 / 0x28u; rem = d0 % 0x28u;          /* 0x04607C divu.w #$28 */
    d0 = (rem << 16) | (q & 0xFFu);            /* 0x046080 andi.w #$ff */
    p = (int32_t)(int16_t)rd16(m, 0x005D16u + (uint32_t)(int32_t)(int16_t)d0 * 2u) * 8; /* 0x046084 ; muls.w #8 */
    r->d[2] = ((uint32_t)p >> 16) | ((uint32_t)p << 16); /* 0x046090 swap */
    wr16(m, a4 + 6u, (uint16_t)(rd16(m, a4 + 6u) + (uint16_t)r->d[2])); /* 0x046092 */
    r->d[0] = d0;
    r->d[1] = 0u;                              /* 0x04606C moveq #0,d1 */
out:
    r->a[7] += 4u;                             /* 0x046096 rts */
}

/* 0x0461D6 (no capture reaches it yet, not counted): shield sprite when the player has one (word $3E) and is not in
 * state 9, flipped with the player (bit 1 of its flags), x +/-10 */
static void h_0461D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3], a4 = r->a[4];
    uint32_t d0;

    if (rd16(m, a3 + 0x3Eu) == 0u || rd16(m, a3 + 0x30u) == 9u) /* 0x0461D6 / 0x0461DE */
        goto out;
    rec(m, a3, a4, 0x062Au, 0u);               /* 0x0461E6-0x0461FC */
    wr16(m, r->a[6] + 0x10u, 0u);              /* 0x046202 */
    link12(m, a3, a4);                         /* 0x046208 */
    d0 = (rd8(m, a3) & 0x02u) ? 0xFFFFFFFFu : 0u; /* 0x046212 bfexts (a3){6:1} */
    wr8(m, a4, (uint8_t)((rd8(m, a4) & ~0x02u) | (d0 & 0x02u))); /* 0x046216 bfins d0,(a4){6:1} */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, 0x00046226u + (uint32_t)(int32_t)(int16_t)d0 * 2u); /* 0x04621A */
    wr16(m, a4 + 6u, (uint16_t)(rd16(m, a4 + 6u) + (uint16_t)d0)); /* 0x04621E */
    r->d[0] = d0;
out:
    r->a[7] += 4u;                             /* 0x046222 rts */
}

static int call(const f3mem_t *m, f3regs_t *r, uint32_t tbl, uint32_t ret)
{
    uint32_t t = rd32(m, tbl + r->d[0] * 4u);

    push_long(m, r, ret);
    switch (t) {
    case 0x00046228u: r->a[7] += 4u; return 0; /* bare rts */
    case 0x0004602Cu: h_04602C(m, r); return 0;
    case 0x000461D6u: h_0461D6(m, r); return 0;
    default: return -1;                    /* 0x046098 not translated yet */
    }
}

int Bb_045E74(const f3mem_t *m, f3regs_t *r)
{
    static const struct { uint8_t off, w; uint32_t tbl, ret; } f[6] = {
        { 0, 2, 0x00045F44u, 0x00045EA8u }, { 2, 1, 0x00045F54u, 0x00045EBAu },
        { 3, 1, 0x00045F5Cu, 0x00045ECCu }, { 4, 2, 0x00045F64u, 0x00045EDEu },
        { 6, 3, 0x00045F74u, 0x00045EF0u }, { 9, 2, 0x00045F94u, 0x00045F02u },
    };
    uint32_t a5 = r->a[5];
    int k;

    r->a[6] = a5 - 0x3280u;                    /* 0x045E74 */
    r->a[4] = a5 - 0x6E38u;                    /* 0x045E78 */
    r->a[3] = a5 - 0x36B8u;                    /* 0x045E7C */
    r->d[7] = 1u;                              /* 0x045E80 moveq #1,d7 */
    r->d[6] = 0u;                              /* 0x045E82 moveq #0,d6 */
    for (;;) {
        uint8_t st = rd8(m, r->a[6]);

        r->a[6] += 1u;                         /* 0x045E84 cmpi.b #2,(a6)+ */
        if (lt2(st) || lt2(rd8(m, a5 - 0x326Bu))) { /* 0x045E88 / 0x045E8C */
            for (k = 0; k < 6; k++) {          /* 0x045F08-0x045F34 */
                wr8(m, r->a[4], (uint8_t)(rd8(m, r->a[4]) & ~0x04u));
                r->a[4] += 0x20u;
            }
        } else {
            r->d[5] = rd32(m, a5 + 0x28Au + (uint32_t)(int32_t)(int16_t)r->d[6] * 4u); /* 0x045E94 */
            for (k = 0; k < 6; k++) {          /* 0x045E9A-0x045F02 */
                r->d[0] = (r->d[5] >> (32 - f[k].off - f[k].w)) & ((1u << f[k].w) - 1u); /* bfextu */
                wr8(m, r->a[4], (uint8_t)(rd8(m, r->a[4]) & ~0x04u)); /* bclr.b #2,(a4) */
                if (call(m, r, f[k].tbl, f[k].ret) < 0)
                    return -1;
                r->a[4] += 0x20u;              /* adda.w #$20,a4 */
            }
        }
        r->a[3] += 0x80u;                      /* 0x045F38 */
        r->d[6] += 1u;                         /* 0x045F3C addq.l #1,d6 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[7] - 1u); /* 0x045F3E dbra */
        if ((uint16_t)r->d[7] == 0xFFFFu)
            break;
    }
    r->a[7] += 4u;                             /* 0x045F42 rts */
    return 0;
}
