/* ROM 0x003F02: emit 0x058F FM note packets to C00480 ring for active channels in A5-0x04A1 (2 groups x 8 channels). */
#include "pb_auto.h"

int Pb_003F02(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint32_t a1 = 0x00C00000u;
    uint16_t d1w, d2w, d3w, d4w;
    uint32_t d0 = 0u;
    int rc;

    r->a[7] = save_sp;                                  /* 0x003F02 movem.l d0-d4/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);
    wr32(m, save_sp + 24u, r->a[1]);
    wr32(m, save_sp + 28u, r->a[2]);

    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);        /* 0x003F06..0x003F10 lea $c00000, a1 ; move.w $480(a1), d1 ; lsr.w #$1, d1 */
    r->a[1] = a1;
    r->d[1] = set_word(r->d[1], d1w);

    d2w = 1u;                                           /* 0x003F5E move.w #$1, d2 */
    d4w = 2u;                                           /* 0x003F62 move.w #$2, d4 */
    while ((uint16_t)(d4w - 1u) != 0xFFFFu) {           /* 0x003F66..0x003F9A bra.b $3f9a / dbra d4, $3f68 */
        d4w = (uint16_t)(d4w - 1u);
        d3w = 1u;                                       /* 0x003F68 moveq #$1, d3 */
        do {
            uint16_t d0w;
            uint32_t a2;
            uint8_t d0b;

            d0w = (uint16_t)((uint16_t)(d2w - 1u) << 3); /* 0x003F6A..0x003F70 */
            d0w = (uint16_t)((d0w & 0xFF00u) | (uint8_t)((uint8_t)d0w + (uint8_t)d3w)); /* 0x003F72 add.b d3, d0 */
            a2 = a5 - 0x04A1u + (uint32_t)(int32_t)(int16_t)d0w; /* 0x003F74 lea.l -$4a1(a5, d0.w), a2 */
            d0b = rd8(m, a2);                           /* 0x003F7A move.b (a2), d0 */
            d0 = (d0 & 0xFFFFFF00u) | d0b;
            if (d0b != 0u) {                            /* 0x003F7C beq.b $3f90 */
                a2 = a5 - 0x1AD4u;                      /* 0x003F7E lea.l -$1ad4(a5), a2 */
                wr16(m, a2, 0x058Fu);                   /* 0x003F82 move.w #$58f, (a2)+ */
                a2 += 2u;
                wr8(m, a2++, (uint8_t)d2w);             /* 0x003F86 move.b d2, (a2)+ */
                wr8(m, a2++, (uint8_t)d3w);             /* 0x003F88 move.b d3, (a2)+ */
                wr8(m, a2++, d0b);                      /* 0x003F8A move.b d0, (a2)+ */
                r->d[0] = d0;
                r->d[1] = set_word(r->d[1], d1w);
                r->d[2] = set_word(r->d[2], d2w);
                r->d[3] = d3w;
                r->d[4] = set_word(r->d[4], d4w);
                r->a[1] = a1;
                r->a[2] = a2;
                push_long(m, r, 0x00003F90u);           /* 0x003F8C bsr.w $3c32 */
                rc = Pb_003C32(m, r);
                if (rc < 0) {
                    return rc;
                }
                d0 = r->d[0];
                d1w = (uint16_t)r->d[1];
                d2w = (uint16_t)r->d[2];
                d3w = (uint16_t)r->d[3];
                d4w = (uint16_t)r->d[4];
                a1 = r->a[1];
            }
            d3w = (uint16_t)(d3w + 1u);                 /* 0x003F90 addq.w #$1, d3 */
        } while (d3w <= 8u);                            /* 0x003F92..0x003F96 cmpi.w #$8, d3 ; bls.b $3f6a */
        d2w = (uint16_t)(d2w + 1u);                     /* 0x003F98 addq.w #$1, d2 */
    }

    d1w = (uint16_t)(d1w + d1w);                        /* 0x003F9E add.w d1, d1 */
    wr16(m, a1 + 0x480u, d1w);                          /* 0x003FA0 move.w d1, $480(a1) */

    r->d[0] = rd32(m, save_sp + 0u);                    /* 0x003FA4 movem.l (a7)+, d0-d4/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[2] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;                                  /* 0x003FA8 rts */
    return 0;
}
