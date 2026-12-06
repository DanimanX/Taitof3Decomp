/* ROM 0x0CCD30: boss main movement/attack state machine; when +0x74(A6) == 0
 * steps edge steering (0x0CCD62/0x0CCD96/0x0CCDCA/0x0CCDFE), diagonal movement
 * (0x0CCE32), and animation selection (0x0CD3D2); always runs attack phase
 * dispatcher 0x0CCF1A (+0x74 = 0..2).
 * Fixed (stack compare): 0x0CCF20 jsr returns to 0x0CCF26; 0x042694 sets A2/D3; the
 * 0x042694 constructor now calls the verified Bb_0C3EFE so its whole frame is written. */
#include "bb_auto.h"

/* ROM 0x0174B2: find a free slot in pool SP+0xC (count+1 at SP+8, stride SP+0xA). */
static void h_0174B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, sp + 0x0Cu);         /* 0x0174B6 */
    uint16_t d0 = rd16(m, sp + 8u), d1 = rd16(m, sp + 0x0Au); /* 0x0174BA-0x0174BE */
    uint32_t d2 = 0u;                          /* 0x0174C2 */

    wr32(m, sp - 16u, r->d[0]);                /* 0x0174B2 */
    wr32(m, sp - 12u, r->d[1]);
    wr32(m, sp - 8u, r->d[2]);
    wr32(m, sp - 4u, r->a[0]);
    for (;;) {
        if (!(rd8(m, a0) & 0x80u)) {           /* 0x0174C4 */
            wr8(m, a0, 0u);                    /* 0x0174CA-0x0174E0 */
            wr8(m, a0 + 1u, 0u);
            wr8(m, a0 + 2u, 0u);
            wr8(m, a0 + 3u, 0u);
            wr8(m, a0 + 0x0Fu, 0u);
            wr32(m, sp + 4u, a0);              /* 0x0174E6 */
            wr16(m, sp + 8u, (uint16_t)d2);    /* 0x0174EA */
            break;
        }
        a0 += (uint32_t)(int32_t)(int16_t)d1;  /* 0x0174F0 */
        d2 += 1u;                              /* 0x0174F2 */
        d0 = (uint16_t)(d0 - 1u);              /* 0x0174F4 */
        if (d0 == 0xFFFFu)
            break;
    }
    r->a[7] += 4u;                             /* 0x0174F8-0x0174FC */
}

