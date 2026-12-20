/* ROM 0x031276: fighter AI task step: reload the task stack, wait a frame while D6 bit 26 is set, else pick the next branch. */
#include "kk_auto.h"

int Kk_031276(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc != 0x031276u)
        return -1;

    r->a[7] = rd32(m, a2 + 0x122u);                                /* 0x031276 movea.l $122(a2),a7 */
    if (r->d[6] & (1u << 26)) {                                    /* 0x03127A btst.b #$1a,d6 ; beq.w $3128e */
        wr16(m, a2 + 0x58u, 0u);                                   /* 0x031282 */
        push_long(m, r, 0x0003128Cu);                              /* 0x031286 jsr $2a8a2.l */
        push_word(m, r, 1u);                                       /* 0x02A8A2 move.w #$1,-(a7) */
        push_long(m, r, 0x0002A8AAu);                              /* 0x02A8A6 jsr $a86.w */
        r->pc = 0x000A86u;
        return 0;
    }
    wr16(m, a2 + 0x13Bu, 0u);                                      /* 0x03128E */
    push_long(m, r, 0x00031298u);                                  /* 0x031292 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[0] == 0u)                                   /* 0x031298 beq.w $30fbc */
        r->pc = 0x030FBCu;
    else if ((uint16_t)r->d[2] > 0x70u)                            /* 0x03129C ; bhi.w $30fbc */
        r->pc = 0x030FBCu;
    else if (!(r->d[6] & (1u << 31)))                              /* 0x0312A4 btst.b #$1f,d6 ; beq.w $32c3a */
        r->pc = 0x032C3Au;
    else if ((uint16_t)r->d[2] > 0x58u)                            /* 0x0312AC ; bhi.w $32c3a */
        r->pc = 0x032C3Au;
    else
        r->pc = 0x0336B6u;                                         /* 0x0312B4 bra.w $336b6 */
    return 0;
}
