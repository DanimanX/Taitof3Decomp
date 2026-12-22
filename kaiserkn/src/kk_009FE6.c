/* ROM 0x009FE6: draw 4-digit hex words from (A2)+ vertically into tilemap RAM via 0x00239C until D7 == 0x20. */
#include "kk_auto.h"

/* ROM 0x00239C: write 4-nibble hex representation of D0.w vertically upwards at (A0) with attribute D6[15:8]. */
static int sub_00239C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t d4w = (uint16_t)r->d[0];                              /* 0x0023A4 move.l d0,d4 */
    uint16_t d5w = 3u;                                             /* 0x0023A0 move.w #$3,d5 */
    uint32_t d6 = r->d[6];
    uint32_t a0 = r->a[0];

    r->a[7] = sp - 8u;                                             /* 0x00239C movem.l d4-d5,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[4]);
    wr32(m, r->a[7] + 4u, r->d[5]);

    for (;;) {
        uint8_t ch;
        d4w = (uint16_t)((d4w << 4) | (d4w >> 12));                /* 0x0023A6 rol.w #$4,d4 */
        ch = (uint8_t)((d4w & 0x0Fu) + 0x30u);                     /* 0x0023A8..0x0023AE */
        if (ch >= 0x3Au) {                                         /* 0x0023B2..0x0023B6 */
            ch = (uint8_t)(ch + 7u);                               /* 0x0023B8 addq.b #$7,d6 */
        }
        d6 = (d6 & 0xFFFFFF00u) | ch;
        wr16(m, a0, (uint16_t)d6);                                 /* 0x0023BA move.w d6,(a0) */
        a0 -= 0x80u;                                               /* 0x0023BC adda.l #$ffffff80,a0 */
        d5w = (uint16_t)(d5w - 1u);                                /* 0x0023C2 dbra d5,$23a6 */
        if (d5w == 0xFFFFu) {
            break;
        }
    }

    r->d[6] = d6;
    r->a[0] = a0;
    r->d[4] = rd32(m, r->a[7] + 0u);                               /* 0x0023C6 movem.l (a7)+,d4-d5 */
    r->d[5] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                                             /* 0x0023CA rts */
    return 0;
}

int Kk_009FE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7w = (uint16_t)r->d[7];

    for (;;) {
        uint16_t attr = 0x8300u;                                   /* 0x009FE6 move.w #$8300,d6 */
        uint16_t val;

        if (d7w == rd16(m, a5 + 0x27F8u)) {                        /* 0x009FEA..0x009FEE cmp.w $27f8(a5),d7 ; bne.b $9ff4 */
            attr = 0xC700u;                                        /* 0x009FF0 move.w #$c700,d6 */
        }
        r->d[6] = (r->d[6] & 0xFFFF0000u) | attr;
        r->a[0] = r->a[1];                                         /* 0x009FF4 movea.l a1,a0 */
        val = rd16(m, r->a[2]);                                    /* 0x009FF6 move.w (a2)+,d0 ; 0x009FF8 move.w d0,d0 */
        r->a[2] += 2u;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | val;

        push_long(m, r, 0x0000A000u);                              /* 0x009FFA jsr $239c.l */
        sub_00239C(m, r);

        r->a[1] -= 2u;                                             /* 0x00A000 subq.w #$2,a1 */
        d7w = (uint16_t)(d7w + 1u);                                /* 0x00A002 addq.w #$1,d7 */
        if (d7w == 0x0020u) {                                      /* 0x00A004..0x00A008 cmpi.w #$20,d7 ; bne.b $9fe6 */
            break;
        }
    }

    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
    r->a[7] += 4u;                                                 /* 0x00A00A rts */
    return 0;
}
