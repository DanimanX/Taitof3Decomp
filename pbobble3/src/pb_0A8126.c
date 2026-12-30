/* ROM 0x0A8126: copy bubble grid 0x413610 to 0x4148D0, clearing header bytes and mirroring/flagging occupied cells. */
#include "pb_auto.h"

int Pb_0A8126(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x004148D0u;                          /* 0x0A8126 lea.l $4148d0.l, a0 */
    uint32_t a1 = 0x00413610u;                          /* 0x0A812C lea.l $413610.l, a1 */
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t d4 = r->d[4];
    uint16_t cnt;

    push_long(m, r, a1);                                /* 0x0A8132 movem.l a0-a1, -(a7) */
    push_long(m, r, a0);

    cnt = rd16(m, 0x0041F788u);                         /* 0x0A8136 move.w $41f788.l, d0 */
    do {
        wr32(m, a0 + 0u, rd32(m, a1 + 0u));             /* 0x0A813C move.l (a1), (a0) */
        wr32(m, a0 + 4u, rd32(m, a1 + 4u));             /* 0x0A813E move.l $4(a1), $4(a0) */
        wr32(m, a0 + 8u, rd32(m, a1 + 8u));             /* 0x0A8144 move.l $8(a1), $8(a0) */
        wr32(m, a0 + 12u, rd32(m, a1 + 12u));           /* 0x0A814A move.l $c(a1), $c(a0) */
        wr8(m, a0, 0u);                                 /* 0x0A8150 clr.b (a0) */
        a0 += 0x10u;                                    /* 0x0A8152 adda.l #$10, a0 */
        a1 += 0x10u;                                    /* 0x0A8158 adda.l #$10, a1 */
        cnt = (uint16_t)(cnt - 1u);                     /* 0x0A815E dbra d0, $a813c */
    } while (cnt != 0xFFFFu);

    a0 = rd32(m, r->a[7] + 0u);                         /* 0x0A8162 movem.l (a7)+, a0-a1 */
    a1 = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    d0 = rd8(m, 0x0041F828u);                           /* 0x0A8166..0x0A8168 moveq #$0, d0 ; move.b $41f828.l, d0 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d0 << 4));   /* 0x0A816E..0x0A8170 */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(d0 - 1u);       /* 0x0A8172 subi.b #$1, d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 << 4));   /* 0x0A8176 lsl.w #$4, d0 */
    a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)d0;     /* 0x0A8178 adda.w d0, a0 */

    d3 = set_word(d3, 0x000Eu);                         /* 0x0A817A move.w #$e, d3 */
    d4 &= 0xFFFFFF00u;                                  /* 0x0A817E clr.b d4 */

    do {
        push_long(m, r, a1);                            /* 0x0A8180 movem.l a0-a1, -(a7) */
        push_long(m, r, a0);

        d2 = rd8(m, 0x0041F828u);                       /* 0x0A8184..0x0A8186 */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 1u)); /* 0x0A818C subi.w #$1, d2 */
        if ((d4 & 1u) == 0u) {                          /* 0x0A8190..0x0A8194 btst.b #$0, d4 ; bne.b $a81a0 */
            a0 -= 0x10u;                                /* 0x0A8196 suba.l #$10, a0 */
            d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 1u)); /* 0x0A819C subi.w #$1, d2 */
        }

        do {
            uint8_t c = rd8(m, a1 + 2u);
            wr8(m, a0 + 2u, c);                         /* 0x0A81A0 move.b $2(a1), $2(a0) */
            if (c != 0u && c != 0xFFu) {                /* 0x0A81A6..0x0A81B4 */
                wr8(m, a0, 0x80u);                      /* 0x0A81B6 move.b #$80, (a0) */
            }
            a1 += 0x10u;                                /* 0x0A81BA adda.l #$10, a1 */
            a0 -= 0x10u;                                /* 0x0A81C0 suba.l #$10, a0 */
            d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 1u)); /* 0x0A81C6 dbra d2, $a81a0 */
        } while ((uint16_t)d2 != 0xFFFFu);

        a0 = rd32(m, r->a[7] + 0u);                     /* 0x0A81CA movem.l (a7)+, a0-a1 */
        a1 = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;

        d4 = set_word(d4, (uint16_t)((uint16_t)d4 + 1u)); /* 0x0A81CE addi.w #$1, d4 */
        a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)d1; /* 0x0A81D2 adda.w d1, a0 */
        a1 += (uint32_t)(int32_t)(int16_t)(uint16_t)d1; /* 0x0A81D4 adda.w d1, a1 */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 - 1u)); /* 0x0A81D6 dbra d3, $a8180 */
    } while ((uint16_t)d3 != 0xFFFFu);

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[7] += 4u;                                      /* 0x0A81DA rts */
    return 0;
}
