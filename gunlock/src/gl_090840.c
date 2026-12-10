#include "gl_auto.h"

static uint32_t set_byte(uint32_t reg, uint8_t value)
{
    return (reg & 0xFFFFFF00u) | value;
}

static uint32_t rotate_right(uint32_t value, uint32_t count)
{
    count &= 31u;
    return (value >> count) | (value << ((32u - count) & 31u));
}

static int local_03A3B8(const f3mem_t *m, f3regs_t *r);

/* ROM 0x03A3B8: Allocate and initialize a $180-byte effect slot. */
static int local_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    /* 0x03A3B8 move.l d7, -(a7) */
    push_long(m, r, r->d[7]);
    /* 0x03A3BA not.b $6209(a5) */
    wr8(m, r->a[5] + 0x6209u, ~rd8(m, r->a[5] + 0x6209u));
    /* 0x03A3BE bmi.b $3a3de */
    if ((int8_t)(rd8(m, r->a[5] + 0x6209u)) < 0)
        goto loc_03A3DE;
    /* 0x03A3C0 lea.l $414208.l, a1 */
    r->a[1] = 0x414208u;
    /* 0x03A3C6 move.w #$2f, d7 */
    r->d[7] = set_word(r->d[7], 0x2Fu);
loc_03A3CA:
    /* 0x03A3CA tst.w (a1) */
    /* 0x03A3CC beq.b $3a3fc */
    if ((uint16_t)(rd16(m, r->a[1])) == 0)
        goto loc_03A3FC;
    /* 0x03A3CE lea.l $180(a1), a1 */
    r->a[1] = r->a[1] + 0x180u;
    /* 0x03A3D2 dbra d7, $3a3ca */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != UINT16_MAX)
        goto loc_03A3CA;
    /* 0x03A3D6 move.l (a7)+, d7 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x03A3D8 suba.l a1, a1 */
    r->a[1] = r->a[1] - r->a[1];
    /* 0x03A3DA tst.l a1 */
    /* 0x03A3DC rts */
    r->a[7] += 4u;
    return 0;
loc_03A3DE:
    /* 0x03A3DE lea.l $418a08.l, a1 */
    r->a[1] = 0x418A08u;
    /* 0x03A3E4 move.w #$2f, d7 */
    r->d[7] = set_word(r->d[7], 0x2Fu);
loc_03A3E8:
    /* 0x03A3E8 lea.l -$180(a1), a1 */
    r->a[1] = r->a[1] - 0x180u;
    /* 0x03A3EC tst.w (a1) */
    /* 0x03A3EE beq.b $3a3fc */
    if ((uint16_t)(rd16(m, r->a[1])) == 0)
        goto loc_03A3FC;
    /* 0x03A3F0 dbra d7, $3a3e8 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != UINT16_MAX)
        goto loc_03A3E8;
    /* 0x03A3F4 move.l (a7)+, d7 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x03A3F6 suba.l a1, a1 */
    r->a[1] = r->a[1] - r->a[1];
    /* 0x03A3F8 tst.l a1 */
    /* 0x03A3FA rts */
    r->a[7] += 4u;
    return 0;
loc_03A3FC:
    /* 0x03A3FC move.w d3, (a1) */
    wr16(m, r->a[1], r->d[3]);
    /* 0x03A3FE move.l $ec4c(a16, d3.w * 4), $4(a1) */
    wr32(m, r->a[1] + 4u, rd32(m, 0x3904Cu + (uint32_t)(int32_t)(int16_t)r->d[3] * 4u));
    /* 0x03A406 movem.l d0-d2, $8(a1) */
    wr32(m, r->a[1] + 8u, r->d[0]);
    wr32(m, r->a[1] + 8u + 4u, r->d[1]);
    wr32(m, r->a[1] + 8u + 8u, r->d[2]);
    /* 0x03A40C move.l d4, $40(a1) */
    wr32(m, r->a[1] + 0x40u, r->d[4]);
    /* 0x03A410 clr.l $3c(a1) */
    wr32(m, r->a[1] + 0x3Cu, 0u);
    /* 0x03A414 clr.w $34(a1) */
    wr16(m, r->a[1] + 0x34u, 0u);
    /* 0x03A418 clr.w $3a(a1) */
    wr16(m, r->a[1] + 0x3Au, 0u);
    /* 0x03A41C move.w #$7ff, $24(a1) */
    wr16(m, r->a[1] + 0x24u, 0x7FFu);
    /* 0x03A422 move.w #$7ff, $26(a1) */
    wr16(m, r->a[1] + 0x26u, 0x7FFu);
    /* 0x03A428 move.l (a7)+, d7 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x03A42A tst.l a1 */
    /* 0x03A42C rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x090840: Allocate two effects using independently selected angles. */
