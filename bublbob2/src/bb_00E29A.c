/* ROM 0x00E29A: enter the player countdown / continue HUD state (state 5):
 * initialize the 5 sprite slots at A6, queue the character palette via
 * 0x019852 (Line-A 0xA01F -> 0x0ED85C), spawn the continue prompt via
 * 0x0AA238, set substate 1, and tick the state via 0x00E3DE. */
#include "bb_auto.h"

#define SX(x) ((uint32_t)(int32_t)(int16_t)(uint16_t)(x))

/* ROM 0x019852: queue palette DMA (Line-A 0xA01F -> 0x0EA2BC -> 0x0ED85C)
 * for player slot arg2 (dest 0x445000 + (arg2<<8)) and palette arg1
 * (src 0x01988C + (arg1<<7)). Preserves all registers except SP (+4). */
static int h_019852(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_a0 = r->a[0], sv_a6 = r->a[6];
    uint16_t w0 = (uint16_t)(rd16(m, sp + 6u) << 8); /* 0x019856-0x01985A */
    uint16_t w1 = (uint16_t)(rd16(m, sp + 4u) << 7); /* 0x01985C-0x019860 */
    uint32_t frame_a6;

    r->a[7] = sp - 8u;                             /* 0x019852 movem.l d0-d1,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_d1);
    push_long(m, r, 0x0001988Cu + SX(w1));          /* 0x019862 pea.l $1988c(pc,d1.w) */
    push_long(m, r, 0x00445000u + SX(w0));          /* 0x019866 pea.l $445000(d0.w) */
    push_word(m, r, 0x0020u);                       /* 0x01986E */
    push_word(m, r, 0x0004u);                       /* 0x019872 */
    push_word(m, r, 0x0004u);                       /* 0x019876 */
    push_word(m, r, 0x0004u);                       /* 0x01987A */
    r->a[7] -= 8u;                                  /* 0x01987E Line-A $A01F frame */
    wr16(m, r->a[7] + 0u, 0x2700u);                 /* SR: supervisor, IPL 7 */
    wr32(m, r->a[7] + 2u, 0x00019882u);             /* PC after the opcode (0x0EA2CC) */
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                         /* 0x0EA2BC link.w a6,#0 */
    frame_a6 = r->a[7];
    r->a[6] = frame_a6;
    r->a[7] -= 8u;                                  /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    push_long(m, r, 0x000EA2DAu);                   /* 0x0EA2D4 jsr 0x0ED85C */
    if (Bb_0ED85C(m, r) < 0)
        return -1;
    r->a[6] = rd32(m, frame_a6);                    /* 0x0EA2E0 unlk a6 ; rte */
    r->a[7] = sp - 8u;                              /* 0x019882 adda.w #$10,a7 */
    sv_d0 = rd32(m, r->a[7] + 0u);                  /* 0x019886 movem.l (a7)+,d0-d1 */
    sv_d1 = rd32(m, r->a[7] + 4u);
    r->d[0] = sv_d0;
    r->d[1] = sv_d1;
    r->a[0] = sv_a0;
    r->a[6] = sv_a6;
    r->a[7] = sp + 4u;                              /* 0x01988A rts */
    return 0;
}

/* ROM 0x0AA238: spawn one-shot player HUD prompt object via 0x0AFC24 if
 * flag bit (4 + (player & 1)) of A5+0x6A61 is clear. */
