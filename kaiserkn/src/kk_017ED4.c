/* ROM 0x017ED4: initialize fighter move state 0x60 (sounds 0x59/0xAD), wait until A2+0x5E != 0, switch to animation D7.w, and enter the per-frame loop yielding at 0x017F7E (F3_EXIT=017F7E stops before jsr $66de.w). */
#include "kk_auto.h"

int Kk_017ED4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc == 0x017F3Au) goto L_017F3A;                         /* from 0x017F32 and 0x017FB4 */

    wr16(m, a2 + 0x5Au, 0x0060u);                                  /* 0x017ED4 move.w #$60,$5a(a2) */
    push_long(m, r, 0x00017EDEu);                                  /* 0x017EDA jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, r->d[0]);                                      /* 0x017EDE movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x0059u);                          /* 0x017EE2 move.w #$59,d0 */
    push_long(m, r, 0x00017EECu);                                  /* 0x017EE6 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x017EEC movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, r->d[0]);                                      /* 0x017EF0 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00ADu);                          /* 0x017EF4 move.w #$ad,d0 */
    push_long(m, r, 0x00017EFEu);                                  /* 0x017EF8 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x017EFE movem.l (a7)+,d0 */
    r->a[7] += 4u;

    wr32(m, a2 + 0x34u, 0u);                                       /* 0x017F02 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x017F06 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x017F0A clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x017F0E clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0005u);                                  /* 0x017F12 move.w #$5,$5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x017F18 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                       /* 0x017F1C clr.w $9a(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x017F20 move.w #$b,$10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x017F26 clr.w $54(a2) */

    push_long(m, r, 0x00017F2Eu);                                  /* 0x017F2A jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    while (rd16(m, a2 + 0x5Eu) == 0u) {                            /* 0x017F2E..0x017F32 tst.w $5e(a2) ; bne.b $17f3a */
        /* 0x017F34 (no capture reaches it yet, not counted): jsr $66de.w yields inside 0066DE */
        push_long(m, r, 0x00017F38u);
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x017F38 */
    }

L_017F3A:
    wr16(m, a2 + 0x5Au, (uint16_t)r->d[7]);                        /* 0x017F3A move.w d7,$5a(a2) */
    push_long(m, r, 0x00017F42u);                                  /* 0x017F3E jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }
    wr16(m, a2 + 0x5Eu, 0u);                                       /* 0x017F42 clr.w $5e(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x017F46 clr.w $62(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x017F4A clr.w $54(a2) */

    /* 0x017F4E..0x017F52: A2+0x5E was just cleared to 0, so the first iteration enters 0x017F54. */
    if (rd8(m, r->a[4] + 6u) != 0u) {                              /* 0x017F54..0x017F58 tst.b $6(a4) ; beq.b $17f7e */
        /* 0x017F5A (no capture reaches it yet, not counted) */
        push_long(m, r, r->d[0]);                                  /* 0x017F5A movem.l d0,-(a7) */
        r->d[0] = set_word(r->d[0], 0x0059u);                      /* 0x017F5E move.w #$59,d0 */
        push_long(m, r, 0x00017F68u);                              /* 0x017F62 jsr $7c16.l */
        if (Kk_007C16(m, r) < 0) {
            return -1;
        }
        r->d[0] = rd32(m, r->a[7]);                                /* 0x017F68 movem.l (a7)+,d0 */
        r->a[7] += 4u;

        push_long(m, r, r->d[0]);                                  /* 0x017F6C movem.l d0,-(a7) */
        r->d[0] = set_word(r->d[0], 0x00ADu);                      /* 0x017F70 move.w #$ad,d0 */
        push_long(m, r, 0x00017F7Au);                              /* 0x017F74 jsr $7c16.l */
        if (Kk_007C16(m, r) < 0) {
            return -1;
        }
        r->d[0] = rd32(m, r->a[7]);                                /* 0x017F7A movem.l (a7)+,d0 */
        r->a[7] += 4u;
    }

    push_long(m, r, 0x017F82u);                                    /* 0x017F7E jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at 0x017F82 */
    return Kk_017F82(m, r);                                        /* the script is finished: the loop goes on at 0x017F82 */
}
