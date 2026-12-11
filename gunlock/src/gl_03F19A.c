/* ROM 0x03F19A: shadow/drone enemy dive-out and return state handler. */
#include "gl_auto.h"

int Gl_03F19A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint8_t b = (uint8_t)(rd8(m, a4 + 0x6Eu) + 1u);         /* 0x03F19A..0x03F1A0 */
    uint32_t d0 = (uint32_t)b;
    uint32_t d1;

    wr8(m, a4 + 0x6Eu, b);                                   /* 0x03F1A2 move.b d0, $6e(a4) */
    if ((int8_t)b < 0) {                                     /* 0x03F1A6 bpl.b $3f1dc */
        wr8(m, a4 + 0xF2u, 0u);                              /* 0x03F1A8 sf.b $f2(a4) */
        wr32(m, a4 + 0x04u, 0x0003F056u);                    /* 0x03F1AC move.l #$3f056, $4(a4) */
        wr8(m, a4 + 0xD4u, 0xFFu);                           /* 0x03F1B4 st.b $d4(a4) */
        wr16(m, a4 + 0x38u, 0xC000u);                        /* 0x03F1B8 move.w #$c000, $38(a4) */
        wr16(m, a4 + 0x60u, 0xC000u);                        /* 0x03F1BE move.w #$c000, $60(a4) */
        wr8(m, a4 + 0x6Eu, 0x80u);                           /* 0x03F1C4 move.b #$80, $6e(a4) */
        d0 = (uint32_t)(-(int32_t)rd32(m, a4 + 0x64u));      /* 0x03F1CA..0x03F1CE */
        wr32(m, a4 + 0x1Cu, d0);                             /* 0x03F1D0 move.l d0, $1c(a4) */
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);       /* 0x03F1D4 add.l d0, $c(a4) */
        r->d[0] = d0;
        return Gl_03F344(m, r);                              /* 0x03F1D8 jmp $3f344(pc) */
    }

    if (rd8(m, a4 + 0x76u) == 0u) {                          /* 0x03F1DC..0x03F1E0 */
        if (rd32(m, a4 + 0x10u) <= 0x8000u) {                /* 0x03F1E2..0x03F1EA */
            wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + 0x40u); /* 0x03F1EC */
        }
    } else {
        uint32_t zpos = rd32(m, a4 + 0x10u);                 /* 0x03F212 */
        if ((int32_t)(zpos - 0x6000u) < 0) {                 /* 0x03F212..0x03F21A */
            uint32_t zvel = rd32(m, a4 + 0x20u);             /* 0x03F21C */
            if ((int32_t)(zvel - 0x0400u) < 0) {             /* 0x03F21C..0x03F224 */
                wr32(m, a4 + 0x20u, zvel + 0x40u);           /* 0x03F226 */
                goto sub_zvel;                               /* 0x03F22E */
            }
            goto add_zpos;                                   /* 0x03F224 bpl.b $3f23c */
        }
sub_zvel:
        {
            uint32_t zvel = rd32(m, a4 + 0x20u);             /* 0x03F22E */
            if ((int32_t)zvel <= 0) {                        /* 0x03F22E..0x03F232 */
                goto update_y;                               /* 0x03F232 ble.b $3f244 */
            }
            wr32(m, a4 + 0x20u, zvel - 0x40u);               /* 0x03F234 */
        }
add_zpos:
        d0 = rd32(m, a4 + 0x20u);                            /* 0x03F23C */
        wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + d0);       /* 0x03F240 */
    }

update_y:
    d0 = rd32(m, a4 + 0x1Cu);                                /* 0x03F1F4 / 0x03F244 */
    d1 = (uint32_t)(-(int32_t)rd32(m, a4 + 0x64u)) - d0;     /* 0x03F1F8..0x03F1FE / 0x03F248..0x03F24E */
    d1 = (uint32_t)((int32_t)d1 >> 5);                       /* 0x03F200 / 0x03F250 asr.l #$5, d1 */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + d1);           /* 0x03F202 / 0x03F252 */
    d0 = rd32(m, a4 + 0x1Cu);                                /* 0x03F206 / 0x03F256 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);           /* 0x03F20A / 0x03F25A */
    r->d[0] = d0;
    r->d[1] = d1;
    return Gl_03F436(m, r);                                  /* 0x03F20E / 0x03F25E jmp $3f436(pc) */
}
