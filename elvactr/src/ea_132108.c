/* ROM 0x132108: per-frame stepper of the sprite-command script at 0x40B4E8:
 * count down the hold timer, advance the 3-word-per-entry script table at
 * 0x132190 while it lasts, then push one or two 18-byte command records into
 * the ring buffer at 0x409D00 (F3_A5+0x1D00) while its pending count is set.
 *
 * Script entry format (d0 = index at A5+0x34EC, stride 4 bytes):
 *   +0 word = sprite id (stored to A5+0x34EA; negative ends the script)
 *   +2 word = hold frames (stored to A5+0x34E8)
 * The sprite id then indexes the long table at 0x1321C6 for the first record's
 * code pointer. sp0 = entry SP; the rts leaves A0 = last ring-buffer pointer,
 * D0.w = current sprite id. */
#include "ea_auto.h"

static uint32_t s16(uint16_t w)
{
    return (uint32_t)(int32_t)(int16_t)w;           /* .w index operands are sign-extended */
}

int Ea_132108(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t a0 = r->a[0];
    uint16_t cnt;

    /* 0x132108 subq.w #$1,$34e8(a5) ; 0x13210C bgt.w $132130 */
    cnt = (uint16_t)(rd16(m, a5 + 0x34E8u) - 1u);
    wr16(m, a5 + 0x34E8u, cnt);
    if ((int16_t)cnt <= 0) {
        uint32_t idx;
        uint16_t v, hold;

        /* 0x132110 move.w $34ec(a5),d0 = script index */
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a5 + 0x34ECu);
        idx = d0 & 0xFFFFu;
        /* 0x132114 move.w $132190(pc,d0.w),$34ea(a5) (scale 4) */
        v = rd16(m, 0x132190u + s16((uint16_t)idx) * 4u);
        wr16(m, a5 + 0x34EAu, v);
        /* 0x13211E bmi.w $13218e: a negative id ends the script */
        if ((int16_t)v < 0) {
            r->d[0] = d0;
            r->a[7] = sp0 + 4u;
            return 0;
        }
        /* 0x132122 move.w $132192(pc,d0.w),$34e8(a5) ; 0x13212C addq.w #1,$34ec(a5) */
        hold = rd16(m, 0x132192u + s16((uint16_t)idx) * 4u);
        wr16(m, a5 + 0x34E8u, hold);
        wr16(m, a5 + 0x34ECu, (uint16_t)(idx + 1u));
    }

    /* 0x132130 move.w $34ea(a5),d0 ; 0x132134 tst.w $1cf0(a5) ; beq.b $132162 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a5 + 0x34EAu);

    if (rd16(m, a5 + 0x1CF0u) != 0u) {
        /* 0x13213A movea.l $1d00(a5),a0 ; build one 18-byte command record */
        a0 = rd32(m, a5 + 0x1D00u);
        wr16(m, a0 - 2u, 0u);                       /* 0x13213E clr.w -(a0) */
        wr16(m, a0 - 4u, 0u);                       /* 0x132140 */
        wr16(m, a0 - 6u, 0x0114u);                  /* 0x132142 */
        wr16(m, a0 - 8u, 0x0050u);                  /* 0x132146 */
        wr16(m, a0 - 10u, 0x0090u);                 /* 0x13214A */
        wr16(m, a0 - 12u, 0u);                      /* 0x13214E */
        wr16(m, a0 - 14u, 0u);                      /* 0x132150 */
        /* 0x132152 move.l $1321c6(pc,d0.w),-(a0) (scale 4) */
        wr32(m, a0 - 18u, rd32(m, 0x1321C6u + s16((uint16_t)d0) * 4u));
        a0 -= 18u;
        /* 0x13215A subq.w #1,$1cf0(a5) ; 0x13215E move.l a0,$1d00(a5) */
        wr16(m, a5 + 0x1CF0u, (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
        wr32(m, a5 + 0x1D00u, a0);
    }

    /* 0x132162 tst.w $1cf0(a5) ; beq.b $13218e */
    if (rd16(m, a5 + 0x1CF0u) != 0u) {
        /* 0x132168 movea.l $1d00(a5),a0 ; second record, fixed code pointer */
        a0 = rd32(m, a5 + 0x1D00u);
        wr16(m, a0 - 2u, 0u);                       /* 0x13216C clr.w -(a0) */
        wr16(m, a0 - 4u, 0u);                       /* 0x13216E */
        wr16(m, a0 - 6u, 0x0114u);                  /* 0x132170 */
        wr16(m, a0 - 8u, 0u);                       /* 0x132174 */
        wr16(m, a0 - 10u, 0u);                      /* 0x132178 */
        wr16(m, a0 - 12u, 0u);                      /* 0x13217C */
        wr16(m, a0 - 14u, 0u);                      /* 0x13217E */
        wr32(m, a0 - 18u, 0x00025B0Eu);             /* 0x132180 move.l #$25b0e */
        a0 -= 18u;
        /* 0x132186 subq.w #1,$1cf0(a5) ; 0x13218A move.l a0,$1d00(a5) */
        wr16(m, a5 + 0x1CF0u, (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
        wr32(m, a5 + 0x1D00u, a0);
    }

    r->d[0] = d0;                                   /* D0.w = current sprite id */
    r->a[0] = a0;                                   /* last ring-buffer pointer */
    r->a[7] = sp0 + 4u;                             /* 0x13218E rts */
    return 0;
}
