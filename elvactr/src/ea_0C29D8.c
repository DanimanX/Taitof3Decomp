/* ROM 0x0C29D8: probe the "occupied" flags of the object at A4 - if the +0x6A
 * word is zero the +0x36 slot is tested (zero means free), and then the twelve
 * 2-byte entries of the row at A4+0x0E that start at (A4+0x0C - 0x18) are
 * scanned for the d2 bit. Returns 0 when the slot is taken (0x0C28E4), -1 when
 * a scanned entry has the bit set (0x0C28E8), else the last scanned offset. */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

int Ea_0C29D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1, d2;

    /* sne.b sets the byte when Z is CLEAR, i.e. when the word is not zero. */
    d0 = (d0 & 0xFFFFFF00u)                   /* 0x0C29D8 tst.w $6a(a4) ; sne.b d0 */
         | (rd16(m, a4 + 0x006Au) != 0u ? 0xFFu : 0x00u);
    d0 = wset(d0, (uint16_t)(int16_t)(int8_t)(uint8_t)d0);      /* 0x0C29DE ext.w d0 */

    if (rd16(m, a4 + 0x0036u + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 2u) != 0u) {
        r->d[0] = 0u;                                      /* 0x0C28E4 moveq #$0,d0 */
        r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0004u);
        r->a[7] += 4u;                                     /* 0x0C28E6 rts */
        return 0;
    }

    d2 = 0x00000003u;                                      /* 0x0C29E8 moveq #$3,d2 */
    d2 = wset(d2, (uint16_t)(d2 + (uint16_t)d0));          /* 0x0C29EA add.w d0,d2 */
    d1 = 0xFFFFFFE8u;                                      /* 0x0C29EC moveq #$e8,d1 */
    d0 = wset(d0, rd16(m, a4 + 0x000Cu));                  /* 0x0C29EE move.w $c(a4),d0 */
    d0 = wset(d0, (uint16_t)(d0 + d1));                    /* 0x0C29F2 add.w d1,d0 */

    for (;;) {
        uint32_t addr;
        uint8_t bit;

        d0 = wset(d0, (uint16_t)(d0 & 0x001Eu));           /* 0x0C29F4 andi.w #$1e,d0 */
        addr = a4 + 0x000Eu + (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
        bit = (uint8_t)(d2 & 7u);                          /* 0x0C29F8 btst.l d2,$e(a4,d0.w) */
        if ((rd8(m, addr) & (uint8_t)(1u << bit)) != 0u) {
            r->d[0] = 0xFFFFFFFFu;                         /* 0x0C28E8 moveq #$ff,d0 */
            r->d[1] = d1;                                  /* as left by the scan */
            r->d[2] = d2;
            /* X: carry of 0x0C29F2 add.w on the first pass, else clear (0x0C2A02) */
            r->sr = (uint16_t)((r->sr & ~0x001Fu) | 0x0008u |
                               (d1 == 0xFFFFFFE8u && rd16(m, a4 + 0x000Cu) >= 0x0018u
                                    ? 0x0010u : 0u));
            r->a[7] += 4u;                                 /* 0x0C28EA rts */
            return 0;
        }
        d0 = wset(d0, (uint16_t)(d0 + 2u));                /* 0x0C2A00 addq.w #$2,d0 */
        d1 = wset(d1, (uint16_t)(d1 + 2u));                /* 0x0C2A02 addq.w #$2,d1 */
        if ((int16_t)(uint16_t)d1 >= 0)                    /* 0x0C2A04 bmi $c29f4 */
            break;
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->sr = (uint16_t)((r->sr & ~0x001Fu) | ((uint16_t)d1 == 0u ? 0x0015u : 0u));
    r->a[7] += 4u;                                         /* 0x0C2A06 rts */
    return 0;
}
