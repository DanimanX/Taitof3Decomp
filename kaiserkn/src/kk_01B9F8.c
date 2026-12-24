/* ROM 0x01B9F8: if A2+0 bit 7 is set, jump directly to 0x0058B8; else run 0x01B962 (yields at 0x000A86 inside 0x0066DE), exit to 0x01B8B8 if D0.w >= 0, or set A2+0x58 = 5 and jump to 0x0058B8. */
#include "kk_auto.h"

/* ROM 0x01B962: initialize A2 state, call Kk_0066D0/Kk_0076F0, loop Kk_006A32 and Kk_0066DE (yielding via 0x000A86). */
static int sKk_01B962(const f3mem_t *m, f3regs_t *r)
{
    r->pc = 0x01B962u;
    if (Kk_01B962(m, r) < 0) return -1;
    return r->pc == 0x000A86u;   /* 1 = the frame wait was reached */
}

int Kk_01B9F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    int rc;

    switch (r->pc) {
    case 0x01B9F8u:
        goto L_01B9F8;
    case 0x01BA04u:
        goto L_01BA04;                                             /* the task comes back from the yield */
    default:
        return -1;
    }

L_01B9F8:
    if ((rd8(m, a2) & 0x80u) != 0u) {                              /* 0x01B9F8..0x01B9FE btst.b #$7, $0(a2) ; bne.b $1ba10 */
        r->pc = 0x0058B8u;                                         /* 0x01BA10 jmp $58b8.w */
        return 0;
    }

    push_long(m, r, 0x0001BA04u);                                  /* 0x01BA00 jsr $1b962(pc) */
    rc = sKk_01B962(m, r);
    if (rc < 0) return -1;
    if (rc > 0) return 0;                                          /* yielded at 0x000A86 inside 0x0066DE */
L_01BA04:

    /* 0x01BA04..0x01BA0A */
    if ((int16_t)(uint16_t)r->d[0] >= 0) {                         /* 0x01BA04..0x01BA06 tst.w d0 ; bpl.w $1b8b8 */
        r->pc = 0x01B8B8u;
        return 0;
    }
    wr16(m, a2 + 0x58u, 0x0005u);                                  /* 0x01BA0A move.w #$5, $58(a2) */
    r->pc = 0x0058B8u;                                             /* 0x01BA10 jmp $58b8.w */
    return 0;
}
