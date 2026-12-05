/* ROM 0x01CBCA: full-screen background rebuild. Uploads the three 0x40-byte
 * palette blocks selected by the stage's palette list (0x002186), then builds
 * one tile column: D5 = (((A5+0xFE step)*0x28 - 0x29) << 10) selects the
 * 0x630000 run to blank, the column record goes through 0x001DFC with the row
 * base D3 = 0, the column D4, count 1 and the sprite list A5+0x348, and 224
 * longs at 0x630000 + D5 are cleared. The loop repeats per frame (Line-A
 * $A010 at 0x01D178), so the capture is taken at 0x01D170 -- the
 * `subq.w #2,-$7D74(a5)` right before that yield -- and the translation covers
 * exactly the first pass. */
#include "bb_auto.h"

/* Line-A $A01F (0x0EA2BC -> 0x0ED85C): with the six arguments pushed (mode,
 * step, step, count, dst, src) build the handler frame and queue the copy job. */
static void a01f_copy(const f3mem_t *m, f3regs_t *r, uint32_t src, uint32_t dst, uint16_t count)
{
    uint32_t sp0 = r->a[7], sv_a6 = r->a[6], frame;

    push_long(m, r, src);
    push_long(m, r, dst);
    push_word(m, r, count);
    push_word(m, r, 4u);
    push_word(m, r, 4u);
    push_word(m, r, 4u);                        /* the pushed $a01f mode */
    r->a[7] -= 8u;                              /* 0x0EA2BC exception frame */
    wr16(m, r->a[7] + 0u, (uint16_t)r->sr);
    wr32(m, r->a[7] + 2u, 0u);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                              /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->d[0] = 0x0000001Fu;                      /* 0x0EA2D0 andi.w #$7f,d0 */
    push_long(m, r, 0x0000ED85Cu);              /* 0x0EA2D4 jsr 0x0ED85C */
    Bb_0ED85C(m, r);
    r->d[0] = rd32(m, frame - 8u);              /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* 0x0EA2E0 unlk a6 ; rte */
    r->a[7] = sp0;
}

/* ROM 0x0021CC: queue the palette block whose index is the byte at (A2,D0.w);
 * the block itself is the 0x40 bytes at 0x0021FA + index*0x40, its destination
 * the A0 the caller advances by 0x40 per call. */
static void sBb_0021CC(const f3mem_t *m, f3regs_t *r, uint32_t a2, uint16_t idx)
{
    uint32_t d0 = rd8(m, a2 + (uint32_t)(int32_t)(int16_t)idx);  /* 0x0021CC */
    uint32_t a0 = r->a[0];

    d0 = (d0 << 6) & 0xFFFFu;                   /* 0x0021D4 lsl.w #$6,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    a01f_copy(m, r, 0x000021FAu + d0, a0, 0x0010u);  /* 0x0021D6..0x0021EE */
    r->a[0] = a0 + 0x40u;                       /* 0x0021F4 adda.w #$40,a0 */
    r->a[7] += 4u;                              /* 0x0021F8 rts */
}

/* ROM 0x002186: upload three palette blocks: A2 = 0x257A + (A5+0x1AC)*0x18 +
 * (A5-0x3272)*2 + the caller's word offset; the palette rows 0x0C, 0x04 and
 * 0x14 are queued into the destination the caller pushed and A0 advances by
 * 0x40 each time. Every register is restored. */
static void sBb_002186(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint32_t sv0 = r->d[0], sva0 = r->a[0], sva1 = r->a[1], sva2 = r->a[2];
    uint32_t a2, a0;

    r->a[7] = sp - 16u;                         /* 0x002186 movem.l d0/a0-a2,-(a7) */
    wr32(m, r->a[7] + 0u, sv0);
    wr32(m, r->a[7] + 4u, sva0);
    wr32(m, r->a[7] + 8u, sva1);
    wr32(m, r->a[7] + 12u, sva2);

    a0 = rd32(m, r->a[7] + 0x14u);              /* 0x00218A movea.l $14(a7),a0 */
    r->a[0] = a0;
    a2 = 0x0000257Au + (uint32_t)(int32_t)(int16_t)rd16(m, a5 + 0x01ACu) * 0x18u; /* 0x00218E */
    a2 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x3272u) * 2u;  /* 0x00219E */
    a2 += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 0x18u);    /* 0x0021A6 */
    r->a[2] = a2;

    push_long(m, r, 0x000021B6u);               /* 0x0021B2 bsr 0x0021CC */
    sBb_0021CC(m, r, a2, 0x000Cu);
    push_long(m, r, 0x000021BEu);               /* 0x0021BA bsr 0x0021CC */
    sBb_0021CC(m, r, a2, 0x0004u);
    push_long(m, r, 0x000021C6u);               /* 0x0021C2 bsr 0x0021CC */
    sBb_0021CC(m, r, a2, 0x0014u);

    r->d[0] = rd32(m, r->a[7] + 0x00u);         /* 0x0021C6 movem.l (a7)+,d0/a0-a2 */
    r->a[0] = rd32(m, r->a[7] + 0x04u);
    r->a[1] = rd32(m, r->a[7] + 0x08u);
    r->a[2] = rd32(m, r->a[7] + 0x0Cu);
    r->a[7] = sp + 4u;                          /* 0x0021CA rts */
}

