/* ROM 0x03C02A: init an object block at A4: clear $66, copy the mode byte $41 into $46, select script $3BF1A/$3BF9A into $60, fill ten $1C-strided slots at $68 with -1, then clamp the count byte at *(A4+$28) to 9 and store it with the advanced pointer. */
#include "gl_auto.h"

int Gl_03C02A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0, d7, a2, a3;
    int i;

    wr16(m, a4 + 0x66u, 0u);                    /* 0x03C02A clr.w $66(a4) */

    d0 = rd8(m, a4 + 0x41u);                    /* 0x03C02E moveq #$0,d0 */
                                                /* 0x03C030 move.b $41(a4),d0 */
    wr16(m, a4 + 0x46u, d0);                    /* 0x03C034 move.w d0,$46(a4) */

    wr32(m, a4 + 0x60u, 0x0003BF1Au);           /* 0x03C038 move.l #$3bf1a,$60(a4) */
    if (rd8(m, a4 + 0x40u) != 0u)               /* 0x03C040 tst.b $40(a4) */
        wr32(m, a4 + 0x60u, 0x0003BF9Au);       /* 0x03C044 beq / 0x03C046 move.l #$3bf9a,$60(a4) */

    a3 = a4 + 0x68u;                            /* 0x03C04E lea.l $68(a4),a3 */
    d0 = 0xFFFFFFFFu;                           /* 0x03C052 moveq #$9,d7 / 0x03C054 moveq #$ff,d0 */
    for (i = 0; i < 10; i++) {                  /* 0x03C05C dbra d7,$3c056 (10 passes) */
        wr32(m, a3, d0);                        /* 0x03C056 move.l d0,(a3) */
        a3 += 0x1Cu;                            /* 0x03C058 lea.l $1c(a3),a3 */
    }

    a2 = rd32(m, a4 + 0x28u);                   /* 0x03C060 movea.l $28(a4),a2 */
    d7 = rd8(m, a2);                            /* 0x03C064 moveq #$0,d7 / 0x03C066 move.b (a2)+,d7 */
    a2 += 1u;
    if (d7 > 9u)                                /* 0x03C068 cmpi.w #$9,d7 / 0x03C06C bls / 0x03C06E moveq #$9,d7 */
        d7 = 9u;
    wr16(m, a4 + 0x64u, d7);                    /* 0x03C070 move.w d7,$64(a4) */
    wr32(m, a4 + 0x28u, a2);                    /* 0x03C074 move.l a2,$28(a4) */

    r->d[0] = d0;                               /* 0x03C078 rts */
    r->d[7] = d7;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] = sp + 4u;
    return 0;
}
