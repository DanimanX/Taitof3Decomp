/* ROM 0x064206: ring of 8 sprites around the object at A4: for each of the
 * 8 offsets in the 0x064272/0x064282 word tables it seeds D0/D1 from $8/$c(A4),
 * D2 = $10(A4)+0x100, D3 = 0xb0, A0 = 0x0C2C6E and calls 0x029B76, then
 * repeats the same spawn through 0x02BC2C. */
#include "gl_auto.h"

int Gl_064206(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[7] = 0x00000007u;                          /* 0x064206 moveq #$7, d7 */

    do {
        int32_t ix = (int32_t)(int16_t)(uint16_t)r->d[7];   /* d7.w, sign-extended index */

        r->d[0] = set_word(r->d[0], rd16(m, 0x00064272u + (uint32_t)ix * 2u)); /* 0x064208 move.w $64272(pc,d7.w),d0 */
        r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];               /* 0x06420E ext.l d0 */
        r->d[0] = r->d[0] << 8;                                                /* 0x064210 asl.l #8, d0 */
        r->d[1] = set_word(r->d[1], rd16(m, 0x00064282u + (uint32_t)ix * 2u)); /* 0x064212 move.w $64282(pc,d7.w),d1 */
        r->d[1] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1];               /* 0x064218 ext.l d1 */
        r->d[1] = r->d[1] << 8;                                                /* 0x06421A asl.l #8, d1 */
        r->d[0] += rd32(m, a4 + 0x08u);                                        /* 0x06421C add.l $8(a4), d0 */
        r->d[1] += rd32(m, a4 + 0x0Cu);                                        /* 0x064220 add.l $c(a4), d1 */
        r->d[2] = rd32(m, a4 + 0x10u);                                         /* 0x064224 move.l $10(a4), d2 */
        r->d[2] += 0x100u;                                                     /* 0x064228 addi.l #$100, d2 */
        r->d[3] = set_word(r->d[3], 0x00B0u);                                  /* 0x06422E move.w #$b0, d3 */
        wr32(m, a4 + 0xB8u, r->d[0]);                                          /* 0x064232 move.l d0, $b8(a4) */
        wr32(m, a4 + 0xBCu, r->d[1]);                                          /* 0x064236 move.l d1, $bc(a4) */
        r->a[0] = 0x000C2C6Eu;                                                 /* 0x06423A lea.l $c2c6e.l, a0 */
        r->d[5] = 0x00000000u;                                                 /* 0x064240 moveq #$0, d5 */
        push_long(m, r, 0x00064248u);                                          /* 0x064242 jsr $29b76.l */
        if (Gl_029B76(m, r) < 0) return -1;

        r->d[0] = rd32(m, a4 + 0xB8u);                                         /* 0x064248 move.l $b8(a4), d0 */
        r->d[1] = rd32(m, a4 + 0xBCu);                                         /* 0x06424C move.l $bc(a4), d1 */
        r->d[2] = rd32(m, a4 + 0x10u);                                         /* 0x064250 move.l $10(a4), d2 */
        r->d[2] += 0x100u;                                                     /* 0x064254 addi.l #$100, d2 */
        r->d[3] = set_word(r->d[3], 0x00B0u);                                  /* 0x06425A move.w #$b0, d3 */
        r->d[5] = 0x00000000u;                                                 /* 0x06425E moveq #$0, d5 */
        r->a[0] = 0x000C2C6Eu;                                                 /* 0x064260 lea.l $c2c6e.l, a0 */
        push_long(m, r, 0x0006426Cu);                                          /* 0x064266 jsr $2bc2c.l */
        if (Gl_02BC2C(m, r) < 0) return -1;

        r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 1u));       /* 0x06426C dbra d7 */
    } while ((uint16_t)r->d[7] != 0xFFFFu);

    r->a[7] += 4u;                                                             /* 0x064270 rts */
    return 0;
}
