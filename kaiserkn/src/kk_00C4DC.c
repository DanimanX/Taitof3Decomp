/* ROM 0x00C4DC: player-input task body: pops object pointer A2 from stack, yields one frame, calls 0x00C7B0
 * to snapshot inputs, and clears object +0x58 while below 0x2D when neither flag 0x139A nor 0x13A2 is set. */
#include "kk_auto.h"

int Kk_00C4DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00C4DCu: break;
    case 0x00C4DEu: goto L_00C4DE;                                   /* the input routines 0x00C51C..0x00C778 come back here */
    case 0x00C4E6u: goto L_00C4E6;
    default: return -1;
    }

    r->a[2] = rd32(m, r->a[7]);                                      /* 0x00C4DC movea.l (a7)+,a2 */
    r->a[7] += 4u;

L_00C4DE:
    push_word(m, r, 0x0001u);                                        /* 0x00C4DE move.w #$1,-(a7) */
    push_long(m, r, 0x0000C4E6u);                                    /* 0x00C4E2 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_00C4E6:
    r->a[7] += 2u;                                                   /* 0x00C4E6 addq.l #$2,a7 */
    push_long(m, r, 0x0000C4ECu);                                    /* 0x00C4E8 jsr $c7b0(pc) */
    if (Kk_00C7B0(m, r) < 0) return -1;
    if (rd8(m, a5 + 0x139Au) != 0u) {                                /* 0x00C4EC tst.b $139a(a5) ; 0x00C4F0 bne.b $c506 */
        if ((rd8(m, r->a[2]) & 0x80u) != 0u ||                       /* 0x00C506..0x00C50C btst.b #$7,$0(a2) ; bne.b $c4de */
            rd32(m, r->a[2] + 8u) != 0u ||                           /* 0x00C50E..0x00C512 tst.l $8(a2) ; bne.b $c4de */
            (rd8(m, r->a[2] + 3u) & 0x10u) != 0u) goto L_00C4DE;     /* 0x00C514..0x00C51A btst.b #$4,$3(a2) ; bne.b $c4de */
        r->pc = 0x00C51Cu;
        return Kk_00C51C(m, r);
    }
    if (rd8(m, a5 + 0x13A2u) != 0u) {                                /* 0x00C4F2 tst.b $13a2(a5) ; 0x00C4F6 bne.b $c53c */
        r->pc = 0x00C53Cu;
        if (Kk_00C51C(m, r) < 0) return -1;
        goto L_00C4DE;                                               /* every way out of 0x00C53C (0x00C774, 0x00C778 too) is a branch to 0x00C4DE */
    }
    if ((int16_t)rd16(m, r->a[2] + 0x58u) < 0x002D) {                /* 0x00C4F8 cmpi.w #$2d,$58(a2) ; 0x00C4FE bge.b $c4de */
        wr16(m, r->a[2] + 0x58u, 0u);                                /* 0x00C500 clr.w $58(a2) */
    }
    goto L_00C4DE;                                                   /* 0x00C504 bra.b $c4de */
}
