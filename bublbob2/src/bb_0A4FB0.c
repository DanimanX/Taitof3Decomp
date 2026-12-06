/* ROM 0x0A4FB0: blend the 32 ramp entries (A0)+ over (A1)+ at the 8.8 factor
 * D2 through Line-A 0xA032 into (A3)+, then queue the 0x20-long copy of the
 * ramp to 0x440800 with Line-A 0xA01F; D0 ends with the queue result. */
#include "bb_auto.h"

/* ROM 0x0EDE40: scale the low three bytes of D3 by the 8.8 factor D2.w
 * (byte0 -> 7-0, byte1 -> 15-8, byte2 -> 23-16; the top byte is ignored).
 * D1 = result; D0 is clobbered. */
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

/* ROM 0x0EDE0E: Line-A 0xA032 service: A6+0x14 is the 8.8 blend factor
 * (clamped to 0x100), A6+0x10 and A6+0xC the two colours; the mixed colour
 * goes to A6-8. d1-d3 are saved and restored. */
static void h_0EDE0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t f = rd16(m, a6 + 0x14u);          /* 0x0EDE12 */
    uint32_t acc;

    if (f > 0x100u)                            /* 0x0EDE16 cmpi.w #$100,d2 ; 0x0EDE1A bls */
        f = 0x100u;                            /* 0x0EDE1C move.w #$100,d2 */
    acc = h_0EDE40(rd32(m, a6 + 0x10u), f);    /* 0x0EDE20 / 0x0EDE24 */
    wr32(m, a6 - 8u, acc);                     /* 0x0EDE26 move.l d1,-8(a6) */
    acc += h_0EDE40(rd32(m, a6 + 0xCu), (uint16_t)(0x100u - f)); /* 0x0EDE2A-0x0EDE34 */
    wr32(m, a6 - 8u, acc);                     /* 0x0EDE36 add.l d1,-8(a6) */
    /* 0x0EDE3A movem.l (a7)+,d1-d3 ; 0x0EDE3E rts (the dispatcher's d0 slot) */
}

/* SR pushed by the trap: supervisor+IPL 7 with the CCR the ROM has there (the
 * last moved long set N/Z, X and the other bits are as the caller left them). */
static uint16_t trap_sr(const f3regs_t *r, uint32_t last)
{
    (void)r; (void)last;
    return 0x2700u;                            /* S set, IPL 7, CCR clear at the trap */
}

/* Run one Line-A service at an inline code site: build the frame + link a6
 * that the 0x0EA2BC dispatcher sets up, run the handler and take its result
 * from A6-8 (the dispatcher's saved D0, which the handler overwrites).
 * Fixed: built the Line-A frames with SR 0x2700, pushed 0x0EA2DA before the handler,
 * and the A0/A1 snapshot per iteration (was written as 0 / stale). */
static uint32_t service_frame(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc,
                              uint32_t last, int (*handler)(const f3mem_t *, f3regs_t *))
{
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], frame, res, sp0 = r->a[7];

    r->a[7] -= 8u;                             /* 68020 format-0 exception frame */
    wr16(m, r->a[7] + 0u, trap_sr(r, last)); /* SR at the trap */
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, r->a[6]);                  /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                             /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_a0);
    push_long(m, r, 0x0000EA2DAu);             /* 0x0EA2D4 jsr ([$ea2e4,pc,d0.w*4]) */
    handler(m, r);
    res = rd32(m, frame - 8u);
    r->d[0] = res;                             /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = sv_a0;
    r->a[6] = rd32(m, frame);                  /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = sp0;                             /* rte: the args are the caller's */
    return res;
}

/* Queue one copy job through Line-A 0xA01F (0x0EA2BC -> 0x0ED85C); the 16
 * argument bytes (src, dst, count, src step, dst step, mode) are already
 * pushed. */
static void queue_copy(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint32_t last)
{
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], frame, res, sp0 = r->a[7];

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, trap_sr(r, last)); /* SR at the trap */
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
    res = rd32(m, frame - 8u);                 /* the job result at A6-8 */
    r->d[0] = res;                             /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = sv_a0;
    r->a[6] = rd32(m, frame);
    r->a[7] = sp0;                             /* rte */
}

int Bb_0A4FB0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a1 = r->a[1], a3 = r->a[3], sp_args, d0, last = 0u;
    uint16_t d1 = 0x1Fu, d2 = (uint16_t)r->d[2];

    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;    /* 0x0A4FB0 move.w #$1f,d1 */
    for (;;) {
        push_word(m, r, d2);                   /* 0x0A4FB4 move.w d2,-(a7) */
        push_long(m, r, rd32(m, a0));          /* 0x0A4FB6 move.l (a0)+,-(a7) */
        a0 += 4u;
        push_long(m, r, rd32(m, a1));          /* 0x0A4FB8 move.l (a1)+,-(a7) */
        last = rd32(m, a1);
        a1 += 4u;
        r->a[0] = a0;
        r->a[1] = a1;
        d0 = service_frame(m, r, 0x000A4FBEu, last, Bb_0EDE0E); /* 0x0A4FBA dc.w $a032 */
        r->a[7] += 10u;                        /* 0x0A4FBE lea $a(a7),a7 */
        wr32(m, a3, d0);                       /* 0x0A4FC2 move.l d0,(a3)+ */
        a3 += 4u;
        d1 = (uint16_t)(d1 - 1u);              /* 0x0A4FC4 dbra d1,$a4fb4 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        if (d1 == 0xFFFFu)
            break;
    }
    push_long(m, r, 0x0040E8F8u);              /* 0x0A4FC8 pea $40e8f8 */
    push_long(m, r, 0x00440800u);              /* 0x0A4FCE pea $440800 */
    push_word(m, r, 0x0020u);                  /* 0x0A4FD4 move.w #$20,-(a7) */
    push_word(m, r, 4u);                       /* 0x0A4FD8 */
    push_word(m, r, 4u);                       /* 0x0A4FDC */
    push_word(m, r, 4u);                       /* 0x0A4FE0 */
    sp_args = r->a[7];
    r->a[0] = a0;
    r->a[1] = a1;
    queue_copy(m, r, 0x000A4FE8u, last);       /* 0x0A4FE4 dc.w $a01f */
    r->a[7] = sp_args + 0x10u;                 /* 0x0A4FE8 lea $10(a7),a7 */
    r->a[0] = a0; r->a[1] = a1; r->a[3] = a3;  /* lea (a0)+/(a1)+/(a3)+ results */
    r->a[7] += 4u;                             /* 0x0A4FEC rts */
    return 0;
}
