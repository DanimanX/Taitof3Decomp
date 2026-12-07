/* ROM 0x031DE2: allocate one of 4 beam-trail slots at A4+0x80..0xC8 and initialize trajectory/velocity */
#include "gl_auto.h"

int Gl_031DE2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t saved_d0 = r->d[0];
    uint32_t saved_d1 = r->d[1];
    uint32_t saved_a0 = r->a[0];
    uint32_t saved_a1 = r->a[1];
    uint32_t a0 = a4 + 0x80u;
    uint16_t cnt = 3u;
    int found = 0;

    /* 0x031DE2 movem.l d0-d1/a0-a1,-(a7) */
    push_long(m, r, saved_a1);
    push_long(m, r, saved_a0);
    push_long(m, r, saved_d1);
    push_long(m, r, saved_d0);

    /* 0x031DE6..031DF4 moveq #3,d0 ; lea $80(a4),a0 ; tst.l (a0) ; beq.b $31dfe ; lea $18(a0),a0 ; dbra d0 */
    do {
        if (rd32(m, a0) == 0u) {
            found = 1;
            break;
        }
        a0 += 0x18u;
        cnt = (uint16_t)(cnt - 1u);
    } while (cnt != 0xFFFFu);

    if (found) {
        uint8_t idx = (uint8_t)(((uint8_t)(rd8(m, a4 + 0xE0u) + 8u) >> 4) & 0x0Fu); /* 0x031DFE..031E06 */
        uint32_t d0 = rd32(m, 0x000320B2u + (uint32_t)idx * 4u); /* 0x031E0A move.l $2a6(pc,d0.w*4),d0 */
        uint16_t d1w;
        uint32_t a1;
        uint8_t ang;
        int16_t amp;
        int32_t vel;

        wr32(m, a0, d0 & 0x00FFFFFFu);                  /* 0x031E10..031E12 move.l d0,(a0) ; andi.l #$ffffff,(a0)+ */
        a0 += 4u;
        wr32(m, a0, rd32(m, a4 + 0x3Cu));               /* 0x031E18 move.l $3c(a4),(a0)+ */
        a0 += 4u;
        wr32(m, a0, rd32(m, a4 + 0x40u));               /* 0x031E1C move.l $40(a4),(a0)+ */
        a0 += 4u;

        d1w = (uint16_t)(rd16(m, a4 + 0x45u) + 0x0100u); /* 0x031E20..031E24 move.w $45(a4),d1 ; addi.w #$100,d1 */
        wr16(m, a0, d1w);                               /* 0x031E28 move.w d1,(a0)+ */
        a0 += 2u;

        wr8(m, a0, (uint8_t)((d0 << 8) | (d0 >> 24)));  /* 0x031E2A..031E2C rol.l #8,d0 ; move.b d0,(a0)+ */
        a0 += 1u;

        if ((int16_t)d1w >= 0x0900) {                   /* 0x031E2E cmpi.w #$900,d1 ; blt.b $31e3a */
            d0 = 0x00E1u;                               /* 0x031E34 move.w #$e1,d0 */
        } else {
            d0 = rd8(m, (uint32_t)(0x0002EE74 + (int32_t)(int16_t)d1w)); /* 0x031E3A move.b $d038(pc,d1.w),d0 */
        }
        wr8(m, a0, (uint8_t)d0);                        /* 0x031E40 move.b d0,(a0)+ */
        a0 += 1u;

        ang = (uint8_t)(rd8(m, a4 + 0xE0u) + 0x80u);    /* 0x031E48..031E50 */
        a1 = 0x00009F76u + (uint32_t)ang * 2u;          /* 0x031E42..031E54 */
        amp = (int16_t)rd16(m, a4 + 0xE2u);

        vel = ((int32_t)(int16_t)rd16(m, a1) * (int32_t)amp) >> 8; /* 0x031E58..031E5E */
        wr32(m, a0, (uint32_t)vel);                     /* 0x031E60 move.l d0,(a0)+ */
        a0 += 4u;

        vel = ((int32_t)(int16_t)rd16(m, a1 - 0x80u) * (int32_t)amp) >> 8; /* 0x031E62..031E6A */
        wr32(m, a0, (uint32_t)vel);                     /* 0x031E6C move.l d0,(a0)+ */

        wr8(m, a4 + 0xE0u, (uint8_t)(rd8(m, a4 + 0xE0u) + rd8(m, a4 + 0xE1u))); /* 0x031E6E..031E72 */
        wr16(m, a4 + 0xE2u, (uint16_t)(amp - 1));       /* 0x031E76 subq.w #1,$e2(a4) */
    }

    /* 0x031DF8 / 0x031E7A movem.l (a7)+,d0-d1/a0-a1 */
    r->a[7] += 16u;
    r->d[0] = saved_d0;
    r->d[1] = saved_d1;
    r->a[0] = saved_a0;
    r->a[1] = saved_a1;
    r->a[7] += 4u;                                      /* 0x031DFC / 0x031E7E rts */
    return 0;
}
