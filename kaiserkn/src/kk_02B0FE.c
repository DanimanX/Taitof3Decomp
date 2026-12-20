/* ROM 0x02B0FE: AI close/mid-range decision handler; branches on A3+0x1A, D2.w, and (A2+1)&3, either exiting to 0x02AE64 or yielding to 0x000A86 via 0x02AAB8 / 0x02B03E -> 0x02A8A2. */
#include "kk_auto.h"

/* Helper for 0x02AAB8 entry through 0x02AA22 -> 0x02A8A2 frame yield at 0x02A8A6. */
static void sKk_02AAB8_yield(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d4 = r->d[4];
    uint32_t a2 = r->a[2];
    uint16_t d0w;

    push_word(m, r, (uint16_t)d0);                                 /* 0x02AAB8 move.w d0, -(a7) */
    push_long(m, r, d1);                                           /* 0x02AABA move.l d1, -(a7) */
    push_long(m, r, d4);                                           /* 0x02AABC move.l d4, -(a7) */
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x02AABE swap d0 */
    d0w = (uint16_t)d0;
    r->d[0] = d0;

    push_long(m, r, 0x0002AAC4u);                                  /* 0x02AAC0 jsr $2aa22(pc) */
    wr16(m, a2 + 0x58u, d0w);                                      /* 0x02AA22 move.w d0, $58(a2) */
    r->d[1] = 0x00000007u;                                         /* 0x02AA26..0x02AA28 moveq #$8, d1 ; subq.w #$1, d1 */
    push_long(m, r, 0x0002AA32u);                                  /* 0x02AA2E jsr $2a8a2(pc) */
    push_word(m, r, 0x0001u);                                      /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w (frame yield) */
    r->pc = 0x00000A86u;
}

int Kk_02B0FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];

    if (rd16(m, a3 + 0x1Au) == 0u) {                               /* 0x02B0FE..0x02B102 tst.w $1a(a3) ; bne.w $2b142 */
        r->d[0] = 0x00050022u;                                     /* 0x02B106..0x02B108 moveq #$22,d0 ; ori.l #$50000,d0 */
        r->d[1] = 0x00900030u;                                     /* 0x02B10E move.l #$900030, d1 */
        r->d[4] = 0x00740048u;                                     /* 0x02B114 move.l #$740048, d4 */
        push_long(m, r, 0x0002B120u);                              /* 0x02B11A jsr $2aab8.l */
        sKk_02AAB8_yield(m, r);
        return 0;
    }

    if ((uint16_t)r->d[2] >= 0x0080u) {                            /* 0x02B142..0x02B146 cmpi.w #$80,d2 ; bcc.w $2b03e */
        uint16_t d0w;
        do {
            push_long(m, r, 0x0002B044u);                          /* 0x02B03E jsr $2a770.l */
            if (Kk_02A770(m, r) < 0) {
                return -1;
            }
            push_long(m, r, 0x0002B048u);                          /* 0x02B044 jsr $1ffa.w */
            if (Kk_001FFA(m, r) < 0) {
                return -1;
            }
            d0w = (uint16_t)(r->d[0] & 0x0003u);                   /* 0x02B048 andi.w #$3, d0 */
            r->d[0] = set_word(r->d[0], d0w);
        } while (d0w == 0u);                                       /* 0x02B04C beq.b $2b03e */
        d0w = (uint16_t)(d0w << 3);                                /* 0x02B04E lsl.w #$3, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        push_long(m, r, 0x0002B056u);                              /* 0x02B050 jsr $2ab16.l */
        wr16(m, a2 + 0x58u, 0x0003u);                              /* 0x02AB16 move.w #$3, $58(a2) */
        r->d[1] = set_word(r->d[1], d0w);                          /* 0x02AB48 move.w d0, d1 */
        push_long(m, r, 0x0002AB4Eu);                              /* 0x02AB4A jsr $2a8a2(pc) */
        push_word(m, r, 0x0001u);                                  /* 0x02A8A2 move.w #$1, -(a7) */
        push_long(m, r, 0x0002A8AAu);                              /* 0x02A8A6 jsr $a86.w (frame yield) */
        r->pc = 0x00000A86u;
        return 0;
    }

    {
        uint8_t d0b = (uint8_t)(rd8(m, a2 + 1u) & 0x03u);          /* 0x02B14A..0x02B14E move.b $1(a2),d0 ; andi.b #$3,d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        if (d0b != 0u) {                                           /* 0x02B152 bne.w $2ae64 */
            return 0;                                              /* exits to 0x02AE64 (stack untouched) */
        }
    }

    r->d[0] = 0x00060022u;                                         /* 0x02B156..0x02B158 moveq #$22,d0 ; ori.l #$60000,d0 */
    r->d[1] = 0x00900030u;                                         /* 0x02B15E move.l #$900030, d1 */
    r->d[4] = 0x00740048u;                                         /* 0x02B164 move.l #$740048, d4 */
    push_long(m, r, 0x0002B170u);                                  /* 0x02B16A jsr $2aab8.l */
    sKk_02AAB8_yield(m, r);
    return 0;
}
