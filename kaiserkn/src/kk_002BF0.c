/* ROM 0x002BF0: drain up to 16 queued palette/VRAM DMA tasks in A5-0x28C targeting 0x440000-0x447FFF. */
#include "kk_auto.h"

static int sKk_002BF0_dispatch(const f3mem_t *m, f3regs_t *r, uint32_t fn)
{
    switch (fn) {
    case 0x00002DAAu:
        return Kk_002DAA(m, r);
    case 0x00002DB2u:
        return Kk_002DB2(m, r);
    case 0x00002DBAu:
        return Kk_002DBA(m, r);
    case 0x00002DCEu:
        return Kk_002DCE(m, r);
    case 0x00002DE2u:
        return Kk_002DE2(m, r);
    case 0x00002DECu:
        return Kk_002DEC(m, r);
    case 0x00002DF6u:
        return Kk_002DF6(m, r);
    case 0x00002E06u:
        return Kk_002E06(m, r);
    case 0x00002E18u:
        return Kk_002E18(m, r);
    case 0x00002E28u:
        return Kk_002E28(m, r);
    case 0x00002E3Au:
        return Kk_002E3A(m, r);
    case 0x00002E84u:
        return Kk_002E84(m, r);
    case 0x00002EF4u:
        return Kk_002EF4(m, r);
    case 0x00002F46u:
        return Kk_002F46(m, r);
    default:
        return -1;
    }
}

int Kk_002BF0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2w = 0x000Fu;

    r->a[2] = r->a[5] - 0x028Cu;                                   /* 0x002BF0 lea.l -$28c(a5),a2 */
    r->d[2] = 0x0000000Fu;                                         /* 0x002BF4 moveq #$f,d2 */

    for (;;) {
        uint32_t d0 = rd32(m, r->a[2]);                            /* 0x002BF6 move.l (a2),d0 */
        r->d[0] = d0;
        if (d0 != 0u) {                                            /* 0x002BF8 beq.b $2c2a */
            uint32_t a4;
            uint32_t d1_pre;
            uint16_t delay;

            r->a[3] = rd32(m, r->a[2] + 0x0Au);                    /* 0x002BFA movem.l $a(a2),a3-a4 */
            a4 = rd32(m, r->a[2] + 0x0Eu);
            r->a[4] = a4;
            d1_pre = a4 - 0x00440000u;                             /* 0x002C00..0x002C02 move.l a4,d1 ; subi.l #$440000,d1 */
            r->d[1] = d1_pre - 0x00008000u;                        /* 0x002C08 subi.l #$8000,d1 */
            if (d1_pre < 0x00008000u) {                            /* 0x002C0E bcc.b $2c2a */
                delay = rd16(m, r->a[2] + 6u);                     /* 0x002C10 tst.w $6(a2) */
                if (delay != 0u) {                                 /* 0x002C14 beq.b $2c1c */
                    wr16(m, r->a[2] + 6u, (uint16_t)(delay - 1u)); /* 0x002C16 subq.w #$1,$6(a2) ; 0x002C1A bra.b $2c2a */
                } else {
                    r->d[3] = set_word(r->d[3], rd16(m, r->a[2] + 8u)); /* 0x002C1C move.w $8(a2),d3 */
                    push_long(m, r, 0x00002C24u);                  /* 0x002C20 jsr (d0.l) */
                    if (sKk_002BF0_dispatch(m, r, d0) < 0) {
                        return -1;
                    }
                    wr32(m, r->a[2], 0u);                          /* 0x002C24 clr.l (a2) */
                    wr16(m, r->a[2] + 4u, 0u);                     /* 0x002C26 clr.w $4(a2) */
                }
            }
        }
        r->a[2] += 0x12u;                                          /* 0x002C2A lea.l $12(a2),a2 */
        d2w = (uint16_t)(d2w - 1u);                                /* 0x002C2E dbra d2,$2bf6 */
        if (d2w == 0xFFFFu) {
            r->d[2] = set_word(r->d[2], 0xFFFFu);
            break;
        }
    }

    r->a[7] += 4u;                                                 /* 0x002C32 rts */
    return 0;
}
