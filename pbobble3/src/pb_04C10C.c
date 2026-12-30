/* ROM 0x04C10C: mark plane bit in A5+0x2DA4 and write 3-bit inverted-low-2 attribute field to line RAM range [start..end]. */
#include "pb_auto.h"

/* ROM 0x04B77A: look up long bit-index pair for plane (D0 & 3) from ROM table 0x04B788. */
static int sub_04B77A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 3u);        /* 0x04B77A andi.w #$3, d0 */

    r->d[0] = rd32(m, 0x0004B788u + (uint32_t)d0w * 4u); /* 0x04B77E move.l $4b788(pc, d0.w*4), d0 */
    r->a[7] += 4u;                                  /* 0x04B786 rts */
    return 0;
}

/* ROM 0x04B870: compute pointer A0 into plane (D0 & 7) line RAM at offset D1.w*2 plus A5-0x626. */
static int sub_04B870(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 7u);        /* 0x04B870 andi.w #$7, d0 */
    uint32_t a0 = rd32(m, 0x0004B886u + (uint32_t)d0w * 4u); /* 0x04B874 movea.l $4b886(pc, d0.w*4), a0 */

    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x0626u); /* 0x04B87C adda.w -$626(a5), a0 */
    a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1];          /* 0x04B880 adda.w d1, a0 */
    a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1];          /* 0x04B882 adda.w d1, a0 */

    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x04B884 rts */
    return 0;
}

int Pb_04C10C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                    /* 0x04C10C link.w a6, #$0 */
    uint32_t save_sp = a6_frame - 16u;
    uint32_t inner_sp;
    uint16_t bit_idx, byte_off;
    uint32_t a0;
    uint16_t d0w, d1w, d2w;

    wr32(m, a6_frame, r->a[6]);
    r->a[7] = save_sp;                              /* 0x04C110 movem.l d0-d2/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);

    r->d[0] = set_word(r->d[0], rd16(m, a6_frame + 8u)); /* 0x04C114 move.w $8(a6), d0 */
    r->a[6] = a6_frame;
    push_long(m, r, 0x0004C11Cu);                   /* 0x04C118 bsr.w $4b77a */
    sub_04B77A(m, r);

    inner_sp = save_sp - 12u;                       /* 0x04C11C movem.l d0-d1/a0, -(a7) */
    r->a[7] = inner_sp;
    wr32(m, inner_sp + 0u, r->d[0]);
    wr32(m, inner_sp + 4u, r->d[1]);
    wr32(m, inner_sp + 8u, r->a[0]);

    a0 = a5 + 0x2DA4u;                              /* 0x04C120 lea.l $2da4(a5), a0 */
    d0w = (uint16_t)r->d[0];                        /* 0x04C124..0x04C126 move.w d0,-(a7) ; move.w (a7)+,d0 */
    wr16(m, inner_sp - 2u, d0w);
    byte_off = (uint16_t)(d0w >> 3);                /* 0x04C128..0x04C12A move.w d0, d1 ; lsr.w #$3, d1 */
    a0 += (uint32_t)(int32_t)(int16_t)byte_off;     /* 0x04C12C adda.w d1, a0 */
    bit_idx = (uint16_t)(d0w & 7u);                 /* 0x04C12E andi.w #$7, d0 */
    wr8(m, a0, (uint8_t)(rd8(m, a0) | (uint8_t)(1u << bit_idx))); /* 0x04C132 bset.b d0, (a0) */

    r->d[0] = rd32(m, inner_sp + 0u);               /* 0x04C134 movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, inner_sp + 4u);
    r->a[0] = rd32(m, inner_sp + 8u);
    r->a[7] = save_sp;

    r->d[0] = set_word(r->d[0], rd16(m, a6_frame + 8u));  /* 0x04C138 move.w $8(a6), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a6_frame + 10u)); /* 0x04C13C move.w $a(a6), d1 */
    push_long(m, r, 0x0004C144u);                   /* 0x04C140 bsr.w $4b870 */
    sub_04B870(m, r);

    a0 = r->a[0];
    d2w = (uint16_t)(rd16(m, a6_frame + 12u) - (uint16_t)r->d[1]); /* 0x04C144..0x04C148 move.w $c(a6),d2 ; sub.w d1,d2 */
    d0w = (uint16_t)(rd16(m, a6_frame + 14u) ^ 0x0006u); /* 0x04C14A..0x04C14E move.w $e(a6),d0 ; bfchg d0{29:2} */

    for (;;) {
        d1w = rd16(m, a0);                          /* 0x04C152 move.w (a0), d1 */
        d1w = (uint16_t)((d1w & 0x1FFFu) | ((d0w & 7u) << 13)); /* 0x04C154 bfins d0, d1{16:3} */
        wr16(m, a0, d1w);                           /* 0x04C158 move.w d1, (a0)+ */
        a0 += 2u;
        if (d2w-- == 0u) {                          /* 0x04C15A dbra d2, $4c152 */
            break;
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04C15E movem.l (a7)+, d0-d2/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x04C162 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x04C164 rts */
    return 0;
}