int Gl_090840(const f3mem_t *m, f3regs_t *r)
{
    /* 0x090840 move.l -$7f0a(a5), d6 */
    r->d[6] = rd32(m, r->a[5] - 0x7F0Au);
    /* 0x090844 moveq #$0, d7 */
    r->d[7] = 0u;
loc_090846:
    /* 0x090846 ror.l #$3, d6 */
    r->d[6] = rotate_right(r->d[6], 3u);
    /* 0x090848 addq.w #$1, d7 */
    r->d[7] = set_word(r->d[7], r->d[7] + 1u);
    /* 0x09084A move.l d6, d5 */
    r->d[5] = r->d[6];
    /* 0x09084C andi.l #$7, d5 */
    r->d[5] = r->d[5] & 7u;
    /* 0x090852 cmpi.w #$3, d7 */
    /* 0x090856 bge.b $90866 */
    if ((int16_t)(r->d[7]) >= (int16_t)(3u))
        goto loc_090866;
    /* 0x090858 move.w d5, d4 */
    r->d[4] = set_word(r->d[4], r->d[5]);
    /* 0x09085A sub.w $22a(a4), d4 */
    r->d[4] = set_word(r->d[4], r->d[4] - rd16(m, r->a[4] + 0x22Au));
    /* 0x09085E addq.w #$2, d4 */
    r->d[4] = set_word(r->d[4], r->d[4] + 2u);
    /* 0x090860 cmpi.w #$4, d4 */
    /* 0x090864 bls.b $90846 */
    if ((uint16_t)(r->d[4]) <= (uint16_t)(4u))
        goto loc_090846;
loc_090866:
    /* 0x090866 move.w d5, $22a(a4) */
    wr16(m, r->a[4] + 0x22Au, r->d[5]);
    /* 0x09086A addi.b #$19, d5 */
    r->d[5] = set_byte(r->d[5], r->d[5] + 0x19u);
    /* 0x09086E lsl.w #$3, d5 */
    r->d[5] = set_word(r->d[5], r->d[5] << 3u);
    /* 0x090870 lsl.w #$8, d5 */
    r->d[5] = set_word(r->d[5], r->d[5] << 8u);
    /* 0x090872 movem.l $8(a4), d0-d2 */
    r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x090878 subi.l #$3340, d0 */
    r->d[0] = r->d[0] - 0x3340u;
    /* 0x09087E addi.l #$ffffe200, d1 */
    r->d[1] = r->d[1] + 0xFFFFE200u;
    /* 0x090884 move.w #$71, d3 */
    r->d[3] = set_word(r->d[3], 0x71u);
    /* 0x090888 move.w #$1, d4 */
    r->d[4] = set_word(r->d[4], 1u);
    /* 0x09088C swap d4 */
    r->d[4] = rotate_right(r->d[4], 16u);
    /* 0x09088E move.w d5, d4 */
    r->d[4] = set_word(r->d[4], r->d[5]);
    /* 0x090890 jsr $3a3b8.l */
    push_long(m, r, 0x90896u);
    if (local_03A3B8(m, r) < 0)
        return -1;
    /* 0x090896 beq.w $90900 */
    if ((uint32_t)(r->a[1]) == 0)
        goto loc_090900;
    /* 0x09089A move.l a4, $60(a1) */
    wr32(m, r->a[1] + 0x60u, r->a[4]);
    /* 0x09089E move.l -$7f0a(a5), d6 */
    r->d[6] = rd32(m, r->a[5] - 0x7F0Au);
    /* 0x0908A2 ror.l #$8, d6 */
    r->d[6] = rotate_right(r->d[6], 8u);
    /* 0x0908A4 swap d6 */
    r->d[6] = rotate_right(r->d[6], 16u);
    /* 0x0908A6 moveq #$0, d7 */
    r->d[7] = 0u;
loc_0908A8:
    /* 0x0908A8 ror.l #$3, d6 */
    r->d[6] = rotate_right(r->d[6], 3u);
    /* 0x0908AA addq.w #$1, d7 */
    r->d[7] = set_word(r->d[7], r->d[7] + 1u);
    /* 0x0908AC move.l d6, d5 */
    r->d[5] = r->d[6];
    /* 0x0908AE andi.l #$7, d5 */
    r->d[5] = r->d[5] & 7u;
    /* 0x0908B4 cmpi.w #$3, d7 */
    /* 0x0908B8 bge.b $908c8 */
    if ((int16_t)(r->d[7]) >= (int16_t)(3u))
        goto loc_0908C8;
    /* 0x0908BA move.w d5, d4 */
    r->d[4] = set_word(r->d[4], r->d[5]);
    /* 0x0908BC sub.w $22c(a4), d4 */
    r->d[4] = set_word(r->d[4], r->d[4] - rd16(m, r->a[4] + 0x22Cu));
    /* 0x0908C0 addq.w #$2, d4 */
    r->d[4] = set_word(r->d[4], r->d[4] + 2u);
    /* 0x0908C2 cmpi.w #$4, d4 */
    /* 0x0908C6 bls.b $908a8 */
    if ((uint16_t)(r->d[4]) <= (uint16_t)(4u))
        goto loc_0908A8;
loc_0908C8:
    /* 0x0908C8 move.w d5, $22c(a4) */
    wr16(m, r->a[4] + 0x22Cu, r->d[5]);
    /* 0x0908CC addi.b #$10, d5 */
    r->d[5] = set_byte(r->d[5], r->d[5] + 0x10u);
    /* 0x0908D0 lsl.w #$3, d5 */
    r->d[5] = set_word(r->d[5], r->d[5] << 3u);
    /* 0x0908D2 lsl.w #$8, d5 */
    r->d[5] = set_word(r->d[5], r->d[5] << 8u);
    /* 0x0908D4 movem.l $8(a4), d0-d2 */
    r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x0908DA addi.l #$3340, d0 */
    r->d[0] = r->d[0] + 0x3340u;
    /* 0x0908E0 addi.l #$ffffe200, d1 */
    r->d[1] = r->d[1] + 0xFFFFE200u;
    /* 0x0908E6 move.w #$71, d3 */
    r->d[3] = set_word(r->d[3], 0x71u);
    /* 0x0908EA move.w #$0, d4 */
    r->d[4] = set_word(r->d[4], 0u);
    /* 0x0908EE swap d4 */
    r->d[4] = rotate_right(r->d[4], 16u);
    /* 0x0908F0 move.w d5, d4 */
    r->d[4] = set_word(r->d[4], r->d[5]);
    /* 0x0908F2 jsr $3a3b8.l */
    push_long(m, r, 0x908F8u);
    if (local_03A3B8(m, r) < 0)
        return -1;
    /* 0x0908F8 beq.w $90900 */
    if ((uint32_t)(r->a[1]) == 0)
        goto loc_090900;
    /* 0x0908FC move.l a4, $60(a1) */
    wr32(m, r->a[1] + 0x60u, r->a[4]);
loc_090900:
    /* 0x090900 rts */
    r->a[7] += 4u;
    return 0;
}
