/* ROM 0x099FE0: Test a segment against the player and arm its hit timer. */
#include "gl_auto.h"

enum { FLAG_C = 1u, FLAG_V = 2u, FLAG_Z = 4u, FLAG_N = 8u };

static unsigned value_flags(uint32_t value, unsigned bits)
{
    const uint32_t mask = UINT32_MAX >> (32u - bits);
    const uint32_t sign = 1u << (bits - 1u);
    return ((value & mask) == 0u ? FLAG_Z : 0u) |
           ((value & sign) != 0u ? FLAG_N : 0u);
}

/* ROM 0x03A3B8: Allocate and initialize an object in the alternating slot bank. */
static int rom_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    unsigned flags = 0u;

    /* 0x03A3B8 move.l d7, -(a7) */
    r->a[7] -= 4u;
    wr32(m, r->a[7], r->d[7]);
    /* 0x03A3BA not.b $6209(a5) */
    {
        uint8_t old_value = (uint8_t)rd8(m, r->a[5] + 0x6209u);
        uint8_t result = (uint8_t)(~old_value);
        wr8(m, r->a[5] + 0x6209u, result);
        flags = value_flags(result, 8u);
    }
    /* 0x03A3BE bmi.b $3a3de */
    if (flags & FLAG_N) {
        goto L_03A3DE;
    }
    /* 0x03A3C0 lea.l $414208.l, a1 */
    r->a[1] = 0x414208u;
    /* 0x03A3C6 move.w #$2f, d7 */
    r->d[7] = set_word(r->d[7], 0x2Fu);
L_03A3CA:
    /* 0x03A3CA tst.w (a1) */
    flags = value_flags(rd16(m, r->a[1]), 16u);
    /* 0x03A3CC beq.b $3a3fc */
    if (flags & FLAG_Z) {
        goto L_03A3FC;
    }
    /* 0x03A3CE lea.l $180(a1), a1 */
    r->a[1] = r->a[1] + 0x180u;
    /* 0x03A3D2 dbra d7, $3a3ca */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu) {
        goto L_03A3CA;
    }
    /* 0x03A3D6 move.l (a7)+, d7 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x03A3D8 suba.l a1, a1 */
    r->a[1] -= r->a[1];
    /* 0x03A3DA tst.l a1 */
    (void)0;
    /* 0x03A3DC rts */
    r->a[7] += 4u;
    return 0;
L_03A3DE:
    /* 0x03A3DE lea.l $418a08.l, a1 */
    r->a[1] = 0x418A08u;
    /* 0x03A3E4 move.w #$2f, d7 */
    r->d[7] = set_word(r->d[7], 0x2Fu);
L_03A3E8:
    /* 0x03A3E8 lea.l -$180(a1), a1 */
    r->a[1] = r->a[1] - 0x180u;
    /* 0x03A3EC tst.w (a1) */
    flags = value_flags(rd16(m, r->a[1]), 16u);
    /* 0x03A3EE beq.b $3a3fc */
    if (flags & FLAG_Z) {
        goto L_03A3FC;
    }
    /* 0x03A3F0 dbra d7, $3a3e8 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu) {
        goto L_03A3E8;
    }
    /* 0x03A3F4 move.l (a7)+, d7 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x03A3F6 suba.l a1, a1 */
    r->a[1] -= r->a[1];
    /* 0x03A3F8 tst.l a1 */
    (void)0;
    /* 0x03A3FA rts */
    r->a[7] += 4u;
    return 0;
L_03A3FC:
    /* 0x03A3FC move.w d3, (a1) */
    wr16(m, r->a[1], r->d[3]);
    /* 0x03A3FE move.l $ec4c(a16, d3.w * 4), $4(a1) */
    wr32(m, r->a[1] + 0x4u, rd32(m, 0x3904Cu + (uint32_t)(int32_t)(int16_t)r->d[3] * 4u));
    /* 0x03A406 movem.l d0-d2, $8(a1) */
    wr32(m, r->a[1] + 0x8u, r->d[0]);
    wr32(m, r->a[1] + 0x8u + 4u, r->d[1]);
    wr32(m, r->a[1] + 0x8u + 8u, r->d[2]);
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
    (void)0;
    /* 0x03A42C rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x042DFC: Allocate a hit effect and attach it to its parent segment. */
