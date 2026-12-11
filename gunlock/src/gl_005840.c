/* ROM 0x005840: ramp palette brightness bits at A5-0x7F16 across 9 yield steps. */
#include "gl_auto.h"

int Gl_005840(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w;
    uint16_t d7w;

    /* 0x005840 movem.l d1/d4-d7,-(a7) */
    push_long(m, r, r->d[7]);
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[1]);

    r->d[7] = 0u;                                        /* 0x005844 moveq #$0,d7 */
    wr8(m, a5 - 0x7F14u, 0xFFu);                         /* 0x005846 st.b -$7f14(a5) */
    d7w = 1u;                                            /* 0x00584A move.w #$1,d7 */
    r->d[7] = set_word(r->d[7], d7w);

    do {
        d1w = d0w;                                       /* 0x00584E move.w d0,d1 */
        r->d[1] = set_word(r->d[1], d1w);
        do {
            uint16_t d5w = rd16(m, a5 - 0x7F2Au);        /* 0x005850 move.w -$7f2a(a5),d5 */
            uint16_t d6w = 3u;                           /* 0x005854 moveq #$3,d6 */
            uint16_t d4w;

            r->d[6] = 3u;
            do {
                d5w = (uint16_t)((d5w << 4) | (d5w >> 12)); /* 0x005856 rol.w #$4,d5 */
                d4w = d5w & 0x000Fu;                     /* 0x005858..00585A */
                if (d4w < 7u)                            /* 0x00585E cmpi.w #$7,d4 ; 0x005862 bcc */
                    d4w = 7u;                            /* 0x005864 moveq #$7,d4 */
                d4w = (uint16_t)(d4w + d7w);             /* 0x005866 add.w d7,d4 */
                if (d4w > 0x000Fu)                       /* 0x005868 cmpi.w #$f,d4 ; 0x00586C bls */
                    d4w = 0x000Fu;                       /* 0x00586E moveq #$f,d4 */
                d5w = (uint16_t)((d5w & 0xFFF0u) + d4w); /* 0x005870..005874 */
                d6w = (uint16_t)(d6w - 1u);              /* 0x005876 dbra d6,$5856 */
            } while (d6w != 0xFFFFu);
            r->d[4] = set_word(r->d[4], d4w);
            r->d[5] = set_word(r->d[5], d5w);
            r->d[6] = set_word(r->d[6], d6w);
            wr16(m, a5 - 0x7F16u, d5w);                  /* 0x00587A move.w d5,-$7f16(a5) */

            push_word(m, r, 1u);                         /* 0x00587E move.w #$1,-(a7) */
            push_long(m, r, 0x00005888u);                /* 0x005882 jsr $14f2.l */
            if (Gl_0014F2(m, r) < 0 || r->pc != 0x00005888u)
                return -1;
            r->a[7] += 2u;                               /* 0x005888 addq.l #$2,a7 */

            if ((int32_t)r->d[7] < 0)                    /* 0x00588A tst.l d7 ; 0x00588C bpl.b $589c */
                return -1;                               /* 0x00588E (no capture reaches it yet, not counted) */

            d1w = (uint16_t)(r->d[1] - 1u);              /* 0x00589C dbra d1,$5850 */
            r->d[1] = set_word(r->d[1], d1w);
        } while (d1w != 0xFFFFu);

        d7w = (uint16_t)(r->d[7] + 1u);                  /* 0x0058A0 addq.w #$1,d7 */
        r->d[7] = set_word(r->d[7], d7w);
        d0w = (uint16_t)r->d[0];
    } while (d7w <= 9u);                                 /* 0x0058A2 cmpi.w #$9,d7 ; 0x0058A6 bls.b $584e */

    /* 0x0058A8 movem.l (a7)+,d1/d4-d7 */
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[4] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[5] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[7] += 4u;                                       /* 0x0058AC rts */
    return 0;
}
