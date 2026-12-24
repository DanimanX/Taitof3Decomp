/* ROM 0x015536: run fighter state 6 (back jump) via 0x01544E or land/recover via 0x0058CC. */
#include "kk_auto.h"

/* ROM 0x0058CC: start or continue back jump state ($5A = 7) and handle landing at $5922. */
static int sKk_0058CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((rd8(m, a2) & 0x80u) != 0u) {                              /* 0x0058CC..0x0058D2 btst.b #$7,$0(a2) ; bne.b $5922 */
        if ((int32_t)rd32(m, a2 + 8u) <= 0) {                      /* 0x005922..0x005926 tst.l $8(a2) ; bgt.b $5930 */
            wr32(m, a2 + 8u, 0u);                                  /* 0x005928 clr.l $8(a2) */
            return (r->pc = 0x005A70u, Kk_005A74(m, r));                               /* 0x00592C bra.w $5a70 */
        }
        goto L_005930;
    }

    wr16(m, a2 + 0x5Au, 0x0007u);                                  /* 0x0058D4 move.w #$7, $5a(a2) */
    r->d[0] = 0u - rd32(m, a2 + 0x48u);                            /* 0x0058DA..0x0058DE move.l $48(a2), d0 ; neg.l d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) r->d[0] = 0u - r->d[0]; /* 0x0058E0..0x0058E8 btst.b #$0, $c(a2) ; beq.b $58ea ; neg.l d0 */
    wr32(m, a2 + 0x34u, r->d[0]);                                  /* 0x0058EA move.l d0, $34(a2) */
    push_long(m, r, 0x0058F2u);                                    /* 0x0058EE jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFDu));     /* 0x0058F2 bclr.b #$1, $3(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x04u));     /* 0x0058F8 bset.b #$2, $3(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x0058FE clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x4Cu));                      /* 0x005902 move.l $4c(a2), $3c(a2) */
    wr32(m, a2 + 0x40u, rd32(m, a2 + 0x50u));                      /* 0x005908 move.l $50(a2), $40(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                  /* 0x00590E move.w #$a, $10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                      /* 0x005914 move.w $20(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                  /* 0x00591A move.w #$30, $a8(a2) */
L_005930:
    wr16(m, a2 + 0x62u, rd16(m, a2 + 0xA2u));                      /* 0x005930 move.w $a2(a2), $62(a2) */
    push_long(m, r, 0x00593Au);                                    /* 0x005936 jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                              /* yielded: the task resumes at 0x00593A */
    wr16(m, a2 + 0xA2u, rd16(m, a2 + 0x62u));                      /* 0x00593A move.w $62(a2), $a2(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                 /* 0x005940 movea.l $78(a2), a0 */
    r->pc = r->a[0];                                               /* 0x005944 jmp (a0) */
    return 0;
}

int Kk_015536(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc == 0x015542u) {                                        /* back from 0x01544E, which waits several frames */
        goto resume;
    }
    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x015536..0x01553C btst.b #$7,$0(a2) ; bne.b $1554e */
        push_long(m, r, 0x00015542u);                              /* 0x01553E jsr $1544e(pc) */
        if (Kk_01544E(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                         /* yielded inside the callee: the task goes on there */
resume:
        if ((int16_t)(uint16_t)r->d[0] >= 0) {                     /* 0x015542..0x015544 tst.w d0 ; bpl.w $153a4 */
            r->pc = 0x0153A4u;
            return 0;                                              /* 0x0153A4 dispatcher (stack untouched) */
        }
        wr16(m, a2 + 0x58u, 0x0006u);                              /* 0x015548 move.w #$6,$58(a2) */
    }
    return sKk_0058CC(m, r);                                       /* 0x01554E jmp $58cc.w */
}
