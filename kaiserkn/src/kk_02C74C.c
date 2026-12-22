/* ROM 0x02C74C: AI guard/anti-projectile check; returns D0=0 (D1=-1/-3) to trigger reaction or D0=-1 otherwise. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02C74C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[1]);                                        /* 0x02C74C movem.l d1, -(a7) */
    CALL(Kk_02ACB4, 0x02ACB4u, 0x02C756u);                           /* 0x02C750 jsr $2acb4.l */
    r->d[1] = rd32(m, r->a[7]);                                      /* 0x02C756 movem.l (a7)+, d1 */
    r->a[7] += 4u;
    if ((int16_t)r->d[0] < 0) goto L_02C76C;                         /* 0x02C75A tst.w d0 ; 0x02C75C bmi.b $2c76c */
    if ((int16_t)r->d[0] > 0xA0) goto L_02C76C;                      /* 0x02C75E cmpi.w #$a0, d0 ; 0x02C762 bgt.w $2c76c */
    r->d[1] = 0xFFFFFFFFu;                                           /* 0x02C766 moveq #$ff, d1 */
    r->d[0] = 0u;                                                    /* 0x02C768 moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02C76A rts */
    r->a[7] += 4u;
    return 0;
L_02C76C:
    if ((r->d[6] & 0x4000000u) != 0u) goto L_02C7A6;                 /* 0x02C76C btst.b #$1a, d6 ; 0x02C770 bne.b $2c7a6 */
    if ((int32_t)r->d[6] >= 0) goto L_02C7A6;                        /* 0x02C772 tst.l d6 ; 0x02C774 bpl.b $2c7a6 */
    if (rd32(m, r->a[3] + 0x34u) == 0u) goto L_02C78C;               /* 0x02C776 tst.l $34(a3) ; 0x02C77A beq.b $2c78c */
    if (rd16(m, r->a[3] + 0x5Au) == 6u) goto L_02C78C;               /* 0x02C77C cmpi.w #$6, $5a(a3) ; 0x02C782 beq.b $2c78c */
    if ((uint16_t)r->d[2] <= 0x88u) goto L_02C79A;                   /* 0x02C784 cmpi.w #$88, d2 ; 0x02C788 bls.b $2c79a */
    goto L_02C7A6;                                                   /* 0x02C78A bra.b $2c7a6 */
L_02C78C:
    if (rd16(m, r->a[3] + 0x56u) == 0x10u) goto L_02C7A0;            /* 0x02C78C cmpi.w #$10, $56(a3) ; 0x02C792 beq.b $2c7a0 */
    if ((uint16_t)r->d[2] > 0x58u) goto L_02C7A6;                    /* 0x02C794 cmpi.w #$58, d2 ; 0x02C798 bhi.b $2c7a6 */
L_02C79A:
    r->d[1] = 0xFFFFFFFDu;                                           /* 0x02C79A moveq #$fd, d1 */
    r->d[0] = 0u;                                                    /* 0x02C79C moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02C79E rts */
    r->a[7] += 4u;
    return 0;
L_02C7A0:
    if ((uint16_t)r->d[2] <= 0xA8u) goto L_02C79A;                   /* 0x02C7A0 cmpi.w #$a8, d2 ; 0x02C7A4 bls.b $2c79a */
L_02C7A6:
    r->d[0] = 0xFFFFFFFFu;                                           /* 0x02C7A6 moveq #$ff, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02C7A8 rts */
    r->a[7] += 4u;
    return 0;
}
