/* ROM 0x031476: targets of the weight table 0x03137A: choose the next weight table (opponent rising or falling) and go to 0x031B64 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_031476(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03161Au: goto L_03161A;   /* other entry of this span */
    case 0x03179Cu: goto L_03179C;   /* other entry of this span */
    case 0x03199Au: goto L_03199A;   /* other entry of this span */
    default: goto L_031476;
    }

L_031476:
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) >= 0) {                      /* 0x031476 tst.l $3c(a3); 0x03147A bmi.b $3147e */
        goto L_031486;                                                 /* 0x03147C bra.b $31486 */
    }
    r->a[0] = 0x03148Eu;                                               /* 0x03147E lea.l $3148e(pc), a0 */
    return leave(r, 0x031B64u);                                        /* 0x031482 bra.w $31b64 */
L_031486:
    r->a[0] = 0x031542u;                                               /* 0x031486 lea.l $31542(pc), a0 */
    return leave(r, 0x031B64u);                                        /* 0x03148A bra.w $31b64 */
L_03161A:
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) >= 0) {                      /* 0x03161A tst.l $3c(a3); 0x03161E bmi.b $31624 */
        goto L_03162C;                                                 /* 0x031620 bra.w $3162c */
    }
    r->a[0] = 0x031634u;                                               /* 0x031624 lea.l $31634(pc), a0 */
    return leave(r, 0x031B64u);                                        /* 0x031628 bra.w $31b64 */
L_03162C:
    r->a[0] = 0x0316E8u;                                               /* 0x03162C lea.l $316e8(pc), a0 */
    return leave(r, 0x031B64u);                                        /* 0x031630 bra.w $31b64 */
L_03179C:
    if (rd16(m, r->a[3] + 0x58u) != 4u) {                              /* 0x03179C cmpi.w #$4, $58(a3); 0x0317A2 beq.w $317be */
        if ((int32_t)rd32(m, r->a[3] + 0x3Cu) >= 0) {                  /* 0x0317A6 tst.l $3c(a3); 0x0317AA bmi.b $317ae */
            goto L_0317B6;                                             /* 0x0317AC bra.b $317b6 */
        }
        r->a[0] = 0x0317C6u;                                           /* 0x0317AE lea.l $317c6(pc), a0 */
        return leave(r, 0x031B64u);                                    /* 0x0317B2 bra.w $31b64 */
L_0317B6:
        r->a[0] = 0x03187Au;                                           /* 0x0317B6 lea.l $3187a(pc), a0 */
        return leave(r, 0x031B64u);                                    /* 0x0317BA bra.w $31b64 */
    }
    r->a[0] = 0x03190Au;                                               /* 0x0317BE lea.l $3190a(pc), a0 */
    return leave(r, 0x031B64u);                                        /* 0x0317C2 bra.w $31b64 */
L_03199A:
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) >= 0) {                      /* 0x03199A tst.l $3c(a3); 0x03199E bmi.b $319a4 */
        goto L_0319AC;                                                 /* 0x0319A0 bra.w $319ac */
    }
    r->a[0] = 0x031A8Cu;                                               /* 0x0319A4 lea.l $31a8c(pc), a0 */
    return leave(r, 0x031B64u);                                        /* 0x0319A8 bra.w $31b64 */
L_0319AC:
    r->a[0] = 0x0319B4u;                                               /* 0x0319AC lea.l $319b4(pc), a0 */
    return leave(r, 0x031B64u);                                        /* 0x0319B0 bra.w $31b64 */
}
