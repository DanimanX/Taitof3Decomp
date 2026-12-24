/* ROM 0x0627CC: step timer slot 0 via 0x05E6FA and pack result into D4 (or load 0x0627FC into A2 if byte <= 3). */
#include "kk_auto.h"

int Kk_0627CC(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[0]);                                   /* 0x0627CC movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0u);                            /* 0x0627D0 move.w #$0,d0 */
    push_long(m, r, 0x000627DAu);                               /* 0x0627D4 jsr $5e6fa.l */
    if (Kk_05E67C(m, r) < 0) {                                  /* ROM 0x05E6FA: bra.w $5e67c */
        return -1;
    }

    if ((uint8_t)(r->d[0] & 0xFFu) <= 3u) {                     /* 0x0627DA..0x0627DE cmpi.b #$3,d0 ; bls.w $627f0 */
        r->a[2] = 0x000627FCu;                                  /* 0x0627F0 lea.l $627fc(pc),a2 */
        r->d[4] = 1u;                                           /* 0x0627F4 moveq #$1,d4 */
    } else {
        uint32_t d4 = set_word(r->d[4], (uint16_t)(r->d[0] & 0xFFFFu)); /* 0x0627E2 move.w d0,d4 */
        d4 = (d4 >> 16) | (d4 << 16);                           /* 0x0627E4 swap d4 */
        r->d[4] = set_word(d4, 1u);                             /* 0x0627E6 move.w #$1,d4 */
    }

    r->d[0] = rd32(m, r->a[7]);                                 /* 0x0627EA / 0x0627F6 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                              /* 0x0627EE / 0x0627FA rts */
    return 0;
}
