/* ROM 0x096D76: record voice/channel byte (A0) in A5+0x7622 table and send two (or three if bit 7 set) DPRAM sound packets via 0x096C5C. */
#include "kk_auto.h"

/* ROM 0x096C5C: copy length-prefixed packet from A5+0x76A2 into DPRAM ring A1+D1.w. */
static void sKk_096C5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = r->a[1];
    uint32_t a2 = a5 + 0x76A2u;                                    /* 0x096C5C lea.l $76a2(a5),a2 */
    uint32_t d0 = 0u;                                              /* 0x096C60 moveq #$0,d0 */
    uint16_t d0w;
    uint16_t d1w = (uint16_t)r->d[1];

    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a2);                          /* 0x096C62 move.b (a2)+,d0 */
    a2 += 1u;
    wr8(m, (uint32_t)((int32_t)a1 + (int32_t)(int16_t)d1w), (uint8_t)d0); /* 0x096C64 move.b d0,(a1,d1.w) */
    d0w = (uint16_t)((uint16_t)d0 - 1u);                           /* 0x096C68 subq.w #$1,d0 */

    for (;;) {
        d1w = (uint16_t)((d1w + 1u) & 0x03FFu);                    /* 0x096C70..0x096C72 addq.w #$1,d1 ; andi.w #$3ff,d1 */
        d0w = (uint16_t)(d0w - 1u);                                /* 0x096C76 dbra d0,$96c6c */
        if (d0w == 0xFFFFu) {
            break;
        }
        wr8(m, (uint32_t)((int32_t)a1 + (int32_t)(int16_t)d1w), rd8(m, a2)); /* 0x096C6C move.b (a2)+,(a1,d1.w) */
        a2 += 1u;
    }

    r->a[2] = a2;
    r->d[0] = (d0 & 0xFFFF0000u) | d0w;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                                 /* 0x096C7A rts */
}

int Kk_096D76(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a5 = r->a[5];
    uint8_t b0 = rd8(m, a0);                                       /* 0x096D76..0x096D78 moveq #$0,d0 ; move.b (a0),d0 */
    uint32_t a2;

    r->d[0] = (uint32_t)b0;
    if ((b0 & 0x80u) == 0u) {                                      /* 0x096D7A bmi.b $96da6 */
        a2 = a5 + 0x7622u;                                         /* 0x096D7C lea.l $7622(a5),a2 */
        wr8(m, (uint32_t)((int32_t)a2 + (int32_t)(int16_t)(uint16_t)b0), b0); /* 0x096D80 move.b (a0),(a2,d0.w) */

        a2 = a5 + 0x76A2u;                                         /* 0x096D84 lea.l $76a2(a5),a2 */
        wr16(m, a2, 0x0381u);                                      /* 0x096D88 move.w #$381,(a2)+ */
        wr8(m, a2 + 2u, b0);                                       /* 0x096D8C move.b (a0),(a2)+ */
        r->a[2] = a2 + 3u;
        push_long(m, r, 0x00096D92u);                              /* 0x096D8E bsr.w $96c5c */
        sKk_096C5C(m, r);

        a2 = a5 + 0x76A2u;                                         /* 0x096D92 lea.l $76a2(a5),a2 */
        wr16(m, a2, 0x0486u);                                      /* 0x096D96 move.w #$486,(a2)+ */
        wr8(m, a2 + 2u, b0);                                       /* 0x096D9A move.b (a0),(a2)+ */
        wr8(m, a2 + 3u, rd8(m, a0 + 1u));                          /* 0x096D9C move.b $1(a0),(a2)+ */
        r->a[2] = a2 + 4u;
        push_long(m, r, 0x00096DA4u);                              /* 0x096DA0 bsr.w $96c5c */
        sKk_096C5C(m, r);
    } else {
        /* 0x096DA6 (not run in this copy, not counted here: validated in another file) */
        uint8_t ch = (uint8_t)(b0 & 0x7Fu);                        /* 0x096DA6 andi.b #$7f,d0 */
        a2 = a5 + 0x7622u;                                         /* 0x096DAA lea.l $7622(a5),a2 */
        wr8(m, (uint32_t)((int32_t)a2 + (int32_t)(int16_t)(uint16_t)ch), b0); /* 0x096DAE */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | ch;                    /* 0x096DB2 move.b d0,d2 */

        a2 = a5 + 0x76A2u;                                         /* 0x096DB4 */
        wr16(m, a2, 0x0381u);                                      /* 0x096DB8 move.w #$381,(a2)+ */
        wr8(m, a2 + 2u, b0);                                       /* 0x096DBC move.b (a0),(a2)+ */
        r->a[2] = a2 + 3u;
        push_long(m, r, 0x00096DC2u);                              /* 0x096DBE bsr.w $96c5c */
        sKk_096C5C(m, r);

        a2 = a5 + 0x76A2u;                                         /* 0x096DC2 */
        wr16(m, a2, 0x0486u);                                      /* 0x096DC6 move.w #$486,(a2)+ */
        wr8(m, a2 + 2u, b0);                                       /* 0x096DCA move.b (a0),(a2)+ */
        wr8(m, a2 + 3u, rd8(m, a0 + 1u));                          /* 0x096DCC move.b $1(a0),(a2)+ */
        r->a[2] = a2 + 4u;
        push_long(m, r, 0x00096DD4u);                              /* 0x096DD0 bsr.w $96c5c */
        sKk_096C5C(m, r);

        a2 = a5 + 0x76A2u;                                         /* 0x096DD4 */
        wr16(m, a2, 0x0486u);                                      /* 0x096DD8 move.w #$486,(a2)+ */
        wr8(m, a2 + 2u, ch);                                       /* 0x096DDC move.b d2,(a2)+ */
        wr8(m, a2 + 3u, rd8(m, a0 + 1u));                          /* 0x096DDE move.b $1(a0),(a2)+ */
        r->a[2] = a2 + 4u;
        push_long(m, r, 0x00096DE6u);                              /* 0x096DE2 bsr.w $96c5c */
        sKk_096C5C(m, r);
    }

    r->a[7] += 4u;                                                 /* 0x096DA4 / 0x096DE6 rts */
    return 0;
}
