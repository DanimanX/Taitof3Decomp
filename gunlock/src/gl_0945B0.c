/* ROM 0x0945B0: Process projectile hits, update its sprite and cull it off-screen. */
#include "gl_auto.h"

static uint32_t set_byte(uint32_t reg, uint8_t value)
{
    return (reg & 0xFFFFFF00u) | value;
}

/* ROM 0x0B55EA: copy (A5+0x7122)[0] bytes from A5+0x7122 into sound DPRAM ring buffer A1+D1 (mod 0x400) */
static int write_sound_packet(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[5] + 0x7122u;                    /* 0x0B55EA lea.l $7122(a5), a2 */
    uint32_t a1 = r->a[1];
    uint16_t d1 = (uint16_t)r->d[1];
    uint8_t cnt = rd8(m, a2++);                         /* 0x0B55EE..0x0B55F0 moveq #0,d0 ; move.b (a2)+, d0 */
    uint16_t d0 = (uint16_t)(cnt - 1u);                 /* 0x0B55F6 subq.w #1, d0 */

    wr8(m, a1 + (uint32_t)(int16_t)d1, cnt);            /* 0x0B55F2 move.b d0, (a1, d1.w) */
    goto step;                                          /* 0x0B55F8 bra.b $b55fe */
    for (;;) {
        wr8(m, a1 + (uint32_t)(int16_t)d1, rd8(m, a2++)); /* 0x0B55FA move.b (a2)+, (a1, d1.w) */
step:
        d1 = (uint16_t)((d1 + 1u) & 0x03FFu);           /* 0x0B55FE..0x0B5600 addq.w #1, d1 ; andi.w #$3ff, d1 */
        if (d0-- == 0u) {                               /* 0x0B5604 dbra d0, $b55fa */
            break;
        }
    }

    r->d[0] = set_word(0u, 0xFFFFu);
    r->d[1] = set_word(r->d[1], d1);
    r->a[2] = a2;
    r->a[7] += 4u;                                      /* 0x0B5608 rts */
    return 0;
}

/* ROM 0x0B574E: queue op-2 sound packet into DPRAM via 0x0B55EA */
static int queue_sound_op2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint8_t ch = rd8(m, a0);                            /* 0x0B574E..0x0B5750 */
    uint16_t idx = (uint16_t)((uint16_t)(ch - 1u) << 3); /* 0x0B5752..0x0B5756 */
    uint8_t low = (uint8_t)((uint8_t)idx + rd8(m, a0 + 2u)); /* 0x0B5758 */
    uint16_t off = (uint16_t)((idx & 0xFF00u) | low);
    uint32_t ptr = a5 + 0x7075u + (uint32_t)(int16_t)off; /* 0x0B575C pea $7075(a5, d0.w) */
    uint8_t cur;
    uint32_t a2;

    push_long(m, r, ptr);
    cur = rd8(m, ptr);                                  /* 0x0B5762 move.b $7075(a5, d0.w), d0 */
    r->d[0] = (uint32_t)cur;
    if (cur != 0u) {                                    /* 0x0B5768 beq.b $b577e */
        /* 0x0B576A */
        a2 = a5 + 0x7122u;
        wr16(m, a2, 0x058Fu); a2 += 2u;
        wr8(m, a2++, rd8(m, a0));
        wr8(m, a2++, rd8(m, a0 + 2u));
        wr8(m, a2++, cur);
        r->a[2] = a2;
        push_long(m, r, 0x000B577Eu);
        write_sound_packet(m, r);
    }

    a2 = a5 + 0x7122u;                                  /* 0x0B577E lea.l $7122(a5), a2 */
    wr16(m, a2, 0x068Du); a2 += 2u;                     /* 0x0B5782 move.w #$68d, (a2)+ */
    wr8(m, a2++, rd8(m, a0));                           /* 0x0B5786 move.b (a0), (a2)+ */
    wr8(m, a2++, rd8(m, a0 + 2u));                      /* 0x0B5788 move.b $2(a0), (a2)+ */
    wr8(m, a2++, rd8(m, a0 + 3u));                      /* 0x0B578C move.b $3(a0), (a2)+ */
    wr8(m, a2++, rd8(m, a0 + 4u));                      /* 0x0B5790 move.b $4(a0), (a2)+ */
    r->a[2] = a2;
    push_long(m, r, 0x000B5798u);                       /* 0x0B5794 bsr.w $b55ea */
    write_sound_packet(m, r);

    a2 = a5 + 0x7122u;                                  /* 0x0B5798 lea.l $7122(a5), a2 */
    wr16(m, a2, 0x068Eu); a2 += 2u;                     /* 0x0B579C move.w #$68e, (a2)+ */
    wr8(m, a2++, rd8(m, a0));                           /* 0x0B57A0 move.b (a0), (a2)+ */
    wr8(m, a2++, rd8(m, a0 + 2u));                      /* 0x0B57A2 move.b $2(a0), (a2)+ */
    wr8(m, a2++, rd8(m, a0 + 5u));                      /* 0x0B57A6 move.b $5(a0), (a2)+ */
    wr8(m, a2++, rd8(m, a0 + 1u));                      /* 0x0B57AA move.b $1(a0), (a2)+ */
    r->a[2] = a2;
    push_long(m, r, 0x000B57B2u);                       /* 0x0B57AE bsr.w $b55ea */
    write_sound_packet(m, r);

    a2 = rd32(m, r->a[7]);                              /* 0x0B57B2 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[2] = a2;
    wr8(m, a2, rd8(m, a0 + 5u));                        /* 0x0B57B4 move.b $5(a0), (a2) */
    r->a[7] += 4u;                                      /* 0x0B57B8 rts */
    return 0;
}

