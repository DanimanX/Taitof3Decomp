/* ROM 0x0AACE0: draw active HUD sprite slots at 0x41CEF0 (x8) and 0x41CF70 (x3) via Pb_002A70, then branch to 0x0AA980 or 0x0AA00C. */
#include "pb_auto.h"

int Pb_0AACE0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = 0x0041CEF0u;                      /* 0x0AACE0 lea.l $41cef0.l, a0 */
    uint16_t d0w = 7u;                              /* 0x0AACE6 move.w #$7, d0 */
    uint16_t d1w;
    int rc;

    r->a[0] = a0;
    do {                                            /* 0x0AACEA..0x0AAD16 */
        r->d[0] = set_word(r->d[0], d0w);
        if (rd8(m, a0) != 0u) {                     /* 0x0AACEA..0x0AACEC tst.b (a0) ; beq.b $aad10 */
            push_word(m, r, 0x0000u);               /* 0x0AACEE move.w #$0, -(a7) */
            push_word(m, r, rd16(m, a0 + 2u));      /* 0x0AACF2 move.w $2(a0), -(a7) */
            push_word(m, r, rd16(m, a0 + 0xEu));    /* 0x0AACF6 move.w $e(a0), -(a7) */
            push_word(m, r, rd16(m, a0 + 0xCu));    /* 0x0AACFA move.w $c(a0), -(a7) */
            push_word(m, r, 0x0000u);               /* 0x0AACFE move.w #$0, -(a7) */
            push_long(m, r, rd32(m, a0 + 4u));      /* 0x0AAD02 move.l $4(a0), -(a7) */
            push_long(m, r, 0x000AAD0Cu);           /* 0x0AAD06 jsr $2a70.l */
            if ((rc = Pb_002A70(m, r)) < 0) return rc;
            r->a[7] += 14u;                         /* 0x0AAD0C lea.l $e(a7), a7 */
        }
        a0 += 0x10u;                                /* 0x0AAD10 adda.l #$10, a0 */
        r->a[0] = a0;
    } while (d0w-- != 0u);                          /* 0x0AAD16 dbra d0, $aacea */

    d1w = 0u;                                       /* 0x0AAD1A clr.w d1 */
    a0 = 0x0041CF70u;                               /* 0x0AAD1C lea.l $41cf70.l, a0 */
    d0w = 2u;                                       /* 0x0AAD22 move.w #$2, d0 */
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;

    do {                                            /* 0x0AAD26..0x0AAD5E */
        r->d[0] = set_word(r->d[0], d0w);
        if (rd8(m, a0) != 0u) {                     /* 0x0AAD26..0x0AAD28 tst.b (a0) ; beq.b $aad58 */
            d1w = 1u;                               /* 0x0AAD2A move.w #$1, d1 */
            r->d[1] = set_word(r->d[1], d1w);
            push_long(m, r, r->d[1]);               /* 0x0AAD2E movem.l d1, -(a7) */
            push_word(m, r, 0x0000u);               /* 0x0AAD32 move.w #$0, -(a7) */
            push_word(m, r, rd16(m, a0 + 2u));      /* 0x0AAD36 move.w $2(a0), -(a7) */
            push_word(m, r, rd16(m, a0 + 0xEu));    /* 0x0AAD3A move.w $e(a0), -(a7) */
            push_word(m, r, rd16(m, a0 + 0xCu));    /* 0x0AAD3E move.w $c(a0), -(a7) */
            push_word(m, r, rd16(m, a0 + 0xAu));    /* 0x0AAD42 move.w $a(a0), -(a7) */
            push_long(m, r, rd32(m, a0 + 4u));      /* 0x0AAD46 move.l $4(a0), -(a7) */
            push_long(m, r, 0x000AAD50u);           /* 0x0AAD4A jsr $2a70.l */
            if ((rc = Pb_002A70(m, r)) < 0) return rc;
            r->a[7] += 14u;                         /* 0x0AAD50 lea.l $e(a7), a7 */
            r->d[1] = rd32(m, r->a[7]);             /* 0x0AAD54 movem.l (a7)+, d1 */
            r->a[7] += 4u;
            d1w = (uint16_t)r->d[1];
        }
        a0 += 0x10u;                                /* 0x0AAD58 adda.l #$10, a0 */
        r->a[0] = a0;
    } while (d0w-- != 0u);                          /* 0x0AAD5E dbra d0, $aad26 */

    r->d[0] = set_word(r->d[0], 0xFFFFu);
    r->a[7] = sp;
    /* 0x0AAD62..0x0AAD68 tst.w d1 ; beq.w $aa980 ; bra.w $aa00c: captured with F3_EXIT=0AA00C,0AA980 F3_INJECT_ABORT=1, SP stays at entry_SP */
    return 0;
}