/* ROM 0x0C3EFE: spawn spread of boss projectiles (group 0x17) aimed at target +0x7C. */
static int h_0C3EFE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sv[9] = {
        r->d[0], r->d[1], r->d[2], r->d[3], r->d[4], r->d[5],
        r->a[0], r->a[1], r->a[6]
    };
    uint32_t sp;
    uint32_t a0, a1;
    uint16_t d1w, d2w = 0u;
    uint8_t d3b = 0u, d5b = 0u;

    r->a[7] -= 36u;                            /* 0x0C3EFE movem.l d0-d5/a0-a1/a6,-(a7) */
    sp = r->a[7];
    for (int i = 0; i < 9; i++)
        wr32(m, sp + (uint32_t)i * 4u, sv[i]);

    a0 = rd32(m, sp + 0x36u);                  /* 0x0C3F02 */
    a1 = rd32(m, a0 + 0x7Cu);                  /* 0x0C3F06 */
    push_long(m, r, rd32(m, a1 + 6u));         /* 0x0C3F0A */
    push_long(m, r, rd32(m, a1 + 0x0Au));      /* 0x0C3F0E */
    push_long(m, r, rd32(m, a0 + 6u));         /* 0x0C3F12 */
    push_long(m, r, rd32(m, a0 + 0x0Au));      /* 0x0C3F16 */
    push_word(m, r, 0u);                       /* 0x0C3F1A */
    push_long(m, r, 0u);                       /* 0x0C3F1E */
    r->a[0] = a0;
    r->a[1] = a1;
    push_long(m, r, 0x000C3F2Au);              /* 0x0C3F24 jsr 0x0BDC16 */
    if (Bb_0BDC16(m, r) < 0)
        return -1;
    d1w = (uint16_t)(rd16(m, r->a[7] + 4u) >> 8); /* 0x0C3F2A, 0x0C3F32 */
    r->a[7] += 0x16u;                          /* 0x0C3F2E */

    if (rd8(m, a0 + 0x76u) & 0x04u) {          /* 0x0C3F3C-0x0C3F42 */
        uint32_t idx = (uint32_t)rd8(m, a5 + 0x6EF6u); /* 0x0C3F44 */
        uint16_t dx;

        d2w = rd8(m, 0x000C40ACu + idx);       /* 0x0C3F48 */
        d3b = rd8(m, 0x000C40ECu + idx * 2u);  /* 0x0C3F50 */
        d5b = rd8(m, 0x000C40EDu + idx * 2u);  /* 0x0C3F58 */
        dx = (uint16_t)(rd16(m, a0 + 6u) - rd16(m, a1 + 6u)); /* 0x0C3F60-0x0C3F64 */
        if (rd8(m, a0 + 3u) & 0x01u) {         /* 0x0C3F68 */
            if ((int16_t)dx < 0)               /* 0x0C3F70 */
                d3b = (uint8_t)(d3b + 0x80u);  /* 0x0C3F74 */
            else
                d3b = (uint8_t)(d3b + (uint8_t)d1w); /* 0x0C3F84 */
        } else {
            if ((int16_t)dx < 0)               /* 0x0C3F7A-0x0C3F7C */
                d3b = (uint8_t)(d3b + (uint8_t)d1w); /* 0x0C3F84 */
        }
    } else if (rd8(m, a0 + 0x76u) & 0x08u) {   /* 0x0C3F88-0x0C3F8E */
        uint32_t idx = (uint32_t)rd8(m, a5 + 0x6EF6u); /* 0x0C3F92 */

        d2w = rd8(m, 0x000C40CCu + idx);       /* 0x0C3F96 */
        d3b = rd8(m, 0x000C412Cu + idx * 2u);  /* 0x0C3F9E */
        d5b = rd8(m, 0x000C412Du + idx * 2u);  /* 0x0C3FA6 */
        d3b = (uint8_t)(d3b + (uint8_t)d1w);   /* 0x0C3FAE */
    }

    d2w = (uint16_t)(d2w - 1u);                /* 0x0C3FB0 */
    for (;;) {
        uint32_t a6;

        push_long(m, r, a5 - 0x60B8u);         /* 0x0C3FB2 */
        push_word(m, r, 0x0040u);              /* 0x0C3FB6 */
        push_word(m, r, 0x002Bu);              /* 0x0C3FBA */
        push_long(m, r, 0u);                   /* 0x0C3FBE */
        push_long(m, r, 0x000C3FCAu);          /* 0x0C3FC4 jsr 0x0174B2 */
        h_0174B2(m, r);
        a6 = rd32(m, r->a[7]);                 /* 0x0C3FCA */
        r->a[7] += 0x0Cu;                      /* 0x0C3FCC */
        if (a6 == 0u) {                        /* 0x0C3FD0-0x0C3FD6 */
            wr8(m, a0 + 2u, (uint8_t)(rd8(m, a0 + 2u) | 0x20u)); /* 0x0C3FD8 */
            break;                             /* 0x0C3FDE */
        }
        wr8(m, a6, 0x8Cu);                     /* 0x0C3FE2 */
        wr8(m, a6 + 1u, 0u);                   /* 0x0C3FE6 */
        wr8(m, a6 + 2u, 0u);                   /* 0x0C3FEC */
        wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u)); /* 0x0C3FF2 */
        wr16(m, a6 + 4u, 0u);                  /* 0x0C3FF8 */
        wr16(m, a6 + 0x10u, 0u);               /* 0x0C3FFE */
        wr16(m, a6 + 0x12u, 0u);               /* 0x0C4004 */
        wr16(m, a6 + 0x18u, 0x2828u);          /* 0x0C400A */
        wr16(m, a6 + 0x16u, 0u);               /* 0x0C4010 */
        wr8(m, a6 + 0x0Eu, 0u);                /* 0x0C4016 */
        wr32(m, a6 + 0x38u, 0x000C3338u);      /* 0x0C401C */
        wr16(m, a6 + 0x3Eu, 0xFFFFu);          /* 0x0C4024 */
        wr16(m, a6 + 0x3Cu, 0u);               /* 0x0C402A */
        wr32(m, a6 + 0x30u, a0);               /* 0x0C4030 */
        wr32(m, a6 + 0x34u, rd32(m, sp + 0x32u)); /* 0x0C4034 */
        wr8(m, a6 + 0x14u, rd8(m, sp + 0x29u)); /* 0x0C403A */
        wr8(m, a6 + 0x22u, 7u);                /* 0x0C4040 */
        push_long(m, r, a6);                   /* 0x0C4046 */
        r->a[6] = a6;
        push_long(m, r, 0x000C404Eu);          /* 0x0C4048 jsr 0x0431AE */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u;                         /* 0x0C404E */

        push_word(m, r, (uint16_t)d3b);        /* 0x0C4052 */
        push_word(m, r, 0x0040u);              /* 0x0C4054 */
        push_long(m, r, 0u);                   /* 0x0C4058 */
        push_long(m, r, 0u);                   /* 0x0C405E */
        push_long(m, r, 0x000C406Au);          /* 0x0C4064 jsr 0x0BDD3E */
        if (Bb_0BDD3E(m, r) < 0)
            return -1;
        {
            uint32_t vx = rd32(m, r->a[7] + 4u); /* 0x0C406A */
            uint32_t vy = rd32(m, r->a[7]);    /* 0x0C406E */
            uint32_t off = 0x00160000u;        /* 0x0C4074 */

            r->a[7] += 0x0Cu;                  /* 0x0C4070 */
            if (rd8(m, a0 + 3u) & 0x01u) {     /* 0x0C407A */
                off = (uint32_t)(-(int32_t)off); /* 0x0C4082 */
                wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 0x01u)); /* 0x0C4084 */
            }
            wr32(m, a6 + 0x2Cu, vx);           /* 0x0C408A */
            wr32(m, a6 + 0x28u, vy);           /* 0x0C408E */
            wr32(m, a6 + 6u, off + rd32(m, sp + 0x2Eu)); /* 0x0C4092-0x0C4096 */
            wr32(m, a6 + 0x0Au, rd32(m, sp + 0x2Au)); /* 0x0C409A */
        }
        d3b = (uint8_t)(d3b + d5b);            /* 0x0C40A0 */
        d2w = (uint16_t)(d2w - 1u);            /* 0x0C40A2 dbra */
        if (d2w == 0xFFFFu)
            break;
    }

    for (int i = 0; i < 6; i++)                /* 0x0C40A6 movem.l (a7)+ */
        r->d[i] = sv[i];
    r->a[0] = sv[6];
    r->a[1] = sv[7];
    r->a[6] = sv[8];
    r->a[7] = sp + 36u + 4u;                   /* 0x0C40AA rts */
    return 0;
}

