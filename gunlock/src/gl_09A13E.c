/* ROM 0x09A13E: iterate over the 4 turret/wing slots at A4+0xC0 (stride 0x50),
 * clear A4+0xB0[i], and for active targetable slots spawn a lock marker via
 * Gl_04296C and store its handle in A4+0xB0[i]. */
#include "gl_auto.h"

int Gl_09A13E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a3 = a4 + 0xC0u;                                  /* 0x09A13E lea.l $c0(a4),a3 */
    uint16_t d7w = 0u;                                         /* 0x09A142 moveq #$0,d7 */

    r->d[7] = 0u;
    for (;;) {
        uint32_t idx4 = (uint32_t)(int32_t)(int16_t)d7w * 4u;
        wr32(m, a4 + 0xB0u + idx4, 0u);                        /* 0x09A144 clr.l $b0(a4,d7.w*4) */

        if ((int16_t)rd16(m, a3) >= 0 &&                       /* 0x09A14A tst.w (a3) ; bmi.b $9a1b2 */
            rd8(m, a3 + 0x4Au) == 1u &&                        /* 0x09A14E cmpi.b #$1,$4a(a3) ; bne.b $9a1b2 */
            rd8(m, a3 + 0x45u) == 0u) {                        /* 0x09A156 tst.b $45(a3) ; bne.b $9a1b2 */
            uint32_t idx8 = (uint32_t)(int32_t)(int16_t)d7w * 8u;
            uint32_t d0 = rd32(m, a4 + 0x08u);                 /* 0x09A15C move.l $8(a4),d0 */
            uint32_t d1 = rd32(m, a4 + 0x0Cu);                 /* 0x09A160 move.l $c(a4),d1 */
            uint16_t d4w;
            uint32_t d4;

            d0 += rd32(m, 0x099520u + idx8);                   /* 0x09A164 add.l $f3ba(pc,d7.w*8),d0 */
            d1 += rd32(m, 0x099524u + idx8);                   /* 0x09A16A add.l $f3b8(pc,d7.w*8),d1 */
            d0 += rd32(m, a3 + 0x38u);                         /* 0x09A170 add.l $38(a3),d0 */
            d1 += rd32(m, a3 + 0x3Cu);                         /* 0x09A174 add.l $3c(a3),d1 */

            d4w = rd16(m, a3 + 0x1Au);                         /* 0x09A178 move.w $1a(a3),d4 */
            d4w = (uint16_t)(d4w >> 4);                        /* 0x09A17C lsr.w #$4,d4 */
            d4w = (uint16_t)(d4w + 0x10u);                     /* 0x09A17E addi.w #$10,d4 */
            d4w = (uint16_t)(d4w >> 5);                        /* 0x09A182 lsr.w #$5,d4 */
            d4w = (uint16_t)(d4w & 0x1Fu);                     /* 0x09A184 andi.w #$1f,d4 */

            d0 += rd32(m, 0x09A03Eu + (uint32_t)d4w * 8u);     /* 0x09A188 add.l $feb4(pc,d4.w*8),d0 */
            d1 += rd32(m, 0x09A042u + (uint32_t)d4w * 8u);     /* 0x09A18E add.l $feb2(pc,d4.w*8),d1 */

            d4w = rd16(m, 0x09A1C0u + (uint32_t)(int32_t)(int16_t)d7w * 2u); /* 0x09A194..09A198 */
            d4 = (r->d[4] & 0xFFFF0000u) | d4w;
            d4 = (d4 >> 16) | (d4 << 16);                      /* 0x09A19E swap d4 */
            d4 = set_word(d4, 0x2001u);                        /* 0x09A1A0 move.w #$2001,d4 */

            r->d[0] = d0;
            r->d[1] = d1;
            r->d[4] = d4;

            push_long(m, r, 0x0009A1AAu);                      /* 0x09A1A4 jsr $4296c.l */
            if (Gl_04296C(m, r) < 0) {
                return -1;
            }
            if ((rd8(m, a5 - 0x34EFu) & 3u) != 0u &&           /* 0x09A1AA beq.b $9a1b2 */
                r->a[1] != 0u) {
                wr32(m, a4 + 0xB0u + idx4, r->a[1]);           /* 0x09A1AC move.l a1,$b0(a4,d7.w*4) */
            }
        }

        a3 += 0x50u;                                           /* 0x09A1B2 lea.l $50(a3),a3 */
        d7w = (uint16_t)(d7w + 1u);                            /* 0x09A1B6 addq.w #$1,d7 */
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w == 4u) {                                       /* 0x09A1B8 cmpi.w #$4,d7 ; bne.b $9a144 */
            break;
        }
    }

    r->a[3] = a3;
    r->a[7] += 4u;                                             /* 0x09A1BE rts */
    return 0;
}
