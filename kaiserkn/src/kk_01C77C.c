/* ROM 0x01C77C: set fighter A2 anim 0x5A, load script via Kk_0066D0, play sounds 0x6E/0xAE via Kk_007C16, clear velocities and face opponent via Kk_0076F0, tick via Kk_0066DE until A2+0x5E != 0, and branch to 0x01B8B8. */
#include "kk_auto.h"

int Kk_01C77C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    switch (r->pc) {                                               /* the same attack with another animation */
    case 0x01C784u:
        wr16(m, a2 + 0x5Au, 0x005Bu);                              /* 0x01C784 move.w #$5b,$5a(a2) ; 0x01C78A bra.b $1c792 */
        break;
    case 0x01C78Cu:
        wr16(m, a2 + 0x5Au, 0x005Cu);                              /* 0x01C78C move.w #$5c,$5a(a2) */
        break;
    default:
        wr16(m, a2 + 0x5Au, 0x005Au);                              /* 0x01C77C move.w #$5a,$5a(a2) ; 0x01C782 bra.b $1c792 */
        break;
    }
    push_long(m, r, 0x0001C796u);                                  /* 0x01C792 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, r->d[0]);                                      /* 0x01C796 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x006Eu);                          /* 0x01C79A move.w #$6e,d0 */
    push_long(m, r, 0x0001C7A4u);                                  /* 0x01C79E jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01C7A4 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, r->d[0]);                                      /* 0x01C7A8 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00AEu);                          /* 0x01C7AC move.w #$ae,d0 */
    push_long(m, r, 0x0001C7B6u);                                  /* 0x01C7B0 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01C7B6 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    wr32(m, a2 + 0x34u, 0u);                                       /* 0x01C7BA clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x01C7BE clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x01C7C2 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x01C7C6 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x01C7CA clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x01C7CE move.w #$b,$10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x01C7D4 clr.w $54(a2) */

    push_long(m, r, 0x0001C7DCu);                                  /* 0x01C7D8 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    while (rd16(m, a2 + 0x5Eu) == 0u) {                            /* 0x01C7DC..0x01C7E0 tst.w $5e(a2) ; bne.b $1c7e8 */
        push_long(m, r, 0x0001C7E6u);                              /* 0x01C7E2 jsr $66de.w */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x01C7E6 */
    }

    wr16(m, a2 + 0x5Eu, 0u);                                       /* 0x01C7E8 clr.w $5e(a2) */
    r->pc = 0x0001B8B8u;
    return 0;                                                      /* 0x01C7EC bra.w $1b8b8 (dispatcher, stack untouched) */
}