/* ROM 0x042694: dispatch projectile constructors 0x17 (0x0C3EFE) or 0x32 (Bb_0C5AB0). */
static int h_042694(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d[5] = { r->d[0], r->d[1], r->d[2], r->d[3], r->d[4] };
    uint32_t sv_a[4] = { r->a[0], r->a[1], r->a[2], r->a[6] };
    uint16_t d0 = rd16(m, sp + 4u), d3;
    uint32_t a6 = rd32(m, sp + 6u);
    uint32_t d2 = rd32(m, sp + 0x0Au);
    uint32_t d1 = rd32(m, sp + 0x0Eu);
    uint32_t a0 = 0x000426DEu + (uint32_t)d0 * 8u;
    uint32_t a1 = rd32(m, a0);
    uint32_t target = rd32(m, a0 + 4u);
    uint32_t extra_a2 = sp + 0x12u;
    uint16_t d4 = 0x0012u;
    int i;

    r->a[7] -= 36u;
    for (i = 0; i < 5; i++)
        wr32(m, r->a[7] + (uint32_t)i * 4u, sv_d[i]);
    for (i = 0; i < 4; i++)
        wr32(m, r->a[7] + 20u + (uint32_t)i * 4u, sv_a[i]);

    d3 = rd16(m, extra_a2);
    extra_a2 += 2u;
    if (d3 > 0u) {
        uint16_t cnt = (uint16_t)(d3 - 1u);
        uint32_t src = extra_a2 + (uint32_t)cnt * 2u + 2u;
        for (;;) {
            src -= 2u;
            r->a[7] -= 2u; wr16(m, r->a[7], rd16(m, src));
            d4 = (uint16_t)(d4 + 2u);
            if (cnt-- == 0u)
                break;
        }
    }
    r->a[6] = a6;
    r->a[0] = a0 + 4u;
    r->a[1] = a1;
    r->a[2] = extra_a2;                        /* 0x0426AE lea $36(a7),a2; 0x0426B6 (a2)+ */
    r->d[3] = set_word(r->d[3], 0xFFFFu);      /* 0x0426B8-0x0426C4 subq/dbra end */
    r->d[4] = set_word(r->d[4], d4);           /* 0x0426B2 move.w #$12,d4 / addq.w #2 */
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = d1;
    r->d[2] = d2;
    push_long(m, r, a6);
    push_long(m, r, a1);
    push_long(m, r, d1);
    push_long(m, r, d2);
    push_word(m, r, d0);
    push_long(m, r, 0x000426D6u);
    if (target == 0x000C3EFEu) {
        if (Bb_0C3EFE(m, r) < 0)
            return -1;
    } else if (target == 0x000C5AB0u) {
        if (Bb_0C5AB0(m, r) < 0)
            return -1;
    } else {
        return -1;
    }
    r->a[7] += (uint32_t)d4;
    for (i = 0; i < 5; i++)
        r->d[i] = sv_d[i];
    r->a[0] = sv_a[0];
    r->a[1] = sv_a[1];
    r->a[2] = sv_a[2];
    r->a[6] = sv_a[3];
    r->a[7] += 36u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0CCD62..0x0CCDFE: edge-transition handlers 0..3. */
static int h_edge_steer(const f3mem_t *m, f3regs_t *r, uint8_t dir)
{
    uint32_t a6 = r->a[6];

    switch (dir) {
    case 0:                                    /* 0x0CCD62 */
        if (rd8(m, a6 + 1u) & 0x04u)
            wr8(m, a6 + 0x62u, (rd8(m, a6 + 2u) & 0x01u) ? 2u : 1u);
        else if (rd8(m, a6 + 2u) & 0x01u)
            wr8(m, a6 + 0x62u, 3u);
        else
            r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)((r->d[2] & 0xFFu) + 1u);
        break;
    case 1:                                    /* 0x0CCD96 */
        if (rd8(m, a6 + 1u) & 0x08u)
            wr8(m, a6 + 0x62u, (rd8(m, a6 + 2u) & 0x01u) ? 3u : 0u);
        else if (rd8(m, a6 + 2u) & 0x01u)
            wr8(m, a6 + 0x62u, 2u);
        else
            r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)((r->d[2] & 0xFFu) + 1u);
        break;
    case 2:                                    /* 0x0CCDCA */
        if (rd8(m, a6 + 1u) & 0x08u)
            wr8(m, a6 + 0x62u, (rd8(m, a6 + 2u) & 0x02u) ? 0u : 3u);
        else if (rd8(m, a6 + 2u) & 0x02u)
            wr8(m, a6 + 0x62u, 1u);
        else
            r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)((r->d[2] & 0xFFu) + 1u);
        break;
    case 3:                                    /* 0x0CCDFE */
        if (rd8(m, a6 + 1u) & 0x04u)
            wr8(m, a6 + 0x62u, (rd8(m, a6 + 2u) & 0x02u) ? 1u : 2u);
        else if (rd8(m, a6 + 2u) & 0x02u)
            wr8(m, a6 + 0x62u, 0u);
        else
            r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)((r->d[2] & 0xFFu) + 1u);
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0CCE32: diagonal move step + facing update (calls 0x0CCEAC). */
static int h_0CCE32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t saved_d5 = r->d[5];
    uint16_t d0w;
    uint32_t d0, d5;
    uint8_t dir;

    r->a[7] -= 4u;                             /* 0x0CCE32 */
    wr32(m, r->a[7], saved_d5);
    push_long(m, r, 0x000CCE3Au);              /* 0x0CCE36 bsr.w 0x0CCEAC */
    d0w = (uint16_t)(rd16(m, a6 + 0x60u) >> 1); /* 0x0CCEAC-0x0CCEB0 */
    d0 = rd32(m, 0x000CCEFEu + (uint32_t)(int16_t)d0w * 4u); /* 0x0CCEB2 */
    d5 = r->d[5] + d0;                         /* 0x0CCEBA */
    if (rd8(m, a6 + 0x76u) & 0x20u)
        d5 += 0x00008000u;
    if (!(rd8(m, a6 + 0x76u) & 0x01u)) {
        if ((rd8(m, a6 + 1u) & 0x02u) || (rd8(m, a6 + 1u) & 0x01u)) {
            uint8_t cnt = (uint8_t)(rd8(m, a6 + 0x77u) + 1u);
            wr8(m, a6 + 0x77u, cnt);
            if ((int8_t)cnt >= 2)
                wr8(m, a6 + 0x76u, (uint8_t)(rd8(m, a6 + 0x76u) | 0x01u));
            else
                d5 += 0x00008000u;
        } else {
            d5 += 0x00008000u;
        }
    }
    r->d[5] = d5;
    r->a[7] += 4u;                             /* 0x0CCEFC rts */

    dir = rd8(m, a6 + 0x62u);                  /* 0x0CCE3A-0x0CCE3C */
    push_long(m, r, 0x000CCE48u);              /* 0x0CCE40 */
    switch (dir) {
    case 0:
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d5);
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) - d5);
        r->a[7] += 4u;
        break;
    case 1:
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) - d5);
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) - d5);
        r->a[7] += 4u;
        break;
    case 2:
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) - d5);
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d5);
        r->a[7] += 4u;
        break;
    case 3:
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d5);
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d5);
        r->a[7] += 4u;
        break;
    default:
        return -1;
    }

    dir = rd8(m, a6 + 0x62u);                  /* 0x0CCE48-0x0CCE4A */
    r->d[0] = (uint32_t)dir;
    if (rd16(m, 0x000CCE7Cu + (uint32_t)dir * 2u) == 0u) /* 0x0CCE4E */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~0x01u)); /* 0x0CCE58 */
    else
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 0x01u));  /* 0x0CCE60 */
    r->d[5] = rd32(m, r->a[7]);                /* 0x0CCE66 */
    r->a[7] += 4u;
    r->a[7] += 4u;                             /* 0x0CCE6A rts */
    return 0;
}

