/* ROM 0x002FC8: C-callable wrapper for 0x002F00; takes stack args (src, dst, pal_idx, shift, count) and returns slot pointer (or -1) in D0. */
#include "pb_auto.h"

/* ROM 0x002F36: find the first free palette fade slot in 0x413000 (32 slots, 6 bytes each), returning slot pointer in A3 (-1 if full) and 0x180-byte buffer offset in D6.w. */
static int fn_002F36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = 0x00413000u;                      /* 0x002F36 lea $413000,a3 */
    uint16_t d7 = 0x001Fu;                          /* 0x002F3C moveq #$1f,d7 */
    uint32_t d6 = 0u;                               /* 0x002F3E moveq #$0,d6 */

    for (;;) {
        if (rd16(m, a3) == 0u)                      /* 0x002F40-0x002F42 tst.w (a3) ; beq.b $2f54 */
            break;
        d6 = set_word(d6, (uint16_t)(d6 + 0x0180u)); /* 0x002F44 addi.w #$180,d6 */
        a3 += 6u;                                   /* 0x002F48 lea $6(a3),a3 */
        d7 = (uint16_t)(d7 - 1u);                   /* 0x002F4C dbra d7,$2f40 */
        if (d7 == 0xFFFFu) {
            a3 = 0xFFFFFFFFu;                       /* 0x002F50 (no capture reaches it yet, not counted) */
            break;
        }
    }

    r->a[3] = a3;
    r->d[6] = d6;
    r->d[7] = (uint32_t)d7;
    r->a[7] += 4u;                                  /* 0x002F54 rts */
    return 0;
}

static uint32_t asr32(uint32_t v, uint32_t cnt)
{
    uint32_t s = cnt & 63u;
    if (s == 0u)
        return v;
    if (s >= 32u)
        return (v & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    if (v & 0x80000000u)
        return (v >> s) | (~0u << (32u - s));
    return v >> s;
}

/* ROM 0x002F56: initialize D2.w 24-byte RGB fade entries at 0x410000+D6 from source (A0)+ and target (A1)+ 0x00RRGGBB arrays using shift D1.w. */
static int fn_002F56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = 0x00410000u + r->d[6];            /* 0x002F56-0x002F5C lea $410000,a2 ; adda.l d6,a2 */
    uint16_t d6w = (uint16_t)r->d[1];               /* 0x002F5E move.w d1,d6 */
    uint16_t d7w = (uint16_t)((uint16_t)r->d[2] - 1u); /* 0x002F60-0x002F62 move.w d2,d7 ; subq.w #$1,d7 */

    for (;;) {
        uint32_t d0 = rd32(m, r->a[0]);             /* 0x002F64 move.l (a0)+,d0 */
        uint32_t d1 = d0;                           /* 0x002F66 move.l d0,d1 */
        uint32_t d2 = d0;                           /* 0x002F68 move.l d0,d2 */
        uint32_t d3 = rd32(m, r->a[1]);             /* 0x002F6A move.l (a1)+,d3 */
        uint32_t d4 = d3;                           /* 0x002F6C move.l d3,d4 */
        uint32_t d5 = d3;                           /* 0x002F6E move.l d3,d5 */

        r->a[0] += 4u;
        r->a[1] += 4u;

        d0 &= 0x00FF0000u;                          /* 0x002F70 andi.l #$ff0000,d0 */
        wr32(m, a2, d0);                            /* 0x002F76 move.l d0,(a2) */
        d3 &= 0x00FF0000u;                          /* 0x002F78 andi.l #$ff0000,d3 */
        d3 -= d0;                                   /* 0x002F7E sub.l d0,d3 */
        d3 = asr32(d3, d6w);                        /* 0x002F80 asr.l d6,d3 */
        wr32(m, a2 + 0x0Cu, d3);                    /* 0x002F82 move.l d3,$c(a2) */

        d1 = (d1 & 0x0000FF00u) << 8;               /* 0x002F86-0x002F8C andi.l #$ff00,d1 ; lsl.l #$8,d1 */
        wr32(m, a2 + 4u, d1);                       /* 0x002F8E move.l d1,$4(a2) */
        d4 = (d4 & 0x0000FF00u) << 8;               /* 0x002F92-0x002F98 andi.l #$ff00,d4 ; lsl.l #$8,d4 */
        d4 -= d1;                                   /* 0x002F9A sub.l d1,d4 */
        d4 = asr32(d4, d6w);                        /* 0x002F9C asr.l d6,d4 */
        wr32(m, a2 + 0x10u, d4);                    /* 0x002F9E move.l d4,$10(a2) */

        d2 &= 0x000000FFu;                          /* 0x002FA2 andi.l #$ff,d2 */
        d2 = (d2 >> 16) | (d2 << 16);               /* 0x002FA8 swap d2 */
        wr32(m, a2 + 8u, d2);                       /* 0x002FAA move.l d2,$8(a2) */
        d5 &= 0x000000FFu;                          /* 0x002FAE andi.l #$ff,d5 */
        d5 = (d5 >> 16) | (d5 << 16);               /* 0x002FB4 swap d5 */
        d5 -= d2;                                   /* 0x002FB6 sub.l d2,d5 */
        d5 = asr32(d5, d6w);                        /* 0x002FB8 asr.l d6,d5 */
        wr32(m, a2 + 0x14u, d5);                    /* 0x002FBA move.l d5,$14(a2) */

        a2 += 0x18u;                                /* 0x002FBE lea $18(a2),a2 */
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;
        r->d[4] = d4;
        r->d[5] = d5;

        d7w = (uint16_t)(d7w - 1u);                 /* 0x002FC2 dbra d7,$2f64 */
        if (d7w == 0xFFFFu)
            break;
    }

    r->d[6] = set_word(r->d[6], d6w);
    r->d[7] = set_word(r->d[7], d7w);
    r->a[2] = a2;
    r->a[7] += 4u;                                  /* 0x002FC6 rts */
    return 0;
}

