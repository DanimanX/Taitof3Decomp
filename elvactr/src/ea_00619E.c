/* ROM 0x00619E: expand the seven 4-bit level geometry nibbles of the stage
 * header at 0x4001F0 into the seven words at 0x40CEBA: every nibble (from
 * +0x14 and +0x16, high nibble first) is incremented and scaled by
 * 0x30 + 16 * ({14:2} of the word at +0xA), i.e. 0x30..0x60. D2 is saved. */
#include "ea_auto.h"

/* bfextu (addr){off:4}: for a memory bitfield the offset counts from the MSB
 * of the byte at addr, so {0:4} is the high nibble of that byte. */
static uint32_t bf4(const f3mem_t *m, uint32_t addr, unsigned off)
{
    uint8_t b = rd8(m, addr + (off >> 3));

    return (off & 4u) ? (uint32_t)(b & 0x0Fu) : (uint32_t)(b >> 4);
}

/* move.w d0,(An)+ style store with the muls.w result of one field. */
static void put_field(const f3mem_t *m, uint32_t dest, uint32_t v)
{
    wr16(m, dest, (uint16_t)v);
}

int Ea_00619E(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[2]);                            /* 0x00619E move.l d2,-(a7) */
    r->a[0] = 0x004001F0u;                               /* 0x0061A0 movea.l #$4001f0,a0 */
    r->a[1] = 0x0040CEBAu;                               /* 0x0061A6 movea.l #$40ceba,a1 */

    /* 0x0061AC bfextu $a(a0){14:2},d0: the low two bits of the word at +0xA,
     * then 0x0061B2 lsl.l #$4, 0x0061B4/0x0061B6 + 0x30, 0x0061B8 move.w d0,d2 */
    r->d[0] = (uint32_t)(rd16(m, r->a[0] + 0x0Au) & 3u) << 4;
    r->d[1] = 0x00000030u;                               /* 0x0061B4 moveq #$30,d1 */
    r->d[0] += r->d[1];                                  /* 0x0061B6 add.l */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]);      /* 0x0061B8 move.w d0,d2 */

    /* 0x0061BA bfextu $14(a0){0:4} ; ext.l ; addq.l #1 ; muls.w d2,d0 ; store */
    r->d[0] = bf4(m, r->a[0] + 0x14u, 0u);
    r->d[0] += 1u;                                       /* 0x0061C2 addq.l */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0]
                         * (int16_t)(uint16_t)r->d[2]);  /* 0x0061C4 muls.w d2,d0 */
    put_field(m, r->a[1] + 0x0u, r->d[0]);               /* 0x0061C6 move.w d0,(a1) */

    /* 0x0061C8 $14(a0){4:4} -> $2(a1) */
    r->d[0] = bf4(m, r->a[0] + 0x14u, 4u);
    r->d[0] += 1u;
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0]
                         * (int16_t)(uint16_t)r->d[2]);
    put_field(m, r->a[1] + 0x2u, r->d[0]);               /* 0x0061D4 */

    /* 0x0061D8 $14(a0){8:4} -> $4(a1) */
    r->d[0] = bf4(m, r->a[0] + 0x14u, 8u);
    r->d[0] += 1u;
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0]
                         * (int16_t)(uint16_t)r->d[2]);
    put_field(m, r->a[1] + 0x4u, r->d[0]);               /* 0x0061E4 */

    /* 0x0061E8 $14(a0){12:4} -> $6(a1) */
    r->d[0] = bf4(m, r->a[0] + 0x14u, 12u);
    r->d[0] += 1u;
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0]
                         * (int16_t)(uint16_t)r->d[2]);
    put_field(m, r->a[1] + 0x6u, r->d[0]);               /* 0x0061F4 */

    /* 0x0061F8 $16(a0){0:4} -> $8(a1) */
    r->d[0] = bf4(m, r->a[0] + 0x16u, 0u);
    r->d[0] += 1u;
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0]
                         * (int16_t)(uint16_t)r->d[2]);
    put_field(m, r->a[1] + 0x8u, r->d[0]);               /* 0x006204 */

    /* 0x006208 $16(a0){4:4} -> $a(a1) */
    r->d[0] = bf4(m, r->a[0] + 0x16u, 4u);
    r->d[0] += 1u;
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0]
                         * (int16_t)(uint16_t)r->d[2]);
    put_field(m, r->a[1] + 0xAu, r->d[0]);               /* 0x006214 */

    /* 0x006218 $16(a0){8:4} -> $c(a1) */
    r->d[0] = bf4(m, r->a[0] + 0x16u, 8u);
    r->d[0] += 1u;
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0]
                         * (int16_t)(uint16_t)r->d[2]);
    put_field(m, r->a[1] + 0xCu, r->d[0]);               /* 0x006224 */

    r->d[2] = rd32(m, r->a[7]);                          /* 0x006228 move.l (a7)+,d2 */
    r->a[7] += 8u;                                       /* the saved D2 + the rts */
    return 0;
}
