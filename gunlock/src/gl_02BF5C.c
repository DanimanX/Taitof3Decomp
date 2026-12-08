/* ROM 0x02BF5C: append one 20-byte tile descriptor to the list whose write
 * pointer hangs at A5+0x31B2 (the list ends at 0x40B6B8): a zero header word,
 * a byte from the table at 0x2EE76 indexed by D7.w, then D3, D0, D1, D5, A0
 * and the constant $32404 (all words except A0 and the constant). */
#include "gl_auto.h"

int Gl_02BF5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 + 0x31B2u);        /* 0x02BF5C movea.l $31b2(a5),a1 */

    if (a1 >= 0x40B6B8u) {                      /* 0x02BF60 cmpa.l #$40b6b8,a1 ; bcc (0x02BF8E rts) */
        r->a[1] = a1;
        r->a[7] += 4u;                          /* 0x02BF8E rts */
        return 0;
    }
    wr16(m, a5 + 0x31B6u, (uint16_t)(rd16(m, a5 + 0x31B6u) + 1u)); /* 0x02BF6A addq.w #$1,$31b6(a5) */
    wr16(m, a1, 0u);                            /* 0x02BF6E clr.w (a1)+ */
    a1 += 2u;
    /* 0x02BF70 move.b (d16,PC,Xn),d4 : full format, base = the extension word
     * at 0x2BF72 + $2F02, index D7.w sign-extended (scale 1) */
    r->d[4] = (r->d[4] & 0xFFFFFF00u)
            | rd8(m, 0x2EE74u + (uint32_t)(int32_t)(int16_t)(r->d[7] & 0xFFFFu));
    wr16(m, a1, (uint16_t)r->d[4]);             /* 0x02BF76 move.w d4,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);             /* 0x02BF78 move.w d3,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);             /* 0x02BF7A move.w d0,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);             /* 0x02BF7C move.w d1,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);             /* 0x02BF7E move.w d5,(a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                       /* 0x02BF80 move.l a0,(a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x32404u);                      /* 0x02BF82 move.l #$32404,(a1)+ */
    a1 += 4u;
    wr32(m, a5 + 0x31B2u, a1);                  /* 0x02BF88 move.l a1,$31b2(a5) */
    r->a[1] = a1;
    r->a[7] += 4u;                              /* 0x02BF8C rts */
    return 0;
}
