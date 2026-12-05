/* ROM 0x09D6FC: build the three "big sprite" entries (0x20 bytes each, from
 * A5-0x6BB8) of this task from the level's background pointers: the first is
 * fixed art 0x1142, and slots 2 and 3 exist (and pick their graphics record
 * from the long table at 0x09DABA) only when the two level-index bytes
 * A5-0x3280/A5-0x3281 are 2. Ends by pushing the yield argument; the Line-A
 * 0xA010 at 0x09D7F2 is outside the captured function. */
#include "bb_auto.h"

int Bb_09D6FC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6;

    r->a[0] = 0x0004B5E2u;                     /* 0x09D6FC movea.l #$4b5e2,a0 */
    push_long(m, r, 0x0009D708u);              /* 0x09D702 jsr 0x00CFE6 */
    if (Bb_00CFE6(m, r) < 0)
        return -1;
    a6 = a5 - 0x6BB8u;                         /* 0x09D708 lea -$6bb8(a5),a6 */
    wr8(m, a6 + 0u, 0x84u);                    /* 0x09D710 move.b #$84,(a6) */
    wr16(m, a6 + 0x10u, 0u);                   /* 0x09D714 */
    wr16(m, a6 + 6u, 0u);                      /* 0x09D71A */
    wr16(m, a6 + 0xAu, 0u);                    /* 0x09D720 */
    wr16(m, a6 + 4u, 0x1142u);                 /* 0x09D726 */
    wr8(m, a6 + 0xEu, 0u);                     /* 0x09D72C */
    wr16(m, a6 + 0x12u, 0u);                   /* 0x09D732 */
    a6 += 0x20u;                               /* 0x09D738 adda.w #$20,a6 */
    wr8(m, a6 + 0u, 0u);                       /* 0x09D73C move.b #$0,(a6) */
    if (rd8(m, a5 - 0x3280u) == 2u) {          /* 0x09D740 cmpi.b #$2,-$3280(a5) */
        wr8(m, a6 + 0u, 0x84u);                /* 0x09D74C */
        wr16(m, a6 + 0x10u, 0u);               /* 0x09D750 */
        wr16(m, a6 + 0x3Cu, 0x0050u);          /* 0x09D756 */
        wr16(m, a6 + 0x3Eu, 0x0080u);          /* 0x09D75C */
        wr16(m, a6 + 4u, 0u);                  /* 0x09D762 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x364Au); /* 0x09D768 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) |      /* 0x09D770 add.w -$c9ae(a5),d0 */
                  (uint16_t)((r->d[0] & 0xFFFFu) + rd16(m, a5 - 0x3652u));
        wr8(m, a6 + 0xEu, 0x40u);              /* 0x09D778 */
        wr32(m, a6 + 0x38u,                    /* 0x09D77E move.l (0x9daba,a0,d0.w*4),$38(a6) */
             rd32(m, 0x09DABAu +
                  (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 4u));
        wr16(m, a6 + 0x36u, 0u);               /* 0x09D788 */
        wr16(m, a6 + 0x12u, 0u);               /* 0x09D78E */
    }
    a6 += 0x20u;                               /* 0x09D794 adda.w #$20,a6 */
    wr8(m, a6 + 0u, 0u);                       /* 0x09D798 move.b #$0,(a6) */
    if (rd8(m, a5 - 0x327Fu) == 2u) {          /* 0x09D79C cmpi.b #$2,-$3281(a5) */
        wr8(m, a6 + 0u, 0x84u);                /* 0x09D7A8 */
        wr16(m, a6 + 0x10u, 0u);               /* 0x09D7AC */
        wr16(m, a6 + 0x3Cu, 0x00F0u);          /* 0x09D7B2 */
        wr16(m, a6 + 0x3Eu, 0x0080u);          /* 0x09D7B8 */
        wr16(m, a6 + 4u, 0u);                  /* 0x09D7BE */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x35CAu); /* 0x09D7C4 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) |      /* 0x09D7CC add.w -$ca2e(a5),d0 */
                  (uint16_t)((r->d[0] & 0xFFFFu) + rd16(m, a5 - 0x35D2u));
        wr8(m, a6 + 0xEu, 0x44u);              /* 0x09D7D4 */
        wr32(m, a6 + 0x38u,                    /* 0x09D7DA move.l $2de(a16,d0.w*4),$38(a6) */
             rd32(m, 0x09DABAu +
                  (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 4u));
        wr16(m, a6 + 0x36u, 0u);               /* 0x09D7E2 */
        wr16(m, a6 + 0x12u, 0u);               /* 0x09D7E8 */
    }
    r->a[6] = a6;
    push_word(m, r, 0x0001u);                  /* 0x09D7EE move.w #$1,-(a7) */
    return 0;                                  /* capture post = 0x09D7F2 */
}