static int h_0AA238(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2];
    uint16_t d0;
    uint8_t bit;

    /* 0x0AA238 movem.l d0-d2,-(a7): 3 longs, d0 at the lowest address */
    r->a[7] = sp - 12u;
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_d1);
    wr32(m, r->a[7] + 8u, sv_d2);
    d0 = (uint16_t)(rd16(m, sp + 4u) & 1u);            /* 0x0AA240 move.w $10(a7),d0 */
    bit = (d0 == 0u) ? 4u : 5u;                        /* 0x0AA23C, 0x0AA248-0x0AA24A */

    if ((rd8(m, a5 + 0x6A61u) & (1u << bit)) == 0u) {  /* 0x0AA24E btst */
        uint16_t x = rd16(m, 0x000AA278u + SX(d0) * 2u); /* 0x0AA254 */
        r->d[0] = (sv_d0 & 0xFFFF0000u) | x;
        r->d[1] = (sv_d1 & 0xFFFF0000u) | bit;
        r->a[7] = sp - 12u;
        push_word(m, r, 0x011Bu);                      /* 0x0AA25A */
        push_word(m, r, x);                            /* 0x0AA25E */
        push_word(m, r, 0x00A0u);                      /* 0x0AA260 */
        push_long(m, r, 0x000AA26Au);                  /* 0x0AA264 jsr 0x0AFC24 */
        if (Bb_0AFC24(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                 /* 0x0AA26A */
        wr8(m, a5 + 0x6A61u, (uint8_t)(rd8(m, a5 + 0x6A61u) | (1u << bit))); /* 0x0AA26E */
    }
    r->d[0] = sv_d0;
    r->d[1] = sv_d1;
    r->d[2] = sv_d2;
    r->a[7] = sp + 4u;                                 /* 0x0AA276 rts */
    return 0;
}

/* ROM 0x00E3DE: active player countdown state tick. */
static int h_00E3DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0;
    uint16_t d7 = (uint16_t)r->d[7], t;

    r->d[1] = 0u;                                      /* 0x00E3DE moveq #0,d1 */
    t = (uint16_t)(rd16(m, a6 + 0x38u) - 1u);
    wr16(m, a6 + 0x38u, t);                            /* 0x00E3E0 subq.w #1,$38(a6) */
    if (t & 0x8000u) {                                 /* 0x00E3E4 bmi.w 0x00E484 */
        /* 0x00E484 (no capture reaches it yet, not counted) */
        return -1;
    }
    a0 = rd32(m, 0x0000E6D2u + SX(d7) * 4u);           /* 0x00E3E8 */
    r->a[0] = a0;
    if (rd8(m, a0 + 2u) & 0x10u) {                     /* 0x00E3EE btst #4,$2(a0) */
        /* 0x00E3F6 (no capture reaches it yet, not counted) */
        uint32_t d1 = rd16(m, a6 + 0x38u);
        uint16_t q = (uint16_t)(d1 / 0x3Cu);
        d1 = (uint32_t)((int16_t)q * 0x3C);
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 - 1u);
        r->d[1] = d1;
        wr16(m, a6 + 0x38u, (uint16_t)d1);
    }
    if (rd8(m, a0 + 2u) & 0x80u) {                     /* 0x00E408 btst #7,$2(a0) */
        /* 0x00E412 (no capture reaches it yet, not counted) */
        return -1;
    }
    push_long(m, r, 0x0000E4B8u);                      /* 0x00E4B4 bsr.w 0x00E824 */
    if (Bb_00E824(m, r) < 0) return -1;
    push_long(m, r, 0x0000E4BCu);                      /* 0x00E4B8 bsr.w 0x00E4CA */
    if (Bb_00E4CA(m, r) < 0) return -1;
    push_long(m, r, 0x0000E4C0u);                      /* 0x00E4BC bsr.w 0x00E596 */
    if (Bb_00E596(m, r) < 0) return -1;
    push_long(m, r, 0x0000E4C4u);                      /* 0x00E4C0 bsr.w 0x00E648 */
    if (Bb_00E648(m, r) < 0) return -1;
    push_long(m, r, 0x0000E4C8u);                      /* 0x00E4C4 bsr.w 0x00E60A */
    if (Bb_00E60A(m, r) < 0) return -1;
    r->a[7] += 4u;                                     /* 0x00E4C8 rts */
    return 0;
}

