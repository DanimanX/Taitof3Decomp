#include "gl_auto.h"

static uint32_t rotate_right(uint32_t value, uint32_t count)
{
    count &= 31u;
    return (value >> count) | (value << ((32u - count) & 31u));
}

static int local_03043A(const f3mem_t *m, f3regs_t *r);

static int local_03BBAA(const f3mem_t *m, f3regs_t *r);

static int local_03BBC8(const f3mem_t *m, f3regs_t *r);

static int local_03A3B8(const f3mem_t *m, f3regs_t *r);

/* ROM 0x03043A: Dispatch the hitbox updater according to the collision mode. */
static int local_03043A(const f3mem_t *m, f3regs_t *r)
{
    /* 0x03043A tst.b $45ec(a5) */
    /* 0x03043E bpl.b $30446 */
    if ((int8_t)(rd8(m, r->a[5] + 0x45ECu)) >= 0) {
        return Gl_030446(m, r);
    }
    /* 0x030440 jmp $30884(pc) */
    return Gl_030884(m, r);
}

/* 0x03BBAA (no capture reaches it yet, not counted): allocate an effect
 * linked to the object's primary position. */
static int local_03BBAA(const f3mem_t *m, f3regs_t *r)
{
    /* 0x03BBAA move.l $46(a4), d4 */
    r->d[4] = rd32(m, r->a[4] + 0x46u);
    /* 0x03BBAE move.w d0, d4 */
    r->d[4] = set_word(r->d[4], r->d[0]);
    /* 0x03BBB0 moveq #$b, d3 */
    r->d[3] = 0xBu;
    /* 0x03BBB2 jsr $3a3b8.l */
    push_long(m, r, 0x3BBB8u);
    if (local_03A3B8(m, r) < 0)
        return -1;
    /* 0x03BBB8 beq.b $3bbc6 */
    if ((uint32_t)(r->a[1]) == 0)
        goto loc_03BBC6;
    /* 0x03BBBA move.l a0, $64(a1) */
    wr32(m, r->a[1] + 0x64u, r->a[0]);
    /* 0x03BBBE lea.l $8(a4), a0 */
    r->a[0] = r->a[4] + 8u;
    /* 0x03BBC2 move.l a0, $60(a1) */
    wr32(m, r->a[1] + 0x60u, r->a[0]);
loc_03BBC6:
    /* 0x03BBC6 rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x03BBC8 (no capture reaches it yet, not counted): allocate an effect
 * linked to a specified position. */
static int local_03BBC8(const f3mem_t *m, f3regs_t *r)
{
    /* 0x03BBC8 move.l $46(a4), d4 */
    r->d[4] = rd32(m, r->a[4] + 0x46u);
    /* 0x03BBCC move.w d0, d4 */
    r->d[4] = set_word(r->d[4], r->d[0]);
    /* 0x03BBCE moveq #$b, d3 */
    r->d[3] = 0xBu;
    /* 0x03BBD0 jsr $3a3b8.l */
    push_long(m, r, 0x3BBD6u);
    if (local_03A3B8(m, r) < 0)
        return -1;
    /* 0x03BBD6 beq.b $3bbe0 */
    if ((uint32_t)(r->a[1]) == 0)
        goto loc_03BBE0;
    /* 0x03BBD8 move.l a0, $64(a1) */
    wr32(m, r->a[1] + 0x64u, r->a[0]);
    /* 0x03BBDC move.l a2, $60(a1) */
    wr32(m, r->a[1] + 0x60u, r->a[2]);
loc_03BBE0:
    /* 0x03BBE0 rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x03A3B8 (no capture reaches it yet, not counted): allocate and initialize
 * a $180-byte effect slot. */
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

/* ROM 0x08F336: Update and draw the paired boss attachments. */
int Gl_08F336(const f3mem_t *m, f3regs_t *r)
{
    /* 0x08F336 move.l (a7)+, $178(a4) */
    uint32_t return_address = rd32(m, r->a[7]);
    r->a[7] += 4u;
    wr32(m, r->a[4] + 0x178u, return_address);
    /* 0x08F33A cmpi.w #$3, $180(a4) */
    /* 0x08F340 bne.w $8f3b8 */
    if ((int16_t)(rd16(m, r->a[4] + 0x180u)) != (int16_t)(3u))
        goto loc_08F3B8;
    /* 0x08F344 tst.w $1c8(a4) */
    /* 0x08F348 bmi.b $8f37e */
    if ((int16_t)(rd16(m, r->a[4] + 0x1C8u)) < 0)
        goto loc_08F37E;
    /* 0x08F34A tst.w $216(a4) */
    /* 0x08F34E beq.w $8f6a0 */
    if ((uint16_t)(rd16(m, r->a[4] + 0x216u)) == 0)
        goto loc_08F6A0;
    /* 0x08F352 lea.l $134(a4), a0 */
    r->a[0] = r->a[4] + 0x134u;
    /* 0x08F356 jsr $307f8.l */
    push_long(m, r, 0x8F35Cu);
    if (Gl_0307F8(m, r) < 0)
        return -1;
    /* 0x08F35C move.w d1, d0 */
    r->d[0] = set_word(r->d[0], r->d[1]);
    /* 0x08F35E beq.b $8f37e */
    if ((uint16_t)(r->d[0]) == 0)
        goto loc_08F37E;
    /* 0x08F360 andi.w #$3fff, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x3FFFu);
    /* 0x08F364 sub.w d0, $1c8(a4) */
    wr16(m, r->a[4] + 0x1C8u, rd16(m, r->a[4] + 0x1C8u) - r->d[0]);
    /* 0x08F368 bmi.w $8f6a0 */
    if ((int16_t)(rd16(m, r->a[4] + 0x1C8u)) < 0)
        goto loc_08F6A0;
    /* 0x08F36C tst.w $3a(a4) */
    /* 0x08F370 bpl.b $8f37e */
    if ((int16_t)(rd16(m, r->a[4] + 0x3Au)) >= 0)
        goto loc_08F37E;
    /* 0x08F372 tst.w $1da(a4) */
    /* 0x08F376 bpl.b $8f37e */
    if ((int16_t)(rd16(m, r->a[4] + 0x1DAu)) >= 0)
        goto loc_08F37E;
    /* 0x08F378 move.w #$1, $1da(a4) */
    wr16(m, r->a[4] + 0x1DAu, 1u);
loc_08F37E:
    /* 0x08F37E tst.w $1ca(a4) */
    /* 0x08F382 bmi.b $8f3b8 */
    if ((int16_t)(rd16(m, r->a[4] + 0x1CAu)) < 0)
        goto loc_08F3B8;
    /* 0x08F384 tst.w $216(a4) */
    /* 0x08F388 beq.w $8f6e6 */
    if ((uint16_t)(rd16(m, r->a[4] + 0x216u)) == 0)
        goto loc_08F6E6;
    /* 0x08F38C lea.l $138(a4), a0 */
    r->a[0] = r->a[4] + 0x138u;
    /* 0x08F390 jsr $307f8.l */
    push_long(m, r, 0x8F396u);
    if (Gl_0307F8(m, r) < 0)
        return -1;
    /* 0x08F396 move.w d1, d0 */
    r->d[0] = set_word(r->d[0], r->d[1]);
    /* 0x08F398 beq.b $8f3b8 */
    if ((uint16_t)(r->d[0]) == 0)
        goto loc_08F3B8;
    /* 0x08F39A andi.w #$3fff, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x3FFFu);
    /* 0x08F39E sub.w d0, $1ca(a4) */
    wr16(m, r->a[4] + 0x1CAu, rd16(m, r->a[4] + 0x1CAu) - r->d[0]);
    /* 0x08F3A2 bmi.w $8f6e6 */
    if ((int16_t)(rd16(m, r->a[4] + 0x1CAu)) < 0)
        goto loc_08F6E6;
    /* 0x08F3A6 tst.w $3a(a4) */
    /* 0x08F3AA bpl.b $8f3b8 */
    if ((int16_t)(rd16(m, r->a[4] + 0x3Au)) >= 0)
        goto loc_08F3B8;
    /* 0x08F3AC tst.w $1dc(a4) */
    /* 0x08F3B0 bpl.b $8f3b8 */
    if ((int16_t)(rd16(m, r->a[4] + 0x1DCu)) >= 0)
        goto loc_08F3B8;
    /* 0x08F3B2 move.w #$1, $1dc(a4) */
    wr16(m, r->a[4] + 0x1DCu, 1u);
loc_08F3B8:
    /* 0x08F3B8 tst.w $216(a4) */
    /* 0x08F3BC bpl.b $8f412 */
    if ((int16_t)(rd16(m, r->a[4] + 0x216u)) >= 0)
        goto loc_08F412;
    /* 0x08F3BE tst.w $1c8(a4) */
    /* 0x08F3C2 bpl.b $8f3d0 */
    if ((int16_t)(rd16(m, r->a[4] + 0x1C8u)) >= 0)
        goto loc_08F3D0;
    /* 0x08F3C4 tst.w $20a(a4) */
    /* 0x08F3C8 bmi.w $8f46a */
    if ((int16_t)(rd16(m, r->a[4] + 0x20Au)) < 0)
        goto loc_08F46A;
    /* 0x08F3CC subq.w #$1, $20a(a4) */
    wr16(m, r->a[4] + 0x20Au, rd16(m, r->a[4] + 0x20Au) - 1u);
loc_08F3D0:
    /* 0x08F3D0 move.w $180(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x180u));
    /* 0x08F3D4 movea.l $376(a16, d0.w * 4), a0 */
    r->a[0] = rd32(m, 0x8F74Cu + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u);
    /* 0x08F3DA movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x08F3DE move.w #$20, d6 */
    r->d[6] = set_word(r->d[6], 0x20u);
    /* 0x08F3E2 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x08F3E4 asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x08F3E6 sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] - r->d[6]);
    /* 0x08F3E8 move.w #$28, d6 */
    r->d[6] = set_word(r->d[6], 0x28u);
    /* 0x08F3EC muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x08F3EE asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x08F3F0 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + r->d[6]);
    /* 0x08F3F2 addq.w #$3, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] + 3u);
    /* 0x08F3F4 cmpi.w #$2, d3 */
    /* 0x08F3F8 beq.b $8f40a */
    if ((int16_t)(r->d[3]) == (int16_t)(2u))
        goto loc_08F40A;
    /* 0x08F3FA tst.w $1da(a4) */
    /* 0x08F3FE bmi.b $8f40a */
    if ((int16_t)(rd16(m, r->a[4] + 0x1DAu)) < 0)
        goto loc_08F40A;
    /* 0x08F400 subq.w #$1, $1da(a4) */
    wr16(m, r->a[4] + 0x1DAu, rd16(m, r->a[4] + 0x1DAu) - 1u);
    /* 0x08F404 bmi.b $8f40a */
    if ((int16_t)(rd16(m, r->a[4] + 0x1DAu)) < 0)
        goto loc_08F40A;
    /* 0x08F406 move.w #$2, d3 */
    r->d[3] = set_word(r->d[3], 2u);
loc_08F40A:
    /* 0x08F40A jsr $2ebd0.l */
    push_long(m, r, 0x8F410u);
    if (Gl_02EBD0(m, r) < 0)
        return -1;
    /* 0x08F410 bra.b $8f46a */
    goto loc_08F46A;
loc_08F412:
    /* 0x08F412 tst.w $1c8(a4) */
    /* 0x08F416 bpl.b $8f422 */
    if ((int16_t)(rd16(m, r->a[4] + 0x1C8u)) >= 0)
        goto loc_08F422;
    /* 0x08F418 tst.w $20a(a4) */
    /* 0x08F41C bmi.b $8f46a */
    if ((int16_t)(rd16(m, r->a[4] + 0x20Au)) < 0)
        goto loc_08F46A;
    /* 0x08F41E subq.w #$1, $20a(a4) */
    wr16(m, r->a[4] + 0x20Au, rd16(m, r->a[4] + 0x20Au) - 1u);
loc_08F422:
    /* 0x08F422 move.w $180(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x180u));
    /* 0x08F426 movea.l $324(a16, d0.w * 4), a0 */
    r->a[0] = rd32(m, 0x8F74Cu + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u);
    /* 0x08F42C movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x08F430 move.w $1a4(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x1A4u));
    /* 0x08F434 move.w $1a6(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x1A6u));
    /* 0x08F438 move.w #$20, d6 */
    r->d[6] = set_word(r->d[6], 0x20u);
    /* 0x08F43C muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x08F43E asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x08F440 sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] - r->d[6]);
    /* 0x08F442 move.w #$28, d6 */
    r->d[6] = set_word(r->d[6], 0x28u);
    /* 0x08F446 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x08F448 asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x08F44A add.w d6, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + r->d[6]);
    /* 0x08F44C addq.w #$3, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] + 3u);
    /* 0x08F44E cmpi.w #$2, d3 */
    /* 0x08F452 beq.b $8f464 */
    if ((int16_t)(r->d[3]) == (int16_t)(2u))
        goto loc_08F464;
    /* 0x08F454 tst.w $1da(a4) */
    /* 0x08F458 bmi.b $8f464 */
    if ((int16_t)(rd16(m, r->a[4] + 0x1DAu)) < 0)
        goto loc_08F464;
    /* 0x08F45A subq.w #$1, $1da(a4) */
    wr16(m, r->a[4] + 0x1DAu, rd16(m, r->a[4] + 0x1DAu) - 1u);
    /* 0x08F45E bmi.b $8f464 */
    if ((int16_t)(rd16(m, r->a[4] + 0x1DAu)) < 0)
        goto loc_08F464;
    /* 0x08F460 move.w #$2, d3 */
    r->d[3] = set_word(r->d[3], 2u);
loc_08F464:
    /* 0x08F464 jsr $2ebd0.l */
    push_long(m, r, 0x8F46Au);
    if (Gl_02EBD0(m, r) < 0)
        return -1;
loc_08F46A:
    /* 0x08F46A tst.w $216(a4) */
    /* 0x08F46E bpl.b $8f4c4 */
    if ((int16_t)(rd16(m, r->a[4] + 0x216u)) >= 0)
        goto loc_08F4C4;
    /* 0x08F470 tst.w $1ca(a4) */
    /* 0x08F474 bpl.b $8f482 */
    if ((int16_t)(rd16(m, r->a[4] + 0x1CAu)) >= 0)
        goto loc_08F482;
    /* 0x08F476 tst.w $20c(a4) */
    /* 0x08F47A bmi.w $8f51c */
    if ((int16_t)(rd16(m, r->a[4] + 0x20Cu)) < 0)
        goto loc_08F51C;
    /* 0x08F47E subq.w #$1, $20c(a4) */
    wr16(m, r->a[4] + 0x20Cu, rd16(m, r->a[4] + 0x20Cu) - 1u);
loc_08F482:
    /* 0x08F482 move.w $180(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x180u));
    /* 0x08F486 movea.l $2d4(a16, d0.w * 4), a0 */
    r->a[0] = rd32(m, 0x8F75Cu + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u);
    /* 0x08F48C movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x08F490 move.w #$20, d6 */
    r->d[6] = set_word(r->d[6], 0x20u);
    /* 0x08F494 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x08F496 asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x08F498 add.w d6, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + r->d[6]);
    /* 0x08F49A move.w #$28, d6 */
    r->d[6] = set_word(r->d[6], 0x28u);
    /* 0x08F49E muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x08F4A0 asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x08F4A2 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + r->d[6]);
    /* 0x08F4A4 addq.w #$3, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] + 3u);
    /* 0x08F4A6 cmpi.w #$2, d3 */
    /* 0x08F4AA beq.b $8f4bc */
    if ((int16_t)(r->d[3]) == (int16_t)(2u))
        goto loc_08F4BC;
    /* 0x08F4AC tst.w $1dc(a4) */
    /* 0x08F4B0 bmi.b $8f4bc */
    if ((int16_t)(rd16(m, r->a[4] + 0x1DCu)) < 0)
        goto loc_08F4BC;
    /* 0x08F4B2 subq.w #$1, $1dc(a4) */
    wr16(m, r->a[4] + 0x1DCu, rd16(m, r->a[4] + 0x1DCu) - 1u);
    /* 0x08F4B6 bmi.b $8f4bc */
    if ((int16_t)(rd16(m, r->a[4] + 0x1DCu)) < 0)
        goto loc_08F4BC;
    /* 0x08F4B8 move.w #$2, d3 */
    r->d[3] = set_word(r->d[3], 2u);
loc_08F4BC:
    /* 0x08F4BC jsr $2ebd0.l */
    push_long(m, r, 0x8F4C2u);
    if (Gl_02EBD0(m, r) < 0)
        return -1;
    /* 0x08F4C2 bra.b $8f51c */
    goto loc_08F51C;
loc_08F4C4:
    /* 0x08F4C4 tst.w $1ca(a4) */
    /* 0x08F4C8 bpl.b $8f4d4 */
    if ((int16_t)(rd16(m, r->a[4] + 0x1CAu)) >= 0)
        goto loc_08F4D4;
    /* 0x08F4CA tst.w $20c(a4) */
    /* 0x08F4CE bmi.b $8f51c */
    if ((int16_t)(rd16(m, r->a[4] + 0x20Cu)) < 0)
        goto loc_08F51C;
    /* 0x08F4D0 subq.w #$1, $20c(a4) */
    wr16(m, r->a[4] + 0x20Cu, rd16(m, r->a[4] + 0x20Cu) - 1u);
loc_08F4D4:
    /* 0x08F4D4 move.w $180(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x180u));
    /* 0x08F4D8 movea.l $282(a16, d0.w * 4), a0 */
    r->a[0] = rd32(m, 0x8F75Cu + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u);
    /* 0x08F4DE movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x08F4E2 move.w $1a8(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x1A8u));
    /* 0x08F4E6 move.w $1aa(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x1AAu));
    /* 0x08F4EA move.w #$20, d6 */
    r->d[6] = set_word(r->d[6], 0x20u);
    /* 0x08F4EE muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x08F4F0 asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x08F4F2 add.w d6, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + r->d[6]);
    /* 0x08F4F4 move.w #$28, d6 */
    r->d[6] = set_word(r->d[6], 0x28u);
    /* 0x08F4F8 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x08F4FA asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x08F4FC add.w d6, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + r->d[6]);
    /* 0x08F4FE addq.w #$3, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] + 3u);
    /* 0x08F500 cmpi.w #$2, d3 */
    /* 0x08F504 beq.b $8f516 */
    if ((int16_t)(r->d[3]) == (int16_t)(2u))
        goto loc_08F516;
    /* 0x08F506 tst.w $1dc(a4) */
    /* 0x08F50A bmi.b $8f516 */
    if ((int16_t)(rd16(m, r->a[4] + 0x1DCu)) < 0)
        goto loc_08F516;
    /* 0x08F50C subq.w #$1, $1dc(a4) */
    wr16(m, r->a[4] + 0x1DCu, rd16(m, r->a[4] + 0x1DCu) - 1u);
    /* 0x08F510 bmi.b $8f516 */
    if ((int16_t)(rd16(m, r->a[4] + 0x1DCu)) < 0)
        goto loc_08F516;
    /* 0x08F512 move.w #$2, d3 */
    r->d[3] = set_word(r->d[3], 2u);
loc_08F516:
    /* 0x08F516 jsr $2ebd0.l */
    push_long(m, r, 0x8F51Cu);
    if (Gl_02EBD0(m, r) < 0)
        return -1;
loc_08F51C:
    /* 0x08F51C cmpi.w #$3, $180(a4) */
    /* 0x08F522 bne.w $8f69a */
    if ((int16_t)(rd16(m, r->a[4] + 0x180u)) != (int16_t)(3u))
        goto loc_08F69A;
    /* 0x08F526 tst.w $216(a4) */
    /* 0x08F52A bpl.b $8f588 */
    if ((int16_t)(rd16(m, r->a[4] + 0x216u)) >= 0)
        goto loc_08F588;
    /* 0x08F52C tst.w $1c8(a4) */
    /* 0x08F530 bmi.w $8f5e0 */
    if ((int16_t)(rd16(m, r->a[4] + 0x1C8u)) < 0)
        goto loc_08F5E0;
    /* 0x08F534 lea.l $134(a4), a0 */
    r->a[0] = r->a[4] + 0x134u;
    /* 0x08F538 move.w $24(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));
    /* 0x08F53C move.w $26(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x26u));
    /* 0x08F540 subi.w #$47, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] - 0x47u);
    /* 0x08F544 subi.w #$20, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] - 0x20u);
    /* 0x08F548 subi.w #$25, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] - 0x25u);
    /* 0x08F54C addi.w #$28, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + 0x28u);
    /* 0x08F550 move.w $1c8(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x1C8u));
    /* 0x08F554 swap d2 */
    r->d[2] = rotate_right(r->d[2], 16u);
    /* 0x08F556 move.w #$3, d2 */
    r->d[2] = set_word(r->d[2], 3u);
    /* 0x08F55A move.w #$3, d3 */
    r->d[3] = set_word(r->d[3], 3u);
    /* 0x08F55E move.w $44(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x08F562 movem.l $8(a4), d5-d7 */
    r->d[5] = rd32(m, r->a[4] + 8u);
    r->d[6] = rd32(m, r->a[4] + 8u + 4u);
    r->d[7] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x08F568 subi.l #$58c0, d5 */
    r->d[5] = r->d[5] - 0x58C0u;
    /* 0x08F56E subi.l #$2800, d5 */
    r->d[5] = r->d[5] - 0x2800u;
    /* 0x08F574 subi.l #$2e40, d6 */
    r->d[6] = r->d[6] - 0x2E40u;
    /* 0x08F57A addi.l #$3200, d6 */
    r->d[6] = r->d[6] + 0x3200u;
    /* 0x08F580 jsr $3043a.l */
    push_long(m, r, 0x8F586u);
    if (local_03043A(m, r) < 0)
        return -1;
    /* 0x08F586 bra.b $8f5e0 */
    goto loc_08F5E0;
loc_08F588:
    /* 0x08F588 tst.w $1c8(a4) */
    /* 0x08F58C bmi.b $8f5e0 */
    if ((int16_t)(rd16(m, r->a[4] + 0x1C8u)) < 0)
        goto loc_08F5E0;
    /* 0x08F58E lea.l $134(a4), a0 */
    r->a[0] = r->a[4] + 0x134u;
    /* 0x08F592 move.w $1a4(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x1A4u));
    /* 0x08F596 move.w $1a6(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x1A6u));
    /* 0x08F59A subi.w #$47, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] - 0x47u);
    /* 0x08F59E subi.w #$20, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] - 0x20u);
    /* 0x08F5A2 subi.w #$25, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] - 0x25u);
    /* 0x08F5A6 addi.w #$28, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + 0x28u);
    /* 0x08F5AA move.w $1c8(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x1C8u));
    /* 0x08F5AE swap d2 */
    r->d[2] = rotate_right(r->d[2], 16u);
    /* 0x08F5B0 move.w #$3, d2 */
    r->d[2] = set_word(r->d[2], 3u);
    /* 0x08F5B4 move.w #$3, d3 */
    r->d[3] = set_word(r->d[3], 3u);
    /* 0x08F5B8 move.w $44(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x08F5BC movem.l $9c(a4), d5-d7 */
    r->d[5] = rd32(m, r->a[4] + 0x9Cu);
    r->d[6] = rd32(m, r->a[4] + 0x9Cu + 4u);
    r->d[7] = rd32(m, r->a[4] + 0x9Cu + 8u);
    /* 0x08F5C2 subi.l #$58c0, d5 */
    r->d[5] = r->d[5] - 0x58C0u;
    /* 0x08F5C8 subi.l #$2800, d5 */
    r->d[5] = r->d[5] - 0x2800u;
    /* 0x08F5CE subi.l #$2e40, d6 */
    r->d[6] = r->d[6] - 0x2E40u;
    /* 0x08F5D4 addi.l #$3200, d6 */
    r->d[6] = r->d[6] + 0x3200u;
    /* 0x08F5DA jsr $306e6.l */
    push_long(m, r, 0x8F5E0u);
    if (Gl_0306E6(m, r) < 0)
        return -1;
loc_08F5E0:
    /* 0x08F5E0 tst.w $216(a4) */
    /* 0x08F5E4 bpl.b $8f642 */
    if ((int16_t)(rd16(m, r->a[4] + 0x216u)) >= 0)
        goto loc_08F642;
    /* 0x08F5E6 tst.w $1ca(a4) */
    /* 0x08F5EA bmi.w $8f69a */
    if ((int16_t)(rd16(m, r->a[4] + 0x1CAu)) < 0)
        goto loc_08F69A;
    /* 0x08F5EE lea.l $138(a4), a0 */
    r->a[0] = r->a[4] + 0x138u;
    /* 0x08F5F2 move.w $24(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));
    /* 0x08F5F6 move.w $26(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x26u));
    /* 0x08F5FA addi.w #$47, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x47u);
    /* 0x08F5FE addi.w #$20, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x20u);
    /* 0x08F602 subi.w #$25, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] - 0x25u);
    /* 0x08F606 addi.w #$28, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + 0x28u);
    /* 0x08F60A move.w $1ca(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x1CAu));
    /* 0x08F60E swap d2 */
    r->d[2] = rotate_right(r->d[2], 16u);
    /* 0x08F610 move.w #$3, d2 */
    r->d[2] = set_word(r->d[2], 3u);
    /* 0x08F614 move.w #$3, d3 */
    r->d[3] = set_word(r->d[3], 3u);
    /* 0x08F618 move.w $44(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x08F61C movem.l $8(a4), d5-d7 */
    r->d[5] = rd32(m, r->a[4] + 8u);
    r->d[6] = rd32(m, r->a[4] + 8u + 4u);
    r->d[7] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x08F622 addi.l #$58c0, d5 */
    r->d[5] = r->d[5] + 0x58C0u;
    /* 0x08F628 addi.l #$2800, d5 */
    r->d[5] = r->d[5] + 0x2800u;
    /* 0x08F62E subi.l #$2e40, d6 */
    r->d[6] = r->d[6] - 0x2E40u;
    /* 0x08F634 addi.l #$3200, d6 */
    r->d[6] = r->d[6] + 0x3200u;
    /* 0x08F63A jsr $3043a.l */
    push_long(m, r, 0x8F640u);
    if (local_03043A(m, r) < 0)
        return -1;
    /* 0x08F640 bra.b $8f69a */
    goto loc_08F69A;
loc_08F642:
    /* 0x08F642 tst.w $1ca(a4) */
    /* 0x08F646 bmi.b $8f69a */
    if ((int16_t)(rd16(m, r->a[4] + 0x1CAu)) < 0)
        goto loc_08F69A;
    /* 0x08F648 lea.l $138(a4), a0 */
    r->a[0] = r->a[4] + 0x138u;
    /* 0x08F64C move.w $1a8(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x1A8u));
    /* 0x08F650 move.w $1aa(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x1AAu));
    /* 0x08F654 addi.w #$47, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x47u);
    /* 0x08F658 addi.w #$20, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x20u);
    /* 0x08F65C subi.w #$25, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] - 0x25u);
    /* 0x08F660 addi.w #$28, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + 0x28u);
    /* 0x08F664 move.w $1ca(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x1CAu));
    /* 0x08F668 swap d2 */
    r->d[2] = rotate_right(r->d[2], 16u);
    /* 0x08F66A move.w #$3, d2 */
    r->d[2] = set_word(r->d[2], 3u);
    /* 0x08F66E move.w #$3, d3 */
    r->d[3] = set_word(r->d[3], 3u);
    /* 0x08F672 move.w $44(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x08F676 movem.l $a8(a4), d5-d7 */
    r->d[5] = rd32(m, r->a[4] + 0xA8u);
    r->d[6] = rd32(m, r->a[4] + 0xA8u + 4u);
    r->d[7] = rd32(m, r->a[4] + 0xA8u + 8u);
    /* 0x08F67C addi.l #$58c0, d5 */
    r->d[5] = r->d[5] + 0x58C0u;
    /* 0x08F682 addi.l #$2800, d5 */
    r->d[5] = r->d[5] + 0x2800u;
    /* 0x08F688 subi.l #$2e40, d6 */
    r->d[6] = r->d[6] - 0x2E40u;
    /* 0x08F68E addi.l #$3200, d6 */
    r->d[6] = r->d[6] + 0x3200u;
    /* 0x08F694 jsr $306e6.l */
    push_long(m, r, 0x8F69Au);
    if (Gl_0306E6(m, r) < 0)
        return -1;
loc_08F69A:
    /* 0x08F69A movea.l $178(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x178u);
    /* 0x08F69E jmp (a0) */
    return 0;  /* The entry return address was popped into the object. */
loc_08F6A0:
    /* 0x08F6A0 move.l #$10000, d0 */
    r->d[0] = 0x10000u;
    /* 0x08F6A6 jsr $1f24.l */
    push_long(m, r, 0x8F6ACu);
    if (Gl_001F24(m, r) < 0)
        return -1;
    /* 0x08F6AC bclr.b #$2, $23f(a4) */
    wr8(m, r->a[4] + 0x23Fu, rd8(m, r->a[4] + 0x23Fu) & ~(1u << 2u));
    /* 0x08F6B2 move.w #$17, $20a(a4) */
    wr16(m, r->a[4] + 0x20Au, 0x17u);
    /* 0x08F6B8 move.w #$1, d0 */
    r->d[0] = set_word(r->d[0], 1u);
    /* 0x08F6BC lea.l $91048(pc), a0 */
    r->a[0] = 0x91048u;
    /* 0x08F6C0 cmpi.w #$4, $22e(a4) */
    /* 0x08F6C6 bge.b $8f6d2 */
    if ((int16_t)(rd16(m, r->a[4] + 0x22Eu)) >= (int16_t)(4u))
        goto loc_08F6D2;
    /* 0x08F6C8 jsr $3bbaa.l */
    push_long(m, r, 0x8F6CEu);
    if (local_03BBAA(m, r) < 0)
        return -1;
    /* 0x08F6CE bra.w $8f37e */
    goto loc_08F37E;
loc_08F6D2:
    /* 0x08F6D2 lea.l $9c(a4), a2 */
    r->a[2] = r->a[4] + 0x9Cu;
    /* 0x08F6D6 jsr $3bbc8.l */
    push_long(m, r, 0x8F6DCu);
    if (local_03BBC8(m, r) < 0)
        return -1;
    /* 0x08F6DC move.w #$ffff, $1c8(a4) */
    wr16(m, r->a[4] + 0x1C8u, 0xFFFFu);
    /* 0x08F6E2 bra.w $8f37e */
    goto loc_08F37E;
loc_08F6E6:
    /* 0x08F6E6 move.l #$10000, d0 */
    r->d[0] = 0x10000u;
    /* 0x08F6EC jsr $1f24.l */
    push_long(m, r, 0x8F6F2u);
    if (Gl_001F24(m, r) < 0)
        return -1;
    /* 0x08F6F2 bclr.b #$3, $23f(a4) */
    wr8(m, r->a[4] + 0x23Fu, rd8(m, r->a[4] + 0x23Fu) & ~(1u << 3u));
    /* 0x08F6F8 move.w #$17, $20c(a4) */
    wr16(m, r->a[4] + 0x20Cu, 0x17u);
    /* 0x08F6FE move.w #$0, d0 */
    r->d[0] = set_word(r->d[0], 0u);
    /* 0x08F702 lea.l $91048(pc), a0 */
    r->a[0] = 0x91048u;
    /* 0x08F706 cmpi.w #$4, $22e(a4) */
    /* 0x08F70C bge.b $8f718 */
    if ((int16_t)(rd16(m, r->a[4] + 0x22Eu)) >= (int16_t)(4u))
        goto loc_08F718;
    /* 0x08F70E jsr $3bbaa.l */
    push_long(m, r, 0x8F714u);
    if (local_03BBAA(m, r) < 0)
        return -1;
    /* 0x08F714 bra.w $8f3b8 */
    goto loc_08F3B8;
loc_08F718:
    /* 0x08F718 lea.l $a8(a4), a2 */
    r->a[2] = r->a[4] + 0xA8u;
    /* 0x08F71C jsr $3bbc8.l */
    push_long(m, r, 0x8F722u);
    if (local_03BBC8(m, r) < 0)
        return -1;
    /* 0x08F722 move.w #$ffff, $1ca(a4) */
    wr16(m, r->a[4] + 0x1CAu, 0xFFFFu);
    /* 0x08F728 bra.w $8f69a */
    goto loc_08F69A;
}
