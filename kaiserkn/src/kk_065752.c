/* ROM 0x065752: advance and draw cutscene/ending animation slot D0&0xF from pointer table 0x0656CA, looping via 0x0657E2 and drawing via 0x003E3C. */
#include "kk_auto.h"

int Kk_065752(const f3mem_t *m, f3regs_t *r)
{
    uint32_t entry_sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t d2;
    uint32_t d3;
    uint32_t d5;
    uint32_t a0;
    uint32_t a1;
    uint32_t a2;
    uint8_t d0b;

    r->a[7] = entry_sp - 48u;                                      /* 0x065752 movem.l d1-d7/a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->d[3]);
    wr32(m, r->a[7] + 12u, r->d[4]);
    wr32(m, r->a[7] + 16u, r->d[5]);
    wr32(m, r->a[7] + 20u, r->d[6]);
    wr32(m, r->a[7] + 24u, r->d[7]);
    wr32(m, r->a[7] + 28u, r->a[0]);
    wr32(m, r->a[7] + 32u, r->a[1]);
    wr32(m, r->a[7] + 36u, r->a[2]);
    wr32(m, r->a[7] + 40u, r->a[3]);
    wr32(m, r->a[7] + 44u, r->a[4]);

    d2 = d0;                                                       /* 0x065756 move.l d0,d2 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 & 0x000Fu);            /* 0x065758 andi.w #$f,d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) << 2);     /* 0x06575C lsl.w #$2,d0 */
    a0 = rd32(m, 0x000656CAu + (uint32_t)(int16_t)d0);             /* 0x06575E movea.l $656ca(pc,d0.w*1),a0 */
    a1 = rd32(m, a0);                                              /* 0x065764 movea.l (a0),a1 */
    a2 = rd32(m, a0 + 6u);                                         /* 0x065766 movea.l $6(a0),a2 */

    r->d[0] = d0;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;

    d0b = rd8(m, a0 + 4u);                                         /* 0x06576A move.b $4(a0),d0 */
    d0 = (d0 & 0xFFFFFF00u) | d0b;
    if ((int8_t)d0b >= (int8_t)rd8(m, a2)) {                       /* 0x06576E..0x065770 cmp.b (a2),d0 ; blt.w $6579e */
        int skip_advance = 0;
        wr8(m, a0 + 4u, 0u);                                       /* 0x065774 move.b #$0,$4(a0) */
        d2 = (d2 << 16) | (d2 >> 16);                              /* 0x06577A swap d2 */
        r->d[2] = d2;
        if ((uint8_t)d2 == rd8(m, a0 + 5u)) {                      /* 0x06577C..0x065780 cmp.b $5(a0),d2 ; bne.b $6578c */
            if ((int16_t)d2 >= 0) {                                /* 0x065782..0x065784 tst.w d2 ; bpl.w $6579e */
                skip_advance = 1;
            } else {
                push_long(m, r, 0x0006578Cu);                      /* 0x065788 jsr $657e2(pc) */
                if (Kk_0657E2(m, r) < 0) {
                    return -1;
                }
                a1 = r->a[1];
                a2 = r->a[2];
            }
        }
        if (!skip_advance) {
            wr32(m, a0 + 6u, rd32(m, a0 + 6u) + 4u);               /* 0x06578C addq.l #$4,$6(a0) */
            wr8(m, a0 + 5u, (uint8_t)(rd8(m, a0 + 5u) + 1u));      /* 0x065790 addq.b #$1,$5(a0) */
            if (rd16(m, a2) == 0xFFFFu) {                          /* 0x065794..0x065798 cmpi.w #$ffff,(a2) ; bne.b $6579e */
                push_long(m, r, 0x0006579Eu);                      /* 0x06579A jsr $657e2(pc) */
                if (Kk_0657E2(m, r) < 0) {
                    return -1;
                }
                a1 = r->a[1];
                a2 = r->a[2];
            }
        }
    }

    wr8(m, a0 + 4u, (uint8_t)(rd8(m, a0 + 4u) + 1u));              /* 0x06579E addq.b #$1,$4(a0) */
    d5 = (r->d[5] & 0xFFFF0000u) | rd16(m, a2 + 2u);               /* 0x0657A2 move.w $2(a2),d5 */
    r->d[5] = d5;

    if ((int8_t)rd8(m, a2 + 1u) >= 0) {                            /* 0x0657A6..0x0657AA tst.b $1(a2) ; bmi.w $657d8 */
        uint16_t d0w = rd16(m, a1);                                /* 0x0657AE move.w (a1),d0 */
        uint16_t off = (uint16_t)rd8(m, a2 + 1u);                  /* 0x0657B0..0x0657B4 move.b $1(a2),d2 ; andi.w #$ff,d2 */
        d0w = (uint16_t)(d0w + off);                               /* 0x0657B8 add.w d2,d0 */
        d0 = (d0 & 0xFFFF0000u) | d0w;
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)(rd16(m, a1 + 4u) + rd16(m, a5 + 0x677Eu)); /* 0x0657BA, 0x0657C2 */
        d3 = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, a1 + 6u) + rd16(m, a5 + 0x6782u)); /* 0x0657BE, 0x0657C6 */
        r->d[0] = d0;
        r->d[2] = d2;
        r->d[3] = d3;

        r->a[7] -= 4u;                                             /* 0x0657CA movem.l a0,-(a7) */
        wr32(m, r->a[7], a0);
        push_long(m, r, 0x000657D4u);                              /* 0x0657CE jsr $3e3c.l */
        if (Kk_003E3C(m, r) < 0) {
            return -1;
        }
        a0 = rd32(m, r->a[7]);                                     /* 0x0657D4 movem.l (a7)+,a0 */
        r->a[7] += 4u;
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0 + 5u);           /* 0x0657D8 move.b $5(a0),d0 */

    r->a[7] = entry_sp - 48u;                                      /* 0x0657DC movem.l (a7)+,d1-d7/a0-a4 */
    r->d[1] = rd32(m, r->a[7] + 0u);
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u);
    r->d[4] = rd32(m, r->a[7] + 12u);
    r->d[5] = rd32(m, r->a[7] + 16u);
    r->d[6] = rd32(m, r->a[7] + 20u);
    r->d[7] = rd32(m, r->a[7] + 24u);
    r->a[0] = rd32(m, r->a[7] + 28u);
    r->a[1] = rd32(m, r->a[7] + 32u);
    r->a[2] = rd32(m, r->a[7] + 36u);
    r->a[3] = rd32(m, r->a[7] + 40u);
    r->a[4] = rd32(m, r->a[7] + 44u);
    r->a[7] = entry_sp + 4u;                                       /* 0x0657E0 rts */
    return 0;
}
