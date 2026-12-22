/* ROM 0x033896: decrement or reload cooldown A2+0x13A and scan fighter action table (0x033916 or 0x03398C) to select AI reaction ID into A2+0x138 (D0=0 on match, D0=0xFFFF if none). */
#include "kk_auto.h"

int Kk_033896(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t a5 = r->a[5];
    uint16_t cnt = rd16(m, a2 + 0x13Au);
    uint16_t d0w;

    if (cnt == 0u) {                                               /* 0x033896..0x03389A tst.w $13a(a2) ; beq.w $338b8 */
        r->a[1] = 0x00033916u;                                     /* 0x0338B8 lea.l $33916(pc),a1 */
    } else {
        if ((int16_t)cnt < 0) {                                    /* 0x03389E bpl.w $338b2 */
            wr16(m, a2 + 0x13Au, 0u);                              /* 0x0338A2 clr.w $13a(a2) */
            d0w = (uint16_t)(rd16(m, a5 + 0x13BCu) * 2u);          /* 0x0338A6..0x0338AA move.w $13bc(a5),d0 ; add.w d0,d0 */
            r->d[0] = set_word(r->d[0], d0w);
            wr16(m, a2 + 0x13Au,                                   /* 0x0338AC move.w $3390e(pc,d0.w),$13a(a2) */
                 rd16(m, 0x0003390Eu + (uint32_t)(int32_t)(int16_t)d0w));
        }
        r->a[1] = 0x0003398Cu;                                     /* 0x0338B2 lea.l $3398c(pc),a1 ; 0x0338B6 bra.b $338bc */
    }

    wr16(m, a2 + 0x13Au, (uint16_t)(rd16(m, a2 + 0x13Au) - 1u));   /* 0x0338BC subq.w #$1,$13a(a2) */

    for (;;) {
        if (rd16(m, r->a[1]) != 0xFFFFu) {                         /* 0x0338C0..0x0338C4 cmpi.w #$ffff,(a1) ; bne.w $338ce */
            d0w = rd16(m, r->a[1]);                                /* 0x0338CE move.w (a1),d0 */
            r->d[0] = set_word(r->d[0], d0w);
            if (d0w == rd16(m, a3 + 0x5Cu)) {                      /* 0x0338D0..0x0338D4 cmp.w $5c(a3),d0 ; bne.w $338e0 */
                d0w = rd16(m, r->a[1] + 4u);                       /* 0x0338D8 move.w $4(a1),d0 */
                goto write_res;                                    /* 0x0338DC bra.w $338f6 */
            }
        } else {
            uint32_t entry = rd32(m, r->a[1] + 2u);                /* 0x0338C8 movea.l $2(a1),a0 */
            r->a[0] = entry;
            switch (entry) {                                       /* 0x0338CC jmp (a0) */
            case 0x0003399Cu:                                      /* ROM 0x03399C */
                push_long(m, r, 0x000339A2u);                      /* 0x03399C jsr $347fc.l */
                if (Kk_0347FC(m, r) < 0) {
                    return -1;
                }
                if ((int16_t)(uint16_t)r->d[0] < 0) {              /* 0x0339A2 bpl.w $338e0 */
                    d0w = 0x0002u;                                 /* 0x0339A6 move.w #$2,d0 */
                    goto write_res;                                /* 0x0339AA bra.w $338f6 */
                }
                break;

            case 0x000339AEu:                                      /* ROM 0x0339AE */
                if ((int32_t)r->d[6] < 0) {                        /* 0x0339AE..0x0339B2 btst #$1f,d6 ; beq.w $338e0 */
                    d0w = 0x0001u;                                 /* 0x0339B6 move.w #$1,d0 */
                    goto write_res;                                /* 0x0339BA bra.w $338f6 */
                }
                break;

            case 0x000339BEu:                                      /* ROM 0x0339BE */
                if (rd16(m, a3 + 0x58u) == 0x0001u &&              /* 0x0339BE..0x0339CC cmpi.w #$1,$58(a3) ; cmpi.w #$72,d2 */
                    (uint16_t)r->d[2] <= 0x0072u) {
                    d0w = 0x0011u;                                 /* 0x0339D0 move.w #$11,d0 */
                    goto write_res;                                /* 0x0339D4 bra.w $338f6 */
                }
                break;

            case 0x000339D8u:                                      /* ROM 0x0339D8 */
                {
                    uint16_t act = rd16(m, a3 + 0x5Au);
                    if (act == 0x002Fu || act == 0x0030u) {        /* 0x0339D8..0x0339E8 cmpi.w #$2f/$30,$5a(a3) */
                        d0w = 0x000Bu;                             /* 0x0339EC move.w #$b,d0 */
                        goto write_res;                            /* 0x0339F0 bra.w $338f6 */
                    }
                }
                break;

            case 0x000339F4u:                                      /* ROM 0x0339F4 */
                {
                    uint16_t act = rd16(m, a3 + 0x5Au);
                    if (act == 0x0031u || act == 0x0032u) {        /* 0x0339F4..0x033A04 cmpi.w #$31/$32,$5a(a3) */
                        d0w = 0x0012u;                             /* 0x033A08 move.w #$12,d0 */
                        goto write_res;                            /* 0x033A0C bra.w $338f6 */
                    }
                }
                break;

            case 0x00033A10u:                                      /* ROM 0x033A10 */
                if ((uint16_t)r->d[2] <= 0x0058u) {                /* 0x033A10..0x033A14 cmpi.w #$58,d2 ; bhi.w $338e0 */
                    d0w = 0x000Cu;                                 /* 0x033A18 move.w #$c,d0 */
                    goto write_res;                                /* 0x033A1C bra.w $338f6 */
                }
                break;

            default:
                return -1;
            }
        }

        r->a[1] += 6u;                                             /* 0x0338E0 addq.w #$6,a1 */
        if (rd32(m, r->a[1]) == 0xFFFFFFFFu) {                     /* 0x0338E2..0x0338E8 cmpi.l #$ffffffff,(a1) ; bne.w $338c0 */
            wr16(m, a2 + 0x138u, 0u);                              /* 0x0338EC clr.w $138(a2) */
            r->d[0] = set_word(r->d[0], 0xFFFFu);                  /* 0x0338F0 move.w #$ffff,d0 */
            r->a[7] += 4u;                                         /* 0x0338F4 rts */
            return 0;
        }
    }

write_res:
    wr16(m, a2 + 0x138u, d0w);                                     /* 0x0338F6 move.w d0,$138(a2) */
    r->d[0] = set_word(r->d[0], 0u);                               /* 0x0338FA clr.w d0 */
    r->a[7] += 4u;                                                 /* 0x0338FC rts */
    return 0;
}
