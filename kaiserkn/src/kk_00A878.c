/* ROM 0x00A878: render "CREDIT XX" or "  ENJOY  " text into tile RAM at 0x61C104..0x61C116.
 * ROM 0x00A8C8: Ghidra's separate entry for the rts after the inline string of the jsr $22b2 at 0x00A8BC inside this routine (covered by this translation).
 */
#include "kk_auto.h"

/* ROM 0x0022B2: write inline NUL-terminated string after JSR backwards as 16-bit tiles from A0, advance return PC. */
static void sKk_0022B2(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t a1 = ret_pc;                                          /* 0x0022B2 movea.l (a7),a1 */
    uint32_t d6 = r->d[6];
    uint8_t ch;

    push_long(m, r, ret_pc);
    for (;;) {
        ch = rd8(m, a1);                                           /* 0x0022B4 move.b (a1)+,d6 */
        a1 += 1u;
        d6 = (d6 & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                                            /* 0x0022B6 beq.b $22bc */
            break;
        }
        r->a[0] -= 2u;                                             /* 0x0022B8 move.w d6,-(a0) */
        wr16(m, r->a[0], (uint16_t)d6);
    }

    {
        uint32_t tmp = a1;                                         /* 0x0022BC exg.l d6,a1 */
        a1 = d6;
        d6 = (tmp + 1u) & ~1u;                                     /* 0x0022BE..0x0022C0 */
        wr32(m, r->a[7], d6);                                      /* 0x0022C4 move.l d6,(a7) */
        tmp = a1;                                                  /* 0x0022C6 exg.l d6,a1 */
        a1 = d6;
        d6 = tmp;
    }

    r->d[6] = d6;
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x0022C8 rts */
}

/* ROM 0x00233C / 0x002344: divide D4 by D7.w (if emit_div != 0) and write one decimal tile backwards to -(A0). */
static void sKk_00233C(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc,
                       uint32_t *d4, uint16_t *d5_w, uint16_t d7_w, int do_div)
{
    push_long(m, r, ret_pc);
    if (do_div) {
        uint16_t q = (uint16_t)(*d4 / d7_w);                       /* 0x00233C divu.w d7,d4 */
        uint16_t rem = (uint16_t)(*d4 % d7_w);
        *d4 = ((uint32_t)rem << 16) | q;
        if (q == 0u) {                                             /* 0x00233E bne.b $2344 */
            r->d[6] = (r->d[6] & 0xFFFFFF00u) | (*d5_w & 0xFFu);   /* 0x002340 move.b d5,d6 */
            goto write_tile;                                       /* 0x002342 bra.b $234c */
        }
    }
    *d5_w = 0x0030u;                                               /* 0x002344 move.w #$30,d5 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (*d4 & 0xFFu);             /* 0x002348 move.b d4,d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[6] + *d5_w); /* 0x00234A add.w d5,d6 */

write_tile:
    r->a[0] -= 2u;                                                 /* 0x00234C move.w d6,-(a0) */
    wr16(m, r->a[0], (uint16_t)r->d[6]);
    *d4 = (uint32_t)(int32_t)(int16_t)(*d4 >> 16);                 /* 0x00234E swap d4 ; 0x002350 ext.l d4 */
    r->a[7] += 4u;                                                 /* 0x002352 rts */
}