/* ROM 0x0CD3D2: pick boss sprite animation 0xCC2D8 / 0xCC2E4 / 0xCC34C. */
static void h_0CD3D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint16_t thresh = rd16(m, a5 + 0x6EF0u);   /* 0x0CD3D2 */
    uint32_t anim;

    r->d[0] = set_word(r->d[0], thresh);
    if ((int16_t)thresh > (int16_t)rd16(m, a6 + 0x60u)) { /* 0x0CD3D6-0x0CD3DA */
        anim = 0x000CC34Cu;                    /* 0x0CD42C */
    } else {
        uint8_t dir = rd8(m, a6 + 0x62u);      /* 0x0CD3DC-0x0CD3DE */
        r->d[0] = (uint32_t)dir;
        r->a[0] = 0x000CD44Cu;                 /* 0x0CD3E2 */
        anim = (rd8(m, 0x000CD44Cu + (uint32_t)dir) == 0u) ? 0x000CC2D8u : 0x000CC2E4u;
    }
    if (rd32(m, a6 + 0x26u) != anim) {
        wr32(m, a6 + 0x26u, anim);
        wr32(m, a6 + 0x2Au, anim);
        wr16(m, a6 + 0x2Eu, 0u);
    }
    r->a[7] += 4u;                             /* 0x0CD44A rts */
}

