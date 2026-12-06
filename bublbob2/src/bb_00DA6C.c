/* ROM 0x00DA6C: player HUD state 2 dispatcher (ready / press start):
 * if credits A5-0x7DDE == 0, switch to state 0x100 (0x00DA88); otherwise
 * Stack fix: Line-A frame SR word and the handler's movem.l d0/a0 + link a6
 * frame below it (SP-44), PC advanced past the trap word, vector 0x28.
 * jump via 0x00DA80 by substate byte A5+0x185+D7*2 (0 = 0x00DA92, 1 = 0x00DBDA). */
#include "bb_auto.h"

#define SX(x) ((uint32_t)(int32_t)(int16_t)(uint16_t)(x))

/* ROM 0x019852: queue palette DMA (Line-A 0xA01F -> 0x0EA2BC -> 0x0ED85C). */
static int h_019852(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_a0 = r->a[0], sv_a6 = r->a[6];
    uint16_t w0 = (uint16_t)(rd16(m, sp + 6u) << 8);
    uint16_t w1 = (uint16_t)(rd16(m, sp + 4u) << 7);
    uint32_t frame_a6;
    uint32_t trap_d0 = (sv_d0 & 0xFFFF0000u) | (uint32_t)w0; /* 0x01985A lsl.w #8,d0 */

    wr32(m, sp - 8u, sv_d0);                   /* 0x019852 movem.l d0-d1,-(a7) */
    wr32(m, sp - 4u, sv_d1);
    wr32(m, sp - 12u, 0x0001988Cu + SX(w1));   /* 0x019862 pea.l $1988c(pc,d1.w) */
    wr32(m, sp - 16u, 0x00445000u + SX(w0));   /* 0x019866 pea.l $445000(d0.w) */
    wr16(m, sp - 18u, 0x0020u);                /* 0x01986E move.w #$20,-(a7) */
    wr16(m, sp - 20u, 0x0004u);                /* 0x019872 */
    wr16(m, sp - 22u, 0x0004u);                /* 0x019876 */
    wr16(m, sp - 24u, 0x0004u);                /* 0x01987A */
    r->a[7] = sp - 44u;                        /* 0x0EA2C0 movem.l d0/a0,-(a7) under the link */
    frame_a6 = sp - 36u;                       /* 0x0EA2BC link.w a6,#0 ; a6 = frame base */
    wr32(m, frame_a6 - 8u, trap_d0);           /* 0x0EA2C0 saved d0 */
    wr32(m, frame_a6 - 4u, sv_a0);             /* 0x0EA2C0 saved a0 */
    wr32(m, frame_a6 + 0x18u, 0x0001988Cu + SX(w1));
    wr32(m, frame_a6 + 0x14u, 0x00445000u + SX(w0));
    wr16(m, frame_a6 + 0x12u, 0x0020u);
    wr16(m, frame_a6 + 0x10u, 0x0004u);
    wr16(m, frame_a6 + 0x0Eu, 0x0004u);
    wr16(m, frame_a6 + 0x0Cu, 0x0004u);
    wr16(m, frame_a6 + 0x0Au, 0x0028u);        /* 0xA01F Line-A vector 10*4 */
    wr32(m, frame_a6 + 0x06u, 0x00019882u);    /* saved PC, advanced past the trap word */
    wr16(m, frame_a6 + 0x04u, 0x2700u);        /* SR at the trap: S + IPL 7, CCR 0 */
    wr32(m, frame_a6 + 0x00u, sv_a6);          /* 0x0EA2BC link.w a6,#0 pushes a6 */
    r->a[6] = frame_a6;
    push_long(m, r, 0x000EA2DAu);
    if (Bb_0ED85C(m, r) < 0)
        return -1;
    r->d[0] = sv_d0;
    r->d[1] = sv_d1;
    r->a[0] = sv_a0;
    r->a[6] = sv_a6;
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x00DC54: enable sprite A6 and update its tile (+4). */
static void h_00DC54(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0, a1;
    uint16_t d0;

    wr8(m, a6, (uint8_t)(rd8(m, a6) | 0x04u));
    d0 = (uint16_t)(rd16(m, a6 + 0x2Au) + rd16(m, a6 + 0x2Cu));
    a0 = rd32(m, 0x0000DC78u + SX(d0) * 4u);
    a1 = rd32(m, a6 + 0x1Eu);
    d0 = rd16(m, a6 + 0x22u);
    d0 = rd16(m, a1 + SX(d0) * 4u);
    wr16(m, a6 + 4u, rd16(m, a0 + SX(d0) * 2u - 2u));
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;
}

/* ROM 0x00DCD0: enable sprite A6+0x80 (A4) and update its tile (+4) from 0x00DCEA. */
static void h_00DCD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a4 = a6 + 0x80u, a0;
    uint16_t d0;

    wr8(m, a4, (uint8_t)(rd8(m, a4) | 0x04u));
    a0 = rd32(m, a6 + 0x1Eu);
    d0 = rd16(m, a6 + 0x22u);
    d0 = rd16(m, a0 + SX(d0) * 4u);
    wr16(m, a4 + 4u, rd16(m, 0x0000DCEAu + SX(d0) * 2u));
    r->a[4] = a4;
    r->a[0] = a0;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[7] += 4u;
}

