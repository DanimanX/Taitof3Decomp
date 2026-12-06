/* ROM 0x00DBDA: tick player HUD "insert coin / press start" state (state 2,
 * substate 1): if start is pressed (bit 7 of input+2) and credits A5-0x7DDE > 0,
 * consume one credit (0x0ED5EA), log via 0x0F4CB8, enter game state 2 /
 * player state 0x400 / char state 1 and call 0x0B2AE8; otherwise step
 * animation (0x00E824) and update tiles via 0x00DC54 and 0x00DCD0.
 * Fixed: 0x00DBF2 movem.l d0-d7/a0-a6 (60 bytes) is now written below SP. */
#include "bb_auto.h"

#define SX(x) ((uint32_t)(int32_t)(int16_t)(uint16_t)(x))

/* ROM 0x0ED5EA: decrement credit counter A5-0x7DDE. */
static void h_0ED5EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 - 0x7DDEu, (uint16_t)(rd16(m, a5 - 0x7DDEu) - 1u)); /* 0x0ED5EA */
    r->a[7] += 4u;                                               /* 0x0ED5EE rts */
}

/* ROM 0x0F4F30: format long arg as (count*2) hex digits via 0x0F4FB4 and push
 * packed bytes into console ring via 0x0F4F8A. */
static int h_0F4F30(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sv_a6 = r->a[6], sv_d2 = r->d[2];
    uint32_t frame_a6, a0;
    uint16_t cnt, d2;

    r->a[7] -= 4u;
    frame_a6 = r->a[7];
    wr32(m, frame_a6, sv_a6);                                    /* 0x0F4F30 link.w a6,#0 */
    r->a[6] = frame_a6;
    r->a[7] -= 4u;
    wr32(m, r->a[7], sv_d2);                                     /* 0x0F4F34 movem.l d2,-(a7) */

    cnt = rd16(m, frame_a6 + 0x0Cu);                             /* 0x0F4F38 */
    push_word(m, r, (uint16_t)(cnt << 1));                       /* 0x0F4F3C-0x0F4F3E */
    push_word(m, r, 0x0030u);                                    /* 0x0F4F40 */
    push_long(m, r, a5 - 0x7226u);                               /* 0x0F4F44 */
    push_long(m, r, rd32(m, frame_a6 + 8u));                     /* 0x0F4F48 */
    push_long(m, r, 0x000F4F50u);                                /* 0x0F4F4C bsr.w 0x0F4FB4 */
    if (Bb_0F4FB4(m, r) < 0)
        return -1;
    r->a[7] += 12u;                                              /* 0x0F4F50 */

    a0 = a5 - 0x7226u;                                           /* 0x0F4F54 */
    d2 = (uint16_t)(cnt - 1u);                                   /* 0x0F4F58-0x0F4F5C */
    for (;;) {
        uint8_t hi = (uint8_t)((rd8(m, a0++) - 0x30u) << 4);     /* 0x0F4F5E-0x0F4F64 */
        uint8_t lo = (uint8_t)(rd8(m, a0++) - 0x30u);            /* 0x0F4F66-0x0F4F68 */
        uint8_t b = (uint8_t)(hi | lo);                          /* 0x0F4F6C */
        r->a[7] -= 4u;
        wr32(m, r->a[7], a0);                                    /* 0x0F4F6E */
        r->a[7] -= 2u;
        wr8(m, r->a[7], b);                                      /* 0x0F4F72 move.b d0,-(a7) */
        push_long(m, r, 0x000F4F78u);                            /* 0x0F4F74 bsr.w 0x0F4F8A */
        if (Bb_0F4F8A(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                           /* 0x0F4F78 */
        a0 = rd32(m, r->a[7]);                                   /* 0x0F4F7A */
        r->a[7] += 4u;
        d2 = (uint16_t)(d2 - 1u);                                /* 0x0F4F7E dbra */
        if (d2 == 0xFFFFu)
            break;
    }
    r->d[2] = sv_d2;                                             /* 0x0F4F82 */
    r->a[6] = sv_a6;                                             /* 0x0F4F86 unlk a6 */
    r->a[7] = frame_a6 + 8u;                                     /* 0x0F4F88 rts */
    return 0;
}

/* ROM 0x0F4CB8: emit 0xB0|player, 2-byte BCD/hex round word, 0xFF to console ring. */
static int h_0F4CB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv_a6 = r->a[6];
    uint32_t frame_a6;
    uint8_t p;
    uint16_t w;

    r->a[7] -= 4u;
    frame_a6 = r->a[7];
    wr32(m, frame_a6, sv_a6);                                    /* 0x0F4CB8 link.w a6,#0 */
    r->a[6] = frame_a6;

    p = (uint8_t)(rd8(m, frame_a6 + 8u) | 0xB0u);                /* 0x0F4CBC-0x0F4CC0 */
    r->a[7] -= 2u;
    wr8(m, r->a[7], p);                                          /* 0x0F4CC4 move.b d0,-(a7) */
    push_long(m, r, 0x000F4CCAu);                                /* 0x0F4CC6 bsr.w 0x0F4F8A */
    if (Bb_0F4F8A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                               /* 0x0F4CCA */

    w = rd16(m, frame_a6 + 0x0Au);                               /* 0x0F4CCC */
    push_word(m, r, 0x0002u);                                    /* 0x0F4CD2 */
    push_long(m, r, SX(w));                                      /* 0x0F4CD0, 0x0F4CD6 */
    push_long(m, r, 0x000F4CDCu);                                /* 0x0F4CD8 bsr.w 0x0F4F30 */
    if (h_0F4F30(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                               /* 0x0F4CDC */

    r->a[7] -= 2u;
    wr8(m, r->a[7], 0xFFu);                                      /* 0x0F4CDE move.b #$ff,-(a7) */
    push_long(m, r, 0x000F4CE6u);                                /* 0x0F4CE2 bsr.w 0x0F4F8A */
    if (Bb_0F4F8A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                               /* 0x0F4CE6 */

    r->a[6] = sv_a6;                                             /* 0x0F4CE8 unlk a6 */
    r->a[7] = frame_a6 + 8u;                                     /* 0x0F4CEA rts */
    return 0;
}

/* ROM 0x0B2AE8: if A5-0x326B == 2, add 3 to A5+0x6D3C clamped to 0x1E. */
static void h_0B2AE8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x326Bu) == 2u) {                            /* 0x0B2AE8 */
        int16_t v = (int16_t)(rd16(m, a5 + 0x6D3Cu) + 3);        /* 0x0B2AF0 */
        if (v > 0x1E)                                            /* 0x0B2B02-0x0B2B08 */
            v = 0x1E;                                            /* 0x0B2B0A */
        wr16(m, a5 + 0x6D3Cu, (uint16_t)v);
    }
    r->a[7] += 4u;                                               /* 0x0B2B10 rts */
}

/* ROM 0x00DC54: enable sprite A6 and update its tile (+4). */
static void h_00DC54(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0, a1;
    uint16_t d0;

    wr8(m, a6, (uint8_t)(rd8(m, a6) | 0x04u));                   /* 0x00DC54 */
    d0 = (uint16_t)(rd16(m, a6 + 0x2Au) + rd16(m, a6 + 0x2Cu));  /* 0x00DC58-0x00DC5C */
    a0 = rd32(m, 0x0000DC78u + SX(d0) * 4u);                     /* 0x00DC60 */
    a1 = rd32(m, a6 + 0x1Eu);                                    /* 0x00DC64 */
    d0 = rd16(m, a6 + 0x22u);                                    /* 0x00DC68 */
    d0 = rd16(m, a1 + SX(d0) * 4u);                              /* 0x00DC6C */
    wr16(m, a6 + 4u, rd16(m, a0 + SX(d0) * 2u - 2u));            /* 0x00DC70 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                               /* 0x00DC76 rts */
}

/* ROM 0x00DCD0: enable sprite A6+0x80 (A4) and update its tile (+4) from 0x00DCEA. */
static void h_00DCD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a4 = a6 + 0x80u, a0;
    uint16_t d0;

    wr8(m, a4, (uint8_t)(rd8(m, a4) | 0x04u));                   /* 0x00DCD0-0x00DCD4 */
    a0 = rd32(m, a6 + 0x1Eu);                                    /* 0x00DCD8 */
    d0 = rd16(m, a6 + 0x22u);                                    /* 0x00DCDC */
    d0 = rd16(m, a0 + SX(d0) * 4u);                              /* 0x00DCE0 */
    wr16(m, a4 + 4u, rd16(m, 0x0000DCEAu + SX(d0) * 2u));        /* 0x00DCE4 */
    r->a[4] = a4;
    r->a[0] = a0;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[7] += 4u;                                               /* 0x00DCEA rts */
}

int Bb_00DBDA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0;
    uint16_t d7 = (uint16_t)r->d[7];

    a0 = rd32(m, 0x0000DC4Cu + SX(d7) * 4u);                     /* 0x00DBDA */
    r->a[0] = a0;
    if ((rd8(m, a0 + 2u) & 0x80u) != 0u && rd16(m, a5 - 0x7DDEu) != 0u) { /* 0x00DBDE-0x00DBEA */
        uint32_t sv[15];
        push_long(m, r, 0x0000DBF2u);                            /* 0x00DBEC jsr 0x0ED5EA */
        h_0ED5EA(m, r);

        for (int i = 0; i < 8; i++) sv[i] = r->d[i];             /* 0x00DBF2 movem.l d0-d7/a0-a6,-(a7) */
        for (int i = 0; i < 7; i++) sv[8 + i] = r->a[i];
        r->a[7] -= 60u;
        for (int i = 0; i < 15; i++)
            wr32(m, r->a[7] + 4u * (uint32_t)i, sv[i]);

        push_word(m, r, rd16(m, a5 + 0xF4u));                    /* 0x00DBF6 */
        r->a[7] -= 2u;
        wr8(m, r->a[7], (uint8_t)d7);                            /* 0x00DBFA move.b d7,-(a7) */
        push_long(m, r, 0x0000DC02u);                            /* 0x00DBFC jsr 0x0F4CB8 */
        if (h_0F4CB8(m, r) < 0)
            return -1;
        r->a[7] += 4u;                                           /* 0x00DC02 */
        r->a[7] += 60u;                                          /* 0x00DC04 movem.l (a7)+ */
        for (int i = 0; i < 8; i++) r->d[i] = sv[i];
        for (int i = 0; i < 7; i++) r->a[i] = sv[8 + i];

        wr8(m, a5 + 0x0200u, 2u);                                /* 0x00DC08 */
        wr16(m, a5 + 0x0184u + SX(d7) * 2u, 0x0400u);            /* 0x00DC0E */
        wr8(m, a5 - 0x3280u + SX(d7), 1u);                       /* 0x00DC16 */
        wr32(m, a5 + 0x0230u + SX(d7) * 4u, 0u);                 /* 0x00DC1E */
        wr16(m, a5 + 0x0242u + SX(d7) * 2u, 0u);                 /* 0x00DC24 */
        push_long(m, r, 0x0000DC30u);                            /* 0x00DC2A jsr 0x0B2AE8 */
        h_0B2AE8(m, r);
        r->a[7] += 4u;                                           /* 0x00DC30 rts */
        return 0;
    }

    push_long(m, r, 0x0000DC36u);                                /* 0x00DC32 bsr.w 0x00E824 */
    if (Bb_00E824(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000DC3Au);                                /* 0x00DC36 bsr.w 0x00DC54 */
    h_00DC54(m, r);
    push_long(m, r, 0x0000DC3Eu);                                /* 0x00DC3A bsr.w 0x00DCD0 */
    h_00DCD0(m, r);
    r->a[7] += 4u;                                               /* 0x00DC3E rts */
    return 0;
}
