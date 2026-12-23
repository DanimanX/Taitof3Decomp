/* ROM 0x04E9AA: project a 3D object (A4) onto screen coordinates using camera offsets at A5-0x7EC4/0x7ECC; deactivate if far offscreen, skip draw if slightly offscreen, otherwise tail-call sprite draw 0x003E3C. */
#include "kk_auto.h"

static uint32_t do_divs_w(uint32_t d, int16_t s)
{
    int32_t n = (int32_t)d;
    int32_t div = (int32_t)s;
    if (div == 0) { /* never: a particle slot in use always holds $100 or more here (the lists in ROM too); the CPU would trap */
        return d;
    }
    int32_t q = n / div;
    if (q < -32768 || q > 32767) {
        return d;
    }
    int32_t rem = n % div;
    return (((uint32_t)(uint16_t)rem) << 16) | (uint16_t)q;
}

int Kk_04E9AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t d2;
    uint32_t d3;
    uint32_t d4 = r->d[4];

    d4 = (d4 & 0xFFFF0000u) | 0xFFF0u;                             /* 0x04E9AA move.w #$fff0,d4 */

    d2 = rd32(m, a5 - 0x7EC4u);                                    /* 0x04E9AE move.l -$7ec4(a5),d2 */
    d2 = d2 - 0x01700000u;                                         /* 0x04E9B2 subi.l #$1700000,d2 */
    d2 = (uint32_t)((int32_t)d2 >> 8);                             /* 0x04E9B8 asr.l #$8,d2 */
    d2 = 0u - d2;                                                  /* 0x04E9BA neg.l d2 */
    d2 = d2 - rd32(m, a4 + 4u);                                    /* 0x04E9BC sub.l $4(a4),d2 */
    d2 = do_divs_w(d2, (int16_t)rd16(m, a4 + 2u));                 /* 0x04E9C0 divs.w $2(a4),d2 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)(d2 + 0x00A0u);            /* 0x04E9C4 addi.w #$a0,d2 */

    d0 = (d0 & 0xFFFF0000u) | (uint16_t)d2;                        /* 0x04E9C8 move.w d2,d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + rd16(m, a5 - 0x7EC4u)); /* 0x04E9CA add.w -$7ec4(a5),d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + 0x0080u);            /* 0x04E9CE addi.w #$80,d0 */
    if ((uint16_t)d0 > 0x0520u) {                                  /* 0x04E9D2..0x04E9D6 (no capture reaches it yet, not counted) */
        wr16(m, a4, 0xFFFFu);                                      /* 0x04EA30 (no capture reaches it yet, not counted) */
        r->d[0] = d0;
        r->d[2] = d2;
        r->d[4] = d4;
        r->a[7] += 4u;                                             /* 0x04EA34 rts */
        return 0;
    }

    d3 = rd32(m, a5 - 0x7ECCu);                                    /* 0x04E9D8 move.l -$7ecc(a5),d3 */
    d3 = d3 - 0x00080000u;                                         /* 0x04E9DC subi.l #$80000,d3 */
    d3 = (uint32_t)((int32_t)d3 >> 8);                             /* 0x04E9E2 asr.l #$8,d3 */
    d3 = 0u - d3;                                                  /* 0x04E9E4 neg.l d3 */
    d3 = d3 + rd32(m, a4 + 8u);                                    /* 0x04E9E6 add.l $8(a4),d3 */
    d3 = do_divs_w(d3, (int16_t)rd16(m, a4 + 2u));                 /* 0x04E9EA divs.w $2(a4),d3 */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)(d3 + 0x0080u);            /* 0x04E9EE addi.w #$80,d3 */

    d0 = (d0 & 0xFFFF0000u) | (uint16_t)d3;                        /* 0x04E9F2 move.w d3,d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + rd16(m, a5 - 0x7ECCu)); /* 0x04E9F4 add.w -$7ecc(a5),d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + 0x0040u);            /* 0x04E9F8 addi.w #$40,d0 */
    if ((uint16_t)d0 > 0x0190u) {                                  /* 0x04E9FC..0x04EA00 (no capture reaches it yet, not counted) */
        wr16(m, a4, 0xFFFFu);                                      /* 0x04EA30 (no capture reaches it yet, not counted) */
        r->d[0] = d0;
        r->d[2] = d2;
        r->d[3] = d3;
        r->d[4] = d4;
        r->a[7] += 4u;                                             /* 0x04EA34 rts */
        return 0;
    }

    d0 = (d0 & 0xFFFF0000u) | (uint16_t)d2;                        /* 0x04EA02 move.w d2,d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + 0x0020u);            /* 0x04EA04 addi.w #$20,d0 */
    if ((uint16_t)d0 > 0x0180u) {                                  /* 0x04EA08..0x04EA0C (no capture reaches it yet, not counted) */
        r->d[0] = d0;
        r->d[2] = d2;
        r->d[3] = d3;
        r->d[4] = d4;
        r->a[7] += 4u;                                             /* 0x04EA34 rts */
        return 0;
    }

    d0 = (d0 & 0xFFFF0000u) | (uint16_t)d3;                        /* 0x04EA0E move.w d3,d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + 0x0030u);            /* 0x04EA10 addi.w #$30,d0 */
    if ((uint16_t)d0 > 0x0160u) {                                  /* 0x04EA14..0x04EA18 (no capture reaches it yet, not counted) */
        r->d[0] = d0;
        r->d[2] = d2;
        r->d[3] = d3;
        r->d[4] = d4;
        r->a[7] += 4u;                                             /* 0x04EA34 rts */
        return 0;
    }

    d4 = (d4 << 16) | (d4 >> 16);                                  /* 0x04EA1A swap d4 */
    d4 = (d4 & 0xFFFF0000u) | rd16(m, a4 + 0x0Cu);                 /* 0x04EA1C move.w $c(a4),d4 */
    d4 = (d4 << 16) | (d4 >> 16);                                  /* 0x04EA20 swap d4 */
    d4 = (d4 & 0xFFFF0000u) | (uint16_t)(d4 - rd16(m, a4 + 2u));   /* 0x04EA22 sub.w $2(a4),d4 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0Eu);                 /* 0x04EA26 move.w $e(a4),d0 */

    r->d[0] = d0;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    return Kk_003E3C(m, r);                                        /* 0x04EA2A jmp $3e3c.l */
}