/* ROM 0x00DBDA: tick player HUD state 2 substate 1. */
static int h_00DBDA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0;
    uint16_t d7 = (uint16_t)r->d[7];

    a0 = rd32(m, 0x0000DC4Cu + SX(d7) * 4u);
    r->a[0] = a0;
    if ((rd8(m, a0 + 2u) & 0x80u) != 0u && rd16(m, a5 - 0x7DDEu) != 0u) {
        /* 0x00DBEC (no capture reaches it yet, not counted) */
        return -1;
    }
    push_long(m, r, 0x0000DC36u);
    if (Bb_00E824(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000DC3Au);
    h_00DC54(m, r);
    push_long(m, r, 0x0000DC3Eu);
    h_00DCD0(m, r);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x00DA92: enter player HUD state 2 substate 0 and tail to 0x00DBDA. */
static int h_00DA92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a6 = r->a[6];
    uint32_t a0 = a6;
    uint16_t d7 = (uint16_t)r->d[7];
    uint16_t d0, d1;

    r->a[0] = a0;
    wr16(m, a6 + 0x2Eu, rd16(m, 0x0000DBC4u + SX(d7) * 2u));
    wr16(m, a6 + 0x32u, 0x00D6u);
    wr32(m, a6 + 0x1Eu, 0x0000DC40u);
    wr16(m, a6 + 0x24u, 0u);
    wr16(m, a6 + 0x22u, 0xFFFFu);
    d0 = rd16(m, a4 + 0x6Eu);
    wr16(m, a6 + 0x2Au, d0);
    d1 = rd16(m, a4 + 0x66u);
    wr16(m, a6 + 0x2Cu, d1);
    d0 = (uint16_t)(d0 + d1);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    push_word(m, r, d7);
    push_word(m, r, d0);
    push_long(m, r, 0x0000DAD2u);
    if (h_019852(m, r) < 0)
        return -1;
    r->a[7] += 4u;

    wr8(m, a0, 0x84u);
    wr16(m, a0 + 0x12u, 0x0400u);
    wr8(m, a0 + 0x0Eu, rd8(m, 0x0000DBCCu + SX(d7)));
    wr16(m, a0 + 6u, rd16(m, a6 + 0x2Eu));
    wr16(m, a0 + 0x0Au, rd16(m, a6 + 0x32u));
    wr8(m, a0, (uint8_t)((rd8(m, a0) & ~0x02u) | ((d7 & 1u) << 1)));

    a0 += 0x40u;
    wr8(m, a0, 0x84u);
    d0 = rd16(m, a4 + 0x6Eu);
    wr8(m, a0 + 0x0Eu, rd8(m, 0x0000DBC8u + SX(d0)));
    wr16(m, a0 + 4u, rd16(m, 0x0000DBCEu + SX(d7) * 2u));
    d0 = (uint16_t)(rd16(m, 0x0000DBD2u + SX(d7) * 2u) + rd16(m, a6 + 0x2Eu));
    wr16(m, a0 + 6u, d0);
    d0 = (uint16_t)(0xFFE8u + rd16(m, a6 + 0x32u));
    wr16(m, a0 + 0x0Au, d0);
    wr16(m, a0 + 0x12u, 0x03FFu);

    a0 += 0x40u;
    wr8(m, a0, 0x84u);
    d0 = rd16(m, a4 + 0x6Eu);
    wr8(m, a0 + 0x0Eu, 0x6Cu);
    d0 = (uint16_t)(rd16(m, 0x0000DBD6u + SX(d7) * 2u) + rd16(m, a6 + 0x2Eu));
    wr16(m, a0 + 6u, d0);
    wr16(m, a0 + 0x0Au, rd16(m, a6 + 0x32u));
    wr16(m, a0 + 0x12u, 0x03FFu);

    a0 += 0x40u;
    wr8(m, a0, 0x84u);
    wr16(m, a0 + 4u, 0x0FE0u);
    wr8(m, a0 + 0x0Eu, 0x6Eu);
    d0 = (uint16_t)(rd16(m, 0x0000DBD2u + SX(d7) * 2u) + rd16(m, a6 + 0x2Eu));
    wr16(m, a0 + 6u, d0);
    d0 = (uint16_t)(0xFFF0u + rd16(m, a6 + 0x32u));
    wr16(m, a0 + 0x0Au, d0);
    wr16(m, a0 + 0x12u, 0x0401u);
    wr8(m, a0, (uint8_t)((rd8(m, a0) & ~0x02u) | ((d7 & 1u) << 1)));
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;

    for (int i = 0; i < 4; i++) {
        a0 += 0x40u;
        wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x04u));
    }
    r->a[0] = a0;

    wr8(m, a5 + 0x0185u + SX(d7) * 2u, 1u);
    return h_00DBDA(m, r);
}

int Bb_00DA6C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7 = (uint16_t)r->d[7];
    uint32_t d0;

    if (rd16(m, a5 - 0x7DDEu) == 0u) {                           /* 0x00DA6C-0x00DA70 */
        /* 0x00DA88 (no capture reaches it yet, not counted) */
        wr16(m, a5 + 0x0184u + SX(d7) * 2u, 0x0100u);
        r->a[7] += 4u;
        return 0;
    }
    d0 = rd8(m, a5 + 0x0185u + SX(d7) * 2u);                     /* 0x00DA72-0x00DA74 */
    r->d[0] = d0;
    switch (rd32(m, 0x0000DA80u + SX(d0) * 4u)) {                /* 0x00DA7A */
    case 0x0000DA92u:
        return h_00DA92(m, r);
    case 0x0000DBDAu:
        return h_00DBDA(m, r);
    default:
        return -1;
    }
}
