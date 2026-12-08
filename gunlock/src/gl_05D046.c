/* ROM 0x05D046: alloc an object slot via 0x3A3B8 (scan a free 0x180-byte cell),
 * initialise its fields, then zero 18 rows of 16 bytes at A1+0x60. */
#include "gl_auto.h"

static uint32_t sub_03A3B8(const f3mem_t *m, f3regs_t *r, uint32_t d3)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a1;
    uint16_t d7;
    int found = 0;

    /* 03A3B8 move.l d7,-(a7) */
    r->a[7] = sp - 4u;
    wr32(m, r->a[7], r->d[7]);

    /* 03A3BA not.b $6209(a5) ; 03A3BE bmi.b $3a3de */
    {
        uint8_t v  = rd8(m, a5 + 0x6209u);
        uint8_t nv = (uint8_t)~v;
        wr8(m, a5 + 0x6209u, nv);

        if (nv & 0x80u) {
            /* 03A3DE lea.l $418a08,a1 ; 03A3E4 move.w #$2f,d7 */
            a1 = 0x418A08u;
            d7 = 0x2Fu;
            do {
                a1 -= 0x180u;                                 /* 03A3E8 */
                if (rd16(m, a1) == 0u) { found = 1; break; } /* 03A3EC/03A3EE */
                d7--;                                         /* 03A3F0 */
            } while (d7 != 0xFFFFu);
        } else {
            /* 03A3C0 lea.l $414208,a1 ; 03A3C6 move.w #$2f,d7 */
            a1 = 0x414208u;
            d7 = 0x2Fu;
            do {
                if (rd16(m, a1) == 0u) { found = 1; break; } /* 03A3CA/03A3CC */
                a1 += 0x180u;                                 /* 03A3CE */
                d7--;                                         /* 03A3D2 */
            } while (d7 != 0xFFFFu);
        }
    }

    if (found) {
        /* 03A3FC move.w d3,(a1) */
        wr16(m, a1, (uint16_t)d3);
        /* 03A3FE move.l $ec4c(a16,d3.w*4),$4(a1): PC-relative indexed.
         * EA = addr(displacement ext word) + signed disp + D3.W*4 */
        {
            uint32_t src = 0x3A400u + (uint32_t)(int16_t)0xEC4C
                                + (uint32_t)(uint16_t)d3 * 4u;
            wr32(m, a1 + 4u, rd32(m, src));
        }
        /* 03A406 movem.l d0-d2,$8(a1) */
        wr32(m, a1 + 8u,  r->d[0]);
        wr32(m, a1 + 12u, r->d[1]);
        wr32(m, a1 + 16u, r->d[2]);
        /* 03A40C move.l d4,$40(a1) */
        wr32(m, a1 + 0x40u, r->d[4]);
        /* 03A410 clr.l $3c(a1) */
        wr32(m, a1 + 0x3Cu, 0u);
        /* 03A414 clr.w $34(a1) */
        wr16(m, a1 + 0x34u, 0u);
        /* 03A418 clr.w $3a(a1) */
        wr16(m, a1 + 0x3Au, 0u);
        /* 03A41C move.w #$7ff,$24(a1) */
        wr16(m, a1 + 0x24u, 0x7FFu);
        /* 03A422 move.w #$7ff,$26(a1) */
        wr16(m, a1 + 0x26u, 0x7FFu);
    } else {
        /* 03A3D8 / 03A3F6 suba.l a1,a1 */
        a1 = 0u;
    }

    /* 03A428 / 03A3D6 / 03A3F4 move.l (a7)+,d7 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] = sp;
    /* 03A42A / 03A3DA / 03A3F8 tst.l a1 -> Z=(a1==0), tested by caller's beq */
    /* 03A42C / 03A3DC / 03A3FA rts */
    r->a[7] += 4u;

    r->a[1] = a1;
    return a1;
}

int Gl_05D046(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d3 = 0x4Eu;
    uint32_t a1;

    /* 05D046 moveq #$4e,d3 */
    r->d[3] = d3;

    /* 05D048 jsr $3a3b8.l */
    push_long(m, r, 0x05D04Eu);
    a1 = sub_03A3B8(m, r, d3);

    /* 05D04E beq.b $5d06c (taken when callee returned A1==0) */
    if (a1 == 0u) goto rts;

    /* 05D050 move.w (a4),$36(a1) */
    wr16(m, a1 + 0x36u, rd16(m, r->a[4]));
    /* 05D054 move.l a4,$3c(a1) */
    wr32(m, a1 + 0x3Cu, r->a[4]);
    /* 05D058 lea.l $60(a1),a0 */
    r->a[0] = a1 + 0x60u;
    /* 05D05C moveq #$11,d1 */
    r->d[1] = 0x11u;
    /* 05D05E moveq #$0,d0 */
    r->d[0] = 0u;

    /* 05D060..05D066: zero 18 rows of 16 bytes starting at A1+0x60 */
    do {
        wr8(m, r->a[0], 0u);                                 /* 05D060 */
        r->a[0] += 0x10u;                                    /* 05D062 */
        r->d[1] = (r->d[1] & 0xFFFF0000u)                    /* 05D066 dbra */
                | (uint16_t)(r->d[1] - 1u);
    } while ((uint16_t)r->d[1] != 0xFFFFu);

    /* 05D06A tst.w d1 (condition codes only, no register change) */

rts:
    /* 05D06C rts */
    r->a[7] = sp + 4u;
    return 0;
}
