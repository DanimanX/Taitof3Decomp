/* ROM 0x001B30: build the 40x26 padded & auto-shaded block map at SP+4 from
 * Stack fix: movem.l save at entry.
 * the 36x26 raw tile-type buffer at SP+8 by calling 0x001B58 then 0x001BAA.
 * Round 2: the movem.l frames of 0x001B58 (6 regs) and 0x001BAA (7 regs) written. */
#include "bb_auto.h"

/* ROM 0x001B58: expand 36x26 raw map at SP+8 into 40x26 padded map at SP+4. */
static int sBb_001B58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2];
    uint32_t sv_a0 = r->a[0], sv_a1 = r->a[1], sv_a2 = r->a[2];
    push_movem(m, r, 0x0707u);                 /* 0x001B58 movem.l d0-d2/a0-a2,-(a7) */
    uint32_t a0 = rd32(m, sp + 0x08u);         /* 0x001B5C movea.l $20(a7),a0 */
    uint32_t a1 = rd32(m, sp + 0x04u);         /* 0x001B60 movea.l $1c(a7),a1 */
    int16_t idx = (rd16(m, 0x00001B98u) == 0u) ? -1 : 0; /* 0x001B64-0x001B6C */
    uint32_t a2 = 0x00001BA2u + (uint32_t)(int32_t)idx * 8u; /* 0x001B6E */
    int r2;

    for (r2 = 0; r2 < 26; r2++) {              /* 0x001B72 */
        int c0;
        wr16(m, a1, 0x0101u);                  /* 0x001B76 */
        a1 += 2u;
        for (c0 = 0; c0 < 36; c0++) {          /* 0x001B7A */
            uint16_t d1 = rd8(m, a0++);        /* 0x001B7E-0x001B80 */
            wr8(m, a1++, rd8(m, a2 + d1));     /* 0x001B82 */
        }
        wr16(m, a1, 0x0101u);                  /* 0x001B8A */
        a1 += 2u;
    }

    r->d[0] = sv_d0;                           /* 0x001B92 movem.l (a7)+ */
    r->d[1] = sv_d1;
    r->d[2] = sv_d2;
    r->a[0] = sv_a0;
    r->a[1] = sv_a1;
    r->a[2] = sv_a2;
    r->a[7] = sp + 4u;                         /* 0x001B96 rts */
    return 0;
}

/* ROM 0x001BAA: edge auto-shading over the 40x26 padded map at SP+4. */
static int sBb_001BAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2], sv_d3 = r->d[3];
    uint32_t sv_a0 = r->a[0], sv_a1 = r->a[1], sv_a2 = r->a[2];
    push_movem(m, r, 0x070Fu);                 /* 0x001BAA movem.l d0-d3/a0-a2,-(a7) */
    uint32_t a0 = rd32(m, sp + 0x04u) + 2u;    /* 0x001BAE-0x001BB6 */
    uint32_t a2 = 0x00001C1Cu;                 /* 0x001BB2 */
    uint16_t d0 = 0x19u;                       /* 0x001BBA */

    for (;;) {
        uint32_t a1 = a0;                      /* 0x001BBE */
        uint16_t d1 = 0x23u;                   /* 0x001BC0 */

        for (;;) {
            uint8_t cur = rd8(m, a1);
            if (cur == 2u || ((uint8_t)(cur - 9u) & 0x80u) == 0u) { /* 0x001BC4-0x001BCE */
                uint8_t d3 = ((uint8_t)(rd8(m, a1 - 1u) - 2u) & 0x80u) ? 0xFFu : 0u; /* 0x001BD0-0x001BD8 */
                d3 = (uint8_t)(d3 << 2);       /* 0x001BDA */
                if (d0 == 0u) {                /* 0x001BDC-0x001BDE */
                    uint8_t d2 = (uint8_t)((int8_t)d3 >> 1); /* 0x001BE0-0x001BE2 */
                    d3 = (uint8_t)(d3 + d2);   /* 0x001BE4 */
                } else {
                    uint8_t d2 = ((uint8_t)(rd8(m, a1 + 0x27u) - 2u) & 0x80u) ? 0xFFu : 0u; /* 0x001BE8-0x001BEE */
                    d2 = (uint8_t)(d2 + d2);   /* 0x001BF0 */
                    d3 = (uint8_t)(d3 + d2);   /* 0x001BF2 */
                    d2 = ((uint8_t)(rd8(m, a1 + 0x28u) - 2u) & 0x80u) ? 0xFFu : 0u; /* 0x001BF4-0x001BFA */
                    d3 = (uint8_t)(d3 + d2);   /* 0x001BFC */
                }
                d3 = (uint8_t)(-(int8_t)d3);   /* 0x001BFE */
                if (d3 != 0u) {                /* 0x001C00 */
                    wr8(m, a1, rd8(m, a2 + (uint32_t)d3)); /* 0x001C02 */
                }
            }
            a1 += 1u;                          /* 0x001C06 */
            if (d1-- == 0u)                    /* 0x001C0A */
                break;
        }
        a0 += 0x28u;                           /* 0x001C0E */
        if (d0-- == 0u)                        /* 0x001C12 */
            break;
    }

    r->d[0] = sv_d0;                           /* 0x001C16 movem.l (a7)+ */
    r->d[1] = sv_d1;
    r->d[2] = sv_d2;
    r->d[3] = sv_d3;
    r->a[0] = sv_a0;
    r->a[1] = sv_a1;
    r->a[2] = sv_a2;
    r->a[7] = sp + 4u;                         /* 0x001C1A rts */
    return 0;
}

int Bb_001B30(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_a0 = r->a[0], sv_a1 = r->a[1];
    uint32_t a0 = rd32(m, sp + 0x08u);         /* 0x001B34 movea.l $10(a7),a0 */
    uint32_t a1 = rd32(m, sp + 0x04u);         /* 0x001B38 movea.l $c(a7),a1 */

    r->a[7] = sp;                           /* 0x movem.l a0-a1,-(a7) */
    push_movem(m, r, 0x0300u);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, a0);                       /* 0x001B3C pea (a0) */
    push_long(m, r, a1);                       /* 0x001B3E pea (a1) */
    push_long(m, r, 0x00001B44u);              /* 0x001B40 bsr.w $1b58 */
    sBb_001B58(m, r);
    r->a[7] += 8u;                             /* 0x001B44 adda.w #$8,a7 */

    push_long(m, r, a1);                       /* 0x001B48 pea (a1) */
    push_long(m, r, 0x00001B4Eu);              /* 0x001B4A bsr.w $1baa */
    sBb_001BAA(m, r);
    r->a[7] += 4u;                             /* 0x001B4E adda.w #$4,a7 */

    r->a[0] = sv_a0;                           /* 0x001B52 movem.l (a7)+,a0-a1 */
    r->a[1] = sv_a1;
    r->a[7] = sp + 4u;                         /* 0x001B56 rts */
    return 0;
}
