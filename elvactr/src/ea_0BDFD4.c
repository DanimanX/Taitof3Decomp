/* ROM 0x0BDFD4: second half of an object-loop iteration (the 0x0BDF3C walker
 * reaches it for records whose +0x16 word is non-negative). It copies that
 * word into D1, clears the D1-th bit of the 12-byte bitmap at A5-0x84E
 * (`bfclr -$84e(a5){D1:1}`: register-offset bit field, bit D1>>3 of the byte
 * and bit D1&7 counted from its MSB), calls the record's +4 handler through
 * D0, then pops the walker's D7/A4. The capture stops at the loop's dbra, so
 * the call is the slot-pop boundary. */
#include "ea_auto.h"

int Ea_0BDFD4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4], d1, off, addr;

    d1 = set_word(0u, rd16(m, a4 + 0x0016u));      /* 0x0BDFD4 moveq #$0,d1 ; 0x0BDFD6 */
    r->d[1] = d1;

    /* 0x0BDFDA bfclr -$84e(a5){D1:1}: the 0x0841 extension word has bit 11 set
     * (register offset), so the field starts D1 bits into the bitmap and is
     * one bit wide. */
    off = d1;
    addr = r->a[5] - 0x084Eu + (off >> 3);
    wr8(m, addr, (uint8_t)(rd8(m, addr) & (uint8_t)~(0x80u >> (off & 7u))));

    switch (r->d[0]) {                             /* 0x0BDFE0 jsr (d0.l) */
    case 0x001358B4u:                              /* bare rts (captured target) */
        break;
    case 0x000CFB96u:
        push_long(m, r, 0x000BDFE4u);
        (void)Ea_0CFB96(m, r);
        break;
    case 0x000CFE4Eu:
        push_long(m, r, 0x000BDFE4u);
        if (Ea_0CFE4E(m, r) != 0) return -1;
        break;
    default:
        return -1;
    }

    /* 0x0BDFE4 movem.l (a7)+,d7/a4 */
    r->d[7] = rd32(m, sp + 0u);
    r->a[4] = rd32(m, sp + 4u);
    r->a[7] = sp + 8u;
    return 0;                                      /* post taken at 0x0BE000 dbra */
}