/* 0x0B570A (no capture reaches it yet, not counted): Queue a bank update. */
static int queue_bank_update(const f3mem_t *m, f3regs_t *r)
{
    uint32_t descriptor = r->a[0];
    uint32_t staging = r->a[5] + 0x7122u;
    uint8_t bank = rd8(m, descriptor);                     /* 0x0B570A–0x0B570E */
    wr8(m, r->a[5] + 0x70A2u + (bank & 0x7Fu), bank);    /* 0x0B5712–0x0B5716 */

    /* 0x0B571A–0x0B5748: publish the bank and its two parameters. */
    static const uint16_t headers[] = {0x0381u, 0x0486u, 0x0488u};
    static const uint32_t returns[] = {0x0B5728u, 0x0B573Au, 0x0B574Cu};
    for (unsigned i = 0; i < 3; ++i) {
        wr16(m, staging, headers[i]);
        wr8(m, staging + 2u, bank);
        if (i != 0)
            wr8(m, staging + 3u, rd8(m, descriptor + i));
        push_long(m, r, returns[i]);
        write_sound_packet(m, r);
    }
    r->a[7] += 4u;                                         /* 0x0B574C */
    return 0;
}

/* 0x0B57BA (no capture reaches it yet, not counted): Queue a raw sound packet. */
static int queue_raw_packet(const f3mem_t *m, f3regs_t *r)
{
    unsigned count = rd8(m, r->a[0]);                      /* 0x0B57BA–0x0B57BE */
    uint32_t data = r->a[0] + 1u;
    uint16_t index = r->d[1];
    for (unsigned i = 0; i < count; ++i) {                /* 0x0B57C0–0x0B57CA */
        wr8(m, r->a[1] + (int16_t)index, rd8(m, data + i));
        index = (index + 1u) & 0x3FFu;
    }
    r->d[1] = set_word(r->d[1], index);
    r->a[7] += 4u;                                         /* 0x0B57CE */
    return 0;
}

