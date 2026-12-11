/* ROM 0x03E4D4: scroll-compensate Y, count down +0x88 timer, then damp Y velocity or switch to 0x03E60A before falling into 0x03F344. */
#include "gl_auto.h"

int Gl_03E4D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    uint32_t d0 = (uint32_t)(-(int32_t)rd32(m, a5 - 0x2954u));       /* 0x03E4D4..0x03E4D8 */
    r->d[0] = d0;
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);                     /* 0x03E4DA add.l d0, $c(a4) */

    uint16_t old88 = rd16(m, a4 + 0x88u);                              /* 0x03E4DE subq.w #$1, $88(a4) */
    uint16_t new88 = (uint16_t)(old88 - 1u);
    wr16(m, a4 + 0x88u, new88);
    if (old88 != 0u && new88 != 0u)                                    /* 0x03E4E2 bhi.w $3e572 */
        goto l_3E572;

    wr32(m, a4 + 0x04u, 0x0003E4F2u);                                  /* 0x03E4E6 move.l #$3e4f2, $4(a4) */
    wr8(m, a4 + 0xF2u, 0xFFu);                                         /* 0x03E4EE st.b $f2(a4) */

    d0 = rd32(m, a5 - 0x2964u) - rd32(m, a4 + 0xACu);                  /* 0x03E4F2..0x03E4F6 */
    r->d[0] = d0;
    uint32_t d1 = 0x0000E000u - d0;                                    /* 0x03E4FA..0x03E500 */
    r->d[1] = d1;
    if ((int32_t)(d1 - rd32(m, a4 + 0x0Cu)) < 0) {                     /* 0x03E502 cmp.l $c(a4), d1 ; 0x03E506 bmi.b $3e562 */
        int32_t d2 = (int32_t)rd32(m, a4 + 0x1Cu);                     /* 0x03E562 move.l $1c(a4), d2 */
        d2 = (d2 >> 1) - d2;                                           /* 0x03E566..0x03E568 */
        d2 >>= 6;                                                      /* 0x03E56C asr.l #$6, d2 */
        r->d[2] = (uint32_t)d2;
        wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + (uint32_t)d2);       /* 0x03E56E add.l d2, $1c(a4) */
        goto l_3E572;
    }

    d0 = (uint32_t)(-(int32_t)rd32(m, a4 + 0x1Cu));                    /* 0x03E508..0x03E50C */
    r->d[0] = d0;
    wr32(m, a4 + 0x64u, d0);                                           /* 0x03E50E move.l d0, $64(a4) */
    wr32(m, a4 + 0x04u, 0x0003E60Au);                                  /* 0x03E512 move.l #$3e60a, $4(a4) */
    return Gl_03E60A(m, r);                                            /* 0x03E51A jmp $3e60a(pc) */

l_3E572:
    if (rd8(m, a4 + 0xD0u) != 0u)                                      /* 0x03E572 tst.b $d0(a4) ; 0x03E576 beq.b $3e57c */
        wr8(m, a4 + 0xD1u, 0xFFu);                                     /* 0x03E578 (no capture reaches it yet, not counted) */
    d0 = rd32(m, a4 + 0x18u);                                          /* 0x03E57C move.l $18(a4), d0 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0);                     /* 0x03E580 add.l d0, $8(a4) */
    d0 = rd32(m, a4 + 0x1Cu);                                          /* 0x03E584 move.l $1c(a4), d0 */
    r->d[0] = d0;
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);                     /* 0x03E588 add.l d0, $c(a4) */
    return Gl_03F344(m, r);                                            /* 0x03E58C jmp $3f344(pc) */
}
