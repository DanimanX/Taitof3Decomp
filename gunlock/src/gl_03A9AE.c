/* ROM 0x03A9AE: clamp/adjust the 16-bit scroll offset at $38(A4) by half of
 * ((D2<<8)+0x80), limited by D1 (a "camera follow with dead-zone" style tweak). */
#include "gl_auto.h"

int Gl_03A9AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t off = a4 + 0x38u;
    uint16_t mem, t;

    /* 0x03A9AE lsl.w #$8,d2  / 0x03A9B0 addi.w #$80,d2 : low word only */
    d2 = (d2 & 0xFFFF0000u) |
         (uint32_t)((uint16_t)((uint16_t)(d2 << 8) + 0x0080u));

    /* 0x03A9B4 move.w d2,d3 : low word only, upper word of D3 preserved */
    d3 = (d3 & 0xFFFF0000u) | (d2 & 0x0000FFFFu);

    /* 0x03A9B6 sub.w $38(a4),d3 */
    mem = rd16(m, off);
    t = (uint16_t)((uint16_t)d3 - mem);
    d3 = (d3 & 0xFFFF0000u) | t;

    if ((int16_t)t >= 0) {
        /* 0x03A9BA bpl.b 0x03A9D4 */
        /* 0x03A9D4 asr.w #$1,d3 (arithmetic on the 16-bit field) */
        t = (uint16_t)((uint16_t)((int16_t)(uint16_t)d3) >> 1);
        d3 = (d3 & 0xFFFF0000u) | t;

        /* 0x03A9D6 cmp.w d1,d3 ; 0x03A9D8 bls.b 0x03A9E0 (unsigned) */
        if ((uint16_t)d3 <= (uint16_t)d1) {
            /* 0x03A9E0 add.w d3,$38(a4) */
            wr16(m, off, (uint16_t)((uint16_t)d3 + (uint16_t)mem));
        } else {
            /* 0x03A9DA add.w d1,$38(a4) */
            wr16(m, off, (uint16_t)((uint16_t)mem + (uint16_t)d1));
        }
    } else {
        /* 0x03A9BC move.w $38(a4),d3 : low word only */
        d3 = (d3 & 0xFFFF0000u) | (uint32_t)mem;

        /* 0x03A9C0 sub.w d2,d3 */
        t = (uint16_t)((uint16_t)d3 - (uint16_t)d2);
        d3 = (d3 & 0xFFFF0000u) | t;

        /* 0x03A9C2 asr.w #$1,d3 */
        t = (uint16_t)((uint16_t)((int16_t)(uint16_t)d3) >> 1);
        d3 = (d3 & 0xFFFF0000u) | t;

        /* 0x03A9C4 cmp.w d1,d3 ; 0x03A9C6 bls.b 0x03A9CE (unsigned) */
        if ((uint16_t)d3 <= (uint16_t)d1) {
            /* 0x03A9CE sub.w d3,$38(a4) */
            wr16(m, off, (uint16_t)((uint16_t)mem - (uint16_t)d3));
        } else {
            /* 0x03A9C8 sub.w d1,$38(a4) */
            wr16(m, off, (uint16_t)((uint16_t)mem - (uint16_t)d1));
        }
    }

    r->d[2] = d2;
    r->d[3] = d3;
    r->a[7] = sp + 4u;                              /* the rts pops the caller's PC */
    return 0;
}
