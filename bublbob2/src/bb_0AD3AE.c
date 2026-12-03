/* ROM 0x0AD3AE: item state: while A5+0x6A61[0] is clear, count down +0x26;
 * when A5+0x6A61[0] is set or +0x26 underflows, send sound 0x70 (0x0F44B6),
 * play sound A5+0x1F0 (0x0F42E6), copy A5+0x21D8 -> A5+0x20C4, refresh 3-row
 * tile DMA via 0x002186 (Line-A 0xA01F -> 0x0ED85C), clear A5+0x1F9 and (A4). */
#include "bb_auto.h"

static int line_a_a01f(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t frame_a6;
    uint32_t sv_a0 = r->a[0], sv_a6 = r->a[6];

    r->a[7] -= 8u;                                       /* 68020 format-0 exception frame */
    wr16(m, r->a[7] + 0u, (uint16_t)r->sr);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                              /* 0x0EA2BC link.w a6,#0 */
    frame_a6 = r->a[7];
    r->a[6] = frame_a6;
    r->a[7] -= 8u;                                       /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = 0x0000001Fu;                               /* 0x0EA2C8-0x0EA2D0 */
    push_long(m, r, 0x000EA2DAu);                        /* 0x0EA2D4 jsr 0x0ED85C */
    if (Bb_0ED85C(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame_a6 - 8u);                    /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = sv_a0;
    r->a[6] = rd32(m, frame_a6);                         /* 0x0EA2E0 unlk a6 */
    r->a[7] = frame_a6 + 12u;                            /* 0x0EA2E2 rte */
    return 0;
}

/* ROM 0x0021CC: queue one 16-word tile DMA copy from 0x0021FA + (*(a2+d0)<<6)
 * to *a0 via Line-A 0xA01F and advance a0 by 0x40. */
static int h_0021CC(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = (uint16_t)rd8(m, r->a[2] + (int16_t)(uint16_t)r->d[0]); /* 0x0021CC */
    uint32_t src;

    d0 = (uint16_t)((d0 & 0xFFu) << 6);                  /* 0x0021D0..0x0021D4 */
    r->d[0] = set_word(r->d[0], d0);
    src = 0x000021FAu + (uint32_t)(int32_t)(int16_t)d0;  /* 0x0021D6 */
    push_long(m, r, src);                                /* 0x0021D6 */
    push_long(m, r, r->a[0]);                            /* 0x0021DA */
    push_word(m, r, 0x0010u);                            /* 0x0021DC */
    push_word(m, r, 4u);                                 /* 0x0021E0 */
    push_word(m, r, 4u);                                 /* 0x0021E4 */
    push_word(m, r, 4u);                                 /* 0x0021E8 */
    if (line_a_a01f(m, r, 0x000021F0u) < 0)              /* 0x0021EC dc.w $a01f */
        return -1;
    r->a[7] += 0x10u;                                    /* 0x0021F0 */
    r->a[0] += 0x40u;                                    /* 0x0021F4 */
    r->a[7] += 4u;                                       /* 0x0021F8 rts */
    return 0;
}

/* ROM 0x002186: queue 3 tile-row DMA copies to SP+4 using stage A5+0x1AC and
 * theme A5-0x3272. */
static int h_002186(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], sv_a1 = r->a[1], sv_a2 = r->a[2];
    uint32_t idx;
    uint16_t off1, off2;

    r->a[7] = sp - 16u;                                  /* 0x002186 movem.l d0/a0-a2,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_a0);
    wr32(m, r->a[7] + 8u, sv_a1);
    wr32(m, r->a[7] + 12u, sv_a2);
    r->a[0] = rd32(m, r->a[7] + 0x14u);                  /* 0x00218A */
    idx = (uint32_t)rd16(m, a5 + 0x01ACu) * 0x18u;       /* 0x00218E..0x002192 mulu #$18,d0 */
    off1 = rd16(m, a5 - 0x3272u);                        /* 0x00219E */
    off2 = rd16(m, r->a[7] + 0x18u);                     /* 0x0021A6 */
    r->a[2] = 0x0000257Au + idx +
              (uint32_t)((int32_t)(int16_t)off1 * 2) +
              (uint32_t)(int32_t)(int16_t)off2;          /* 0x002196..0x0021AA */

    r->d[0] = set_word(r->d[0], 0x000Cu);                /* 0x0021AE */
    push_long(m, r, 0x000021B6u);                        /* 0x0021B2 bsr 0x0021CC */
    if (h_0021CC(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], 4u);                     /* 0x0021B6 */
    push_long(m, r, 0x000021BEu);                        /* 0x0021BA bsr 0x0021CC */
    if (h_0021CC(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], 0x0014u);                /* 0x0021BE */
    push_long(m, r, 0x000021C6u);                        /* 0x0021C2 bsr 0x0021CC */
    if (h_0021CC(m, r) < 0)
        return -1;

    r->d[0] = sv_d0;                                     /* 0x0021C6 movem.l (a7)+ */
    r->a[0] = sv_a0;
    r->a[1] = sv_a1;
    r->a[2] = sv_a2;
    r->a[7] = sp + 4u;                                   /* 0x0021CA rts */
    return 0;
}

int Bb_0AD3AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    if ((rd8(m, a5 + 0x6A61u) & 1u) == 0u) {             /* 0x0AD3AE */
        uint16_t t = rd16(m, a4 + 0x26u);                /* 0x0AD3B6 subq.w #1,$26(a4) */

        wr16(m, a4 + 0x26u, (uint16_t)(t - 1u));
        if (t != 0u) {                                   /* 0x0AD3BA bcc */
            r->a[7] += 4u;                               /* 0x0AD41A rts */
            return 0;
        }
    }
    push_word(m, r, 0x0070u);                            /* 0x0AD3BC */
    push_long(m, r, 0x000AD3C6u);                        /* 0x0AD3C0 jsr 0x0F44B6 */
    if (Bb_0F44B6(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                       /* 0x0AD3C6 */
    {
        uint16_t id = rd16(m, a5 + 0x01F0u);

        if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x21Cu) == 0u ||
            rd8(m, a5 - 0x326Bu) == 2u || id == 0x008Bu) { /* 0x0AD3C8..0x0AD3E8 */
            wr16(m, a5 - 0x32B4u, id);                   /* 0x0AD3EA */
            push_word(m, r, id);                         /* 0x0AD3F0 */
            push_long(m, r, 0x000AD3FAu);                /* 0x0AD3F4 jsr 0x0F42E6 */
            if (Bb_0F42E6(m, r) < 0)
                return -1;
            r->a[7] += 2u;                               /* 0x0AD3FA */
        }
    }
    wr16(m, a5 + 0x20C4u, rd16(m, a5 + 0x21D8u));        /* 0x0AD3FC */
    push_word(m, r, 0u);                                 /* 0x0AD402 */
    push_long(m, r, rd32(m, a5 + 0x034Cu));              /* 0x0AD406 */
    push_long(m, r, 0x000AD410u);                        /* 0x0AD40A jsr 0x002186 */
    if (h_002186(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                       /* 0x0AD410 */
    wr8(m, a5 + 0x01F9u, 0u);                            /* 0x0AD414 */
    wr32(m, a4, 0u);                                     /* 0x0AD418 */
    r->a[7] += 4u;                                       /* 0x0AD41A rts */
    return 0;
}
