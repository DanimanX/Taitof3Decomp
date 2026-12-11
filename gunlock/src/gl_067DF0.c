/* ROM 0x067DF0: initialize 15 trail/segment slots at A4+0x90..0x17F and compute initial head coordinates from A4+0x08..0x10 and angle A4+0x42. */
#include "gl_auto.h"

static void gl_009E26(const f3mem_t *m, f3regs_t *r)
{
    /* 0x009E26 lea.l $9ef6(pc), a0 */
    uint32_t a0 = 0x009EF6u;
    /* 0x009E2A andi.w #$ff, d0 */
    uint16_t idx = (uint16_t)(r->d[0] & 0x00FFu);
    /* 0x009E2E move.w (a0, d0.w * 2), d0 ; 0x009E32 ext.l d0 */
    int32_t val = (int32_t)(int16_t)rd16(m, a0 + (uint32_t)idx * 2u);
    /* 0x009E34 add.l d0, d0 ; 0x009E36 add.l d0, d0 */
    r->a[0] = a0;
    r->d[0] = (uint32_t)(val << 2);
    /* 0x009E38 rts */
    r->a[7] += 4u;
}

static void gl_009E3A(const f3mem_t *m, f3regs_t *r)
{
    /* 0x009E3A lea.l $9f76(pc), a0 */
    uint32_t a0 = 0x009F76u;
    /* 0x009E3E andi.w #$ff, d0 */
    uint16_t idx = (uint16_t)(r->d[0] & 0x00FFu);
    /* 0x009E42 move.w (a0, d0.w * 2), d0 ; 0x009E46 ext.l d0 */
    int32_t val = (int32_t)(int16_t)rd16(m, a0 + (uint32_t)idx * 2u);
    /* 0x009E48 add.l d0, d0 ; 0x009E4A add.l d0, d0 */
    r->a[0] = a0;
    r->d[0] = (uint32_t)(val << 2);
    /* 0x009E4C rts */
    r->a[7] += 4u;
}

int Gl_067DF0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    /* 0x067DF0 lea.l $90(a4), a3 */
    uint32_t a3 = a4 + 0x90u;
    /* 0x067DF4 move.w #$e, d0 ; 0x067DF8 moveq #0, d1 ; 0x067DFA moveq #0, d2 */
    uint16_t d0w = 0x000Eu;
    uint32_t d1 = 0u;
    uint32_t d2 = 0u;
    /* 0x067DFC move.b $42(a4), d2 ; 0x067E00 lsl.w #$8, d2 */
    d2 = (uint32_t)rd8(m, a4 + 0x42u) << 8;

    /* 0x067E02..0x067E14 initialize 15 16-byte slots */
    do {
        wr32(m, a3, d2);
        wr32(m, a3 + 4u, d1);
        wr32(m, a3 + 8u, d1);
        wr32(m, a3 + 0xCu, d1);
        a3 += 0x10u;
        d0w = (uint16_t)(d0w - 1u);
    } while (d0w != 0xFFFFu);

    /* 0x067E18 lea.l $90(a4), a2 ; 0x067E1C movea.l a2, a3 ; 0x067E1E adda.w #$e0, a3 */
    uint32_t a2 = a4 + 0x90u;
    a3 = a2 + 0xE0u;

    /* 0x067E22 movem.l $8(a4), d0-d2 ; 0x067E28..0x067E2C lsl.l #$8, d0..d2 */
    uint32_t d0 = rd32(m, a4 + 8u) << 8;
    d1 = rd32(m, a4 + 0xCu) << 8;
    d2 = rd32(m, a4 + 0x10u) << 8;

    /* 0x067E2E move.w #$1, (a3) ; 0x067E32 movem.l d0-d2, $4(a3) */
    wr16(m, a3, 1u);
    wr32(m, a3 + 4u, d0);
    wr32(m, a3 + 8u, d1);
    wr32(m, a3 + 0xCu, d2);
    /* 0x067E38 movem.l d0-d1, $68(a4) ; 0x067E3E move.l d2, $c(a2) ; 0x067E42 move.w #$1, (a2) */
    wr32(m, a4 + 0x68u, d0);
    wr32(m, a4 + 0x6Cu, d1);
    wr32(m, a2 + 0xCu, d2);
    wr16(m, a2, 1u);

    /* 0x067E46 move.b $42(a4), d1 ; 0x067E4A move.b d1, d0 */
    d1 = (d1 & 0xFFFFFF00u) | rd8(m, a4 + 0x42u);
    d0 = (d0 & 0xFFFFFF00u) | (d1 & 0xFFu);

    /* 0x067E4C jsr $9e3a.l */
    r->d[0] = d0;
    push_long(m, r, 0x067E52u);
    gl_009E3A(m, r);
    d0 = r->d[0];

    /* 0x067E52 lsl.l #$2, d0 ; move.l d0, d2 ; lsl.l #$1, d2 ; add.l d2, d0 */
    d0 <<= 2;
    d2 = d0 << 1;
    d0 += d2;
    /* 0x067E5A add.l $4(a3), d0 ; 0x067E5E move.l d0, $4(a2) ; 0x067E62 move.l d0, $70(a4) */
    d0 += rd32(m, a3 + 4u);
    wr32(m, a2 + 4u, d0);
    wr32(m, a4 + 0x70u, d0);

    /* 0x067E66 move.b d1, d0 ; 0x067E68 jsr $9e26.l */
    d0 = (d0 & 0xFFFFFF00u) | (d1 & 0xFFu);
    r->d[0] = d0;
    push_long(m, r, 0x067E6Eu);
    gl_009E26(m, r);
    d0 = r->d[0];

    /* 0x067E6E lsl.l #$2, d0 ; move.l d0, d2 ; lsl.l #$1, d2 ; add.l d2, d0 */
    d0 <<= 2;
    d2 = d0 << 1;
    d0 += d2;
    /* 0x067E76 add.l $8(a3), d0 ; 0x067E7A move.l d0, $8(a2) ; 0x067E7E move.l d0, $74(a4) */
    d0 += rd32(m, a3 + 8u);
    wr32(m, a2 + 8u, d0);
    wr32(m, a4 + 0x74u, d0);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[2] = a2;
    r->a[3] = a3;
    /* 0x067E82 rts */
    r->a[7] += 4u;
    return 0;
}
