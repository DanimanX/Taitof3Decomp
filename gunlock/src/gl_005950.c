/* ROM 0x005950: Flash palette entry 0x13C via Gl_002C50 according to countdown timer at A5-0x5CF2 */
#include "gl_auto.h"

int Gl_005950(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t cnt;

    wr16(m, a5 - 0x7F38u, 0u);                              /* 0x005950 clr.w -$7f38(a5) */
    cnt = rd16(m, a5 - 0x5CF2u);                            /* 0x005954 move.w -$5cf2(a5), d0 */
    r->d[0] = set_word(r->d[0], cnt);
    if (cnt == 0u) {                                        /* 0x005958..0x00595A bne; rts */
        r->a[7] += 4u;
        return 0;
    }

    if ((int16_t)cnt < 0) {                                 /* 0x00595C bmi.b $5980 */
        wr16(m, a5 - 0x5CF2u, 0u);                          /* 0x005980 clr.w -$5cf2(a5) */
        r->a[0] = 0x00005992u;                              /* 0x005984 lea.l $5992(pc), a0 */
    } else {
        wr16(m, a5 - 0x5CF2u, (uint16_t)(cnt - 1u));        /* 0x00595E subq.w #$1, -$5cf2(a5) */
        if (cnt > 3u) {                                     /* 0x005962..0x005966 cmpi.w #$3, d0; bhi.b $598a */
            wr16(m, a5 - 0x5CF2u, 0u);                      /* 0x00598A clr.w -$5cf2(a5) */
            r->a[7] += 4u;                                  /* 0x00598E rts */
            return 0;
        }
        /* 0x005968..0x00596E lea.l $598e(pc, d0.w*2), a0; nop; nop */
        r->a[0] = 0x0000598Eu + (uint32_t)(int32_t)(int16_t)cnt * 2u;
    }

    wr16(m, a5 - 0x7F38u, 0x0100u);                         /* 0x005970 move.w #$100, -$7f38(a5) */
    r->d[0] = set_word(r->d[0], 0x013Cu);                   /* 0x005976 move.w #$13c, d0 */
    r->d[1] = 0u;                                           /* 0x00597A moveq #$0, d1 */
    return Gl_002C50(m, r);                                 /* 0x00597C jmp $2c50.w */
}
