/* ROM 0x08D678: coin/dip check - mode byte at 0x404B11 & 3 vs the two flags at 0x4022E6/0x4022E8; charges the word at A4+0x244 by 0x708 (or 0xE10) and returns D0=1, else returns D0=0. */
#include "gl_auto.h"

int Gl_08D678(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint8_t  b;
    int      charge = 0;
    uint16_t amount = 0;

    /* 0x08D678 move.b -$34ef(a5),d0  ->  byte at 0x404B11, zero-extended into D0 */
    d0 = rd8(m, a5 - 0x34EFu);

    /* 0x08D67C andi.b #$3,d0  ->  byte op: only the low byte of D0 changes */
    d0 = (d0 & 0xFFFFFF00u) | (d0 & 0x03u);

    /* 0x08D680 tst.b -$5d1a(a5) ; 0x08D684 sne.b d1  ->  flag byte at 0x4022E6 */
    b = rd8(m, a5 - 0x5D1Au);
    d1 = (d1 & 0xFFFFFF00u) | (b != 0u ? 1u : 0u);

    /* 0x08D686 tst.b -$5d18(a5) ; 0x08D68A sne.b d2  ->  flag byte at 0x4022E8 */
    b = rd8(m, a5 - 0x5D18u);
    d2 = (d2 & 0xFFFFFF00u) | (b != 0u ? 1u : 0u);

    /* 0x08D68C cmp.b d1,d2 ; 0x08D68E bne.b 0x08D6A0 */
    if ((d1 & 0xFFu) != (d2 & 0xFFu)) {
        /* 0x08D6A0 tst.b d0 ; 0x08D6A2 beq.b 0x08D6B0 */
        if ((d0 & 0xFFu) == 0u) {
            charge = 1; amount = 0x0E10u;          /* 0x08D6B0 */
        } else {
            charge = 0;                            /* 0x08D6A4 moveq #$0,d0 */
        }
    } else {
        /* 0x08D690 tst.b d1 ; 0x08D692 beq.b 0x08D6A4 */
        if ((d1 & 0xFFu) == 0u) {
            charge = 0;
        } else if ((d0 & 0xFFu) == 3u) {
            /* 0x08D694 cmpi.b #$3,d0 ; 0x08D698 beq.b 0x08D6A4 */
            charge = 0;
        } else if ((d0 & 0xFFu) == 0u) {
            /* 0x08D69A tst.b d0 ; 0x08D69C beq.b 0x08D6B0 */
            charge = 1; amount = 0x0E10u;
        } else {
            /* 0x08D69E bra.b 0x08D6A8 */
            charge = 1; amount = 0x0708u;
        }
    }

    if (charge) {
        /* 0x08D6A8 subi.w #$708,$244(a4)  /  0x08D6B0 subi.w #$e10,$244(a4) */
        wr16(m, a4 + 0x0244u, (uint16_t)(rd16(m, a4 + 0x0244u) - amount));
        r->d[0] = 1u;                              /* 0x08D6B6 moveq #$1,d0 */
    } else {
        r->d[0] = 0u;                              /* 0x08D6A4 moveq #$0,d0 */
    }

    r->d[1] = d1;                                  /* the sne.b results are kept */
    r->d[2] = d2;

    r->a[7] = sp + 4u;                             /* 0x08D6A6/0x08D6B8 rts pops the caller's PC */
    return 0;
}