int Bb_01CBCA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d4, d5, a1, d2;
    int i;

    r->a[7] -= 2u;                                 /* 0x01CBCA move.w #0,-(a7) */
    wr16(m, r->a[7], 0u);
    r->a[7] -= 4u;                                 /* 0x01CBCE move.l $34c(a5),-(a7) */
    wr32(m, r->a[7], rd32(m, a5 + 0x034Cu));
    push_long(m, r, 0x0001CBD8u);                  /* 0x01CBD2 jsr 0x002186 */
    sBb_002186(m, r);
    r->a[7] += 6u;                                 /* 0x01CBD8 adda.w #$6,a7 */

    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x009Fu;   /* 0x01CBDC move.w #$9f,d1 */
    r->d[3] &= 0xFFFF0000u;                        /* 0x01CBE0 move.w #$0,d3 */

    d4 = (uint16_t)(rd16(m, a5 + 0x00FEu) * 0x28u); /* 0x01CBE4-0x01CBE8 mulu.w */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
    d5 = (uint16_t)(d4 - 0x29u);                   /* 0x01CBEE subi.w #$29,d5 */
    d5 = (uint16_t)(d5 << 8);                      /* 0x01CBF2 lsl.w #$8,d5 */
    d5 = (uint16_t)(d5 << 2);                      /* 0x01CBF4 lsl.w #$2,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;

    d2 = (r->d[2] & 0xFFFF0000u) | 0x0000u;        /* 0x01CBF6 move.w #$0,d2 */
    d2 = (uint16_t)(d2 - 2u);                      /* 0x01CBFA subq.w #$2,d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    /* 0x01CBFC bcc.w $1d170: subtracting 2 from 0 borrows, so this falls through */

    r->d[2] = 0x00000006u;                         /* 0x01CC00 move.w #$6,d2 */

    r->a[7] -= 4u;                                 /* 0x01CC04 move.l $348(a5),-(a7) */
    wr32(m, r->a[7], rd32(m, a5 + 0x0348u));
    r->a[7] -= 2u;                                 /* 0x01CC08 move.w d3,-(a7) */
    wr16(m, r->a[7], (uint16_t)r->d[3]);
    r->a[7] -= 2u;                                 /* 0x01CC0A move.w d4,-(a7) */
    wr16(m, r->a[7], d4);
    r->a[7] -= 2u;                                 /* 0x01CC0C move.w #$1,-(a7) */
    wr16(m, r->a[7], 1u);
    push_long(m, r, 0x0001CC16u);                  /* 0x01CC10 jsr 0x001DFC */
    if (Bb_001DFC(m, r) < 0)
        return -1;
    r->a[7] += 10u;                                /* 0x01CC16 adda.w #$a,a7 */

    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((r->d[3] & 0xFFFFu) + 1u); /* 0x01CC1A */
    d4 = (uint16_t)(d4 + 1u);                      /* 0x01CC1C addq.w #$1,d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;

    a1 = 0x00630000u + d5;                         /* 0x01CC1E / 0x01CC24 andi.l #$ffff ; 0x01CC2A */
    d5 = (uint16_t)(d5 + 0x400u);                  /* 0x01CC2C addi.w #$400,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;

    for (i = 0; i < 224; i++) {                    /* 0x01CC30..0x01D16A move.l #0,(a1)+ */
        wr32(m, a1, 0u);
        a1 += 4u;
    }
    r->a[1] = a1;
    return 0;                                      /* stop at 0x01D170 (captured exit) */
}
