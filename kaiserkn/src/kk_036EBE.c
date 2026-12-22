/* ROM 0x036EBE: check projectile proximity via Kk_02ACB4 (returning D1=-1, D0=0 if 0<=D0.w<=0xA0), else check opponent state D6 and distance D2.w (returning D1=-3, D0=0 or D0=-1). */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_036EBE(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[1]);                                          /* 0x036EBE movem.l d1, -(a7) */
    push_long(m, r, 0x036EC8u);                                        /* 0x036EC2 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    r->d[1] = rd32(m, r->a[7]);                                        /* 0x036EC8 movem.l (a7)+, d1 */
    r->a[7] += 4u;
    if ((int16_t)r->d[0] >= 0) {                                       /* 0x036ECC tst.w d0; 0x036ECE bmi.b $36ede */
        if ((int16_t)r->d[0] <= 0xA0) {                                /* 0x036ED0 cmpi.w #$a0, d0; 0x036ED4 bgt.w $36ede */
            r->d[1] = 0xFFFFFFFFu;                                     /* 0x036ED8 moveq #$ff, d1 */
            r->d[0] = 0u;                                              /* 0x036EDA moveq #$0, d0 */
            return rts(m, r);                                          /* 0x036EDC rts */
        }
    }
    if ((r->d[6] & 0x4000000u) == 0u) {                                /* 0x036EDE btst.b #$1a, d6; 0x036EE2 bne.b $36f0a */
        if ((int32_t)r->d[6] < 0) {                                    /* 0x036EE4 tst.l d6; 0x036EE6 bpl.b $36f0a */
            if (rd32(m, r->a[3] + 0x34u) != 0u) {                      /* 0x036EE8 tst.l $34(a3); 0x036EEC beq.b $36efe */
                if (rd16(m, r->a[3] + 0x5Au) != 6u) {                  /* 0x036EEE cmpi.w #$6, $5a(a3); 0x036EF4 beq.b $36efe */
                    if ((uint16_t)r->d[2] <= 0x9Cu) goto L_036F04;     /* 0x036EF6 cmpi.w #$9c, d2; 0x036EFA bls.b $36f04 */
                    goto L_036F0A;                                     /* 0x036EFC bra.b $36f0a */
                }
            }
            if ((uint16_t)r->d[2] > 0x58u) goto L_036F0A;              /* 0x036EFE cmpi.w #$58, d2; 0x036F02 bhi.b $36f0a */
L_036F04:
            r->d[1] = 0xFFFFFFFDu;                                     /* 0x036F04 moveq #$fd, d1 */
            r->d[0] = 0u;                                              /* 0x036F06 moveq #$0, d0 */
            return rts(m, r);                                          /* 0x036F08 rts */
        }
    }
L_036F0A:
    r->d[0] = 0xFFFFFFFFu;                                             /* 0x036F0A moveq #$ff, d0 */
    return rts(m, r);                                                  /* 0x036F0C rts */
}
