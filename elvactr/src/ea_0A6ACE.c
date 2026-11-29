/* ROM 0x0A6ACE: walk the 16-record table at A5-0xA6A (records 0x20 bytes),
 * and for every non-empty record whose words +4 and +8 both lie inside the
 * cmp2.w bounds at A5-0xAE4 / A5-0xAE0 write 0xFFFF to record +0xE.
 *
 *   0A6ACE  lea -$a6a(a5),a0 ; d7 = 0xF
 *   0A6AD6  tst.l (a0) ; beq -> next record
 *   0A6ADA  d0 = word 4(a0) ; cmp2.w -$ae4(a5),d0 ; bcs -> next record
 *   0A6AE2  d1 = word 8(a0) ; cmp2.w -$ae0(a5),d1 ; bcs -> next record
 *   0A6AF2  word 0xE(a0) = 0xFFFF
 *   0A6AF8  a0 += 0x20 ; dbra d7
 *
 * CMP2.W compares signed bounds and sets C when the value is outside them. */
#include "ea_auto.h"

/* cmp2.w (d16,A5),Dn -> C set when Dn is outside the signed bounds at addr. */
static int cmp2_out(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, addr), hi = (int16_t)rd16(m, addr + 2u);
    int16_t c = (int16_t)v;

    if (lo <= hi)
        return c < lo || c > hi;
    return c > hi || c < lo;
}

int Ea_0A6ACE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x0A6Au;                    /* 0x0A6ACE lea -$a6a(a5),a0 */
    uint16_t d7 = 15u;                             /* 0x0A6AD2 move.w #$f,d7 */
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d1 = (uint16_t)r->d[1];

    for (;;) {
        if (rd32(m, a0) != 0u) {                   /* 0x0A6AD6 tst.l (a0) ; beq */
            d0 = rd16(m, a0 + 0x04u);              /* 0x0A6ADA move.w 4(a0),d0 */
            d1 = rd16(m, a0 + 0x08u);              /* 0x0A6ADE move.w 8(a0),d1 */
            if (!cmp2_out(m, a5 - 0x0AE4u, d0)) {  /* 0x0A6AE2 cmp2.w ; 0x0A6AE8 bcs */
                if (!cmp2_out(m, a5 - 0x0AE0u, d1)) /* 0x0A6AEA..0x0A6AF0 */
                    wr16(m, a0 + 0x0Eu, 0xFFFFu);  /* 0x0A6AF2 move.w #$ffff,$e(a0) */
            }
        }
        a0 += 0x20u;                               /* 0x0A6AF8 lea $20(a0),a0 */
        d7 = (uint16_t)(d7 - 1u);                  /* 0x0A6AFC dbra d7 */
        if (d7 == 0xFFFFu)
            break;
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    r->a[0] = a0;
    r->a[7] += 4u;                                 /* rts */
    return 0;
}