/* ROM 0x0B562A: queue sound effect ID (word at SP+4) into sound DPRAM */
static int queue_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp, svd0, svd1, svd2, sva0, sva1, sva2;
    int16_t cmd, max_cmd;
    uint32_t a0, a1;
    uint16_t d1;
    uint8_t op;
    int16_t off;

    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) == 0u) {         /* 0x0B562A tst.b -$5d1c(a5) ; bmi.b $b563e */
        if (rd8(m, a5 - 0x5D50u) == 0u ||               /* 0x0B5630 tst.b -$5d50(a5) ; beq.b $b563c */
            rd8(m, a5 - 0x5CF7u) == 0u) {               /* 0x0B5636 */
            r->a[7] += 4u;                              /* 0x0B563C rts */
            return 0;
        }
    }
    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) {         /* 0x0B563E */
        r->a[7] += 4u;
        return 0;
    }

    sp = r->a[7];                                       /* 0x0B5644 movem.l d0-d2/a0-a2, -(a7) */
    svd0 = r->d[0]; svd1 = r->d[1]; svd2 = r->d[2];
    sva0 = r->a[0]; sva1 = r->a[1]; sva2 = r->a[2];
    wr32(m, sp - 24u, svd0); wr32(m, sp - 20u, svd1); wr32(m, sp - 16u, svd2);
    wr32(m, sp - 12u, sva0); wr32(m, sp - 8u, sva1); wr32(m, sp - 4u, sva2);
    r->a[7] = sp - 24u;

    if (rd8(m, a5 + 0x70A0u) != 0u) {                   /* 0x0B5648 */
        goto out;
    }
    cmd = (int16_t)rd16(m, sp + 4u);                    /* 0x0B564E move.w $1c(a7), d0 */
    if (cmd < 0) {                                      /* 0x0B5652 */
        goto out;
    }
    max_cmd = (int16_t)rd16(m, 0x000B5EB4u);            /* 0x0B5654 move.w $b5eb4.l, d2 */
    if (cmd > max_cmd) {                                /* 0x0B565A */
        goto out;
    }

    a1 = 0x00C00000u;                                   /* 0x0B565E lea.l $c00000.l, a1 */
    d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);         /* 0x0B5664..0x0B5668 */
    a0 = rd32(m, a5 + 0x709Cu);                         /* 0x0B566A movea.l $709c(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)cmd * 4));    /* 0x0B566E movea.l (a0, d0.w*4), a0 */
    op = rd8(m, a0++);                                  /* 0x0B5672..0x0B5674 moveq #0, d0 ; move.b (a0)+, d0 */
    off = (int16_t)rd16(m, 0x000B568Eu + (uint32_t)op * 2u); /* 0x0B5676 */

    r->d[0] = (uint32_t)(uint16_t)off;
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], (uint16_t)max_cmd);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x000B5682u);                       /* 0x0B567E jsr $b568e(pc, d0.w) */
    switch (0x0B568Eu + (int32_t)off) {                /* 0x0B568E */
    case 0x0B5698u:
        if (Gl_0B5698(m, r) < 0)
            return -1;
        break;
    case 0x0B570Au:
        if (queue_bank_update(m, r) < 0)
            return -1;
        break;
    case 0x0B574Eu:
        if (queue_sound_op2(m, r) < 0)
            return -1;
        break;
    case 0x0B57BAu:
        if (queue_raw_packet(m, r) < 0)
            return -1;
        break;
    case 0x0B57D0u:
        r->a[7] += 4u;                                  /* 0x0B57D0 rts */
        break;
    default:
        return -1;                                      /* Sound opcode outside the dispatch table. */
    }

    d1 = (uint16_t)r->d[1];
    d1 = (uint16_t)(d1 + d1);                           /* 0x0B5682 add.w d1, d1 */
    wr16(m, a1 + 0x480u, d1);                           /* 0x0B5684 move.w d1, $480(a1) */

out:
    r->d[0] = svd0; r->d[1] = svd1; r->d[2] = svd2;     /* 0x0B5688 movem.l (a7)+, d0-d2/a0-a2 */
    r->a[0] = sva0; r->a[1] = sva1; r->a[2] = sva2;
    r->a[7] = sp + 4u;                                  /* 0x0B568C rts */
    return 0;
}

/* ROM 0x03A3B8: Allocate and initialize a $180-byte effect slot. */
static int allocate_effect(const f3mem_t *m, f3regs_t *r)
{
    /* 0x03A3B8 move.l d7, -(a7) */
    push_long(m, r, r->d[7]);
    /* 0x03A3BA not.b $6209(a5) */
    wr8(m, r->a[5] + 0x6209u, ~rd8(m, r->a[5] + 0x6209u));
    /* 0x03A3BE bmi.b $3a3de */
    if ((int8_t)(rd8(m, r->a[5] + 0x6209u)) < 0)
        goto loc_03A3DE;
    /* 0x03A3C0 lea.l $414208.l, a1 */
    r->a[1] = 0x414208u;
    /* 0x03A3C6 move.w #$2f, d7 */
    r->d[7] = set_word(r->d[7], 0x2Fu);
loc_03A3CA:
    /* 0x03A3CA tst.w (a1) */
    /* 0x03A3CC beq.b $3a3fc */
    if ((uint16_t)(rd16(m, r->a[1])) == 0)
        goto loc_03A3FC;
    /* 0x03A3CE lea.l $180(a1), a1 */
    r->a[1] = r->a[1] + 0x180u;
    /* 0x03A3D2 dbra d7, $3a3ca */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != UINT16_MAX)
        goto loc_03A3CA;
    /* 0x03A3D6 move.l (a7)+, d7 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x03A3D8 suba.l a1, a1 */
    r->a[1] = r->a[1] - r->a[1];
    /* 0x03A3DA tst.l a1 */
    /* 0x03A3DC rts */
    r->a[7] += 4u;
    return 0;
