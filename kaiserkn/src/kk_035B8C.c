/* ROM 0x035B8C: pick a weight table for 0x0341F4 by distance (limits at 0x035BFE / 0x035C04) */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

/* ROM 0x001FF4: two PRNG steps: D0 = first word in the high half, second word in the low half. */
static int s_001FF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x001FF8u);                                    /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                        /* falls into 0x001FFA */
}

int Kk_035B8C(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x035B8C clr.w $138(a2) */
    push_long(m, r, 0x035B96u);                                        /* 0x035B90 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0338FEu);           /* 0x035B96 beq.w $338fe */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 7) return leave(r, 0x035858u); /* 0x035B9A cmpi.w #$7, $62(a3); 0x035BA0 bgt.w $35858 */
    if (rd16(m, r->a[3] + 0x34u) != 0u) {                              /* 0x035BA4 tst.w $34(a3); 0x035BA8 beq.w $35bcc */
        if ((rd8(m, r->a[2] + 0xDu) & 0x1u) != 0u) {                   /* 0x035BAC btst.b #$0, $d(a2); 0x035BB2 beq.b $35bc0 */
            if ((int16_t)rd16(m, r->a[3] + 0x34u) < 0) goto L_035BD6;  /* 0x035BB4 tst.w $34(a3); 0x035BB8 bmi.w $35bd6 */
            goto L_035BDA;                                             /* 0x035BBC bra.w $35bda */
        }
        if ((int16_t)rd16(m, r->a[3] + 0x34u) < 0) goto L_035BDA;      /* 0x035BC0 tst.w $34(a3); 0x035BC4 bmi.w $35bda */
        goto L_035BD6;                                                 /* 0x035BC8 bra.w $35bd6 */
    }
    r->a[0] = 0x035BFEu;                                               /* 0x035BCC lea.l $35bfe.l, a0 */
    goto L_035BE4;                                                     /* 0x035BD2 bra.w $35be4 */
L_035BD6:
    return leave(r, 0x035858u);                                        /* 0x035BD6 bra.w $35858 */
L_035BDA:
    r->a[0] = 0x035C04u;                                               /* 0x035BDA lea.l $35c04.l, a0 */
    goto L_035BE4;                                                     /* 0x035BE0 bra.w $35be4 */
L_035BE4:
    if ((uint16_t)r->d[2] <= rd16(m, r->a[0])) {                       /* 0x035BE4 cmp.w (a0), d2; 0x035BE6 bhi.w $35c0a */
        if ((uint16_t)r->d[2] > rd16(m, r->a[0] + 2u)) goto L_035C80;  /* 0x035BEA cmp.w $2(a0), d2; 0x035BEE bhi.w $35c80 */
        if ((uint16_t)r->d[2] > rd16(m, r->a[0] + 4u)) goto L_035CF6;  /* 0x035BF2 cmp.w $4(a0), d2; 0x035BF6 bhi.w $35cf6 */
        goto L_035D06;                                                 /* 0x035BFA bra.w $35d06 */
    }
    r->a[0] = 0x035C14u;                                               /* 0x035C0A lea.l $35c14.l, a0 */
    return leave(r, 0x0341F4u);                                        /* 0x035C10 bra.w $341f4 */
L_035C80:
    r->a[0] = 0x035C8Au;                                               /* 0x035C80 lea.l $35c8a.l, a0 */
    return leave(r, 0x0341F4u);                                        /* 0x035C86 bra.w $341f4 */
L_035CF6:
    push_long(m, r, 0x035CFAu);                                        /* 0x035CF6 jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    if ((r->d[0] & 0x1u) == 0u) return leave(r, 0x035858u);            /* 0x035CFA btst.b #$0, d0; 0x035CFE beq.w $35858 */
    return leave(r, 0x0357D2u);                                        /* 0x035D02 bra.w $357d2 */
L_035D06:
    r->a[0] = 0x035D10u;                                               /* 0x035D06 lea.l $35d10.l, a0 */
    return leave(r, 0x0341F4u);                                        /* 0x035D0C bra.w $341f4 */
}
