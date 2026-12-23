/* ROM 0x002C34: process the 16 queued copy/palette tasks at A5-0x28C (0x12 bytes per slot). */
#include "kk_auto.h"

static int run_handler(const f3mem_t *m, f3regs_t *r, uint32_t fn)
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

int Kk_002C34(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2w;

    r->a[2] = r->a[5] - 0x028Cu;                                   /* 0x002C34 lea.l -$28c(a5),a2 */
    r->d[2] = 0x0000000Fu;                                         /* 0x002C38 moveq #$f,d2 */
    d2w = 0x000Fu;

    for (;;) {
        r->d[0] = rd32(m, r->a[2]);                                /* 0x002C3A move.l (a2),d0 */
        if (r->d[0] != 0u) {                                       /* 0x002C3C beq.b $2c5e */
            uint16_t delay = rd16(m, r->a[2] + 6u);                /* 0x002C3E tst.w $6(a2) */
            if (delay != 0u) {                                     /* 0x002C42 beq.b $2c4a */
                wr16(m, r->a[2] + 6u, (uint16_t)(delay - 1u));     /* 0x002C44 subq.w #$1,$6(a2) ; 0x002C48 bra.b $2c5e */
            } else {
                r->a[3] = rd32(m, r->a[2] + 0x0Au);                /* 0x002C4A movem.l $a(a2),a3-a4 */
                r->a[4] = rd32(m, r->a[2] + 0x0Eu);
                r->d[3] = set_word(r->d[3], rd16(m, r->a[2] + 8u)); /* 0x002C50 move.w $8(a2),d3 */
                push_long(m, r, 0x002C58u);                        /* 0x002C54 jsr (d0.l) */
                if (run_handler(m, r, r->d[0]) < 0)
                    return -1;
                wr32(m, r->a[2], 0u);                              /* 0x002C58 clr.l (a2) */
                wr16(m, r->a[2] + 4u, 0u);                         /* 0x002C5A clr.w $4(a2) */
            }
        }
        r->a[2] += 0x12u;                                          /* 0x002C5E lea.l $12(a2),a2 */
        d2w = (uint16_t)(d2w - 1u);                                /* 0x002C62 dbra d2,$2c3a */
        if (d2w == 0xFFFFu) {
            break;
        }
    }

    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0xFFFFu;
    r->a[7] += 4u;                                                 /* 0x002C66 rts */
    return 0;
}
