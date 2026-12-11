/* ROM 0x03B000: play sound 0x31, clear Z pos/vel, periodically spawn debris/child objects via 0x03B04E, set sprite dir from D6, and enter 0x03B4FA/0x03B450. */
#include "gl_auto.h"

/* ROM 0x0B55EA: copy (A5+0x7122)[0] bytes from A5+0x7122 into sound DPRAM ring buffer A1+D1 (mod 0x400) */
static int sGl_0B55EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[5] + 0x7122u;
    uint32_t a1 = r->a[1];
    uint16_t d1 = (uint16_t)r->d[1];
    uint8_t cnt = rd8(m, a2++);
    uint16_t d0 = (uint16_t)(cnt - 1u);

    wr8(m, a1 + (uint32_t)(int16_t)d1, cnt);
    goto step;
    for (;;) {
        wr8(m, a1 + (uint32_t)(int16_t)d1, rd8(m, a2++));
step:
        d1 = (uint16_t)((d1 + 1u) & 0x03FFu);
        if (d0-- == 0u) {
            break;
        }
    }

    r->d[0] = set_word(0u, 0xFFFFu);
    r->d[1] = set_word(r->d[1], d1);
    r->a[2] = a2;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B574E: queue op-2 sound packet into DPRAM via 0x0B55EA */
static int sGl_0B574E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint8_t ch = rd8(m, a0);
    uint16_t idx = (uint16_t)((uint16_t)(ch - 1u) << 3);
    uint8_t low = (uint8_t)((uint8_t)idx + rd8(m, a0 + 2u));
    uint16_t off = (uint16_t)((idx & 0xFF00u) | low);
    uint32_t ptr = a5 + 0x7075u + (uint32_t)(int16_t)off;
    uint8_t cur;
    uint32_t a2;

    push_long(m, r, ptr);
    cur = rd8(m, ptr);
    r->d[0] = (uint32_t)cur;
    if (cur != 0u) {
        a2 = a5 + 0x7122u;
        wr16(m, a2, 0x058Fu); a2 += 2u;
        wr8(m, a2++, rd8(m, a0));
        wr8(m, a2++, rd8(m, a0 + 2u));
        wr8(m, a2++, cur);
        r->a[2] = a2;
        push_long(m, r, 0x000B577Eu);
        sGl_0B55EA(m, r);
    } else {
        /* 0x0B5768..0x0B577E skip (no capture reaches it yet, not counted) */
        return -1;
    }

    a2 = a5 + 0x7122u;
    wr16(m, a2, 0x068Du); a2 += 2u;
    wr8(m, a2++, rd8(m, a0));
    wr8(m, a2++, rd8(m, a0 + 2u));
    wr8(m, a2++, rd8(m, a0 + 3u));
    wr8(m, a2++, rd8(m, a0 + 4u));
    r->a[2] = a2;
    push_long(m, r, 0x000B5798u);
    sGl_0B55EA(m, r);

    a2 = a5 + 0x7122u;
    wr16(m, a2, 0x068Eu); a2 += 2u;
    wr8(m, a2++, rd8(m, a0));
    wr8(m, a2++, rd8(m, a0 + 2u));
    wr8(m, a2++, rd8(m, a0 + 5u));
    wr8(m, a2++, rd8(m, a0 + 1u));
    r->a[2] = a2;
    push_long(m, r, 0x000B57B2u);
    sGl_0B55EA(m, r);

    a2 = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[2] = a2;
    wr8(m, a2, rd8(m, a0 + 5u));
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B562A: queue sound effect ID (word at SP+4) into sound DPRAM */
static int sGl_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp, svd0, svd1, svd2, sva0, sva1, sva2;
    int16_t cmd, max_cmd;
    uint32_t a0, a1;
    uint16_t d1;
    uint8_t op;
    int16_t off;

    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) == 0u) {
        /* 0x0B5630..0x0B563C (no capture reaches it yet, not counted) */
        return -1;
    }
    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) {
        /* 0x0B563E..0x0B5642 skip (no capture reaches it yet, not counted) */
        return -1;
    }

    sp = r->a[7];
    svd0 = r->d[0]; svd1 = r->d[1]; svd2 = r->d[2];
    sva0 = r->a[0]; sva1 = r->a[1]; sva2 = r->a[2];
    wr32(m, sp - 24u, svd0); wr32(m, sp - 20u, svd1); wr32(m, sp - 16u, svd2);
    wr32(m, sp - 12u, sva0); wr32(m, sp - 8u, sva1); wr32(m, sp - 4u, sva2);
    r->a[7] = sp - 24u;

    if (rd8(m, a5 + 0x70A0u) != 0u) {
        /* 0x0B5648 (no capture reaches it yet, not counted) */
        return -1;
    }
    cmd = (int16_t)rd16(m, sp + 4u);
    if (cmd < 0) {
        /* 0x0B5652 (no capture reaches it yet, not counted) */
        return -1;
    }
    max_cmd = (int16_t)rd16(m, 0x000B5EB4u);
    if (cmd > max_cmd) {
        /* 0x0B565A (no capture reaches it yet, not counted) */
        return -1;
    }

    a1 = 0x00C00000u;
    d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);
    a0 = rd32(m, a5 + 0x709Cu);
    a0 = rd32(m, a0 + (uint32_t)((int32_t)cmd * 4));
    op = rd8(m, a0++);
    off = (int16_t)rd16(m, 0x000B568Eu + (uint32_t)op * 2u);

    r->d[0] = (uint32_t)(uint16_t)off;
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], (uint16_t)max_cmd);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x000B5682u);
    if ((uint32_t)(0x000B568Eu + (int32_t)off) == 0x000B574Eu) {
        sGl_0B574E(m, r);
    } else {
        return -1;                                     /* 0x0B568E (no capture reaches it yet, not counted) */
    }

    d1 = (uint16_t)r->d[1];
    d1 = (uint16_t)(d1 + d1);
    wr16(m, a1 + 0x480u, d1);

    r->d[0] = svd0; r->d[1] = svd1; r->d[2] = svd2;
    r->a[0] = sva0; r->a[1] = sva1; r->a[2] = sva2;
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x03B04E: conditionally spawn type-14 child, then fall through to Gl_03B0A4. */
static int sGl_03B04E(const f3mem_t *m, f3regs_t *r)
{
    if ((r->d[7] & 0x20u) != 0u) {                     /* 0x03B04E btst.b #$5,d7 ; beq $3b0a4 */
        /* 0x03B054..0x03B0A0 (no capture reaches it yet, not counted) */
        return -1;
    }
    return Gl_03B0A4(m, r);                            /* 0x03B0A4..0x03B0E0 */
}

