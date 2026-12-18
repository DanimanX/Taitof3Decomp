/* ROM 0x025454: draw 13-column player 2 health/meter bar into tile RAM (0x61CD88..0x61CDA0) from D4.w value, A4+0x60 health, and D6 bit 2 flash flag. */
#include "kk_auto.h"

int Kk_025454(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x0061CD88u;                                     /* 0x025454 lea.l $61cd88.l,a0 */
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0];
    uint32_t d2 = r->d[2];
    uint32_t d6 = r->d[6];
    uint16_t d4w = (uint16_t)r->d[4];
    uint16_t d0w, d2w, d7w, pal;

    d2w = 0x005Eu;                                                 /* 0x02545A move.w #$5e,d2 */
    d2 = set_word(d2, d2w);
    d0w = (uint16_t)(d4w - d2w);                                   /* 0x02545E..0x025460 move.w d4,d0 ; sub.w d2,d0 */
    if ((int16_t)d4w < (int16_t)d2w) {                             /* 0x025462 bge.b $25466 */
        d0 = 0u;                                                   /* 0x025464 moveq #$0,d0 */
        d0w = 0u;
    } else {
        d0 = set_word(d0, d0w);
    }
    d0w = (uint16_t)(d0w + 0x00A0u);                               /* 0x025466 addi.w #$a0,d0 */
    pal = ((int16_t)rd16(m, a4 + 0x60u) <= 0x0022 && (d6 & 4u) != 0u)
          ? 0x9200u : 0x9000u;                                     /* 0x02546A..0x025476 */
    d0w |= pal;                                                    /* 0x025478/0x025488 ori.w #$9000/$9200,d0 */
    wr16(m, a0, d0w);                                              /* 0x02547C/0x02548C move.w d0,(a0) */
    d0w = (uint16_t)(d0w + 0x0010u);                               /* 0x02547E/0x02548E addi.w #$10,d0 */
    wr16(m, a0 - 0x80u, d0w);                                      /* 0x025482/0x025492 move.w d0,-$80(a0) */
    d0 = set_word(d0, d0w);
    a0 += 2u;                                                      /* 0x025496 lea.l $2(a0),a0 */

    d2w = 0x0056u;                                                 /* 0x02549A move.w #$56,d2 */
    d2 = set_word(d2, d2w);
    d7w = 10u;                                                     /* 0x02549E moveq #$a,d7 */
    for (;;) {
        d0w = (uint16_t)(d4w - d2w);                               /* 0x0254A0..0x0254A2 move.w d4,d0 ; sub.w d2,d0 */
        if ((int16_t)d0w > 8) {                                    /* 0x0254A4..0x0254A8 cmpi.w #8,d0 ; ble.b $254ae */
            d0 = 8u;                                               /* 0x0254AA moveq #$8,d0 */
            d0w = 8u;
        } else if ((int16_t)d0w < 0) {                             /* 0x0254AE..0x0254B0 tst.w d0 ; bpl.b $254b4 */
            d0 = 0u;                                               /* 0x0254B2 moveq #$0,d0 */
            d0w = 0u;
        } else {
            d0 = set_word(d0, d0w);
        }
        d0w = (uint16_t)(d0w + 0x0080u);                           /* 0x0254B4 addi.w #$80,d0 */
        pal = ((int16_t)rd16(m, a4 + 0x60u) <= 0x0022 && (d6 & 4u) != 0u)
              ? 0x9200u : 0x9000u;                                 /* 0x0254B8..0x0254C4 */
        d0w |= pal;                                                /* 0x0254C6/0x0254DC ori.w #$9000/$9200,d0 */
        wr16(m, a0, d0w);                                          /* 0x0254CA/0x0254E0 move.w d0,(a0) */
        d0w = (uint16_t)(d0w + 0x0010u);                           /* 0x0254CC/0x0254E2 addi.w #$10,d0 */
        wr16(m, a0 - 0x80u, d0w);                                  /* 0x0254D0/0x0254E6 move.w d0,-$80(a0) */
        d0 = set_word(d0, d0w);

        d2w = (uint16_t)(d2w - 8u);                                /* 0x0254D4/0x0254EA subq.w #8,d2 */
        if ((int16_t)d2w < 0) {                                    /* 0x0254D6/0x0254EC bpl.b $254f0 */
            d2 = 0u;                                               /* 0x0254D8/0x0254EE moveq #$0,d2 */
            d2w = 0u;
        } else {
            d2 = set_word(d2, d2w);
        }
        a0 += 2u;                                                  /* 0x0254F0 lea.l $2(a0),a0 */
        d7w = (uint16_t)(d7w - 1u);                                /* 0x0254F4 dbra d7,$254a0 */
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    d0w = d4w;                                                     /* 0x0254F8 move.w d4,d0 */
    if ((int16_t)d0w < 0) {                                        /* 0x0254FA bpl.b $25500 */
        d0 = 0u;                                                   /* 0x0254FC moveq #$0,d0 */
        d0w = 0u;
    } else if ((int16_t)d0w > 6) {                                 /* 0x025500..0x025504 cmpi.w #6,d0 ; ble.b $25508 */
        d0 = 6u;                                                   /* 0x025506 moveq #$6,d0 */
        d0w = 6u;
    } else {
        d0 = set_word(d0, d0w);
    }
    d0w = (uint16_t)(d0w + 0x00A7u);                               /* 0x025508 addi.w #$a7,d0 */
    pal = ((int16_t)rd16(m, a4 + 0x60u) <= 0x0022 && (d6 & 4u) != 0u)
          ? 0x9200u : 0x9000u;                                     /* 0x02550C..0x025518 */
    d0w |= pal;                                                    /* 0x02551A/0x02552A ori.w #$9000/$9200,d0 */
    wr16(m, a0, d0w);                                              /* 0x02551E/0x02552E move.w d0,(a0) */
    d0w = (uint16_t)(d0w + 0x0010u);                               /* 0x025520/0x025530 addi.w #$10,d0 */
    wr16(m, a0 - 0x80u, d0w);                                      /* 0x025524/0x025534 move.w d0,-$80(a0) */

    r->d[0] = set_word(d0, d0w);
    r->d[2] = d2;
    r->d[7] = set_word(r->d[7], d7w);
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x025538 rts */
    return 0;
}
