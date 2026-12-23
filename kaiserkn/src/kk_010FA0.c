/* ROM 0x010FA0: set script pointer 0x010FE0, action 0x10, priority 0xC, then jump to 0x00605A (start/loop action until $5E(A2) != 0 or yield at 0x000A86). */
#include "kk_auto.h"

/* ROM 0x00605A: shared action runner (clear hit ID 0x10, zero velocity/timer, face opponent, loop 0x007B8A + 0x0066DE until $5E != 0). */
static int sKk_00605A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t sp;

    push_long(m, r, 0x0000605Eu);                                  /* 0x00605A jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) return -1;

    push_word(m, r, 0x0010u);                                      /* 0x00605E move.w #$10, -(a7) */
    push_long(m, r, 0x00006066u);                                  /* 0x006062 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                 /* 0x006066 addq.l #$2, a7 */

    wr32(m, a2 + 0x34u, 0u);                                       /* 0x006068 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x00606C clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x006070 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x006074 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x006078 clr.w $62(a2) */

    push_long(m, r, 0x00006080u);                                  /* 0x00607C jsr $76f6.w */
    if (Kk_0076F6(m, r) < 0) return -1;

    for (;;) {
        if (rd16(m, a2 + 0x5Eu) != 0u) {                           /* 0x006080..0x006084 tst.w $5e(a2) ; bne.w $6092 */
            wr16(m, a2 + 0x5Eu, 0u);                               /* 0x006092 clr.w $5e(a2) */
            r->a[0] = rd32(m, a2 + 0x78u);                         /* 0x006096 movea.l $78(a2), a0 */
            r->pc = r->a[0];                                           /* 0x00609A jmp (a0) */
            return 0;
        }
        push_long(m, r, 0x0000608Cu);                              /* 0x006088 jsr $7b8a.w */
        if (Kk_007B8A(m, r) < 0) return -1;

        sp = r->a[7];
        push_long(m, r, 0x00006090u);                              /* 0x00608C jsr $66de(pc) */
        if (Kk_0066DE(m, r) < 0) {
            if (r->a[7] != sp - 4u) return -1;
            push_word(m, r, 1u);                                   /* 0x006902 move.w #$1, -(a7) */
            push_long(m, r, 0x0000690Au);                          /* 0x006906 jsr $a86.w */
            r->pc = 0x000A86u;
            return 0;
        }
    }                                                              /* 0x006090 bra.b $6080 */
}

int Kk_010FA0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    /* DATA 0x010FE0-0x010FED: seven words 3, 1, AD, D, AD, 19, 35: table whose address goes to +0xB8 */
    wr32(m, a2 + 0xB8u, 0x00010FE0u);                              /* 0x010FA0 move.l #$10fe0, $b8(a2) */
    wr16(m, a2 + 0x5Au, 0x0010u);                                  /* 0x010FA8 move.w #$10, $5a(a2) */
    wr16(m, a2 + 0x10u, 0x000Cu);                                  /* 0x010FAE move.w #$c, $10(a2) */
    return sKk_00605A(m, r);                                       /* 0x010FB4 jmp $605a.w */
}