/* ROM 0x0CD450: scan 4 player slots for active target within 120px in front. */
static void h_0CD450(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t sp = r->a[7];
    uint32_t sv[7] = {
        r->d[1], r->d[2], r->d[3], r->d[4], r->d[5], r->a[0], r->a[1]
    };
    uint32_t a0 = a5 - 0x3280u, a1 = a5 - 0x36B8u;
    uint16_t d1 = 3u;
    uint32_t d0;

    r->a[7] = sp - 28u;
    for (int i = 0; i < 7; i++)
        wr32(m, r->a[7] + (uint32_t)i * 4u, sv[i]);

    for (;;) {
        if (rd8(m, a0) == 2u) {
            uint16_t dx = !(rd8(m, a6) & 0x02u)
                ? (uint16_t)(rd16(m, a1 + 6u) - rd16(m, a6 + 6u))
                : (uint16_t)(rd16(m, a6 + 6u) - rd16(m, a1 + 6u));
            if (!(dx & 0x8000u) && (int16_t)dx < 0x0078) {
                uint16_t dy = (uint16_t)(rd16(m, a6 + 0x0Au) - rd16(m, a1 + 0x0Au));
                if (dy & 0x8000u)
                    dy = (uint16_t)(-(int16_t)dy);
                if ((int16_t)dy < 0x0078) {
                    d0 = 0u;
                    break;
                }
            }
        }
        a0 += 1u;
        a1 += 0x80u;
        d1 = (uint16_t)(d1 - 1u);
        if (d1 == 0xFFFFu) {
            d0 = 0xFFFFFFFFu;
            break;
        }
    }

    r->d[0] = d0;
    r->d[1] = sv[0];
    r->d[2] = sv[1];
    r->d[3] = sv[2];
    r->d[4] = sv[3];
    r->d[5] = sv[4];
    r->a[0] = sv[5];
    r->a[1] = sv[6];
    r->a[7] = sp + 4u;
}

