/* ROM 0x02C2FE: AI branch on opponent state A3+0x1A: check range D2.w and A2+1 bits 1..0 (exiting to 0x02C22E or 0x02C068), or call 0x02AAB8 (which enters 0x02AA22/0x02A8A2 and yields at 0x000A86). */
#include "kk_auto.h"

/* ROM 0x02AAB8: save D0.w/D1.l/D4.l, swap D0, enter 0x02AA22 to set A2+0x58=D0.w and D1=7, then enter 0x02A8A2 to yield at 0x000A86. */
static int sKk_02AAB8_yield(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, (uint16_t)r->d[0]);                            /* 0x02AAB8 move.w d0, -(a7) */
    push_long(m, r, r->d[1]);                                      /* 0x02AABA move.l d1, -(a7) */
    push_long(m, r, r->d[4]);                                      /* 0x02AABC move.l d4, -(a7) */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                   /* 0x02AABE swap d0 */
    push_long(m, r, 0x0002AAC4u);                                  /* 0x02AAC0 jsr $2aa22(pc) */
    wr16(m, r->a[2] + 0x58u, (uint16_t)r->d[0]);                   /* 0x02AA22 move.w d0, $58(a2) */
    r->d[1] = 7u;                                                  /* 0x02AA26 moveq #$8, d1 ; 0x02AA28 subq.w #$1, d1 */
    push_long(m, r, 0x0002AA32u);                                  /* 0x02AA2E jsr $2a8a2(pc) */
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}

int Kk_02C2FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];

    if (rd16(m, a3 + 0x1Au) == 0u) {                               /* 0x02C2FE..0x02C302 tst.w $1a(a3) ; bne.b $2c346 */
        wr8(m, a2 + 0x67u, 0xFBu);                                 /* 0x02C304 move.b #$fb, $67(a2) */
        r->d[0] = 0x00050022u;                                     /* 0x02C30A moveq #$22, d0 ; 0x02C30C ori.l #$50000, d0 */
        r->d[1] = 0x00900030u;                                     /* 0x02C312 move.l #$900030, d1 */
        r->d[4] = 0x00740048u;                                     /* 0x02C318 move.l #$740048, d4 */
        push_long(m, r, 0x0002C324u);                              /* 0x02C31E jsr $2aab8.l */
        return sKk_02AAB8_yield(m, r);
    }

    if ((uint16_t)r->d[2] >= 0x0080u) {                            /* 0x02C346..0x02C34A cmpi.w #$80, d2 ; bcc.w $2c22e */
        r->pc = 0x0002C22Eu;
        return 0;                                                  /* exits to 0x02C22E (stack untouched) */
    }

    {
        uint8_t d0b = (uint8_t)(rd8(m, a2 + 1u) & 0x03u);          /* 0x02C34E..0x02C352 move.b $1(a2), d0 ; andi.b #$3, d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        if (d0b != 0u) {                                           /* 0x02C356 bne.w $2c068 */
            r->pc = 0x0002C068u;
            return 0;                                              /* exits to 0x02C068 (stack untouched) */
        }
    }

    r->d[0] = 0x00060022u;                                         /* 0x02C35A moveq #$22, d0 ; 0x02C35C ori.l #$60000, d0 */
    r->d[1] = 0x00900030u;                                         /* 0x02C362 move.l #$900030, d1 */
    r->d[4] = 0x00740048u;                                         /* 0x02C368 move.l #$740048, d4 */
    push_long(m, r, 0x0002C374u);                                  /* 0x02C36E jsr $2aab8.l */
    return sKk_02AAB8_yield(m, r);
}
