/* ROM 0x063388: build 8-byte sound/command packet at A5-0x7E2C using scaled fields from Pb_0637C4 and enqueue into C00000 ring via Pb_062F4A. */
#include "pb_auto.h"

int Pb_063388(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint16_t d0w, d1w;
    uint32_t a0, a1, a2;
    int rc;

    r->a[7] = save_sp;                              /* 0x063388 movem.l d0-d1/a0-a2,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);
    wr32(m, save_sp + 16u, r->a[2]);

    d0w = rd16(m, save_sp + 0x18u);                 /* 0x06338C move.w $18(a7),d0 */
    a0 = rd32(m, a5 - 0x7EB4u);                     /* 0x063390 movea.l -$7eb4(a5),a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x063394 movea.l (a0,d0.w*4),a0 */
    a0 += 1u;                                       /* 0x063398 adda.w #$1,a0 */
    d0w = (uint16_t)(rd8(m, a0) & 0x7Fu);           /* 0x06339C..0x0633A0 */
    r->d[0] = (uint32_t)d0w;
    r->a[0] = a0;
    a1 = a5 - 0x7EACu;                              /* 0x0633A4 lea.l -$7eac(a5),a1 */
    r->a[1] = a1;

    if (rd8(m, a1 + (uint32_t)(int32_t)(int16_t)d0w) != 0u) { /* 0x0633A8..0x0633AC */
        a1 = 0x00C00000u;                           /* 0x0633AE lea.l $c00000.l,a1 */
        r->a[1] = a1;
        d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1); /* 0x0633B4..0x0633B8 */
        r->d[1] = set_word(r->d[1], d1w);

        if ((int8_t)rd8(m, save_sp + 0x1Du) < 0) {  /* 0x0633BA..0x0633BE */
            wr8(m, save_sp + 0x1Du, rd8(m, a0 + 1u)); /* 0x0633C0 */
        }
        if ((int8_t)rd8(m, save_sp + 0x1Fu) < 0) {  /* 0x0633C6..0x0633CA */
            wr8(m, save_sp + 0x1Fu, rd8(m, a0 + 1u)); /* 0x0633CC */
        }

        wr16(m, a5 - 0x7E1Cu, 0u);                  /* 0x0633D2 */
        wr16(m, a5 - 0x7E1Au, 0u);                  /* 0x0633D6 */
        wr8(m, a5 - 0x7E19u, rd8(m, save_sp + 0x1Du)); /* 0x0633DA */
        push_long(m, r, 0x000633E4u);               /* 0x0633E0 bsr.w $637c4 */
        if ((rc = Pb_0637C4(m, r)) < 0) return rc;
        wr8(m, save_sp + 0x1Du, rd8(m, a5 - 0x7E18u)); /* 0x0633E4 */

        wr16(m, a5 - 0x7E1Cu, 0u);                  /* 0x0633EA */
        wr16(m, a5 - 0x7E1Au, 0u);                  /* 0x0633EE */
        wr8(m, a5 - 0x7E19u, rd8(m, save_sp + 0x1Fu)); /* 0x0633F2 */
        push_long(m, r, 0x000633FCu);               /* 0x0633F8 bsr.w $637c4 */
        if ((rc = Pb_0637C4(m, r)) < 0) return rc;
        wr8(m, save_sp + 0x1Fu, rd8(m, a5 - 0x7E18u)); /* 0x0633FC */

        a2 = a5 - 0x7E2Cu;                          /* 0x063402 lea.l -$7e2c(a5),a2 */
        wr16(m, a2, 0x0789u);                       /* 0x063406 move.w #$789,(a2)+ */
        a2 += 2u;
        wr8(m, a2++, rd8(m, a0));                   /* 0x06340A move.b (a0),(a2)+ */
        wr8(m, a2++, rd8(m, save_sp + 0x1Du));      /* 0x06340C move.b $1d(a7),(a2)+ */
        wr8(m, a2++, rd8(m, save_sp + 0x1Fu));      /* 0x063410 move.b $1f(a7),(a2)+ */
        wr8(m, a2++, rd8(m, save_sp + 0x1Bu));      /* 0x063414 move.b $1b(a7),(a2)+ */
        wr8(m, a2++, 0u);                           /* 0x063418 move.b #$0,(a2)+ */
        r->a[2] = a2;

        push_long(m, r, 0x00063420u);               /* 0x06341C bsr.w $62f4a */
        if ((rc = Pb_062F4A(m, r)) < 0) return rc;

        d1w = (uint16_t)(r->d[1] & 0xFFFFu);
        d1w = (uint16_t)(d1w + d1w);                /* 0x063420 add.w d1,d1 */
        wr16(m, a1 + 0x480u, d1w);                  /* 0x063422 move.w d1,$480(a1) */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x063426 movem.l (a7)+,d0-d1/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[2] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                              /* 0x06342A rts */
    return 0;
}