/* ROM 0x002F00: allocate a palette fade slot (0x002F36), record count D2.w, step budget (1<<D1.w), base index D0.w, initialize fade array (0x002F56), and return slot in A0 (-1 on failure). */
static int fn_002F00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp;

    r->sr |= 0x0700u;                               /* 0x002F00 ori.w #$700,sr */

    save_sp = sp - 44u;                             /* 0x002F04 movem.l d0-d7/a1-a3,-(a7) */
    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->d[6]);
    wr32(m, save_sp + 28u, r->d[7]);
    wr32(m, save_sp + 32u, r->a[1]);
    wr32(m, save_sp + 36u, r->a[2]);
    wr32(m, save_sp + 40u, r->a[3]);

    push_long(m, r, 0x002F0Cu);                     /* 0x002F08 jsr $2f36(pc) */
    fn_002F36(m, r);

    r->d[7] = r->a[3];                              /* 0x002F0C move.l a3,d7 */
    if ((int32_t)r->d[7] < 0) {                     /* 0x002F0E bmi.b $2f28 */
        r->a[0] = 0xFFFFFFFFu;                      /* 0x002F28 (no capture reaches it yet, not counted) */
    } else {
        uint16_t d2w = (uint16_t)r->d[2];
        wr16(m, r->a[3], d2w);                      /* 0x002F10 move.w d2,(a3) */
        if (d2w == 0u) {                            /* 0x002F12 beq.b $2f28 */
            r->a[0] = 0xFFFFFFFFu;                  /* 0x002F28 (no capture reaches it yet, not counted) */
        } else {
            uint32_t sh = r->d[1] & 63u;
            uint16_t d5w = sh >= 16u ? 0u : (uint16_t)(1u << sh);
            r->d[5] = d5w;                          /* 0x002F14-0x002F16 moveq #$1,d5 ; lsl.w d1,d5 */
            wr16(m, r->a[3] + 2u, d5w);             /* 0x002F18 move.w d5,$2(a3) */
            wr16(m, r->a[3] + 4u, (uint16_t)r->d[0]); /* 0x002F1C move.w d0,$4(a3) */
            push_long(m, r, 0x002F24u);             /* 0x002F20 jsr $2f56(pc) */
            fn_002F56(m, r);
            r->a[0] = r->a[3];                      /* 0x002F24 movea.l a3,a0 */
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x002F2C movem.l (a7)+,d0-d7/a1-a3 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->d[6] = rd32(m, save_sp + 24u);
    r->d[7] = rd32(m, save_sp + 28u);
    r->a[1] = rd32(m, save_sp + 32u);
    r->a[2] = rd32(m, save_sp + 36u);
    r->a[3] = rd32(m, save_sp + 40u);
    r->sr &= 0xF0FFu;                               /* 0x002F30 andi.w #$f0ff,sr */
    r->a[7] = sp + 4u;                              /* 0x002F34 rts */
    return 0;
}

int Pb_002FC8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 16u;

    wr32(m, a6_frame, r->a[6]);                     /* 0x002FC8 link.w a6,#$0 */
    r->a[6] = a6_frame;

    r->a[7] = save_sp;                              /* 0x002FCC movem.l d1-d2/a0-a1,-(a7) */
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);

    r->a[0] = rd32(m, a6_frame + 8u);               /* 0x002FD0 movea.l $8(a6),a0 */
    r->a[1] = rd32(m, a6_frame + 0x0Cu);            /* 0x002FD4 movea.l $c(a6),a1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a6_frame + 0x10u) << 6)); /* 0x002FD8,0x002FE4 move.w $10(a6),d0 ; lsl.w #$6,d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a6_frame + 0x12u)); /* 0x002FDC move.w $12(a6),d1 */
    r->d[2] = set_word(r->d[2], rd16(m, a6_frame + 0x14u)); /* 0x002FE0 move.w $14(a6),d2 */

    push_long(m, r, 0x002FEAu);                     /* 0x002FE6 jsr $2f00(pc) */
    fn_002F00(m, r);

    r->d[0] = r->a[0];                              /* 0x002FEA move.l a0,d0 */
    r->d[1] = rd32(m, save_sp + 0u);                /* 0x002FEC movem.l (a7)+,d1-d2/a0-a1 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x002FF0 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x002FF2 rts */
    return 0;
}
