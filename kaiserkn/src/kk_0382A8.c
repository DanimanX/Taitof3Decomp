/* ROM 0x0382A8: check projectile proximity via Kk_02ACB4 (returning D1=-1, D0=0 if 0<=D0.w<=0xA0), else check opponent state D6 and distance D2.w (returning D1=-3, D0=0 or D0=-1). */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_0382A8(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[1]);                                          /* 0x0382A8 movem.l d1, -(a7) */
    push_long(m, r, 0x0382B2u);                                        /* 0x0382AC jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    r->d[1] = rd32(m, r->a[7]);                                        /* 0x0382B2 movem.l (a7)+, d1 */
    r->a[7] += 4u;
    if ((int16_t)r->d[0] >= 0) {                                       /* 0x0382B6 tst.w d0; 0x0382B8 bmi.b $382c8 */
        if ((int16_t)r->d[0] <= 0xA0) {                                /* 0x0382BA cmpi.w #$a0, d0; 0x0382BE bgt.w $382c8 */
            r->d[1] = 0xFFFFFFFFu;                                     /* 0x0382C2 moveq #$ff, d1 */
            r->d[0] = 0u;                                              /* 0x0382C4 moveq #$0, d0 */
            return rts(m, r);                                          /* 0x0382C6 rts */
        }
    }
    if ((r->d[6] & 0x4000000u) == 0u) {                                /* 0x0382C8 btst.b #$1a, d6; 0x0382CC bne.b $382f4 */
        if ((int32_t)r->d[6] < 0) {                                    /* 0x0382CE tst.l d6; 0x0382D0 bpl.b $382f4 */
            if (rd32(m, r->a[3] + 0x34u) != 0u) {                      /* 0x0382D2 tst.l $34(a3); 0x0382D6 beq.b $382e8 */
                if (rd16(m, r->a[3] + 0x58u) != 6u) {                  /* 0x0382D8 cmpi.w #$6, $58(a3); 0x0382DE beq.b $382e8 */
                    if ((uint16_t)r->d[2] <= 0x9Cu) goto L_0382EE;     /* 0x0382E0 cmpi.w #$9c, d2; 0x0382E4 bls.b $382ee */
                    goto L_0382F4;                                     /* 0x0382E6 bra.b $382f4 */
                }
            }
            if ((uint16_t)r->d[2] > 0x58u) goto L_0382F4;              /* 0x0382E8 cmpi.w #$58, d2; 0x0382EC bhi.b $382f4 */
L_0382EE:
            r->d[1] = 0xFFFFFFFDu;                                     /* 0x0382EE moveq #$fd, d1 */
            r->d[0] = 0u;                                              /* 0x0382F0 moveq #$0, d0 */
            return rts(m, r);                                          /* 0x0382F2 rts */
        }
    }
L_0382F4:
    r->d[0] = 0xFFFFFFFFu;                                             /* 0x0382F4 moveq #$ff, d0 */
    return rts(m, r);                                                  /* 0x0382F6 rts */
}
