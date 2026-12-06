/* ROM 0x0B6588: spawn the six "explosion" sparkles of effect object A6.
 *
 *   0B6588  A5+0x6DBA = 0x258
 *   0B658E  spawn #1 (0x0AFC24: 0x28,0xA0,0x108) and when it succeeds set
 *           its +0x2C word to 5
 *   0B65AC  d0 = 5, d6 = 0 ; six spawns from the 0x0B65F8 table (x, y, long
 *           word), each with 0x132 as the type argument; on success the long
 *           goes to +0x2C and the 0x0B670C pointer (d6*4) to +0x28
 *   0B65EC  push 2 then Line-A 0xA010 yield (the capture closes here)
 *
 * Fix (full-register check): the abort capture closes ON 0x0B65EC, so its post
 * SP is still the entry SP; the A010 yield word is not pushed.
 *
 * Fix (stack): d0 (the dbra counter) is mirrored into r->d[0] each pass so the
 * 0x0174B2 save inside 0x0AFC24 stores the right counter word.
 *
 * Each 0x0AFC24 call returns its spawn in A3 and sets carry when the pool is
 * full. */
#include "bb_auto.h"

int Bb_0B6588(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d0, d1, d2, d6;
    uint32_t d3;

    wr16(m, a5 + 0x6DBAu, 0x0258u);            /* 0x0B6588 move.w #$258,$6dba(a5) */
    push_word(m, r, 0x0108u);                  /* 0x0B658E */
    push_word(m, r, 0x00A0u);                  /* 0x0B6592 */
    push_word(m, r, 0x0028u);                  /* 0x0B6596 */
    push_long(m, r, 0x000B65A0u);              /* 0x0B659A jsr $afc24.l */
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x0B65A0 lea $6(a7),a7 */
    if (!(r->sr & 1u))                         /* 0x0B65A4 bcs */
        wr16(m, r->a[3] + 0x2Cu, 5u);          /* 0x0B65A6 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0005u; /* 0x0B65AC move.w #5,d0 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | 0x0000u; /* 0x0B65B0 clr.w d6 */
    d0 = 5u;
    d6 = 0u;

    for (;;) {
        d1 = rd16(m, 0x000B65F8u + (uint32_t)(int32_t)(int16_t)d0 * 8u); /* 0x0B65B2 */
        d2 = rd16(m, 0x000B65FAu + (uint32_t)(int32_t)(int16_t)d0 * 8u); /* 0x0B65B8 */
        d3 = rd32(m, 0x000B65FCu + (uint32_t)(int32_t)(int16_t)d0 * 8u); /* 0x0B65BE */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
        r->d[3] = d3;                          /* 0x0B65BE move.l ... ,d3 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0; /* 0x0B65B2 dbra counter is live in d0 */

        push_word(m, r, 0x0132u);              /* 0x0B65C4 */
        push_word(m, r, d1);                   /* 0x0B65C8 */
        push_word(m, r, d2);                   /* 0x0B65CA */
        push_long(m, r, 0x000B65D2u);          /* 0x0B65CC jsr $afc24.l */
        if (Bb_0AFC24(m, r) < 0)
            return -1;
        r->a[7] += 6u;                         /* 0x0B65D2 lea $6(a7),a7 */
        if (!(r->sr & 1u)) {                   /* 0x0B65D6 bcs */
            wr32(m, r->a[3] + 0x2Cu, d3);      /* 0x0B65D8 */
            a0 = rd32(m, 0x000B670Cu + (uint32_t)(int32_t)(int16_t)d6 * 4u); /* 0x0B65DC */
            r->a[0] = a0;
            wr32(m, r->a[3] + 0x28u, a0);      /* 0x0B65E2 */
        }
        d6 = (uint16_t)(d6 + 1u);              /* 0x0B65E6 addq.w #$1,d6 */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
        d0 = (uint16_t)(d0 - 1u);              /* 0x0B65E8 dbra d0 */
        if (d0 == 0xFFFFu)
            break;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    /* 0x0B65EC move.w #2,-(a7) ; 0x0B65F0 dc.w $a010: the abort capture stops ON
     * 0x0B65EC, before that push, so its post SP is the entry SP: the yield word
     * is not pushed. */
    return 0;
}
