/* ROM 0x08C008: set tilemap scroll/step state via Pb_08BC80 and fill low byte of plane arg0 words arg1..arg2 with 0x800000/arg4. */
#include "pb_auto.h"

/* ROM 0x08BC6A: unsigned 32-bit divide D0 = 0x800000 / D0. */
static int sub_08BC6A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d1;

    push_long(m, r, r->d[1]);                       /* 0x08BC6A movem.l d1, -(a7) */
    d1 = r->d[0];                                   /* 0x08BC6E..0x08BC74 move.l #$800000, d1 ; exg.l d0, d1 */
    if (d1 != 0u) {                                 /* 0x08BC76 divu.l d1, d0 */
        r->d[0] = 0x00800000u / d1;
    } else {
        r->d[0] = 0x00800000u;
    }
    r->d[1] = rd32(m, r->a[7]);                     /* 0x08BC7A movem.l (a7)+, d1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x08BC7E rts */
    return 0;
}

int Pb_08C008(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 24u;
    uint16_t arg0, arg1, d6w, d7w;
    uint32_t a0;

    wr32(m, a6_frame, r->a[6]);                     /* 0x08C008 link.w a6, #$0 */
    r->a[6] = a6_frame;
    r->a[7] = save_sp;                              /* 0x08C00C movem.l d0-d1/d6-d7/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[6]);
    wr32(m, save_sp + 12u, r->d[7]);
    wr32(m, save_sp + 16u, r->a[0]);
    wr32(m, save_sp + 20u, r->a[1]);

    arg0 = rd16(m, a6_frame + 8u);                  /* 0x08C010 move.w $8(a6), d0 */
    arg1 = rd16(m, a6_frame + 0x0Au);               /* 0x08C014 move.w $a(a6), d1 */
    r->d[0] = set_word(r->d[0], arg0);
    r->d[1] = set_word(r->d[1], arg1);
    push_long(m, r, 0x0008C01Cu);                   /* 0x08C018 bsr.w $8baac */
    if (Pb_08BAAC(m, r) < 0) {
        return -1;
    }

    d6w = 2u;                                       /* 0x08C01C move.w #$2, d6 */
    d7w = rd16(m, a6_frame + 0x0Cu);                /* 0x08C020 move.w $c(a6), d7 */
    d7w = (uint16_t)(d7w - (uint16_t)r->d[1]);      /* 0x08C024 sub.w d1, d7 */
    if ((d7w & 0x8000u) != 0u) {                    /* 0x08C026 bpl.b $8c02c */
        d6w = (uint16_t)(-(int16_t)d6w);            /* 0x08C028 neg.w d6 */
        d7w = (uint16_t)(-(int16_t)d7w);            /* 0x08C02A neg.w d7 */
    }

    r->d[0] = set_word(r->d[0], rd16(m, a6_frame + 0x0Eu)); /* 0x08C02E move.w $e(a6), d0 */
    r->d[1] = rd32(m, a6_frame + 0x10u);            /* 0x08C032 move.l $10(a6), d1 */
    push_long(m, r, 0x0008C03Au);                   /* 0x08C036 bsr.w $8bc80 */
    if (Pb_08BC80(m, r) < 0) {
        return -1;
    }
    wr16(m, r->a[1], (uint16_t)r->d[0]);            /* 0x08C03A move.w d0, (a1) */

    r->d[0] = rd32(m, a6_frame + 0x10u);            /* 0x08C03C move.l $10(a6), d0 */
    push_long(m, r, 0x0008C044u);                   /* 0x08C040 bsr.w $8bc6a */
    sub_08BC6A(m, r);

    a0 = r->a[0];
    for (;;) {                                      /* 0x08C044..0x08C04C */
        uint16_t v = (uint16_t)((rd16(m, a0) & 0xFF00u) | (r->d[0] & 0x00FFu));
        wr16(m, a0, v);
        a0 += (uint32_t)(int32_t)(int16_t)d6w;      /* 0x08C04A adda.w d6, a0 */
        if (d7w == 0u) {                            /* 0x08C04C dbra d7, $8c044 */
            break;
        }
        d7w--;
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08C050 movem.l (a7)+, d0-d1/d6-d7/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[6] = rd32(m, save_sp + 8u);
    r->d[7] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[1] = rd32(m, save_sp + 20u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x08C054 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x08C056 rts */
    return 0;
}