loc_03A3DE:
    /* 0x03A3DE lea.l $418a08.l, a1 */
    r->a[1] = 0x418A08u;
    /* 0x03A3E4 move.w #$2f, d7 */
    r->d[7] = set_word(r->d[7], 0x2Fu);
loc_03A3E8:
    /* 0x03A3E8 lea.l -$180(a1), a1 */
    r->a[1] = r->a[1] - 0x180u;
    /* 0x03A3EC tst.w (a1) */
    /* 0x03A3EE beq.b $3a3fc */
    if ((uint16_t)(rd16(m, r->a[1])) == 0)
        goto loc_03A3FC;
    /* 0x03A3F0 dbra d7, $3a3e8 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != UINT16_MAX)
        goto loc_03A3E8;
    /* 0x03A3F4 move.l (a7)+, d7 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x03A3F6 suba.l a1, a1 */
    r->a[1] = r->a[1] - r->a[1];
    /* 0x03A3F8 tst.l a1 */
    /* 0x03A3FA rts */
    r->a[7] += 4u;
    return 0;
loc_03A3FC:
    /* 0x03A3FC move.w d3, (a1) */
    wr16(m, r->a[1], r->d[3]);
    /* 0x03A3FE move.l $ec4c(a16, d3.w * 4), $4(a1) */
    wr32(m, r->a[1] + 4u, rd32(m, 0x3904Cu + (uint32_t)(int32_t)(int16_t)r->d[3] * 4u));
    /* 0x03A406 movem.l d0-d2, $8(a1) */
    wr32(m, r->a[1] + 8u, r->d[0]);
    wr32(m, r->a[1] + 8u + 4u, r->d[1]);
    wr32(m, r->a[1] + 8u + 8u, r->d[2]);
    /* 0x03A40C move.l d4, $40(a1) */
    wr32(m, r->a[1] + 0x40u, r->d[4]);
    /* 0x03A410 clr.l $3c(a1) */
    wr32(m, r->a[1] + 0x3Cu, 0u);
    /* 0x03A414 clr.w $34(a1) */
    wr16(m, r->a[1] + 0x34u, 0u);
    /* 0x03A418 clr.w $3a(a1) */
    wr16(m, r->a[1] + 0x3Au, 0u);
    /* 0x03A41C move.w #$7ff, $24(a1) */
    wr16(m, r->a[1] + 0x24u, 0x7FFu);
    /* 0x03A422 move.w #$7ff, $26(a1) */
    wr16(m, r->a[1] + 0x26u, 0x7FFu);
    /* 0x03A428 move.l (a7)+, d7 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x03A42A tst.l a1 */
    /* 0x03A42C rts */
    r->a[7] += 4u;
    return 0;
}

static uint32_t rotate_right(uint32_t value, unsigned count)
{
    count &= 31u;
    return (value >> count) | (value << ((32u - count) & 31u));
}

