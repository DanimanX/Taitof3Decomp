/* ROM 0x0EDEBA: convert a block of packed colours. (A6) points at a parameter
 * block: +0xC word = count (0 = do nothing), +0xE long = destination,
 * +0x12 long = source. Every 32-bit source colour goes through 0x0EDEE2,
 * which builds a hue/saturation pair from its three bytes and returns
 * (hue << 16) | (saturation << 8) | the brightest byte.
 * Fixed: movem.l d1-d7/a1 store order (D1..D7, A1 at ascending addresses) and
 * the bsr 0x0EDEE2 return address 0x0EDED4. */
#include "bb_auto.h"

/* ROM 0x0EDEE2: one packed colour -> (hue<<16)|(sat<<8)|max, D0 in/out. The
 * three scanned bytes end as D0 = byte 1, D1 = byte 2, D2 = byte 3 (bytes
 * counted from the MSB); D6 = max, D7 = min. Saturation = (max-min)*256/max
 * clamped to 0xFF; hue = the 0x200/0x400/0x600 sector offsets, wrapped to
 * 0..0x5FF, of the angle between the two non-dominant channels. */
static void sEDEE2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t v = r->d[0];                      /* 0x0EDEE2 */
    uint16_t d6 = 0u, d7 = 0xFFu;              /* clr.w d6 ; move.w #$ff,d7 */
    uint16_t d5, d3w, d4w;
    int32_t n;

    (void)m;
    for (int i = 0; i < 3; i++) {              /* 0x0EDEE8 moveq #$2,d5 ... dbra */
        uint8_t b = (uint8_t)v;                /* low byte of D0 */
        if (b > (uint8_t)d6)                   /* 0x0EDEEA cmp.b d6,d0 ; bls 0x0EDEF0 */
            d6 = b;                            /* 0x0EDEEE move.b d0,d6 */
        if (b < (uint8_t)d7)                   /* 0x0EDEF0 cmp.b d7,d0 ; bcc 0x0EDEF6 */
            d7 = b;                            /* 0x0EDEF4 move.b d0,d7 */
        v = (v >> 8) | (v << 24);              /* 0x0EDEF6 ror.l #8,d0 */
    }
    /* 0x0EDEFC-0x0EDF04 bfextu: after three rotations D0 = b1 b2 b3 b0 */
    r->d[1] = (uint32_t)((v >> 16) & 0xFFu);   /* d0{8:8}  -> original byte 2 */
    r->d[2] = (uint32_t)((v >> 8) & 0xFFu);    /* d0{16:8} -> original byte 3 */
    r->d[0] = (uint32_t)((v >> 24) & 0xFFu);   /* d0{0:8}  -> original byte 1 */

    d5 = d6;                                   /* 0x0EDF08 move.w d6,d5 */
    if (d5 == 0u) {                            /* 0x0EDF0A beq 0x0EDF18 */
        d3w = 0u;                              /* 0x0EDF18 clr.w d3 ; clr.w d4 */
        d4w = 0u;
    } else if ((uint8_t)r->d[0] == (uint8_t)r->d[1]   /* 0x0EDF0C cmp.b d0,d1 */
               && (uint8_t)r->d[1] == (uint8_t)r->d[2] /* 0x0EDF10 cmp.b d1,d2 */
               && (uint8_t)r->d[0] == (uint8_t)r->d[2]) { /* 0x0EDF14 cmp.b d0,d2 */
        d3w = 0u;
        d4w = 0u;
    } else {
        /* 0x0EDF20: saturation = (max-min)<<8 / max, remainder in the high word */
        n = (int32_t)(int16_t)(uint16_t)(d6 - d7) << 8;   /* move.w d5,d4 ; sub.w d7,d4 ; ext.l ; asl.l #8 */
        d4w = (uint16_t)(n / (int16_t)d6);     /* 0x0EDF28 divs.w d5,d4 */
        d3w = 0u;                              /* 0x0EDF2C clr.w d3 */

        if ((uint8_t)d5 == (uint8_t)r->d[0]) {         /* 0x0EDF2E cmp.b d0,d5 ; bne */
            n = (int32_t)(int16_t)(uint16_t)((uint16_t)r->d[1] - (uint16_t)r->d[2]) << 8; /* 0x0EDF32 */
            d3w = (uint16_t)(n / (int16_t)(uint16_t)(d6 - d7)); /* 0x0EDF3A divs.w d6,d3 */
        } else if ((uint8_t)d5 == (uint8_t)r->d[1]) {  /* 0x0EDF3E cmp.b d1,d5 ; bne */
            n = (int32_t)(int16_t)(uint16_t)((uint16_t)r->d[2] - (uint16_t)r->d[0]) << 8; /* 0x0EDF42 */
            d3w = (uint16_t)(n / (int16_t)(uint16_t)(d6 - d7)); /* 0x0EDF4A divs.w d6,d3 */
            d3w = (uint16_t)(d3w + 0x200u);    /* 0x0EDF4C addi.w #$200,d3 */
        } else if ((uint8_t)d5 == (uint8_t)r->d[2]) {  /* 0x0EDF52 cmp.b d2,d5 ; bne */
            n = (int32_t)(int16_t)(uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[1]) << 8; /* 0x0EDF56 */
            d3w = (uint16_t)(n / (int16_t)(uint16_t)(d6 - d7)); /* 0x0EDF5E divs.w d6,d3 */
            d3w = (uint16_t)(d3w + 0x400u);    /* 0x0EDF60 addi.w #$400,d3 */
        }
    }

    if ((d3w & 0x8000u) != 0u)                 /* 0x0EDF64 tst.w d3 ; bpl 0x0EDF6C */
        d3w = (uint16_t)(d3w + 0x600u);        /* 0x0EDF68 addi.w #$600,d3 */
    if ((int16_t)d4w > 0x00FF)                 /* 0x0EDF6C cmpi.w #$ff,d4 ; ble 0x0EDF76 */
        d4w = 0x00FFu;                         /* 0x0EDF72 move.w #$ff,d4 */

    r->d[0] = ((uint32_t)d3w << 16)            /* 0x0EDF76 move.w d3,d0 ; swap d0 */
              | (uint32_t)(uint16_t)(d4w << 8) /* 0x0EDF7A lsl.w #8,d4 ; move.w d4,d0 */
              | (uint32_t)d5;                  /* 0x0EDF7E move.b d5,d0 */
    r->a[7] += 4u;                             /* rts */
}

