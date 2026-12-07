/* ROM 0x1374D8: 4-frame tick that refreshes a run of panel words from the word
 * at $4(A4) (forward from 0x626230, or backward from 0x6263D0 when A5-0x7EC2 is
 * non-zero), then arms the one-shot panel-object helper 0x137F66. */
#include "ea_auto.h"

/* Set when a callee reached from a helper could not finish: the entry then reports the bail. */
static int ea_callee_bailed;

static void h_137F66(const f3mem_t *m, f3regs_t *r);

/* 0x137F66: unless A5+0x34FE is already set, queue the two hard-coded text
 * records 0x138890 and 0x13889A through the dispatcher at 0x12C348. Clean
 * leaf: it pops its own return address. */
static void h_137F66(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[5] + 0x34FEu) != 0u) {        /* 0x137F66 tst.w ; 0x137F6A beq */
        r->a[7] += 4u;                             /* 0x137F6E rts */
        return;
    }

    push_word(m, r, 0x0001u);                      /* 0x137F70 move.w #1,-(a7) */
    push_word(m, r, 0x0000u);                      /* 0x137F74 */
    push_word(m, r, 0x0080u);                      /* 0x137F78 */
    push_word(m, r, 0x0000u);                      /* 0x137F7C */
    push_word(m, r, 0x001Cu);                      /* 0x137F80 */
    push_word(m, r, 0x0040u);                      /* 0x137F84 */
    push_word(m, r, 0x00A0u);                      /* 0x137F88 */
    push_long(m, r, 0x00138890u);                  /* 0x137F8C move.l #$138890,-(a7) */
    push_long(m, r, 0x00137F98u);                  /* 0x137F92 jsr $12c348 */
    if (Ea_12C348(m, r) != 0) ea_callee_bailed = 1;                               /* pops the return address */
    r->a[7] += 0x12u;                              /* 0x137F98 lea $12(a7),a7 */

    push_word(m, r, 0x0001u);                      /* 0x137F9C */
    push_word(m, r, 0x0000u);                      /* 0x137FA0 */
    push_word(m, r, 0x0000u);                      /* 0x137FA4 */
    push_word(m, r, 0x0000u);                      /* 0x137FA8 */
    push_word(m, r, 0x001Cu);                      /* 0x137FAC */
    push_word(m, r, 0x0060u);                      /* 0x137FB0 */
    push_word(m, r, 0x00A0u);                      /* 0x137FB4 */
    push_long(m, r, 0x0013889Au);                  /* 0x137FB8 move.l #$13889a,-(a7) */
    push_long(m, r, 0x00137FC4u);                  /* 0x137FBE jsr $12c348 */
    if (Ea_12C348(m, r) != 0) ea_callee_bailed = 1;                               /* pops the return address */
    r->a[7] += 0x12u;                              /* 0x137FC4 lea $12(a7),a7 */
    r->a[7] += 4u;                                 /* 0x137FC8 rts */
}

int Ea_1374D8(const f3mem_t *m, f3regs_t *r)
{
    ea_callee_bailed = 0;
    const uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint16_t w;

    w = (uint16_t)(rd16(m, a4) - 1u);              /* 0x1374D8 subq.w #$1,(a4) */
    wr16(m, a4, w);

    if ((int16_t)w <= 0) {                         /* 0x1374DA bgt.w $13751c */
        wr16(m, a4, 0x0004u);                      /* 0x1374DE move.w #$4,(a4) */
        wr16(m, a4 + 4u,                          /* 0x1374E2 addi.w #$10ef,$4(a4) */
             (uint16_t)(rd16(m, a4 + 4u) + 0x10EFu));
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 4u); /* 0x1374E8 move.w $4(a4),d0 */

        if (rd16(m, a5 - 0x7EC2u) == 0u) {         /* 0x1374EC tst.w -$7ec2(a5) */
            a0 = 0x00626230u;                      /* 0x1374F4 lea.l $626230.l,a0 */
            d1 &= 0xFFFF0000u;                     /* 0x1374FA move.w #0,d1 */
            d2 = (d2 & 0xFFFF0000u) | (uint16_t)d0; /* 0x1374FE move.w d0,d2 */
            wr16(m, a0, (uint16_t)d2);             /* 0x137500 move.w d2,(a0)+ */
            a0 += 2u;
            d1 = (d1 & 0xFFFF0000u) | 0xFFFFu;     /* 0x137502 dbra d1 (one pass) */
            /* 0x137506 bra.w $13751c */
        } else {
            a0 = 0x006263D0u;                      /* 0x13750A lea.l $6263d0.l,a0 */
            d1 &= 0xFFFF0000u;                     /* 0x137510 move.w #0,d1 */
            d2 = (d2 & 0xFFFF0000u) | (uint16_t)d0; /* 0x137514 move.w d0,d2 */
            a0 -= 2u;                              /* 0x137516 move.w d2,-(a0) */
            wr16(m, a0, (uint16_t)d2);
            d1 = (d1 & 0xFFFF0000u) | 0xFFFFu;     /* 0x137518 dbra d1 (one pass) */
        }
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;

    push_long(m, r, 0x00137520u);                  /* 0x13751C bsr.w $137f66 */
    h_137F66(m, r);                                /* pops the return address */

    r->a[7] += 4u;                                 /* 0x137520 rts */
    return ea_callee_bailed ? -1 : 0;
}