/* ROM 0x03B04E: Spawn the optional first debris object and the main debris. */
static int spawn_debris(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4];

    if ((r->d[7] & 0x20u) != 0u) {                         /* 0x03B04E–0x03B052 */
        r->d[0] = rd32(m, object + 8u);                    /* 0x03B054 */
        r->d[1] = rd32(m, object + 0xCu);
        r->d[2] = rd32(m, object + 0x10u);
        r->d[3] = 0xEu;                                    /* 0x03B05A */
        push_long(m, r, r->d[4]);                          /* 0x03B05C */
        r->d[7] = rotate_right(r->d[7], 8u);               /* 0x03B064 */
        uint8_t direction = r->d[7] & 0x3Fu;              /* 0x03B05E–0x03B068 */
        r->d[5] = set_byte(r->d[5], direction >> 1);       /* 0x03B06C–0x03B06E */
        direction += (uint8_t)r->d[5] - 0x2Fu;            /* 0x03B070–0x03B072 */
        if ((int32_t)r->d[7] < 0)                          /* 0x03B076–0x03B078 */
            direction += 0x80u;                            /* 0x03B07A */
        r->d[7] = rotate_right(r->d[7], 8u);               /* 0x03B080 */
        uint8_t variation = (r->d[7] & 0x1Fu) - 0x10u;    /* 0x03B082–0x03B088 */
        r->d[4] = ((uint32_t)direction << 8) | variation;   /* 0x03B07E–0x03B088 */
        push_long(m, r, 0x03B092u);                        /* 0x03B08C */
        if (allocate_effect(m, r) < 0)
            return -1;
        r->d[4] = rd32(m, r->a[7]);                       /* 0x03B092 */
        r->a[7] += 4u;
        if (r->a[1] == 0) {                                /* 0x03B094–0x03B096 */
            r->a[7] += 4u;                                 /* 0x03B0E0 */
            return 0;
        }
        for (unsigned i = 0; i < 3; ++i) {
            r->d[i] = rd32(m, object + 0x18u + 4u * i);   /* 0x03B098 */
            wr32(m, r->a[1] + 0x18u + 4u * i, r->d[i]);   /* 0x03B09E */
        }
    }
    return Gl_03B0A4(m, r);                                /* 0x03B0A4 */
}

/* ROM 0x03AFBA: Play the destruction sound, spawn debris when due and start the trail. */
static int destroy_projectile(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4];
    uint32_t debris_timer = r->a[5] + 0x6218u;

    push_word(m, r, 0x31u);                                /* 0x03AFBA */
    push_long(m, r, 0x03AFC4u);                            /* 0x03AFBE */
    if (queue_sound(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                         /* 0x03AFC4 */
    wr32(m, object + 0x10u, 0);                            /* 0x03AFC6 */
    wr32(m, object + 0x20u, 0);                            /* 0x03AFCA */
    uint16_t next = rd16(m, debris_timer) - 1u;             /* 0x03AFCE */
    wr16(m, debris_timer, next);
    if ((int16_t)next < 0) {                               /* 0x03AFD2 */
        unsigned shift = rd16(m, object + 2u) & 0x1Fu;     /* 0x03AFD6–0x03AFDA */
        r->d[6] = set_word(r->d[6], shift);
        r->d[7] = rotate_right(rd32(m, r->a[5] - 0x7F0Au), shift); /* 0x03AFDE–0x03AFE2 */
        r->d[0] = set_word(r->d[0], (r->d[7] & 7u) + 4u); /* 0x03AFE4–0x03AFEA */
        wr16(m, debris_timer, r->d[0]);                    /* 0x03AFEC */
        r->d[4] = rotate_right(r->d[4], 8u) & 0xFF000000u; /* 0x03AFF0–0x03AFF2 */
        push_long(m, r, 0x03AFFCu);                        /* 0x03AFF8 */
        if (spawn_debris(m, r) < 0)
            return -1;
    }
    return Gl_03B50C(m, r);                                /* 0x03AFD2 / 0x03AFFC */
}

int Gl_0945B0(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x945B6u); /* 0x0945B0 jsr $25632.l */
    if (Gl_025632(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], r->d[1]); /* 0x0945B6 move.w d1, d0 */
    if ((uint16_t)r->d[0] == 0) /* 0x0945B8 beq.b $945d2 */
        goto check_effect;
    r->d[0] = set_word(r->d[0], r->d[0] & 0x3FFFu); /* 0x0945BA andi.w #$3fff, d0 */
    wr16(m, r->a[4] + 0x36u, rd16(m, r->a[4] + 0x36u) - r->d[0]); /* 0x0945BE sub.w d0, $36(a4) */
    if ((int16_t)rd16(m, r->a[4] + 0x36u) < 0) /* 0x0945C2 bmi.w $94644 */
        goto handle_damage;
    /* 0x0945C6 tst.w $3a(a4) */
    if ((int16_t)rd16(m, r->a[4] + 0x3Au) >= 0) /* 0x0945CA bpl.b $945d2 */
        goto check_effect;
    wr16(m, r->a[4] + 0x3Au, 0x1u); /* 0x0945CC move.w #$1, $3a(a4) */

check_effect:
    /* 0x0945D2 tst.w $86(a4) */
    if ((uint16_t)rd16(m, r->a[4] + 0x86u) == 0) /* 0x0945D6 beq.b $945ee */
        goto choose_sprite;
    wr16(m, r->a[4] + 0x86u, 0); /* 0x0945D8 clr.w $86(a4) */
    r->a[0] = r->a[4] + 0x8u; /* 0x0945DC lea.l $8(a4), a0 */
    r->d[0] = rd32(m, r->a[0]); /* 0x0945E0 move.l (a0), d0 */
    r->d[1] = rd32(m, r->a[0] + 0x4u); /* 0x0945E2 move.l $4(a0), d1 */
    r->d[4] = 0x1u; /* 0x0945E6 moveq #$1, d4 */
    push_long(m, r, 0x945EEu); /* 0x0945E8 jsr $3c6b8.l */
    if (Gl_03C6B8(m, r) < 0)
        return -1;

choose_sprite:
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u)); /* 0x0945EE move.w $46(a4), d3 */
    /* 0x0945F2 tst.w $3a(a4) */
    if ((int16_t)rd16(m, r->a[4] + 0x3Au) < 0) /* 0x0945F6 bmi.b $94600 */
        goto draw_sprite;
    wr16(m, r->a[4] + 0x3Au, rd16(m, r->a[4] + 0x3Au) - 0x1u); /* 0x0945F8 subq.w #$1, $3a(a4) */
    if ((int16_t)rd16(m, r->a[4] + 0x3Au) < 0) /* 0x0945FC bmi.b $94600 */
        goto draw_sprite;
    r->d[3] = 0x2u; /* 0x0945FE moveq #$2, d3 */

