/* ROM 0x04F388: mark $5F08(A5) if $5E9E(A5)==0, spawn task 0x59 at 0x050556 if $5E9E(A5)>=2, spawn task 0x58 at 0x04F460 and 0x5D, set $13A8(A5)=0x32, and increment $5E9F(A5) and $5E9E(A5). */
#include "kk_auto.h"

int Kk_04F388(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t cnt = rd8(m, a5 + 0x5E9Eu);

    if (cnt == 0u) {                                                /* 0x04F388..0x04F38C tst.b $5e9e(a5) ; bne.b $4f392 */
        /* 0x04F38E (no capture reaches it yet, not counted) */
        wr8(m, a5 + 0x5F08u, 0xFFu);
    }
    if (cnt >= 2u) {                                                /* 0x04F392..0x04F398 cmpi.b #$2,$5e9e(a5) ; bcs.b $4f3aa */
        push_long(m, r, 0x00050556u);                               /* 0x04F39A move.l #$50556,-(a7) */
        push_word(m, r, 0x0059u);                                   /* 0x04F3A0 move.w #$59,-(a7) */
        push_long(m, r, 0x0004F3A8u);                               /* 0x04F3A4 jsr $cd2.w */
        if (Kk_000CD2(m, r) < 0) {
            return -1;
        }
        r->a[7] += 6u;                                              /* 0x04F3A8 addq.l #$6,a7 */
    }
    push_long(m, r, 0x0004F460u);                                   /* 0x04F3AA move.l #$4f460,-(a7) */
    push_word(m, r, 0x0058u);                                       /* 0x04F3B0 move.w #$58,-(a7) */
    push_long(m, r, 0x0004F3B8u);                                   /* 0x04F3B4 jsr $cdc.w */
    if (Kk_000CDC(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                  /* 0x04F3B8 addq.l #$6,a7 */
    push_word(m, r, 0x005Du);                                       /* 0x04F3BA move.w #$5d,-(a7) */
    push_long(m, r, 0x0004F3C2u);                                   /* 0x04F3BE jsr $cd2.w */
    if (Kk_000CD2(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                  /* 0x04F3C2 addq.l #$2,a7 */
    wr16(m, a5 + 0x13A8u, 0x0032u);                                 /* 0x04F3C4 move.w #$32,$13a8(a5) */
    wr8(m, a5 + 0x5E9Fu, (uint8_t)(rd8(m, a5 + 0x5E9Fu) + 1u));     /* 0x04F3CA addq.b #$1,$5e9f(a5) */
    wr8(m, a5 + 0x5E9Eu, (uint8_t)(cnt + 1u));                      /* 0x04F3CE addq.b #$1,$5e9e(a5) */
    r->a[7] += 4u;                                                  /* 0x04F3D2 rts */
    return 0;
}
