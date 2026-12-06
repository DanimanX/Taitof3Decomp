/* ROM 0x00DA92: enter the player HUD "insert coin / press start" state
 * Fixed (stack pass 2): h_019852 rebuilt as the real 0x019852 (movem + Line-A 0xA01F frame); 0x00DBF2 movem frame written.
 * (state 2, substate 0): initialize 4 HUD sprite slots at A6, clear bit 2 of
 * the remaining 4 slots, queue palette via 0x019852, set substate 1, and
 * tail-call 0x00DBDA. */
#include "bb_auto.h"

#define SX(x) ((uint32_t)(int32_t)(int16_t)(uint16_t)(x))

/* ROM 0x019852: queue palette DMA (Line-A 0xA01F -> 0x0EA2BC -> 0x0ED85C)
 * for player slot arg2 and palette arg1. Preserves all regs except SP. */
static int h_019852(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_a6 = r->a[6];
    uint16_t w0 = (uint16_t)(rd16(m, sp + 6u) << 8); /* 0x019856-0x01985A */
    uint16_t w1 = (uint16_t)(rd16(m, sp + 4u) << 7); /* 0x01985C-0x019860 */
    uint32_t frame, trap_sp;

    r->a[7] = sp - 8u;                                 /* 0x019852 movem.l d0-d1,-(a7) */
    wr32(m, sp - 8u, sv_d0);
    wr32(m, sp - 4u, sv_d1);
    push_long(m, r, 0x0001988Cu + SX(w1));             /* 0x019862 pea.l */
    push_long(m, r, 0x00445000u + SX(w0));             /* 0x019866 pea.l */
    push_word(m, r, 0x0020u);                          /* 0x01986E */
    push_word(m, r, 0x0004u);                          /* 0x019872 */
    push_word(m, r, 0x0004u);                          /* 0x019876 */
    push_word(m, r, 0x0004u);                          /* 0x01987A */
    /* 0x01987E dc.w $a01f: Line-A exception frame (SR, PC, vector 0x28).
     * CCR at the trap is set by 0x019860 lsl.w #$7,d1 (X unchanged). */
    r->a[7] -= 8u;
    trap_sp = r->a[7];
    wr16(m, trap_sp + 0u, 0x2700u);   /* supervisor SR pushed by the A-line trap */
    wr32(m, trap_sp + 2u, 0x00019882u);
    wr16(m, trap_sp + 6u, 0x0028u);
    push_long(m, r, sv_a6);                            /* link a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                                     /* movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    push_long(m, r, 0x000EA2DAu);                      /* 0x0EA2D4 jsr 0x0ED85C */
    if (Bb_0ED85C(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);                      /* movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                           /* unlk a6 ; rte */
    r->a[7] = trap_sp + 8u;
    r->a[7] += 16u;                                    /* 0x019882 adda.w #$10,a7 */
    r->d[0] = rd32(m, sp - 8u);                         /* 0x019886 movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                                  /* 0x01988A rts */
    return 0;
}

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
    wr32(m, frame_a6, sv_a6);                                    /* 0x0F4F30 */
    r->a[6] = frame_a6;
    r->a[7] -= 4u;
    wr32(m, r->a[7], sv_d2);                                     /* 0x0F4F34 */

    cnt = rd16(m, frame_a6 + 0x0Cu);                             /* 0x0F4F38 */
    push_word(m, r, (uint16_t)(cnt << 1));                       /* 0x0F4F3C-0x0F4F3E */
    push_word(m, r, 0x0030u);                                    /* 0x0F4F40 */
    push_long(m, r, a5 - 0x7226u);                               /* 0x0F4F44 */
    push_long(m, r, rd32(m, frame_a6 + 8u));                     /* 0x0F4F48 */
    push_long(m, r, 0x000F4F50u);                                /* 0x0F4F4C */
    if (Bb_0F4FB4(m, r) < 0)
        return -1;
    r->a[7] += 12u;                                              /* 0x0F4F50 */

    a0 = a5 - 0x7226u;                                           /* 0x0F4F54 */
    d2 = (uint16_t)(cnt - 1u);                                   /* 0x0F4F58-0x0F4F5C */
    for (;;) {
        uint8_t hi = (uint8_t)((rd8(m, a0++) - 0x30u) << 4);
        uint8_t lo = (uint8_t)(rd8(m, a0++) - 0x30u);
        uint8_t b = (uint8_t)(hi | lo);
        r->a[7] -= 4u;
        wr32(m, r->a[7], a0);
        r->a[7] -= 2u;
        wr8(m, r->a[7], b);
        push_long(m, r, 0x000F4F78u);
        if (Bb_0F4F8A(m, r) < 0)
            return -1;
        r->a[7] += 2u;
        a0 = rd32(m, r->a[7]);
        r->a[7] += 4u;
        d2 = (uint16_t)(d2 - 1u);
        if (d2 == 0xFFFFu)
            break;
    }
    r->d[2] = sv_d2;
    r->a[6] = sv_a6;
    r->a[7] = frame_a6 + 8u;
    return 0;
}

