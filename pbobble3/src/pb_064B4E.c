/* ROM 0x064B4E: add table-indexed score bonus for object A4 to P1/P2 score state unless A0+0x10 bit 5 is set. */
#include "pb_auto.h"

int Pb_064B4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d0w, d1w;

    r->a[7] = save_sp;                              /* 0x064B4E movem.l d0-d1/a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[1]);

    a1 = a5 - 0x073Eu;                              /* 0x064B52 lea.l -$73e(a5), a1 */
    if ((rd8(m, a0 + 0x0010u) & 0x20u) == 0u) {     /* 0x064B56..0x064B5C btst.b #$5, $10(a0) ; bne.b $64bca */
        /* 0x064B5E..0x064BC6: (no capture reaches it yet, not counted) */
        if ((rd8(m, a0 + 0x0010u) & 0x08u) != 0u) { /* 0x064B5E..0x064B64 (no capture reaches it yet, not counted) */
            a1 = a5 + 0x019Eu;                      /* 0x064B66 (no capture reaches it yet, not counted) */
        }
        r->a[1] = a1;

        d0w = rd16(m, a4 + 0x005Au);                /* 0x064B6A (no capture reaches it yet, not counted) */
        r->d[0] = set_word(r->d[0], d0w);
        if ((rd8(m, a4 + 0x005Fu) & 0x02u) != 0u) { /* 0x064B6E..0x064B74 bftst $5e(a4){14:1} ; beq.b $64b80 (no capture reaches it yet, not counted) */
            d1w = rd16(m, 0x00064C20u + (uint32_t)((int32_t)(int16_t)d0w * 2)); /* 0x064B76 (no capture reaches it yet, not counted) */
        } else {
            d1w = rd16(m, 0x00064BD0u + (uint32_t)((int32_t)(int16_t)d0w * 2)); /* 0x064B80 (no capture reaches it yet, not counted) */
        }
        r->d[1] = set_word(r->d[1], d1w);

        push_long(m, r, a0);                        /* 0x064B88 movem.l a0, -(a7) (no capture reaches it yet, not counted) */
        d0w = rd16(m, a4 + 0x004Au);                /* 0x064B8C (no capture reaches it yet, not counted) */
        r->d[0] = set_word(r->d[0], d0w);
        push_long(m, r, 0x00064B96u);               /* 0x064B90 jsr $150ea8.l: ROM data (0001 000A 00FC...), not code (no capture reaches it yet, not counted) */
        return -1;

        /* 0x064B96..0x064BC6 unreachable past 0x064B90 data call:
         * movem.l (a7)+, a0 ; beq.b $64b9e ; lsl.w #1, d1 ;
         * btst.b #7, $10(a0) ; bne.b $64bc4 ; lsl.w #1, d1 ;
         * move.w d1, -$60be(a5) ; move.w $46(a4), -$60c4(a5) ;
         * move.w $4a(a4), -$60c2(a5) ; move.w #$93, -$60c0(a5) ;
         * jsr $3a3a.l (ROM data) ; ext.l d1 ; add.l d1, $62(a1) */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x064BCA movem.l (a7)+, d0-d1/a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[1] = rd32(m, save_sp + 8u);
    r->a[7] = sp + 4u;                              /* 0x064BCE rts */
    return 0;
}
