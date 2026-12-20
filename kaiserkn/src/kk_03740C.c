/* ROM 0x03740C: AI close-range wait/punish loop; exits to 0x0367D6 (D6>=0), 0x03756A (A3+0x5C==6), or 0x03798C (A3+0x5C==11), calls Kk_02A770 + clears A2+0x58 + yields via 0x02A8A2 (A3+0x3C>=0, D2.w>0x48, or D3.w>0x58), or sets D0.w=0x0A and yields via 0x02A96A->0x02A8A2. */
#include "kk_auto.h"

int Kk_03740C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint16_t state;

    if ((int32_t)r->d[6] >= 0) {                                   /* 0x03740C..0x03740E tst.l d6 ; bpl.w $367d6 */
        return 0;                                                  /* exits to 0x0367D6 (stack untouched) */
    }
    state = rd16(m, a3 + 0x5Cu);
    if (state == 0x0006u) {                                        /* 0x037412..0x037418 cmpi.w #$6,$5c(a3) ; beq.w $3756a */
        return 0;                                                  /* exits to 0x03756A (stack untouched) */
    }
    if (state == 0x000Bu) {                                        /* 0x03741C..0x037422 cmpi.w #$b,$5c(a3) ; beq.w $3798c */
        return 0;                                                  /* exits to 0x03798C (stack untouched) */
    }
    if ((int32_t)rd32(m, a3 + 0x3Cu) >= 0) {                       /* 0x037426..0x03742A tst.l $3c(a3) ; bmi.b $3743e */
        push_long(m, r, 0x00037432u);                              /* 0x03742C jsr $2a770.l */
        if (Kk_02A770(m, r) < 0) {
            return -1;
        }
        wr16(m, a2 + 0x58u, 0u);                                   /* 0x037432 clr.w $58(a2) */
        push_long(m, r, 0x0003743Cu);                              /* 0x037436 jsr $2a8a2.l */
        return 0;                                                  /* exits at 0x02A8A2 (task yield) */
    }

    /* 0x03743E..0x037454 re-checks D6 >= 0 and A3+0x5C == 6/11 (unchanged since no yield occurred) */
    if ((uint16_t)r->d[2] > 0x0048u ||                             /* 0x037458..0x03745C cmpi.w #$48,d2 ; bls.b $37470 */
        (int16_t)r->d[3] > 0x0058) {                               /* 0x037470..0x037474 cmpi.w #$58,d3 ; bgt.b $3745e */
        push_long(m, r, 0x00037464u);                              /* 0x03745E jsr $2a770.l */
        if (Kk_02A770(m, r) < 0) {
            return -1;
        }
        wr16(m, a2 + 0x58u, 0u);                                   /* 0x037464 clr.w $58(a2) */
        push_long(m, r, 0x0003746Eu);                              /* 0x037468 jsr $2a8a2.l */
        return 0;                                                  /* exits at 0x02A8A2 (task yield) */
    }

    r->d[0] = set_word(r->d[0], 0x000Au);                          /* 0x037476 move.w #$a,d0 */
    push_long(m, r, 0x00037480u);                                  /* 0x03747A jsr $2a96a.l */
    /* ROM 0x02A96A: store D0.w to A2+0x58, set D1=7, and call 0x02A8A2 (task yield). */
    wr16(m, a2 + 0x58u, (uint16_t)r->d[0]);                        /* 0x02A96A move.w d0,$58(a2) */
    r->d[1] = 0x00000007u;                                         /* 0x02A96E..0x02A970 moveq #$8,d1 ; subq.w #$1,d1 */
    push_long(m, r, 0x0002A97Au);                                  /* 0x02A976 jsr $2a8a2(pc) */
    return 0;                                                      /* exits at 0x02A8A2 (task yield) */
}