/* ROM 0x0F4CB8: emit 0xB0|player, 2-byte round word, 0xFF to console ring. */
static int h_0F4CB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv_a6 = r->a[6];
    uint32_t frame_a6;
    uint8_t p;
    uint16_t w;

    r->a[7] -= 4u;
    frame_a6 = r->a[7];
    wr32(m, frame_a6, sv_a6);                                    /* 0x0F4CB8 */
    r->a[6] = frame_a6;

    p = (uint8_t)(rd8(m, frame_a6 + 8u) | 0xB0u);                /* 0x0F4CBC-0x0F4CC0 */
    r->a[7] -= 2u;
    wr8(m, r->a[7], p);                                          /* 0x0F4CC4 */
    push_long(m, r, 0x000F4CCAu);                                /* 0x0F4CC6 */
    if (Bb_0F4F8A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                               /* 0x0F4CCA */

    w = rd16(m, frame_a6 + 0x0Au);                               /* 0x0F4CCC */
    push_word(m, r, 0x0002u);                                    /* 0x0F4CD2 */
    push_long(m, r, SX(w));                                      /* 0x0F4CD0, 0x0F4CD6 */
    push_long(m, r, 0x000F4CDCu);                                /* 0x0F4CD8 */
    if (h_0F4F30(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                               /* 0x0F4CDC */

    r->a[7] -= 2u;
    wr8(m, r->a[7], 0xFFu);                                      /* 0x0F4CDE */
    push_long(m, r, 0x000F4CE6u);                                /* 0x0F4CE2 */
    if (Bb_0F4F8A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                               /* 0x0F4CE6 */

    r->a[6] = sv_a6;
    r->a[7] = frame_a6 + 8u;
    return 0;
}

/* ROM 0x0B2AE8: if A5-0x326B == 2, add 3 to A5+0x6D3C clamped to 0x1E. */
static void h_0B2AE8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x326Bu) == 2u) {                            /* 0x0B2AE8 */
        int16_t v = (int16_t)(rd16(m, a5 + 0x6D3Cu) + 3);
        if (v > 0x1E)
            v = 0x1E;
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

/* ROM 0x00DBDA: tick player HUD state 2 substate 1. */
static int h_00DBDA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0;
    uint16_t d7 = (uint16_t)r->d[7];

    a0 = rd32(m, 0x0000DC4Cu + SX(d7) * 4u);                     /* 0x00DBDA */
    r->a[0] = a0;
    if ((rd8(m, a0 + 2u) & 0x80u) != 0u && rd16(m, a5 - 0x7DDEu) != 0u) { /* 0x00DBDE-0x00DBEA */
        uint32_t sv[15];
        push_long(m, r, 0x0000DBF2u);                            /* 0x00DBEC */
        h_0ED5EA(m, r);

        for (int i = 0; i < 8; i++) sv[i] = r->d[i];             /* 0x00DBF2 */
        for (int i = 0; i < 7; i++) sv[8 + i] = r->a[i];
        r->a[7] -= 60u;
        /* Whalefix: write the movem.l d0-d7/a0-a6 frame (ascending). */
        for (int i = 0; i < 15; i++)
            wr32(m, r->a[7] + 4u * (uint32_t)i, sv[i]);

        push_word(m, r, rd16(m, a5 + 0xF4u));                    /* 0x00DBF6 */
        r->a[7] -= 2u;
        wr8(m, r->a[7], (uint8_t)d7);                            /* 0x00DBFA */
        push_long(m, r, 0x0000DC02u);                            /* 0x00DBFC */
        if (h_0F4CB8(m, r) < 0)
            return -1;
        r->a[7] += 4u;                                           /* 0x00DC02 */
        r->a[7] += 60u;                                          /* 0x00DC04 */
        for (int i = 0; i < 8; i++) r->d[i] = sv[i];
        for (int i = 0; i < 7; i++) r->a[i] = sv[8 + i];

        wr8(m, a5 + 0x0200u, 2u);                                /* 0x00DC08 */
        wr16(m, a5 + 0x0184u + SX(d7) * 2u, 0x0400u);            /* 0x00DC0E */
        wr8(m, a5 - 0x3280u + SX(d7), 1u);                       /* 0x00DC16 */
        wr32(m, a5 + 0x0230u + SX(d7) * 4u, 0u);                 /* 0x00DC1E */
        wr16(m, a5 + 0x0242u + SX(d7) * 2u, 0u);                 /* 0x00DC24 */
        push_long(m, r, 0x0000DC30u);                            /* 0x00DC2A */
        h_0B2AE8(m, r);
        r->a[7] += 4u;                                           /* 0x00DC30 rts */
        return 0;
    }

    push_long(m, r, 0x0000DC36u);                                /* 0x00DC32 */
    if (Bb_00E824(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000DC3Au);                                /* 0x00DC36 */
    h_00DC54(m, r);
    push_long(m, r, 0x0000DC3Eu);                                /* 0x00DC3A */
    h_00DCD0(m, r);
    r->a[7] += 4u;                                               /* 0x00DC3E rts */
    return 0;
}

int Bb_00DA92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a6 = r->a[6];
    uint32_t a0 = a6;                                            /* 0x00DA92 */
    uint16_t d7 = (uint16_t)r->d[7];
    uint16_t d0, d1;

    r->a[0] = a0;
    wr16(m, a6 + 0x2Eu, rd16(m, 0x0000DBC4u + SX(d7) * 2u));     /* 0x00DA94 */
    wr16(m, a6 + 0x32u, 0x00D6u);                                /* 0x00DA9C */
    wr32(m, a6 + 0x1Eu, 0x0000DC40u);                            /* 0x00DAA2 */
    wr16(m, a6 + 0x24u, 0u);                                     /* 0x00DAAA */
    wr16(m, a6 + 0x22u, 0xFFFFu);                                /* 0x00DAB0 */
    d0 = rd16(m, a4 + 0x6Eu);                                    /* 0x00DAB6 */
    wr16(m, a6 + 0x2Au, d0);                                     /* 0x00DABA */
    d1 = rd16(m, a4 + 0x66u);                                    /* 0x00DABE */
    wr16(m, a6 + 0x2Cu, d1);                                     /* 0x00DAC2 */
    d0 = (uint16_t)(d0 + d1);                                    /* 0x00DAC6 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    push_word(m, r, d7);                                         /* 0x00DAC8 */
    push_word(m, r, d0);                                         /* 0x00DACA */
    push_long(m, r, 0x0000DAD2u);                                /* 0x00DACC jsr 0x019852 */
    if (h_019852(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                               /* 0x00DAD2 */

    wr8(m, a0, 0x84u);                                           /* 0x00DAD6 */
    wr16(m, a0 + 0x12u, 0x0400u);                                /* 0x00DADA */
    wr8(m, a0 + 0x0Eu, rd8(m, 0x0000DBCCu + SX(d7)));            /* 0x00DAE0 */
    wr16(m, a0 + 6u, rd16(m, a6 + 0x2Eu));                       /* 0x00DAEA */
    wr16(m, a0 + 0x0Au, rd16(m, a6 + 0x32u));                    /* 0x00DAF0 */
    wr8(m, a0, (uint8_t)((rd8(m, a0) & ~0x02u) | ((d7 & 1u) << 1))); /* 0x00DAF6 bfins d7,(a0){6:1} */

    a0 += 0x40u;                                                 /* 0x00DAFA */
    wr8(m, a0, 0x84u);                                           /* 0x00DAFE */
    d0 = rd16(m, a4 + 0x6Eu);                                    /* 0x00DB02 */
    wr8(m, a0 + 0x0Eu, rd8(m, 0x0000DBC8u + SX(d0)));            /* 0x00DB06 */
    wr16(m, a0 + 4u, rd16(m, 0x0000DBCEu + SX(d7) * 2u));        /* 0x00DB0E */
    d0 = (uint16_t)(rd16(m, 0x0000DBD2u + SX(d7) * 2u) + rd16(m, a6 + 0x2Eu)); /* 0x00DB16-0x00DB1C */
    wr16(m, a0 + 6u, d0);                                        /* 0x00DB20 */
    d0 = (uint16_t)(0xFFE8u + rd16(m, a6 + 0x32u));              /* 0x00DB24-0x00DB28 */
    wr16(m, a0 + 0x0Au, d0);                                     /* 0x00DB2C */
    wr16(m, a0 + 0x12u, 0x03FFu);                                /* 0x00DB30 */

    a0 += 0x40u;                                                 /* 0x00DB36 */
    wr8(m, a0, 0x84u);                                           /* 0x00DB3A */
    d0 = rd16(m, a4 + 0x6Eu);                                    /* 0x00DB3E */
    wr8(m, a0 + 0x0Eu, 0x6Cu);                                   /* 0x00DB42 */
    d0 = (uint16_t)(rd16(m, 0x0000DBD6u + SX(d7) * 2u) + rd16(m, a6 + 0x2Eu)); /* 0x00DB48-0x00DB4E */
    wr16(m, a0 + 6u, d0);                                        /* 0x00DB52 */
    wr16(m, a0 + 0x0Au, rd16(m, a6 + 0x32u));                    /* 0x00DB56 */
    wr16(m, a0 + 0x12u, 0x03FFu);                                /* 0x00DB5C */

    a0 += 0x40u;                                                 /* 0x00DB62 */
    wr8(m, a0, 0x84u);                                           /* 0x00DB66 */
    wr16(m, a0 + 4u, 0x0FE0u);                                   /* 0x00DB6A */
    wr8(m, a0 + 0x0Eu, 0x6Eu);                                   /* 0x00DB70 */
    d0 = (uint16_t)(rd16(m, 0x0000DBD2u + SX(d7) * 2u) + rd16(m, a6 + 0x2Eu)); /* 0x00DB76-0x00DB7C */
    wr16(m, a0 + 6u, d0);                                        /* 0x00DB80 */
    d0 = (uint16_t)(0xFFF0u + rd16(m, a6 + 0x32u));              /* 0x00DB84-0x00DB88 */
    wr16(m, a0 + 0x0Au, d0);                                     /* 0x00DB8C */
    wr16(m, a0 + 0x12u, 0x0401u);                                /* 0x00DB90 */
    wr8(m, a0, (uint8_t)((rd8(m, a0) & ~0x02u) | ((d7 & 1u) << 1))); /* 0x00DB96 bfins d7,(a0){6:1} */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;

    for (int i = 0; i < 4; i++) {                                /* 0x00DB9A-0x00DBB6 */
        a0 += 0x40u;
        wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x04u));
    }
    r->a[0] = a0;

    wr8(m, a5 + 0x0185u + SX(d7) * 2u, 1u);                      /* 0x00DBBA */
    return h_00DBDA(m, r);                                       /* 0x00DBC2 bra.b 0x00DBDA */
}
