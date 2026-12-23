/* ROM 0x0339D8: check fighter action-table continuation from 0x033976 (A3+0x5A in 0x2F..0x32 or D2.w <= 0x58) and store result in A2+0x138. */
#include "kk_auto.h"

int Kk_0339D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint16_t act = rd16(m, a3 + 0x5Au);
    uint16_t d0w;

    if (act == 0x2Fu || act == 0x30u) {                            /* 0x0339D8..0x0339E8 cmpi.w #$2f/$30,$5a(a3) */
        d0w = 0x000Bu;                                             /* 0x0339EC move.w #$b,d0 */
        goto write_res;                                            /* 0x0339F0 bra.w $338f6 */
    }

    for (;;) {
        uint32_t entry;
        r->a[1] += 6u;                                             /* 0x0338E0 addq.w #$6,a1 */
        if (rd32(m, r->a[1]) == 0xFFFFFFFFu) {                     /* 0x0338E2..0x0338E8 cmpi.l #$ffffffff,(a1) ; bne.w $338c0 */
            wr16(m, a2 + 0x138u, 0u);                              /* 0x0338EC clr.w $138(a2) */
            r->d[0] = set_word(r->d[0], 0xFFFFu);                  /* 0x0338F0 move.w #$ffff,d0 */
            r->a[7] += 4u;                                         /* 0x0338F4 rts */
            return 0;
        }
        if (rd16(m, r->a[1]) != 0xFFFFu) {                         /* 0x0338C0..0x0338C4 cmpi.w #$ffff,(a1) ; bne.w $338ce */
            /* 0x0338CE (not run in this copy, not counted here: validated in another file) */
            d0w = rd16(m, r->a[1]);
            r->d[0] = set_word(r->d[0], d0w);
            if (d0w != rd16(m, a3 + 0x5Cu)) {
                continue;
            }
            d0w = rd16(m, r->a[1] + 4u);
            goto write_res;
        }
        entry = rd32(m, r->a[1] + 2u);                             /* 0x0338C8 movea.l $2(a1),a0 */
        r->a[0] = entry;
        if (entry == 0x000339F4u) {                                /* 0x0338CC jmp (a0) -> 0x0339F4 */
            if (act == 0x31u || act == 0x32u) {                    /* 0x0339F4..0x033A04 cmpi.w #$31/$32,$5a(a3) */
                d0w = 0x0012u;                                     /* 0x033A08 move.w #$12,d0 */
                goto write_res;                                    /* 0x033A0C bra.w $338f6 */
            }
        } else if (entry == 0x00033A10u) {                         /* 0x0338CC jmp (a0) -> 0x033A10 */
            if ((uint16_t)r->d[2] <= 0x0058u) {                    /* 0x033A10..0x033A14 cmpi.w #$58,d2 ; bhi.w $338e0 */
                d0w = 0x000Cu;                                     /* 0x033A18 move.w #$c,d0 */
                goto write_res;                                    /* 0x033A1C bra.w $338f6 */
            }
        } else {
            return -1;                                             /* 0x0338CC other table handler (not counted: impossible, only these two handlers follow in the table) */
        }
    }

write_res:
    wr16(m, a2 + 0x138u, d0w);                                     /* 0x0338F6 move.w d0,$138(a2) */
    r->d[0] = set_word(r->d[0], 0u);                               /* 0x0338FA clr.w d0 */
    r->a[7] += 4u;                                                 /* 0x0338FC rts */
    return 0;
}
