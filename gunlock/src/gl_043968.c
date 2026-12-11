/* ROM 0x043968: boss tick dispatcher: entry hook that either jumps into the
 * "approach" state block at 0x43426 (Z set at entry or $138(a4)==1) or runs
 * the 0x43976 stage-select/monitor block, then tail-dispatches through the
 * handler pointer at $7c(a4) and the shared boss tick at 0x445EA. */
#include "gl_auto.h"

int Gl_043968(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t fn7c;

    /* 0x043968 beq.w $43426 (Z flag of the caller, from the captured SR) */
    /* The single capture enters with Z=1, so the 0x43976..0x444DA block below
     * is not reached by it yet (not counted); it is translated from the bytes. */
    if ((r->sr & 0x0004u) == 0u && rd16(m, a4 + 0x138u) != 0x0001u) {
        /* 0x04396C cmpi.w #$1,$138(a4) ; 0x043972 beq.w $43426 (not taken) */
        uint16_t w;

        push_long(m, r, 0x0004397Au);              /* 0x043976 jsr $444de(pc) */
        if (Gl_0444DE(m, r) < 0)
            return -1;

        if ((uint8_t)r->d[0] != 0u) {              /* 0x04397A beq.b $439cc */
            uint16_t d1w, d2w;

            r->a[0] = 0x000439C0u;                 /* 0x04397C lea.l $439c0(pc),a0 */
            d1w = (uint16_t)r->d[0];               /* 0x043980 move.w d0,d1 */
            d1w = (uint16_t)(d1w >> 2);            /* 0x043982 lsr.w #$2,d1 */
            d2w = (uint16_t)(d1w >> 2);            /* 0x043984 move.w d1,d2 ; 0x043986 lsr.w #$2,d2 */
            r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
            d1w = (uint16_t)((d1w | d2w) & 3u);    /* 0x043988 or.w d2,d1 ; 0x04398A andi.w #$3,d1 */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
            if (d1w != 0u) {                       /* 0x04398E beq.b $4399c */
                d1w = (uint16_t)(d1w - 1u);        /* 0x043990 subq.w #$1,d1 */
                r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
                wr32(m, a4 + 0x04u,                /* 0x043992 move.l (a0,d1.w*4),$4(a4) */
                     rd32(m, r->a[0] + 4u * (uint32_t)d1w));
            } else {
                r->a[0] = 0x000439B4u;             /* 0x04399C lea.l $439b4(pc),a0 */
                r->d[0] = (r->d[0] & 0xFFFF0000u) |
                          (uint16_t)((uint16_t)r->d[0] & 3u); /* 0x0439A0 andi.w #$3,d0 */
                if ((uint16_t)r->d[0] != 0u) {     /* 0x0439A4 beq.w $444d4 */
                    uint16_t d0w = (uint16_t)((uint16_t)r->d[0] - 1u); /* 0x0439A8 */
                    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
                    wr32(m, a4 + 0x04u,            /* 0x0439AA move.l (a0,d0.w*4),$4(a4) */
                         rd32(m, r->a[0] + 4u * (uint32_t)d0w));
                }
            }
        } else if ((int16_t)rd16(m, a4 + 0x68u) >= 0) {  /* 0x0439CC tst.w $68(a4) ; bmi.w $444d4 */
            w = (uint16_t)(rd16(m, a4 + 0x68u) + 1u); /* 0x0439D4 addq.w #$1,$68(a4) */
            wr16(m, a4 + 0x68u, w);
            if (w >= 0x0780u) {                    /* 0x0439D8 cmpi.w #$780,$68(a4) ; bcs.b $439f0 */
                if ((int16_t)rd16(m, a4 + 0x36u) > 0x0923) /* 0x0439E0..0x0439E6 ble.b $439fa */
                    wr16(m, a4 + 0x36u, 0x0923u);  /* 0x0439E8 move.w #$923,$36(a4) */
                wr32(m, a4 + 0x04u, 0x00043B5Cu);  /* 0x0439FA move.l #$43b5c,$4(a4) */
            } else if ((int16_t)rd16(m, a4 + 0x36u) <= 0x086F) { /* 0x0439F0..0x0439F6 bgt.w $444d4 */
                wr32(m, a4 + 0x04u, 0x00043B5Cu);  /* 0x0439FA */
            }
        }

        /* 0x0444D4 jsr ([$7c,a4]) ; 0x0444DA bra.w $445ea */
        fn7c = rd32(m, a4 + 0x7Cu);
        push_long(m, r, 0x000444DAu);
        switch (fn7c) {
        case 0x00044560u: if (Gl_044560(m, r) < 0) return -1; break;
        case 0x00044580u: if (Gl_044580(m, r) < 0) return -1; break;
        case 0x000445BCu: if (Gl_0445BC(m, r) < 0) return -1; break;
        case 0x0004454Cu:                       /* 0x04454C decelerate 1/16 and integrate */
            r->d[0] = rd32(m, a4 + 0x18u);
            r->d[1] = rd32(m, a4 + 0x1Cu);
            r->d[0] -= (uint32_t)((int32_t)r->d[0] >> 4);
            r->d[1] -= (uint32_t)((int32_t)r->d[1] >> 4);
            wr32(m, a4 + 0x18u, r->d[0]);
            wr32(m, a4 + 0x1Cu, r->d[1]);
            wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);
            wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]);
            r->a[7] += 4u;
            break;
        default:
            return -1;                          /* target not translated */
        }
        return Gl_0445EA(m, r);                 /* 0x0444DA bra.w $445ea */
    }

    /* ---- 0x43426 (Z=1 at entry, or $138(a4)==1): approach state block ---- */
    wr32(m, a4 + 0x04u, 0x0004346Au);           /* 0x043426 move.l #$4346a,$4(a4) */
    wr32(m, a4 + 0x7Cu, 0x00044560u);           /* 0x04342E move.l #$44560,$7c(a4) */
    r->d[0] = rd32(m, a4 + 0x08u);              /* 0x043436 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = 0u;                               /* 0x04343C moveq #$0,d2 */
    r->d[3] = 0u;                               /* 0x04343E moveq #$0,d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) |
              rd16(m, a5 - 0x5CF0u);            /* 0x043440 move.w -$5cf0(a5),d3 */
    {                                           /* 0x043444 lsl.w #$8,d3 */
        uint16_t lo = (uint16_t)((uint16_t)r->d[3] << 8);
        r->d[3] = (r->d[3] & 0xFFFF0000u) | lo;
    }
    r->d[3] = (uint32_t)(0u - r->d[3]);         /* 0x043446 neg.l d3 */
    r->d[3] = r->d[3] + 0x00008000u;            /* 0x043448 addi.l #$8000,d3 */
    wr32(m, a4 + 0x84u, r->d[3]);               /* 0x04344E move.l d3,$84(a4) */

    push_long(m, r, 0x00043458u);               /* 0x043452 jsr $afa4.l */
    if (Gl_00AFA4(m, r) < 0)
        return -1;
    r->d[1] = 0x00000160u;                      /* 0x043458 move.l #$160,d1 */
    push_long(m, r, 0x00043464u);               /* 0x04345E jsr $4b638.l */
    if (Gl_04B638(m, r) < 0)
        return -1;

    wr32(m, a4 + 0x88u, r->d[0]);               /* 0x043464 movem.l d0-d1,$88(a4) */
    wr32(m, a4 + 0x8Cu, r->d[1]);
    return Gl_04346A(m, r);                     /* 0x04346A fallthrough */
}