draw_sprite:
    r->a[0] = 0xC3ECEu; /* 0x094600 lea.l $c3ece.l, a0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u); /* 0x094606 move.l $8(a4), d0 */
    r->d[1] = rd32(m, r->a[4] + 0xCu); /* 0x09460A move.l $c(a4), d1 */
    r->d[5] = 0x0u; /* 0x09460E moveq #$0, d5 */
    r->d[5] = set_byte(r->d[5], rd8(m, r->a[4] + 0x38u)); /* 0x094610 move.b $38(a4), d5 */
    r->d[5] = set_byte(r->d[5], r->d[5] + 0x8u); /* 0x094614 addq.b #$8, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[5] >> 0x4u); /* 0x094616 lsr.w #$4, d5 */
    push_long(m, r, 0x9461Eu); /* 0x094618 jsr $2da84.l */
    if (Gl_02DA84(m, r) < 0)
        return -1;
    wr16(m, r->a[4] + 0x24u, r->d[0]); /* 0x09461E move.w d0, $24(a4) */
    wr16(m, r->a[4] + 0x26u, r->d[1]); /* 0x094622 move.w d1, $26(a4) */
    wr16(m, r->a[4] + 0x44u, r->d[4]); /* 0x094626 move.w d4, $44(a4) */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x7Eu); /* 0x09462A addi.w #$7e, d0 */
    /* 0x09462E cmpi.w #$fc, d0 */
    if ((uint16_t)r->d[0] > (uint16_t)0xFCu) /* 0x094632 bhi.w $94658 */
        goto clear_object;
    r->d[1] = set_word(r->d[1], r->d[1] + 0xAEu); /* 0x094636 addi.w #$ae, d1 */
    /* 0x09463A cmpi.w #$15c, d1 */
    if ((uint16_t)r->d[1] > (uint16_t)0x15Cu) /* 0x09463E bhi.w $94658 */
        goto clear_object;
    r->a[7] += 4u; /* 0x094642 rts */
    return 0;

handle_damage:
    r->d[0] = 0x300u; /* 0x094644 move.l #$300, d0 */
    push_long(m, r, 0x94650u); /* 0x09464A jsr $1f24.l */
    if (Gl_001F24(m, r) < 0)
        return -1;
    r->d[4] = 0x0u; /* 0x094650 moveq #$0, d4 */
    return destroy_projectile(m, r); /* 0x094652 jmp $3afba.l */

clear_object:
    wr16(m, r->a[4], 0); /* 0x094658 clr.w (a4) */
    r->a[7] += 4u; /* 0x09465A rts */
    return 0;
}
