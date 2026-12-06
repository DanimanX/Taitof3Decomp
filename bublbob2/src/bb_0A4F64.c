/* ROM 0x0A4F64: rebuild the 32-entry palette ramp A5+0x68F8 (blend of the two
 * 24-bit colour tables 0x0A5918 / 0x0A5998 at the factor A5+0x6982) and queue
 * its copy to 0x440800; once the index passes 0x100 the ramp is dropped and
 * bit 1 of A5+0x698C is set.
 * Fixed round 2: the 0x0A4F64 movem.l d0-d7/a0-a6 (15 longs at SP-0x3C) was
 * never written below the entry SP. */
#include "bb_auto.h"

/* ROM 0x0EDE40: scale the low three bytes of D3 by the 8.8 factor D2.w,
 * each byte in place (byte0 -> 7-0, byte1 -> 15-8, byte2 -> 23-16; the top
 * byte is ignored). D1 = result; D0 is clobbered. */
static uint32_t h_0EDE40(uint32_t d3, uint16_t f)
{
    uint32_t d1, d0;

    d1 = (d3 & 0xFFu);                         /* 0x0EDE40 bfextu d3{24:8},d1 */
    d1 = (d1 * (uint32_t)f) & 0xFFFFu;         /* 0x0EDE44 mulu.w d2,d1 */
    d1 = (d1 >> 8);                            /* 0x0EDE46 lsr.w #8,d1 */
    d0 = ((d3 >> 8) & 0xFFu);                  /* 0x0EDE48 bfextu d3{16:8},d0 */
    d0 = (d0 * (uint32_t)f) & 0xFFFFu;         /* 0x0EDE4C mulu.w d2,d0 */
    d0 = d0 & 0xFF00u;                         /* 0x0EDE4E andi.w #$ff00,d0 */
    d1 = (d1 | d0) & 0xFFFFu;                  /* 0x0EDE52 or.w d0,d1 */
    d0 = ((d3 >> 16) & 0xFFu);                 /* 0x0EDE54 bfextu d3{8:8},d0 */
    d0 = (d0 * (uint32_t)f) & 0xFFFFu;         /* 0x0EDE58 mulu.w d2,d0 */
    d0 = d0 >> 8;                              /* 0x0EDE5A lsr.w #8,d0 */
    d0 = (d0 << 16) | (d0 >> 16);              /* 0x0EDE5C swap d0 */
    return d1 | d0;                            /* 0x0EDE5E or.l d0,d1 */
}

/* ROM 0x0EDE0E: Line-A 0xA032 service — A6+0x14 is the 8.8 blend factor
 * (clamped to 0x100), A6+0x10 and A6+0xC the two colours; the mixed colour
 * goes to A6-8. d1-d3 are saved and restored, so only A6-8 changes. */
static void h_0EDE0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t f = rd16(m, a6 + 0x14u);          /* 0x0EDE12 */
    uint32_t acc;

    if (f > 0x100u)                            /* 0x0EDE16 cmpi.w #$100,d2 ; bls */
        f = 0x100u;                            /* 0x0EDE1C move.w #$100,d2 */
    acc = h_0EDE40(rd32(m, a6 + 0x10u), f);    /* 0x0EDE20 / 0x0EDE24 */
    wr32(m, a6 - 8u, acc);                     /* 0x0EDE26 move.l d1,-8(a6) */
    acc += h_0EDE40(rd32(m, a6 + 0x0Cu), (uint16_t)(0x100u - f)); /* 0x0EDE2A-0x0EDE34 */
    wr32(m, a6 - 8u, acc);                     /* 0x0EDE36 add.l d1,-8(a6) */
    /* 0x0EDE3A movem.l (a7)+,d1-d3 */
}

/* Run one Line-A service at an inline code site: build the 68020 format-0
 * frame + link a6 that the 0x0EA2BC dispatcher sets up, call the handler and
 * take its result from A6-8 (the ROM's callers read it in D0), then put the
 * dispatcher's saved D0/A0 back. */
static uint32_t service_frame(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc,
                              void (*handler)(const f3mem_t *, f3regs_t *))
{
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], frame, res, sp0 = r->a[7];

    r->a[7] -= 8u;                             /* 68020 format-0 exception frame */
    wr16(m, r->a[7] + 0u, (uint16_t)(r->sr | 0x2000u));
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, r->a[6]);                  /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                             /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_a0);
    handler(m, r);
    res = rd32(m, frame - 8u);
    r->d[0] = sv_d0;                           /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = sv_a0;
    r->a[6] = rd32(m, frame);                  /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = sp0;                             /* rte: the args are the caller's */
    return res;
}

/* Queue one copy job through Line-A 0xA01F (0x0EA2BC -> 0x0ED85C); the 16
 * argument bytes (src, dst, count, src step, dst step, mode) are already
 * pushed. */
static void queue_copy(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], frame, sp0 = r->a[7];

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, (uint16_t)(r->sr | 0x2000u));
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, r->a[6]);
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = 0x0000001Fu;                     /* 0x0EA2D0 andi.w #$7f,d0 */
    push_long(m, r, 0x000EA2DAu);
    Bb_0ED85C(m, r);
    r->d[0] = sv_d0;
    r->a[0] = sv_a0;
    r->a[6] = rd32(m, frame);
    r->a[7] = sp0;                             /* rte */
}