int Bb_00E29A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a6 = r->a[6];
    uint32_t a0 = a6;                                  /* 0x00E29A movea.l a6,a0 */
    uint16_t d7 = (uint16_t)r->d[7];
    uint16_t d0, d1;

    r->a[0] = a0;
    wr16(m, a6 + 0x2Eu, rd16(m, 0x0000E3D0u + SX(d7) * 2u)); /* 0x00E29C */
    wr16(m, a6 + 0x32u, 0x00D6u);                      /* 0x00E2A4 */
    wr32(m, a6 + 0x1Eu, 0x0000E6F0u);                  /* 0x00E2AA */
    wr16(m, a6 + 0x24u, 0u);                           /* 0x00E2B2 */
    wr16(m, a6 + 0x22u, 0xFFFFu);                      /* 0x00E2B8 */
    wr16(m, a5 - 0x4280u, 0x04ECu);                    /* 0x00E2BE */
    wr16(m, a5 - 0x4080u, 0x04ECu);                    /* 0x00E2C4 */
    d0 = rd16(m, a4 + 0x6Eu);                          /* 0x00E2CA */
    wr16(m, a6 + 0x2Au, d0);                           /* 0x00E2CE */
    d1 = rd16(m, a4 + 0x66u);                          /* 0x00E2D2 */
    wr16(m, a6 + 0x2Cu, d1);                           /* 0x00E2D6 */
    d0 = (uint16_t)(d0 + d1);                          /* 0x00E2DA */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    push_word(m, r, d7);                               /* 0x00E2DC */
    push_word(m, r, d0);                               /* 0x00E2DE */
    push_long(m, r, 0x0000E2E6u);                      /* 0x00E2E0 jsr 0x019852 */
    if (h_019852(m, r) < 0) return -1;
    r->a[7] += 4u;                                     /* 0x00E2E6 */

    wr8(m, a0, 0x84u);                                 /* 0x00E2EA */
    wr16(m, a0 + 0x12u, 0x0400u);                      /* 0x00E2EE */
    wr8(m, a0 + 0x0Eu, rd8(m, 0x0000E0B6u + SX(d7)));  /* 0x00E2F4 */
    wr16(m, a0 + 6u, rd16(m, a6 + 0x2Eu));             /* 0x00E2FE */
    wr16(m, a0 + 0x0Au, rd16(m, a6 + 0x32u));          /* 0x00E304 */
    wr8(m, a0, (uint8_t)((rd8(m, a0) & ~0x02u) | ((d7 & 1u) << 1))); /* 0x00E30A bfins d7,(a0){6:1} */
    wr8(m, a6, (uint8_t)((rd8(m, a6) & ~0x10u) | ((d7 & 1u) << 4))); /* 0x00E30E bfins d7,(a6){3:1} */

    a0 += 0x40u;                                       /* 0x00E312 */
    wr8(m, a0, 0x80u);                                 /* 0x00E316 */
    d0 = rd16(m, a4 + 0x6Eu);                          /* 0x00E31A */
    wr8(m, a0 + 0x0Eu, rd8(m, 0x0000E3D6u + SX(d0)));  /* 0x00E31E */
    wr16(m, a0 + 0x12u, 0x03FFu);                      /* 0x00E328 */
    d0 = rd16(m, 0x0000E6C2u + SX(d7) * 2u);           /* 0x00E32E */

    a0 += 0x40u;                                       /* 0x00E334 */
    wr8(m, a0, 0x84u);                                 /* 0x00E338 */
    d0 = rd16(m, a4 + 0x6Eu);                          /* 0x00E33C */
    wr8(m, a0 + 0x0Eu, 0u);                            /* 0x00E340 */
    wr16(m, a0 + 4u, 0x113Fu);                         /* 0x00E346 */
    wr16(m, a0 + 0x12u, 0x03FFu);                      /* 0x00E34C */
    d0 = (uint16_t)(rd16(m, 0x0000E3DAu + SX(d7) * 2u) + rd16(m, a6 + 0x2Eu)); /* 0x00E352-0x00E358 */
    wr16(m, a0 + 6u, d0);                              /* 0x00E35C */
    d0 = (uint16_t)(0xFFFEu + rd16(m, a6 + 0x32u));    /* 0x00E360-0x00E364 */
    wr16(m, a0 + 0x0Au, d0);                           /* 0x00E368 */

    a0 += 0x40u;                                       /* 0x00E36C */
    wr8(m, a0, 0x84u);                                 /* 0x00E370 */
    wr8(m, a0 + 0x0Eu, 0x6Eu);                         /* 0x00E374 */
    wr16(m, a0 + 4u, 0x0C20u);                         /* 0x00E37A */
    wr16(m, a0 + 0x12u, 0x0401u);                      /* 0x00E380 */
    d0 = (uint16_t)(rd16(m, 0x0000E0BCu + SX(d7) * 2u) + rd16(m, a6 + 0x2Eu)); /* 0x00E386-0x00E38C */
    wr16(m, a0 + 6u, d0);                              /* 0x00E390 */
    wr16(m, a0 + 0x0Au, rd16(m, a6 + 0x32u));          /* 0x00E394 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;

    for (int i = 0; i < 4; i++) {                      /* 0x00E39A-0x00E3B6 */
        a0 += 0x40u;
        wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x04u));
    }
    r->a[0] = a0;

    push_word(m, r, d7);                               /* 0x00E3BA */
    push_long(m, r, 0x0000E3C2u);                      /* 0x00E3BC jsr 0x0AA238 */
    if (h_0AA238(m, r) < 0) return -1;
    r->a[7] += 2u;                                     /* 0x00E3C2 */

    wr8(m, a5 + 0x0185u + SX(d7) * 2u, 1u);            /* 0x00E3C6 */
    return h_00E3DE(m, r);                             /* 0x00E3CE bra.b 0x00E3DE */
}
