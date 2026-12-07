/* ROM 0x009A6C: update layer scroll-RAM buffer pointers in A5-0x5CC4..A5-0x5CA0 for current flip/page state */
#include "gl_auto.h"

int Gl_009A6C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d5;
    uint8_t d6, flip;
    uint32_t a0, a1, a2, a3;

    if ((rd8(m, a5 - 0x5CCDu) & 0x80u) == 0u) {        /* 0x009A6C..0x009A70 tst.b -$5ccd(a5) ; bmi.b $9a76 */
        wr8(m, a5 - 0x5CCEu, (uint8_t)~rd8(m, a5 - 0x5CCEu)); /* 0x009A72 not.b -$5cce(a5) */
    }
    if (rd8(m, a5 - 0x5D51u) == 0u) {                   /* 0x009A76..0x009A7A tst.b -$5d51(a5) ; bne.b $9a82 */
        d5 = 0x003Eu;                                   /* 0x009A7C (no capture reaches it yet, not counted) */
    } else {
        d5 = 0x0002u;                                   /* 0x009A82 move.w #$2, d5 */
    }
    r->d[5] = set_word(r->d[5], d5);

    flip = rd8(m, a5 - 0x5CCEu);
    d6 = rd8(m, a5 - 0x5CCCu);                          /* 0x009A86 move.b -$5ccc(a5), d6 */
    a2 = 0x00624400u;                                   /* 0x009A8A lea.l $624400.l, a2 */
    a3 = 0x00624600u;                                   /* 0x009A90 lea.l $624600.l, a3 */
    if (flip != 0u) {                                   /* 0x009A96..0x009A9A tst.b -$5cce(a5) ; beq.b $9ab0 */
        if ((d6 & 0x40u) != 0u) a2 += 0x800u;           /* 0x009A9C..0x009AA2 btst.b #6,d6 ; lea $800(a2),a2 */
        if ((d6 & 0x80u) != 0u) a3 += 0x800u;           /* 0x009AA6..0x009AAC btst.b #7,d6 ; lea $800(a3),a3 */
    }
    a2 += (uint32_t)(int16_t)d5;                        /* 0x009AB0 adda.w d5, a2 */
    a3 += (uint32_t)(int16_t)d5;                        /* 0x009AB2 adda.w d5, a3 */
    wr32(m, a5 - 0x5CC4u, a2);                          /* 0x009AB4 move.l a2, -$5cc4(a5) */
    wr32(m, a5 - 0x5CC0u, a3);                          /* 0x009AB8 move.l a3, -$5cc0(a5) */

    d6 = rd8(m, a5 - 0x5CCAu);                          /* 0x009ABC move.b -$5cca(a5), d6 */
    a0 = 0x0062A000u;                                   /* 0x009AC0 lea.l $62a000.l, a0 */
    a1 = 0x0062A200u;                                   /* 0x009AC6 lea.l $62a200.l, a1 */
    a2 = 0x0062A400u;                                   /* 0x009ACC lea.l $62a400.l, a2 */
    a3 = 0x0062A600u;                                   /* 0x009AD2 lea.l $62a600.l, a3 */
    if (flip != 0u) {                                   /* 0x009AD8..0x009ADC tst.b -$5cce(a5) ; beq.b $9b06 */
        if ((d6 & 0x10u) != 0u) a0 += 0x800u;           /* 0x009ADE..0x009AE4 btst.b #4,d6 ; lea $800(a0),a0 */
        if ((d6 & 0x20u) != 0u) a1 += 0x800u;           /* 0x009AE8..0x009AEE btst.b #5,d6 ; lea $800(a1),a1 */
        if ((d6 & 0x40u) != 0u) a2 += 0x800u;           /* 0x009AF2..0x009AF8 btst.b #6,d6 ; lea $800(a2),a2 */
        if ((d6 & 0x80u) != 0u) a3 += 0x800u;           /* 0x009AFC..0x009B02 btst.b #7,d6 ; lea $800(a3),a3 */
    }
    a0 += (uint32_t)(int16_t)d5;                        /* 0x009B06 adda.w d5, a0 */
    a1 += (uint32_t)(int16_t)d5;                        /* 0x009B08 adda.w d5, a1 */
    a2 += (uint32_t)(int16_t)d5;                        /* 0x009B0A adda.w d5, a2 */
    a3 += (uint32_t)(int16_t)d5;                        /* 0x009B0C adda.w d5, a3 */
    wr32(m, a5 - 0x5CBCu, a0);                          /* 0x009B0E move.l a0, -$5cbc(a5) */
    wr32(m, a5 - 0x5CB8u, a1);                          /* 0x009B12 move.l a1, -$5cb8(a5) */
    wr32(m, a5 - 0x5CB4u, a2);                          /* 0x009B16 move.l a2, -$5cb4(a5) */
    wr32(m, a5 - 0x5CB0u, a3);                          /* 0x009B1A move.l a3, -$5cb0(a5) */

    d6 = rd8(m, a5 - 0x5CC8u);                          /* 0x009B1E move.b -$5cc8(a5), d6 */
    a0 = 0x00628000u;                                   /* 0x009B22 lea.l $628000.l, a0 */
    a1 = 0x00628200u;                                   /* 0x009B28 lea.l $628200.l, a1 */
    a2 = 0x00628400u;                                   /* 0x009B2E lea.l $628400.l, a2 */
    a3 = 0x00628600u;                                   /* 0x009B34 lea.l $628600.l, a3 */
    if (flip != 0u) {                                   /* 0x009B3A..0x009B3E tst.b -$5cce(a5) ; beq.b $9b68 */
        if ((d6 & 0x10u) != 0u) a0 += 0x800u;           /* 0x009B40..0x009B46 btst.b #4,d6 ; lea $800(a0),a0 */
        if ((d6 & 0x20u) != 0u) a1 += 0x800u;           /* 0x009B4A..0x009B50 btst.b #5,d6 ; lea $800(a1),a1 */
        if ((d6 & 0x40u) != 0u) a2 += 0x800u;           /* 0x009B54..0x009B5A btst.b #6,d6 ; lea $800(a2),a2 */
        if ((d6 & 0x80u) != 0u) a3 += 0x800u;           /* 0x009B5E..0x009B64 btst.b #7,d6 ; lea $800(a3),a3 */
    }
    a0 += (uint32_t)(int16_t)d5;                        /* 0x009B68 adda.w d5, a0 */
    a1 += (uint32_t)(int16_t)d5;                        /* 0x009B6A adda.w d5, a1 */
    a2 += (uint32_t)(int16_t)d5;                        /* 0x009B6C adda.w d5, a2 */
    a3 += (uint32_t)(int16_t)d5;                        /* 0x009B6E adda.w d5, a3 */
    wr32(m, a5 - 0x5CACu, a0);                          /* 0x009B70 move.l a0, -$5cac(a5) */
    wr32(m, a5 - 0x5CA8u, a1);                          /* 0x009B74 move.l a1, -$5ca8(a5) */
    wr32(m, a5 - 0x5CA4u, a2);                          /* 0x009B78 move.l a2, -$5ca4(a5) */
    wr32(m, a5 - 0x5CA0u, a3);                          /* 0x009B7C move.l a3, -$5ca0(a5) */

    if (rd8(m, a5 - 0x5CD0u) != 0u) {                   /* 0x009B80..0x009B84 tst.b -$5cd0(a5) ; beq.b $9b9e */
        wr32(m, a5 - 0x5CC4u, 0x00402374u);             /* 0x009B86..0x009B96 (no capture reaches it yet, not counted) */
        wr32(m, a5 - 0x5CB4u, 0x00402538u);
        wr32(m, a5 - 0x5CA4u, 0x004026FCu);
    }

    r->d[6] = (r->d[6] & 0xFFFFFF00u) | d6;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] += 4u;                                      /* 0x009B9E rts */
    return 0;
}