/* ROM 0x0A4FB0: mix the 32 ramp entries (A0)+ over (A1)+ at factor D2 through
 * Line-A 0xA032 into A3, then queue the 0x20-long copy of A3 to 0x440800. */
static void h_0A4FB0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a1 = r->a[1], a3 = r->a[3], sp_args;
    uint16_t d1 = 0x1Fu, d2 = (uint16_t)r->d[2];
    uint32_t d0 = r->d[0];

    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;    /* 0x0A4FB0 move.w #$1f,d1 */
    for (;;) {
        push_word(m, r, d2);                   /* 0x0A4FB4 move.w d2,-(a7) */
        push_long(m, r, rd32(m, a0));          /* 0x0A4FB6 move.l (a0)+,-(a7) */
        a0 += 4u;
        push_long(m, r, rd32(m, a1));          /* 0x0A4FB8 move.l (a1)+,-(a7) */
        a1 += 4u;
        /* 0x0A4FBA dc.w $a032 -> 0x0EA2BC -> 0x0EDE0E */
        d0 = service_frame(m, r, 0x000A4FBEu, h_0EDE0E);
        r->a[7] += 10u;                        /* 0x0A4FBE lea $a(a7),a7 */
        wr32(m, a3, d0);                       /* 0x0A4FC2 move.l d0,(a3)+ */
        a3 += 4u;
        d1 = (uint16_t)(d1 - 1u);              /* 0x0A4FC4 dbra d1,$a4fb4 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        if (d1 == 0xFFFFu)
            break;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (d0 & 0xFFFFu);
    push_long(m, r, 0x0040E8F8u);              /* 0x0A4FC8 pea $40e8f8 */
    push_long(m, r, 0x00440800u);              /* 0x0A4FCE pea $440800 */
    push_word(m, r, 0x0020u);                  /* 0x0A4FD4 move.w #$20,-(a7) */
    push_word(m, r, 4u);                       /* 0x0A4FD8 */
    push_word(m, r, 4u);                       /* 0x0A4FDC */
    push_word(m, r, 4u);                       /* 0x0A4FE0 */
    sp_args = r->a[7];
    queue_copy(m, r, 0x000A4FE8u);             /* 0x0A4FE4 dc.w $a01f */
    r->a[7] = sp_args + 0x10u;                 /* 0x0A4FE8 lea $10(a7),a7 */
    r->a[0] = a0; r->a[1] = a1; r->a[3] = a3;  /* lea (a0)+/(a1)+/(a3)+ results */
    r->d[0] = d0;
    r->a[7] += 4u;                             /* 0x0A4FEC rts */
}

int Bb_0A4F64(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sd[8], sa[7];
    int i;

    for (i = 0; i < 8; i++) sd[i] = r->d[i];   /* 0x0A4F64 movem.l d0-d7/a0-a6,-(a7) */
    for (i = 0; i < 7; i++) sa[i] = r->a[i];
    /* the 15-long save frame at SP-0x3C: d0 at the lowest address, a6 last */
    r->a[7] = sp - 0x3Cu;
    for (i = 0; i < 8; i++)
        wr32(m, r->a[7] + (uint32_t)(i * 4), sd[i]);
    for (i = 0; i < 7; i++)
        wr32(m, r->a[7] + 32u + (uint32_t)(i * 4), sa[i]);

    if (rd8(m, a5 + 0x698Au) != 0u) {          /* 0x0A4F68 cmpi.b #0,$698a(a5) */
        if ((int16_t)rd16(m, a5 + 0x6982u) > 0x100) { /* 0x0A4F72 cmpi.w #$100 ; bgt */
            /* 0x0A4FA0 */
            wr8(m, a5 + 0x698Au, 0u);          /* 0x0A4FA4 clr.b $698a(a5) */
            wr8(m, a5 + 0x698Cu, (uint8_t)(rd8(m, a5 + 0x698Cu) | 0x02u)); /* 0x0A4FA8 bset #1 */
            for (i = 0; i < 8; i++) r->d[i] = sd[i];
            for (i = 0; i < 7; i++) r->a[i] = sa[i];
            r->a[7] = sp + 4u;                 /* 0x0A4FAE rts */
            return 0;
        }
        r->a[0] = 0x000A5918u;                  /* 0x0A4F7C lea $a5918(pc),a0 */
        r->a[1] = 0x000A5998u;                  /* 0x0A4F82 lea $a5998(pc),a1 */
        r->a[3] = 0x0040E8F8u;                  /* 0x0A4F88 lea $40e8f8.l,a3 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a5 + 0x6982u); /* 0x0A4F8E move.w $6982(a5),d2 */
        push_long(m, r, 0x000A4F96u);           /* 0x0A4F92 bsr.w $a4fb0 */
        h_0A4FB0(m, r);
        wr16(m, a5 + 0x6982u, (uint16_t)(rd16(m, a5 + 0x6982u) + 1u)); /* 0x0A4F96 addq.w #1 */
    }
    /* 0x0A4F9A movem.l (a7)+,d0-d7/a0-a6 */
    for (i = 0; i < 8; i++) r->d[i] = sd[i];
    for (i = 0; i < 7; i++) r->a[i] = sa[i];
    r->a[7] = sp + 4u;                          /* 0x0A4F9E rts */
    return 0;
}
