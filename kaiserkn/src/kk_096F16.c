/* ROM 0x096F16: read byte from A0, mask to 7 bits, look up in table at A5+0x7622;
 * if non-zero, copy it into two command buffers (0x0486 and 0x0382) via helper 0x096C5C. */
#include "kk_auto.h"

static void sKk_096C5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = r->a[1];
    uint32_t a2 = a5 + 0x76A2u;
    uint32_t d0, d1;

    r->a[2] = a2;                                   /* 0x096C5C lea.l $76a2(a5),a2 */
    r->d[0] = 0;                                    /* 0x096C60 moveq #$0,d0 */
    d0 = rd8(m, a2); a2 += 1;                      /* 0x096C62 move.b (a2)+,d0 */
    r->d[0] = d0;
    wr8(m, a1 + (r->d[1] & 0xFFFF), d0);           /* 0x096C64 move.b d0,(a1,d1.w) */
    d0 = (d0 - 1) & 0xFFFFFFFF;                    /* 0x096C68 subq.w #$1,d0 */
    r->d[0] = d0;

    /* 0x096C6A bra.b $96C70 -> enter loop at addq */
    do {
        wr8(m, a1 + (r->d[1] & 0xFFFF), rd8(m, a2)); /* 0x096C6C move.b (a2)+,(a1,d1.w) */
        a2 += 1;
        d1 = (r->d[1] + 1) & 0xFFFF;               /* 0x096C70 addq.w #$1,d1 */
        r->d[1] = d1;
        d1 &= 0x3FF;                                /* 0x096C72 andi.w #$3ff,d1 */
        r->d[1] = d1;
        d0 = (d0 - 1) & 0xFFFFFFFF;                /* 0x096C76 dbra d0,$96C6C */
        r->d[0] = d0;
    } while ((int16_t)d0 != -1);
}

int Kk_096F16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t d0, d2;
    uint32_t a2;

    r->d[0] = 0;                                    /* 0x096F16 moveq #$0,d0 */
    d0 = rd8(m, a0);                                /* 0x096F18 move.b (a0),d0 */
    r->d[0] = d0;
    d0 &= 0x7F;                                     /* 0x096F1A andi.b #$7f,d0 */
    r->d[0] = d0;

    a2 = a5 + 0x7622u;                              /* 0x096F1E lea.l $7622(a5),a2 */
    r->a[2] = a2;
    d2 = rd8(m, a2 + d0);                           /* 0x096F22 move.b (a2,d0.w),d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;

    if (d2 == 0) {                                  /* 0x096F26 beq.b $96F4C */
        r->a[7] = r->a[7] + 4u;                    /* 0x096F4C rts */
        return 0;
    }

    wr8(m, a2 + d0, 0);                             /* 0x096F28 clr.b (a2,d0.w) */

    a2 = a5 + 0x76A2u;                              /* 0x096F2C lea.l $76a2(a5),a2 */
    r->a[2] = a2;
    wr16(m, a2, 0x0486); a2 += 2;                  /* 0x096F30 move.w #$486,(a2)+ */
    wr8(m, a2, d2); a2 += 1;                       /* 0x096F34 move.b d2,(a2)+ */
    wr8(m, a2, 0); a2 += 1;                        /* 0x096F36 move.b #$0,(a2)+ */
    r->a[2] = a2;

    push_long(m, r, 0x096F3Eu);                     /* 0x096F3A bsr.w $96C5C */
    sKk_096C5C(m, r);

    a2 = a5 + 0x76A2u;                              /* 0x096F3E lea.l $76a2(a5),a2 */
    r->a[2] = a2;
    wr16(m, a2, 0x0382); a2 += 2;                  /* 0x096F42 move.w #$382,(a2)+ */
    wr8(m, a2, d2); a2 += 1;                       /* 0x096F46 move.b d2,(a2)+ */
    r->a[2] = a2;

    push_long(m, r, 0x096F4Cu);                     /* 0x096F48 bsr.w $96C5C */
    sKk_096C5C(m, r);

    r->a[7] = r->a[7] + 4u;                         /* 0x096F4C rts */
    return 0;
}