int Bb_0EDEBA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d7;

    r->a[7] -= 32u;                            /* 0x0EDEBA movem.l d1-d7/a1,-(a7) */
    for (int i = 1; i <= 7; i++)               /* ascending: D1..D7, A1 */
        wr32(m, r->a[7] + 4u * (uint32_t)(i - 1), r->d[i]);
    wr32(m, r->a[7] + 28u, r->a[1]);

    d7 = rd16(m, a6 + 0x0Cu);                  /* 0x0EDEBE move.w $c(a6),d7 */
    if (d7 != 0u) {                            /* 0x0EDEC2 beq 0x0EDEDC */
        uint32_t a0, a1;

        d7 = (uint16_t)(d7 - 1u);              /* 0x0EDEC4 subq.w #1,d7 */
        a0 = rd32(m, a6 + 0x12u);              /* 0x0EDEC6 movea.l $12(a6),a0 */
        a1 = rd32(m, a6 + 0x0Eu);              /* 0x0EDECA movea.l $e(a6),a1 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
        r->a[0] = a0;
        for (;;) {
            push_word(m, r, (uint16_t)r->d[7]); /* 0x0EDECE move.w d7,-(a7) */
            r->d[0] = rd32(m, a0);              /* 0x0EDED0 move.l (a0)+,d0 */
            a0 += 4u;
            push_long(m, r, 0x000EDED4u);       /* 0x0EDED2 bsr 0x0EDEE2 */
            sEDEE2(m, r);
            wr32(m, a1, r->d[0]);               /* 0x0EDED4 move.l d0,(a1)+ */
            a1 += 4u;
            r->d[7] = (r->d[7] & 0xFFFF0000u) | rd16(m, r->a[7]); /* 0x0EDED6 move.w (a7)+,d7 */
            r->a[7] += 2u;
            r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[7] - 1u); /* 0x0EDED8 dbra */
            if ((uint16_t)r->d[7] == 0xFFFFu)
                break;
        }
        r->a[0] = a0;
        r->a[1] = a1;
    }

    for (int i = 1; i <= 7; i++)               /* 0x0EDEDC movem.l (a7)+ */
        r->d[i] = rd32(m, r->a[7] + 4u * (uint32_t)(i - 1));
    r->a[1] = rd32(m, r->a[7] + 28u);
    r->a[7] += 32u;
    r->a[7] += 4u;                             /* 0x0EDEE0 rts */
    return 0;
}