/* ROM 0x0022F8: format low byte of D0 as 3 right-aligned decimal tiles ending at A0. */
static void sKk_0022F8(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sp;
    uint32_t d4;
    uint16_t d5_w;

    push_long(m, r, ret_pc);
    sp = r->a[7];
    r->a[7] = sp - 16u;                                            /* 0x0022F8 movem.l d4-d7,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[4]);
    wr32(m, r->a[7] + 4u, r->d[5]);
    wr32(m, r->a[7] + 8u, r->d[6]);
    wr32(m, r->a[7] + 12u, r->d[7]);

    d4 = r->d[0] & 0xFFu;                                          /* 0x0022FC..0x0022FE */
    d5_w = 0x0020u;                                                /* 0x002304 move.w #$20,d5 */

    sKk_00233C(m, r, 0x00002330u, &d4, &d5_w, 100u, 1);            /* 0x00232C..0x00232E */
    sKk_00233C(m, r, 0x00002334u, &d4, &d5_w, 10u, 1);             /* 0x002330..0x002332 */
    sKk_00233C(m, r, 0x00002336u, &d4, &d5_w, 0u, 0);              /* 0x002334 */

    r->d[4] = rd32(m, r->a[7] + 0u);                               /* 0x002336 movem.l (a7)+,d4-d7 */
    r->d[5] = rd32(m, r->a[7] + 4u);
    r->d[6] = rd32(m, r->a[7] + 8u);
    r->d[7] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                                             /* 0x00233A rts */
}

int Kk_00A878(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0_w;
    uint8_t d1_b;

    if (r->pc != 0x00A882u &&                                      /* 0x00A882: the path of region 2 (ROM word 0x1FFFFE == 2) */
        rd16(m, 0x001FFFFEu) != 2u) {                              /* 0x00A878..0x00A880 */
        goto show_credit;
    }
    d1_b = rd8(m, a5 + 0x139Eu);                                   /* 0x00A882 move.b $139e(a5),d1 */
    d1_b = (uint8_t)(d1_b + rd8(m, a5 + 0x13A0u));                 /* 0x00A886 add.b $13a0(a5),d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1_b;
    if (d1_b == 0u) {                                              /* 0x00A88A beq.b $a8a4 */
        goto show_credit;
    }
    if (rd8(m, a5 + 0x13CFu) == 0u) {                              /* 0x00A88C..0x00A890 */
        goto show_credit;
    }
    if (rd16(m, a5 - 0x1E8Cu) != 0u) {                             /* 0x00A892..0x00A896 */
        goto show_enjoy;
    }
    d0_w = rd16(m, a5 - 0x1E4Cu);                                  /* 0x00A898 move.w -$1e4c(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0_w;
    if (d0_w == 0u) {                                              /* 0x00A89C beq.b $a8a4 */
        goto show_credit;
    }
    {
        uint16_t orig = d0_w;
        uint16_t sub = rd16(m, a5 - 0x1E68u);
        d0_w = (uint16_t)(orig - sub);                             /* 0x00A89E sub.w -$1e68(a5),d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0_w;
        if ((int16_t)orig <= (int16_t)sub) {                       /* 0x00A8A2 ble.b $a8ca */
            goto show_enjoy;
        }
    }

show_credit:
    r->d[6] = (r->d[6] & 0xFFFF0000u) | 0x8900u;                   /* 0x00A8A4 move.w #$8900,d6 */
    r->a[0] = 0x0061C10Au;                                         /* 0x00A8A8 lea.l $61c10a.l,a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x1E8Cu);     /* 0x00A8AE move.w -$1e8c(a5),d0 */
    sKk_0022F8(m, r, 0x0000A8B6u);                                 /* 0x00A8B2 jsr $22f8.w */
    r->a[0] = 0x0061C116u;                                         /* 0x00A8B6 lea.l $61c116.l,a0 */
    sKk_0022B2(m, r, 0x0000A8C0u);                                 /* 0x00A8BC jsr $22b2.w */
    /* DATA 0x00A8C0-0x00A8C7: "CREDIT ", the string that 0x0022B2 reads after its return address */
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                                 /* 0x00A8C8 rts */
    return 0;

show_enjoy:
    r->d[6] = (r->d[6] & 0xFFFF0000u) | 0x8900u;                   /* 0x00A8CA move.w #$8900,d6 */
    r->a[0] = 0x0061C116u;                                         /* 0x00A8CE lea.l $61c116.l,a0 */
    sKk_0022B2(m, r, 0x0000A8D8u);                                 /* 0x00A8D4 jsr $22b2.w */
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                                 /* 0x00A8E2 rts */
    return 0;
}
