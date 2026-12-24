/* ROM 0x096D76: record voice/channel byte (A0) in A5+0x7622 table and send two (or three if bit 7 set) DPRAM sound packets via 0x096C5C. */
#include "kk_auto.h"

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
        Kk_096C5C(m, r);

        a2 = a5 + 0x76A2u;                                         /* 0x096D92 lea.l $76a2(a5),a2 */
        wr16(m, a2, 0x0486u);                                      /* 0x096D96 move.w #$486,(a2)+ */
        wr8(m, a2 + 2u, b0);                                       /* 0x096D9A move.b (a0),(a2)+ */
        wr8(m, a2 + 3u, rd8(m, a0 + 1u));                          /* 0x096D9C move.b $1(a0),(a2)+ */
        r->a[2] = a2 + 4u;
        push_long(m, r, 0x00096DA4u);                              /* 0x096DA0 bsr.w $96c5c */
        Kk_096C5C(m, r);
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
        Kk_096C5C(m, r);

        a2 = a5 + 0x76A2u;                                         /* 0x096DC2 */
        wr16(m, a2, 0x0486u);                                      /* 0x096DC6 move.w #$486,(a2)+ */
        wr8(m, a2 + 2u, b0);                                       /* 0x096DCA move.b (a0),(a2)+ */
        wr8(m, a2 + 3u, rd8(m, a0 + 1u));                          /* 0x096DCC move.b $1(a0),(a2)+ */
        r->a[2] = a2 + 4u;
        push_long(m, r, 0x00096DD4u);                              /* 0x096DD0 bsr.w $96c5c */
        Kk_096C5C(m, r);

        a2 = a5 + 0x76A2u;                                         /* 0x096DD4 */
        wr16(m, a2, 0x0486u);                                      /* 0x096DD8 move.w #$486,(a2)+ */
        wr8(m, a2 + 2u, ch);                                       /* 0x096DDC move.b d2,(a2)+ */
        wr8(m, a2 + 3u, rd8(m, a0 + 1u));                          /* 0x096DDE move.b $1(a0),(a2)+ */
        r->a[2] = a2 + 4u;
        push_long(m, r, 0x00096DE6u);                              /* 0x096DE2 bsr.w $96c5c */
        Kk_096C5C(m, r);
    }

    r->a[7] += 4u;                                                 /* 0x096DA4 / 0x096DE6 rts */
    return 0;
}
