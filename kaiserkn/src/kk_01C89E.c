/* ROM 0x01C89E: initialize special action 0x53 (zero velocity, set flags/frame), trigger sound 0xAE if script byte +6 is nonzero, then enter Kk_0066DE coroutine yield. */
#include "kk_auto.h"

int Kk_01C89E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr16(m, a2 + 0x5Au, 0x0053u);                                  /* 0x01C89E move.w #$53, $5a(a2) */
    r->d[6] = 0u;                                                  /* 0x01C8A4 moveq #$0, d6 */
                                                                   /* 0x01C8A6 bra.b $1c8ce */
    push_long(m, r, 0x0001C8D2u);                                  /* 0x01C8CE jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x0001C8D6u);                                  /* 0x01C8D2 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x01C8D6 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x01C8DA clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x01C8DE clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x01C8E2 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x01C8E6 clr.w $62(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x01C8EA clr.w $54(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x01C8EE move.w #$b, $10(a2) */
    wr16(m, a2 + 0x6Au, 0x00CBu);                                  /* 0x01C8F4 move.w #$cb, $6a(a2) */
    r->d[7] = 0u;                                                  /* 0x01C8FA moveq #$0, d7 */
                                                                   /* 0x01C8FC tst.w d7 ; 0x01C8FE bne.b $1c93a (d7==0) */
    if (rd8(m, r->a[4] + 6u) != 0u) {                              /* 0x01C900 tst.b $6(a4) ; 0x01C904 beq.w $1c9a8 */
        wr32(m, a2 + 0x3Cu, 0x00070000u);                          /* 0x01C908 move.l #$70000, $3c(a2) */
        wr32(m, a2 + 0x40u, 0xFFFFC000u);                          /* 0x01C910 move.l #$ffffc000, $40(a2) */
        wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x22u));                  /* 0x01C918 move.w $22(a2), $1e(a2) */
        wr16(m, a2 + 0xA8u, 0x0030u);                              /* 0x01C91E move.w #$30, $a8(a2) */
        r->d[7] = 0xFFFFFFFFu;                                     /* 0x01C924 moveq #$ff, d7 */
        push_long(m, r, r->d[0]);                                  /* 0x01C926 movem.l d0, -(a7) */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x00AEu;               /* 0x01C92A move.w #$ae, d0 */
        push_long(m, r, 0x0001C934u);                              /* 0x01C92E jsr $7c16.l */
        if (Kk_007C16(m, r) < 0) {
            return -1;
        }
        r->d[0] = rd32(m, r->a[7]);                                /* 0x01C934 movem.l (a7)+, d0 */
        r->a[7] += 4u;
    }
    push_long(m, r, r->d[6]);                                      /* 0x01C9A8 movem.l d6, -(a7) */
    push_long(m, r, 0x0001C9B0u);                                  /* 0x01C9AC jsr $66de.w (exit boundary) */
    r->pc = 0x000066DEu;
    return 0;
}
