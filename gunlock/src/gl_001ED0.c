/* ROM 0x001ED0: format 32-bit D0 as 8 hex words to tilemap A0 (stride 0x80), replacing up to 6 leading zero nibbles with (D2&0xFF00)|'0' */
#include "gl_auto.h"

static uint32_t rol32(uint32_t v, unsigned n)
{
    return (v << n) | (v >> (32u - n));
}

int Gl_001ED0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = (r->d[2] & 0xFFFFFF00u) | 0x30u; /* 0x001ED4 move.b #$30,d2 */
    uint32_t d3 = 5u;                              /* 0x001ED2 moveq #5,d3 */
    uint32_t d4 = 0x0Fu;                           /* 0x001ED0 moveq #$f,d4 */
    uint32_t d5 = r->d[5];
    uint32_t a0 = r->a[0];
    uint16_t nib;

    for (;;) {
        d0 = rol32(d0, 4u);                        /* 0x001ED8 rol.l #4,d0 */
        nib = (uint16_t)(d0 & d4);                 /* 0x001EDA..0x001EDC */
        d5 = (d5 & 0xFFFF0000u) | nib;
        if (nib != 0u) {                           /* 0x001EDE bne 0x001EF2 */
            for (;;) {
                d1 = (d1 & 0xFFFFFF00u) | rd8(m, 0x001E90u + nib); /* 0x001EF2 move.b $1e90(pc,d5.w),d1 */
                wr16(m, a0, (uint16_t)d1);         /* 0x001EF6 move.w d1,(a0) */
                a0 += 0x80u;                       /* 0x001EF8 lea $80(a0),a0 */
                d3 = (d3 & 0xFFFF0000u) | (uint16_t)(d3 - 1u);
                if ((d3 & 0xFFFFu) == 0xFFFFu) {   /* 0x001EFC dbra d3,0x001EEC */
                    break;
                }
                d0 = rol32(d0, 4u);                /* 0x001EEC rol.l #4,d0 */
                nib = (uint16_t)(d0 & d4);         /* 0x001EEE..0x001EF0 */
                d5 = (d5 & 0xFFFF0000u) | nib;
            }
            break;
        }
        wr16(m, a0, (uint16_t)d2);                 /* 0x001EE0 move.w d2,(a0) */
        a0 += 0x80u;                               /* 0x001EE2 lea $80(a0),a0 */
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)(d3 - 1u);
        if ((d3 & 0xFFFFu) == 0xFFFFu) {           /* 0x001EE6 dbra d3,0x001ED8 */
            break;
        }
    }

    /* 0x001F00..0x001F0C: always emit 7th nibble */
    d0 = rol32(d0, 4u);
    nib = (uint16_t)(d0 & d4);
    d5 = (d5 & 0xFFFF0000u) | nib;
    d1 = (d1 & 0xFFFFFF00u) | rd8(m, 0x001E90u + nib);
    wr16(m, a0, (uint16_t)d1);
    a0 += 0x80u;

    /* 0x001F10..0x001F1E: always emit 8th nibble */
    d0 = rol32(d0, 4u);
    nib = (uint16_t)(d0 & d4);
    d5 = (d5 & 0xFFFF0000u) | nib;
    d1 = (d1 & 0xFFFFFF00u) | rd8(m, 0x001E90u + nib);
    wr16(m, a0, (uint16_t)d1);
    a0 += 0x80u;

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->a[0] = a0;
    r->a[7] += 4u;                                 /* 0x001F22 rts */
    return 0;
}