/* ROM 0x0CCF1A: dispatch +0x74(A6) attack phases 0..2. */
static int h_0CCF1A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint8_t st = rd8(m, a6 + 0x74u);           /* 0x0CCF1C */

    r->d[0] = (uint32_t)st;                    /* 0x0CCF1A */
    push_long(m, r, 0x000CCF26u);              /* 0x0CCF20 jsr ([$ccf2a,pc,d0.w*4]) */
    switch (st) {
    case 0: {                                  /* 0x0CCF36 */
        push_long(m, r, 0x000CCF3Au);
        h_0CD450(m, r);
        if ((uint16_t)r->d[0] != 0u) {
            uint32_t step = (rd8(m, a6 + 0x76u) & 0x20u) ? 2u : 1u;
            uint16_t t = (uint16_t)(rd16(m, a6 + 0x64u) - (uint16_t)step);
            r->d[0] = step;
            wr16(m, a6 + 0x64u, t);
            if ((int16_t)t < 0) {
                wr16(m, a6 + 0x64u, rd16(m, a6 + 0x78u));
                wr8(m, a5 + 0x6EE1u, 0x1Eu);
                wr8(m, a6 + 0x74u, (uint8_t)(rd8(m, a6 + 0x74u) + 1u));
            }
        }
        r->a[7] += 4u;
        break;
    }
    case 1: {                                  /* 0x0CCF62 */
        uint8_t cnt = (uint8_t)(rd8(m, a5 + 0x6EE1u) - 1u);
        wr8(m, a5 + 0x6EE1u, cnt);
        if ((int8_t)cnt < 0) {                 /* 0x0CCF66 bpl */
            wr8(m, a5 + 0x6EE1u, 0x1Eu);       /* 0x0CCF68 */
            wr8(m, a6 + 0x74u, (uint8_t)(rd8(m, a6 + 0x74u) + 1u)); /* 0x0CCF6E */
        } else {
            uint8_t masked = (uint8_t)(cnt & 0xF0u); /* 0x0CCF7A */
            r->d[0] = (uint32_t)masked;
            if (masked == cnt) {               /* 0x0CCF7E-0x0CCF82 */
                push_word(m, r, 0u);           /* 0x0CCF84 */
                push_long(m, r, rd32(m, a6 + 6u)); /* 0x0CCF88 */
                push_long(m, r, rd32(m, a6 + 0x0Au)); /* 0x0CCF8C */
                push_long(m, r, a6);           /* 0x0CCF90 */
                push_word(m, r, 0x0032u);      /* 0x0CCF92 */
                push_long(m, r, 0x000CCF9Cu);  /* 0x0CCF96 jsr 0x042694 */
                if (h_042694(m, r) < 0)
                    return -1;
                r->a[7] += 0x10u;              /* 0x0CCF9C */
            }
        }
        r->a[7] += 4u;
        break;
    }
    case 2: {                                  /* 0x0CCFA2 */
        uint32_t a0 = rd32(m, a6 + 0x7Cu);      /* 0x0CCFA2 */
        int fire = 0;

        r->a[0] = a0;
        if (rd8(m, a6 + 0x76u) & 0x04u) {      /* 0x0CCFA6 */
            if (!(rd8(m, a0 + 1u) & 0x80u))    /* 0x0CCFAE */
                fire = 1;
        } else if (rd8(m, a6 + 0x76u) & 0x08u) { /* 0x0CCFB8 */
            fire = 1;
        }
        if (fire) {
            push_word(m, r, 0u);               /* 0x0CCFC0 */
            push_long(m, r, rd32(m, a6 + 6u)); /* 0x0CCFC4 */
            push_long(m, r, rd32(m, a6 + 0x0Au)); /* 0x0CCFC8 */
            push_long(m, r, a6);               /* 0x0CCFCC */
            push_word(m, r, 0x0017u);          /* 0x0CCFCE */
            push_long(m, r, 0x000CCFD8u);      /* 0x0CCFD2 jsr 0x042694 */
            if (h_042694(m, r) < 0)
                return -1;
            r->a[7] += 0x10u;                  /* 0x0CCFD8 */
        }
        wr8(m, a6 + 0x74u, 0u);                /* 0x0CCFDC */
        r->a[7] += 4u;
        break;
    }
    default:
        return -1;
    }
    r->a[7] += 4u;                             /* 0x0CCF28 rts */
    return 0;
}

int Bb_0CCD30(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x74u) == 0u) {            /* 0x0CCD30-0x0CCD34 */
        uint8_t dir = rd8(m, a6 + 0x62u);      /* 0x0CCD36-0x0CCD38 */

        r->d[0] = (uint32_t)dir;
        push_long(m, r, 0x000CCD44u);          /* 0x0CCD3C jsr ([$ccd52,pc,d0.w*4]) */
        if (h_edge_steer(m, r, dir) < 0)
            return -1;
        push_long(m, r, 0x000CCD48u);          /* 0x0CCD44 bsr.w 0x0CCE32 */
        if (h_0CCE32(m, r) < 0)
            return -1;
        push_long(m, r, 0x000CCD4Cu);          /* 0x0CCD48 bsr.w 0x0CD3D2 */
        h_0CD3D2(m, r);
    }
    push_long(m, r, 0x000CCD50u);              /* 0x0CCD4C bsr.w 0x0CCF1A */
    if (h_0CCF1A(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0CCD50 rts */
    return 0;
}
