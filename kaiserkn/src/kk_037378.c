/* ROM 0x037378: AI mid/far-range decision handler; picks action code 4/5/6 from D2.w, exits to 0x0367D6 when D2>0x90, D3<=0x48, A3+0x3C<0 and D6>=0, otherwise yields to 0x000A86 via 0x02AA50 or 0x02A770 -> 0x02A8A2. */
#include "kk_auto.h"

int Kk_037378(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t d0 = 4u;                                              /* 0x037378 moveq #$4, d0 */
    uint32_t d1;
    uint16_t d2w = (uint16_t)r->d[2];
    int16_t d3s = (int16_t)r->d[3];

    if (d2w > 0x0090u) {                                           /* 0x03737A..0x03737E cmpi.w #$90,d2 ; bls.b $37384 */
        d0 = 5u;                                                   /* 0x037380 moveq #$5, d0 */
        r->d[0] = d0;
        if (d3s <= 0x0048 && (int32_t)rd32(m, a3 + 0x3Cu) < 0) {   /* 0x03738E..0x037398 */
            if ((int32_t)r->d[6] >= 0) {                           /* 0x03739A..0x03739C tst.l d6 ; bpl.w $367d6 */
                return 0;                                          /* exits to 0x0367D6 (stack untouched) */
            }
            if (d2w > 0x0058u && d2w < 0x007Eu) {                  /* 0x0373A0..0x0373AA */
                /* 0x0373AC..0x0373C4 (no capture reaches it yet, not counted) */
                return -1;
            }
            push_long(m, r, 0x000373CEu);                          /* 0x0373C8 jsr $2a770.l */
            if (Kk_02A770(m, r) < 0) {
                return -1;
            }
            wr16(m, a2 + 0x58u, 0x0000u);                          /* 0x0373CE clr.w $58(a2) */
            push_long(m, r, 0x000373D8u);                          /* 0x0373D2 jsr $2a8a2.l */
            push_word(m, r, 0x0001u);                              /* 0x02A8A2 move.w #$1, -(a7) */
            push_long(m, r, 0x0002A8AAu);                          /* 0x02A8A6 jsr $a86.w (frame yield) */
            r->pc = 0x00000A86u;
            return 0;
        }
    } else if (d2w <= 0x0070u) {                                   /* 0x037384..0x037388 cmpi.w #$70,d2 ; bhi.b $373da */
        d0 = 6u;                                                   /* 0x03738A moveq #$6, d0 */
    }

    d0 = (d0 << 16) | 0x0022u;                                     /* 0x0373DA..0x0373DC swap d0 ; move.w #$22, d0 */
    d1 = d0;                                                       /* 0x0373E0 move.l d0, d1 */
    r->d[0] = d0;
    r->d[1] = d1;

    push_long(m, r, 0x000373E6u);                                  /* 0x0373E2 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) {
        return -1;
    }

    d0 = (r->d[0] & 0x00000001u) | d1;                             /* 0x0373E6..0x0373EC andi.l #1,d0 ; or.l d1,d0 */
    d1 = 0x00880054u;                                              /* 0x0373EE move.l #$880054, d1 */
    r->d[0] = d0;
    r->d[1] = d1;

    push_long(m, r, 0x000373FAu);                                  /* 0x0373F4 jsr $2aa50.l */
    push_word(m, r, (uint16_t)d0);                                 /* 0x02AA50 move.w d0, -(a7) */
    push_long(m, r, d1);                                           /* 0x02AA52 move.l d1, -(a7) */
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x02AA54 swap d0 */
    r->d[0] = d0;
    push_long(m, r, 0x0002AA5Au);                                  /* 0x02AA56 jsr $2aa22(pc) */
    wr16(m, a2 + 0x58u, (uint16_t)d0);                             /* 0x02AA22 move.w d0, $58(a2) */
    r->d[1] = 0x00000007u;                                         /* 0x02AA26..0x02AA28 moveq #$8,d1 ; subq.w #1,d1 */
    push_long(m, r, 0x0002AA32u);                                  /* 0x02AA2E jsr $2a8a2(pc) */
    push_word(m, r, 0x0001u);                                      /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w (frame yield) */
    r->pc = 0x00000A86u;
    return 0;
}
