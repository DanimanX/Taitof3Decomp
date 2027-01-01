/* ROM 0x05E8EE: (mid-instruction of 0x05E8EC bsr.w $60412 in routine 0x05E8B0..0x05E964, which calls mid-insns 0x060412/0x000EA6 and tail-branches to 0x05E82A): increment 0x41F7DA, transition on timer/input at 0x64/0x190, latch stage/char 0x41F80C/0x41F80E, and tail-call 0x05E82A. */
#include "pb_auto.h"

/* partial 0x05E82A: call Pb_05E86A then jump to data table 0x146C48. */
static int sub_05E82A(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x0005E82Eu);                   /* 0x05E82A bsr.w $5e86a */
    if ((rc = Pb_05E86A(m, r)) < 0) return rc;

    push_long(m, r, 0x0005E834u);                   /* 0x05E82E jsr $146c48.l */
    r->pc = 0x00146C48u;                            /* 0x146C48 holds data table (000a 00ff 8000 0630...) */
    return 0;
}

int Pb_05E8EE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t t;
    uint16_t d0w;

    switch (r->pc) {
    case 0x0005E8F0u: goto L_05E8F0;
    case 0x0005E920u: goto L_05E920;
    default: break;
    }

    t = (uint16_t)(rd16(m, 0x0041F7DAu) + 1u);      /* 0x05E8B0 addi.w #$1, $41f7da.l */
    wr16(m, 0x0041F7DAu, t);
    if (t < 0x0064u) {                              /* 0x05E8B8..0x05E8C0 cmpi.w #$64, $41f7da.l ; bcs.w $5e964 */
        return sub_05E82A(m, r);                    /* 0x05E964 bra.w $5e82a */
    }

    if (rd8(m, 0x0041F84Eu) == 1u) {                /* 0x05E8C4..0x05E8CC cmpi.b #$1, $41f84e.l ; bne.b $5e8d8 */
        if (rd8(m, 0x00407954u) != 0u) {            /* 0x05E8CE..0x05E8D4 tst.b $407954.l ; bne.b $5e8ec */
            goto L_05E8EC;
        }
        /* 0x05E8D6 bra.b $5e8e0 */
    } else if (rd8(m, 0x00407958u) != 0u) {         /* 0x05E8D8..0x05E8DE tst.b $407958.l ; bne.b $5e8ec */
        goto L_05E8EC;
    }

    if (rd16(m, 0x0041F7DAu) < 0x0190u) {           /* 0x05E8E0..0x05E8E8 cmpi.w #$190, $41f7da.l ; bcs.w $5e964 */
        return sub_05E82A(m, r);                    /* 0x05E964 bra.w $5e82a */
    }

L_05E8EC:
    /* 0x05E8EE-0x05E8EF: second word of 0x05E8EC bsr.w $60412 */
    push_long(m, r, 0x0005E8F0u);                   /* 0x05E8EC bsr.w $60412 */
    r->pc = 0x00060412u;                            /* 0x060412 is mid-loop inside 0x060402 */
    return 0;

L_05E8F0:
    wr16(m, 0x0041F7DAu, 0u);                       /* 0x05E8F0 clr.w $41f7da.l */
    wr16(m, 0x0041F774u, 0u);                       /* 0x05E8F6 clr.w $41f774.l */
    if (rd16(m, 0x0040AFD4u) == 0u) {               /* 0x05E8FC..0x05E902 tst.w $40afd4.l ; bne.b $5e90e */
        wr16(m, 0x0041F772u, 0x0020u);              /* 0x05E904 move.w #$20, $41f772.l */
        return sub_05E82A(m, r);                    /* 0x05E90C bra.b $5e82a */
    }

    d0w = rd16(m, 0x0041F77Eu);                     /* 0x05E90E move.w $41f77e.l, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w < 0x0014u) {                            /* 0x05E914..0x05E918 cmpi.w #$14, d0 ; bcc.b $5e926 */
        push_long(m, r, 0x0005E920u);               /* 0x05E91A jsr $ea6.l */
        r->pc = 0x00000EA6u;                        /* 0x000EA6 is mid-instruction (09a2) of 0x000EA4 pea.l $9a2(a3) */
        return 0;
    }
    d0w = (uint16_t)(d0w - 0x0014u);                /* 0x05E926 subi.w #$14, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    goto L_05E92A;

L_05E920:
    d0w = (uint16_t)(r->d[0] & 0x0007u);            /* 0x05E920 andi.w #$7, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    /* 0x05E924 bra.b $5e92a */

L_05E92A:
    wr16(m, 0x0041F80Cu, d0w);                      /* 0x05E92A move.w d0, $41f80c.l */
    r->a[0] = 0x00413410u;                          /* 0x05E930 lea.l $413410.l, a0 */
    if (rd8(m, 0x0041F84Eu) != 0u) {                /* 0x05E936..0x05E93C tst.b $41f84e.l ; beq.b $5e944 */
        r->a[0] = 0x00413510u;                      /* 0x05E93E lea.l $413510.l, a0 */
    }
    r->d[0] = (uint32_t)rd8(m, r->a[0] + 0x3Fu);    /* 0x05E944..0x05E946 moveq #$0, d0 ; move.b $3f(a0), d0 */
    wr16(m, 0x0041F80Eu, (uint16_t)r->d[0]);        /* 0x05E94A move.w d0, $41f80e.l */
    wr16(m, 0x0041F774u, 0u);                       /* 0x05E950 clr.w $41f774.l */
    wr16(m, 0x0041F7DAu, 0u);                       /* 0x05E956 clr.w $41f7da.l */
    wr16(m, 0x0041F772u, 0x0022u);                  /* 0x05E95C move.w #$22, $41f772.l */
    return sub_05E82A(m, r);                        /* 0x05E964 bra.w $5e82a */
}
