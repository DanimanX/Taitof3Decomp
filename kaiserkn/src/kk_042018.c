/* ROM 0x042018: end-of-round/stage cutscene task dispatcher: branches to 0x042A32 (spawn 0x041EF2 and run 0x042AEA HUD/portrait setup) when A5+0x455A is nonzero, or loops waiting on A5+0x455B / A5+0x139B+0x139F. */
#include "kk_auto.h"

int Kk_042018(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x042018u: break;
    case 0x042050u: goto L_042050;
    default: return -1;
    }

    if (rd8(m, a5 + 0x455Au) != 0u) {                                /* 0x042018 tst.b $455a(a5); 0x04201C bne.w $42a32 */
        r->pc = 0x00042A32u;
        return Kk_042A32(m, r);
    }

    if ((rd8(m, a5 + 0x4558u) & 0x80u) != 0u) {                      /* 0x042020 tst.b $4558(a5); 0x042024 bpl.b $42038 */
        if (rd8(m, a5 + 0x4556u) == 0u) {                            /* 0x042026 tst.b $4556(a5); 0x04202A beq.w $42a10 */
            r->pc = 0x00042A10u; return Kk_042A10(m, r);
        }
        if (rd16(m, a5 + 0x13A6u) > 9u) {                            /* 0x04202E cmpi.w #$9,$13a6(a5); 0x042034 bhi.w $42f4e */
            r->pc = 0x00042F4Eu; return Kk_042F4E(m, r);
        }
    }

    push_long(m, r, r->a[6]);                                        /* 0x042038 link.w a6,#$ffc0 */
    r->a[6] = r->a[7];
    r->a[7] = r->a[6] - 0x40u;
    wr16(m, r->a[6] - 0x40u, 0x0000u);                               /* 0x04203C clr.w -$40(a6) */
    wr8(m, r->a[6] - 0x34u, 0x00u);                                  /* 0x042040 sf.b -$34(a6) */
    wr8(m, r->a[6] - 0x33u, 0x00u);                                  /* 0x042044 sf.b -$33(a6) */

L_042048:
    push_word(m, r, 0x0001u);                                        /* 0x042048 move.w #$1,-(a7) */
    push_long(m, r, 0x00042050u);                                    /* 0x04204C jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_042050:
    r->a[7] += 2u;                                                   /* 0x042050 addq.l #2,a7 */
    if (rd8(m, a5 + 0x139Bu) != 0u && rd8(m, a5 + 0x139Fu) != 0u) {  /* 0x042052..0x04205C */
        goto L_0420D8;
    }
    if (rd8(m, a5 + 0x455Bu) == 0u) {                                /* 0x04205E tst.b $455b(a5); 0x042062 bne.b $420b6 */
        goto L_042048;                                               /* 0x042064 bra.b $42048 */
    }
    wr8(m, a5 + 0x4561u, 0x01u);                                     /* 0x0420B6 move.b #$1,$4561(a5) */
    wr8(m, r->a[6] - 0x34u, 0xFFu);                                  /* 0x0420BC st.b -$34(a6) */
    wr8(m, r->a[6] - 0x2Bu, 0x0Fu);                                  /* 0x0420C0 move.b #$f,-$2b(a6) */
    wr8(m, r->a[6] - 0x2Cu, 0x0Bu);                                  /* 0x0420C6 move.b #$b,-$2c(a6) */
    wr32(m, r->a[6] - 0x30u, 0x00000000u);                           /* 0x0420CC clr.l -$30(a6) */
    wr8(m, r->a[6] - 0x33u, (rd8(m, a5 + 0x4557u) & 0x80u) ? 0xFFu : 0x00u); /* 0x0420D0..0x0420D4 */

L_0420D8:                                                            /* from here on both players share the code */
    r->pc = 0x000420D8u;
    return Kk_042066(m, r);
}
