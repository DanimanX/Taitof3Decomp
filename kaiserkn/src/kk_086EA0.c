/* ROM 0x086EA0: check active P1/P2 input bits ($139B/$138E/$138A and $139C/$1390/$138C off A5) masked by 0x700F0, returning 0 or -1 in D0. */
#include "kk_auto.h"

int Kk_086EA0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t d1;

    if (rd8(m, a5 + 0x139Bu) != 0u) {                              /* 0x086EA0..0x086EA4 tst.b $139b(a5) ; beq.b $86ec2 */
        d0 = set_word(d0, rd16(m, a5 + 0x138Eu));                   /* 0x086EA6 move.w $138e(a5),d0 */
        d0 = (d0 << 16) | (d0 >> 16);                               /* 0x086EAA swap d0 */
        d0 = set_word(d0, rd16(m, a5 + 0x138Au));                   /* 0x086EAC move.w $138a(a5),d0 */
        d1 = d0;                                                    /* 0x086EB0 move.l d0,d1 */
        d1 = (d1 >> 8) | (d1 << 24);                                /* 0x086EB2 ror.l #$8,d1 */
        d1 = ~d1;                                                   /* 0x086EB4 not.l d1 */
        d0 |= d1;                                                   /* 0x086EB6 or.l d1,d0 */
        d0 = ~d0;                                                   /* 0x086EB8 not.l d0 */
        d0 &= 0x000700F0u;                                          /* 0x086EBA andi.l #$700f0,d0 */
        r->d[0] = d0;
        r->d[1] = d1;
        if (d0 != 0u) {                                             /* 0x086EC0 bne.b $86ee8 */
            r->d[0] = 0xFFFFFFFFu;                                  /* 0x086EE8 moveq #$ff,d0 */
            r->a[7] += 4u;                                          /* 0x086EEA rts */
            return 0;
        }
    }

    if (rd8(m, a5 + 0x139Cu) != 0u) {                              /* 0x086EC2..0x086EC6 tst.b $139c(a5) ; beq.b $86ee4 */
        d0 = set_word(d0, rd16(m, a5 + 0x1390u));                   /* 0x086EC8 move.w $1390(a5),d0 */
        d0 = (d0 << 16) | (d0 >> 16);                               /* 0x086ECC swap d0 */
        d0 = set_word(d0, rd16(m, a5 + 0x138Cu));                   /* 0x086ECE move.w $138c(a5),d0 */
        d1 = d0;                                                    /* 0x086ED2 move.l d0,d1 */
        d1 = (d1 >> 8) | (d1 << 24);                                /* 0x086ED4 ror.l #$8,d1 */
        d1 = ~d1;                                                   /* 0x086ED6 not.l d1 */
        d0 |= d1;                                                   /* 0x086ED8 or.l d1,d0 */
        d0 = ~d0;                                                   /* 0x086EDA not.l d0 */
        d0 &= 0x000700F0u;                                          /* 0x086EDC andi.l #$700f0,d0 */
        r->d[0] = d0;
        r->d[1] = d1;
        if (d0 != 0u) {                                             /* 0x086EE2 bne.b $86ee8 */
            r->d[0] = 0xFFFFFFFFu;                                  /* 0x086EE8 moveq #$ff,d0 */
            r->a[7] += 4u;                                          /* 0x086EEA rts */
            return 0;
        }
    }

    r->d[0] = 0u;                                                   /* 0x086EE4 moveq #$0,d0 */
    r->a[7] += 4u;                                                  /* 0x086EE6 rts */
    return 0;
}
