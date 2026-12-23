/* ROM 0x02A902: start an action (D0 = action/flag) on fighter A2 and wait one frame */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02A902(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02A912u: goto L_02A912;
    case 0x02A92Eu: goto L_02A92E;
    case 0x02A942u: goto L_02A942;
    case 0x02A95Au: goto L_02A95A;
    default: break;
    }
    push_long(m, r, r->d[0]);                                        /* 0x02A902 movem.l d0, -(a7) */
L_02A906:
    if (rd16(m, r->a[2] + 0x5Au) != 0x47u) goto L_02A914;            /* 0x02A906 cmpi.w #$47, $5a(a2) ; 0x02A90C bne.b $2a914 */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02A912u);                           /* 0x02A90E jsr $2a8a2(pc) */
L_02A912:
    goto L_02A906;                                                   /* 0x02A912 bra.b $2a906 */
L_02A914:
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x02A914 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    wr16(m, r->a[2] + 0x58u, (uint16_t)r->d[0]);                     /* 0x02A918 move.w d0, $58(a2) */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02A91C swap d0 */
    wr8(m, r->a[2] + 0x67u, (uint8_t)r->d[0]);                       /* 0x02A91E move.b d0, $67(a2) */
    r->d[1] = 8u;                                                    /* 0x02A922 moveq #$8, d1 */
L_02A924:
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x02A924 subq.w #$1, d1 */
    if ((int16_t)r->d[1] < 0) goto L_02A952;                         /* 0x02A926 bmi.w $2a952 */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02A92Eu);                           /* 0x02A92A jsr $2a8a2(pc) */
L_02A92E:
    if ((r->d[7] & 0x20000000u) != 0u) goto L_02A952;                /* 0x02A92E btst.b #$1d, d7 ; 0x02A932 bne.b $2a952 */
    if ((r->d[7] & 0x400u) == 0u) goto L_02A924;                     /* 0x02A934 btst.b #$a, d7 ; 0x02A938 beq.b $2a924 */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02A93A clr.w $58(a2) */
L_02A93E:
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02A942u);                           /* 0x02A93E jsr $2a8a2(pc) */
L_02A942:
    if ((r->d[7] & 0x4000000u) != 0u) goto L_02A93E;                 /* 0x02A942 btst.b #$1a, d7 ; 0x02A946 bne.b $2a93e */
    if ((r->d[7] & 0x80000000u) != 0u) goto L_02A93E;                /* 0x02A948 btst.b #$1f, d7 ; 0x02A94C bne.b $2a93e */
    goto L_02A516;                                                   /* 0x02A94E bra.w $2a516 */
L_02A952:
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02A952 clr.w $58(a2) */
L_02A956:
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02A95Au);                           /* 0x02A956 jsr $2a8a2(pc) */
L_02A95A:
    if ((r->d[7] & 0x20000000u) != 0u) goto L_02A956;                /* 0x02A95A btst.b #$1d, d7 ; 0x02A95E bne.b $2a956 */
    if ((r->d[7] & 0x80000000u) != 0u) goto L_02A956;                /* 0x02A960 btst.b #$1f, d7 ; 0x02A964 bne.b $2a956 */
    goto L_02A500;                                                   /* 0x02A966 bra.w $2a500 */
L_02A500:
    r->d[0] = 0u;                                                    /* 0x02A500 moveq #$0, d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 4u);                      /* its flags: a beq / bmi after the rts reads them */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02A502 rts */
    r->a[7] += 4u;
    return 0;
L_02A516:
    r->d[0] = 0xFFFFFFFFu;                                           /* 0x02A516 moveq #$ff, d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 8u);                      /* its flags: a beq / bmi after the rts reads them */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02A518 rts */
    r->a[7] += 4u;
    return 0;
}