static int rom_042DFC(const f3mem_t *m, f3regs_t *r)
{
    unsigned flags = 0u;

    int allocated = 0;
    /* 0x042DFC movem.l d0-d4/a1, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x042E00 tst.w -$5ce4(a5) */
    flags = value_flags(rd16(m, r->a[5] - 0x5CE4u), 16u);
    /* 0x042E04 bne.b $42e44 */
    if (!(flags & FLAG_Z)) {
        goto L_042E44;
    }
    /* 0x042E06 move.b -$34ef(a5), d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[5] - 0x34EFu));
    /* 0x042E0A andi.b #$3, d2 */
    {
        uint8_t old_value = (uint8_t)r->d[2];
        uint8_t operand = (uint8_t)0x3u;
        uint8_t result = (uint8_t)(old_value & operand);
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(result);
        flags = value_flags(result, 8u);
    }
    /* 0x042E0E beq.b $42e44 */
    if (flags & FLAG_Z) {
        goto L_042E44;
    }
    /* 0x042E10 clr.l d2 */
    r->d[2] = 0u;
    /* 0x042E12 move.w #$3c, d3 */
    r->d[3] = set_word(r->d[3], 0x3Cu);
    /* 0x042E16 andi.l #$ffffff, d4 */
    r->d[4] = r->d[4] & 0xFFFFFFu;
    /* 0x042E1C addi.l #$2000000, d4 */
    r->d[4] = r->d[4] + 0x2000000u;
    /* 0x042E22 jsr $3a3b8.l */
    push_long(m, r, 0x42E28u);
    if (rom_03A3B8(m, r) < 0) {
        return -1;
    }
    /* 0x042E28 beq.b $42e44 */
    if (r->a[1] == 0u) {
        goto L_042E44;
    }
    /* 0x042E2A move.l a4, $60(a1) */
    wr32(m, r->a[1] + 0x60u, r->a[4]);
    /* 0x042E2E sub.l $8(a4), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[4] + 0x8u);
    /* 0x042E32 sub.l $c(a4), d1 */
    r->d[1] = r->d[1] - rd32(m, r->a[4] + 0xCu);
    /* 0x042E36 asr.l #$8, d0 */
    r->d[0] = (int32_t)r->d[0] >> 0x8u;
    /* 0x042E38 asr.l #$8, d1 */
    r->d[1] = (int32_t)r->d[1] >> 0x8u;
    /* 0x042E3A move.w d0, $64(a1) */
    wr16(m, r->a[1] + 0x64u, r->d[0]);
    /* 0x042E3E move.w d1, $66(a1) */
    wr16(m, r->a[1] + 0x66u, r->d[1]);
    /* 0x042E42 moveq #$1, d0 */
    r->d[0] = 0x1u;
    allocated = 1;
L_042E44:
    /* 0x042E44 movem.l (a7)+, d0-d4/a1 */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[4] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x042E48 rts */
    r->sr = (uint16_t)((r->sr & ~4u) | (allocated ? 0u : 4u));
    r->a[7] += 4u;
    return 0;
}

int Gl_099FE0(const f3mem_t *m, f3regs_t *r)
{
    unsigned flags = 0u;

    /* 0x099FE0 tst.b $45(a3) */
    flags = value_flags(rd8(m, r->a[3] + 0x45u), 8u);
    /* 0x099FE4 bne.b $9a03c */
    if (!(flags & FLAG_Z)) {
        goto L_09A03C;
    }
    /* 0x099FE6 move.l $38(a3), d0 */
    r->d[0] = rd32(m, r->a[3] + 0x38u);
    /* 0x099FEA move.l $3c(a3), d1 */
    r->d[1] = rd32(m, r->a[3] + 0x3Cu);
    /* 0x099FEE add.l $6c(a4), d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[4] + 0x6Cu);
    /* 0x099FF2 add.l $70(a4), d1 */
    r->d[1] = r->d[1] + rd32(m, r->a[4] + 0x70u);
    /* 0x099FF6 move.w $1a(a3), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[3] + 0x1Au));
    /* 0x099FFA lsr.w #$4, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[4] >> 0x4u);
    /* 0x099FFC addi.w #$10, d4 */
    r->d[4] = set_word(r->d[4], r->d[4] + 0x10u);
    /* 0x09A000 lsr.w #$5, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[4] >> 0x5u);
    /* 0x09A002 andi.w #$1f, d4 */
    r->d[4] = set_word(r->d[4], r->d[4] & 0x1Fu);
    /* 0x09A006 add.l $9a03e(pc, d4.w), d0 */
    r->d[0] = r->d[0] + rd32(m, 0x9A03Eu + (uint32_t)(int32_t)(int16_t)r->d[4] * 8u);
    /* 0x09A00A nop */
    /* 0x09A00C add.l $9a042(pc, d4.w), d1 */
    r->d[1] = r->d[1] + rd32(m, 0x9A042u + (uint32_t)(int32_t)(int16_t)r->d[4] * 8u);
    /* 0x09A010 nop */
    /* 0x09A012 move.w $1a(a3), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[3] + 0x1Au));
    /* 0x09A016 lsr.w #$4, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[4] >> 0x4u);
    /* 0x09A018 addi.w #$10, d4 */
    r->d[4] = set_word(r->d[4], r->d[4] + 0x10u);
    /* 0x09A01C lsr.w #$5, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[4] >> 0x5u);
    /* 0x09A01E andi.w #$1f, d4 */
    r->d[4] = set_word(r->d[4], r->d[4] & 0x1Fu);
    /* 0x09A022 lsl.w #$3, d4 */
    r->d[4] = set_word(r->d[4], r->d[4] << 0x3u);
    /* 0x09A024 addi.w #$100, d4 */
    r->d[4] = set_word(r->d[4], r->d[4] + 0x100u);
    /* 0x09A028 swap d4 */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);
    /* 0x09A02A move.w #$3000, d4 */
    r->d[4] = set_word(r->d[4], 0x3000u);
    /* 0x09A02E jsr $42dfc.l */
    push_long(m, r, 0x9A034u);
    if (rom_042DFC(m, r) < 0) {
        return -1;
    }
    /* 0x09A034 beq.b $9a03c */
    if ((r->sr & 4u) != 0u) {
        goto L_09A03C;
    }
    /* 0x09A036 move.w #$7, $46(a3) */
    wr16(m, r->a[3] + 0x46u, 0x7u);
L_09A03C:
    /* 0x09A03C rts */
    r->a[7] += 4u;
    return 0;
}