int Gl_03B000(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t cnt;
    uint32_t d0, d1, d4, d6, d7;
    uint8_t b0, b5;
    uint32_t a0;

    push_word(m, r, 0x0031u);                          /* 0x03B000 move.w #$31,-(a7) */
    push_long(m, r, 0x0003B00Au);                      /* 0x03B004 jsr $b562a.l */
    if (sGl_0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                     /* 0x03B00A addq.l #$2,a7 */

    wr32(m, a4 + 0x10u, 0u);                           /* 0x03B00C clr.l $10(a4) */
    wr32(m, a4 + 0x20u, 0u);                           /* 0x03B010 clr.l $20(a4) */
    push_word(m, r, (uint16_t)r->d[6]);                /* 0x03B014 move.w d6,-(a7) */
    cnt = (uint16_t)(rd16(m, a5 + 0x6218u) - 1u);      /* 0x03B016 subq.w #$1,$6218(a5) */
    wr16(m, a5 + 0x6218u, cnt);
    if ((int16_t)cnt < 0) {                            /* 0x03B01A bpl.w $3b044 */
        d6 = (r->d[6] & 0xFFFF0000u) | (rd16(m, a4 + 2u) & 0x1Fu); /* 0x03B01E..0x03B022 */
        d7 = rd32(m, a5 - 0x7F0Au);                    /* 0x03B026 move.l -$7f0a(a5),d7 */
        {
            uint32_t rot = d6 & 0x3Fu;
            if (rot != 0u)
                d7 = (d7 >> rot) | (d7 << (32u - rot)); /* 0x03B02A ror.l d6,d7 */
        }
        d0 = set_word(r->d[0], (uint16_t)((d7 & 0x07u) + 4u)); /* 0x03B02C..0x03B032 */
        wr16(m, a5 + 0x6218u, (uint16_t)d0);           /* 0x03B034 move.w d0,$6218(a5) */
        d4 = r->d[4];
        d4 = ((d4 >> 8) | (d4 << 24)) & 0xFF000000u;   /* 0x03B038..0x03B03A ror.l #8,d4 ; andi.l #$ff000000,d4 */
        r->d[0] = d0;
        r->d[4] = d4;
        r->d[6] = d6;
        r->d[7] = d7;
        push_long(m, r, 0x0003B044u);                  /* 0x03B040 jsr $3b04e(pc) */
        if (sGl_03B04E(m, r) < 0)
            return -1;
    }

    r->d[6] = set_word(r->d[6], rd16(m, r->a[7]));     /* 0x03B044 move.w (a7)+,d6 */
    r->a[7] += 2u;
    wr8(m, a4 + 0x40u, (uint8_t)r->d[6]);              /* 0x03B046 move.b d6,$40(a4) */

    /* 0x03B04A bra.w $3b4fa */
    wr32(m, a4 + 0x60u, 0x0003BA8Bu);                  /* 0x03B4FA move.l #$3ba8b,$60(a4) */
    b0 = (uint8_t)(rd8(m, a4 + 0x40u) + 0x80u);        /* 0x03B502..0x03B506 move.b $40(a4),d0 ; addi.b #$80,d0 */
    b0 = (uint8_t)((uint8_t)(b0 + 8u) >> 2);           /* 0x03B530..0x03B532 addq.b #$8,d0 ; lsr.b #$2,d0 */
    d0 = (r->d[0] & 0xFFFF0000u) | (uint16_t)(b0 & 0x3Cu); /* 0x03B534 andi.w #$3c,d0 */
    r->d[0] = d0;
    wr32(m, a4 + 0x64u, rd32(m, 0x0003B54Cu + (uint32_t)(int16_t)(uint16_t)d0));
                                                       /* 0x03B538 move.l $3b54c(pc,d0.w),$64(a4) */

    /* 0x03B53E bra.w $3b450 */
    wr32(m, a4 + 0x04u, 0x0003B458u);                  /* 0x03B450 move.l #$3b458,$4(a4) */
    a0 = rd32(m, a4 + 0x60u);                          /* 0x03B458 movea.l $60(a4),a0 */
    b5 = rd8(m, a0++);                                 /* 0x03B45C move.b (a0)+,d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(int16_t)(int8_t)b5); /* 0x03B45E ext.w d5 */
    if ((int8_t)b5 < 0) {                              /* 0x03B460 bmi.b $3b4a4 */
        /* 0x03B4A4 (no capture reaches it yet, not counted) */
        return -1;
    }
    wr32(m, a4 + 0x60u, a0);                           /* 0x03B462 move.l a0,$60(a4) */
    r->d[0] = rd32(m, a4 + 0x08u);                     /* 0x03B466 move.l $8(a4),d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                     /* 0x03B46A move.l $c(a4),d1 */
    r->d[3] = 0x0Au;                                   /* 0x03B46E moveq #$a,d3 */
    r->a[0] = rd32(m, a4 + 0x64u);                     /* 0x03B470 movea.l $64(a4),a0 */
    push_long(m, r, 0x0003B47Au);                      /* 0x03B474 jsr $2d544.l */
    if (Gl_02D544(m, r) < 0)
        return -1;

    d1 = rd32(m, a4 + 0x18u);                          /* 0x03B47A move.l $18(a4),d1 */
    d0 = (uint32_t)((int32_t)d1 >> 5);                 /* 0x03B47E..0x03B480 move.l d1,d0 ; asr.l #$5,d0 */
    d1 -= d0;                                          /* 0x03B482 sub.l d0,d1 */
    wr32(m, a4 + 0x18u, d1);                           /* 0x03B484 move.l d1,$18(a4) */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d1);     /* 0x03B488 add.l d1,$8(a4) */

    d0 = rd32(m, a5 - 0x294Cu);                        /* 0x03B48C move.l -$294c(a5),d0 */
    d1 = rd32(m, a4 + 0x1Cu);                          /* 0x03B490 move.l $1c(a4),d1 */
    d0 = (uint32_t)((int32_t)(d0 - d1) >> 4);          /* 0x03B494..0x03B496 sub.l d1,d0 ; asr.l #$4,d0 */
    d1 += d0;                                          /* 0x03B498 add.l d0,d1 */
    wr32(m, a4 + 0x1Cu, d1);                           /* 0x03B49A move.l d1,$1c(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1);     /* 0x03B49E add.l d1,$c(a4) */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                                     /* 0x03B4A2 rts */
    return 0;
}
