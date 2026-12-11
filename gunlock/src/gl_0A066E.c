/* ROM 0x0A066E: same debris spawn as 0x0A05AC for the second countdown
 * (0x12-A4+0x69, speed A4+0x64), but both D6/D7 offsets come from table
 * 0xA071A and are biased by +0x1000, and D1 is computed before the facing
 * test. Sound 0x58 when byte 0xA059C+index is set. */
#include "gl_auto.h"

#define W16(x, v) ((x) = ((x) & 0xFFFF0000u) | (uint16_t)(v))
#define B8(x, v)  ((x) = ((x) & 0xFFFFFF00u) | (uint8_t)(v))

/* ROM 0x0B55EA: copy the staging packet into the sound ring and advance its index. */
static void sGl_0B55EA(const f3mem_t *m, f3regs_t *r, uint32_t return_pc,
                       uint16_t *index, uint16_t header, const uint8_t *payload)
{
    uint32_t staging = r->a[5] + 0x7122u;
    unsigned count = header >> 8;

    wr16(m, staging, header);
    for (unsigned i = 0; i < count - 2u; ++i)
        wr8(m, staging + 2u + i, payload[i]);
    push_long(m, r, return_pc);

    for (unsigned i = 0; i < count; ++i) {
        wr8(m, 0x00C00000u + *index, rd8(m, staging + i));
        *index = (uint16_t)((*index + 1u) & 0x03FFu);
    }
    r->a[7] += 4u;
}

/* ROM 0x0B574E: queue a replacement and two setup packets for a sound effect. */
static void sGl_0B574E(const f3mem_t *m, f3regs_t *r, uint16_t *index, uint32_t effect)
{
    uint8_t bank = rd8(m, effect);
    uint8_t channel = rd8(m, effect + 2u);
    uint16_t slot_offset = (uint16_t)((bank - 1u) * 8u);
    uint32_t slot;
    uint8_t current, replacement;
    uint8_t payload[3], setup[4], start[4];

    slot_offset = (uint16_t)((slot_offset & 0xFF00u) | (uint8_t)(slot_offset + channel));
    slot = r->a[5] + 0x7075u + (uint32_t)(int16_t)slot_offset;
    push_long(m, r, slot);
    current = rd8(m, slot);
    replacement = rd8(m, effect + 5u);

    if (current != 0u) {
        payload[0] = bank; payload[1] = channel; payload[2] = current;
        sGl_0B55EA(m, r, 0x000B577Eu, index, 0x058Fu, payload);
    }
    setup[0] = bank; setup[1] = channel;
    setup[2] = rd8(m, effect + 3u); setup[3] = rd8(m, effect + 4u);
    sGl_0B55EA(m, r, 0x000B5798u, index, 0x068Du, setup);
    start[0] = bank; start[1] = channel;
    start[2] = replacement; start[3] = rd8(m, effect + 1u);
    sGl_0B55EA(m, r, 0x000B57B2u, index, 0x068Eu, start);

    wr8(m, rd32(m, r->a[7]), replacement);
    r->a[7] += 8u;
}

/* ROM 0x0B562A: conditional sound command dispatch (D6 of the caller is untouched). */
static int sGl_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t entry_sp = r->a[7];
    int16_t command;
    uint16_t index;
    uint32_t table, descriptor;
    uint8_t kind;
    int i;

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) >= 0 &&
        (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u)) {
        r->a[7] += 4u;
        return 0;
    }
    if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {
        r->a[7] += 4u;
        return 0;
    }

    for (i = 2; i >= 0; --i)
        push_long(m, r, r->a[i]);
    for (i = 2; i >= 0; --i)
        push_long(m, r, r->d[i]);

    command = (int16_t)rd16(m, entry_sp + 4u);
    if (rd8(m, a5 + 0x70A0u) == 0u && command >= 0 &&
        command <= (int16_t)rd16(m, 0x000B5EB4u)) {
        index = rd16(m, 0x00C00480u) >> 1;
        table = rd32(m, a5 + 0x709Cu);
        descriptor = rd32(m, table + (uint32_t)command * 4u);
        kind = rd8(m, descriptor);
        if (kind != 2u)
            return -1;
        push_long(m, r, 0x000B5682u);
        sGl_0B574E(m, r, &index, descriptor + 1u);
        wr16(m, 0x00C00480u, (uint16_t)(index * 2u));
    }
    r->a[7] = entry_sp + 4u;
    return 0;
}

/* ROM 0x03A606: grab a free 0x80-byte slot in the 0x41C608 / 0x41DE08 lists,
 * fill it from D3/D0-D2/D4; A1 = 0 when every slot is busy (CC: Z set). */
static int sub_3A606(const f3mem_t *m, f3regs_t *r)
{
    uint8_t b;
    uint32_t a1;
    int i, found = 0;

    push_long(m, r, r->d[7]);                           /* 0x03A606 move.l d7,-(a7) */
    b = (uint8_t)(rd8(m, r->a[5] + 0x620Du) ^ 0xFFu);   /* 0x03A608 not.b $620d(a5) */
    wr8(m, r->a[5] + 0x620Du, b);

    if ((b & 0x80u) != 0u) {
        a1 = 0x0041DE08u;
        for (i = 0; i <= 0x2F && !found; i++) {
            a1 -= 0x80u;
            if (rd16(m, a1) == 0u)
                found = 1;
        }
        if (!found)
            a1 = 0u;
    } else {
        a1 = 0x0041C608u;
        for (i = 0; i <= 0x2F && !found; i++) {
            if (rd16(m, a1) == 0u)
                found = 1;
            else
                a1 += 0x80u;
        }
        if (!found)
            a1 = 0u;
    }

    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = a1;

    if (a1 != 0u) {
        wr16(m, a1, (uint16_t)r->d[3]);
        wr32(m, a1 + 4u, rd32(m, 0x0394B4u + (uint32_t)(int32_t)(int16_t)r->d[3] * 4u));
        wr32(m, a1 + 8u, r->d[0]);
        wr32(m, a1 + 12u, r->d[1]);
        wr32(m, a1 + 16u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);
        wr32(m, a1 + 0x3Cu, 0u);
        wr16(m, a1 + 0x34u, 0u);
        wr16(m, a1 + 0x3Au, 0u);
        wr16(m, a1 + 0x24u, 0x07FFu);
        wr16(m, a1 + 0x26u, 0x07FFu);
    }
    r->a[7] += 4u;                                      /* 0x03A67A rts (caller pushed the return address) */
    return (a1 != 0u);
}

int Gl_0A066E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t ea;

    if (rd32(m, a4 + 0x64u) == 0u)                      /* 0x0A066E tst.l $64(a4) ; beq $a0680 */
        goto done;
    r->d[6] = 0x00000012u;                              /* 0x0A0674 moveq #$12, d6 */
    B8(r->d[6], (uint8_t)((uint8_t)r->d[6] - rd8(m, a4 + 0x69u))); /* 0x0A0676 sub.b $69(a4), d6 */
    if ((int8_t)(uint8_t)r->d[6] >= 0x10)               /* 0x0A067A cmpi.b #$10, d6 ; blt $a0682 */
        goto done;

    if (rd8(m, 0x000A059Cu + (uint32_t)(uint8_t)r->d[6]) != 0u) { /* 0x0A0682 tst.b $a059c(pc,d6.w) */
        push_word(m, r, 0x0058u);                       /* 0x0A068A move.w #$58, -(a7) */
        push_long(m, r, 0x000A0694u);                   /* 0x0A068E jsr $b562a.l */
        if (sGl_0B562A(m, r) < 0) return -1;
        r->a[7] += 2u;                                  /* 0x0A0694 addq.l #$2, a7 */
    }

    B8(r->d[2], (uint8_t)r->d[6]);                      /* 0x0A0696 move.b d6, d2 */
    W16(r->d[2], (uint16_t)r->d[2] & 3u);               /* 0x0A0698 andi.w #$3, d2 */
    if ((uint16_t)r->d[2] >= 3u)                        /* 0x0A069C cmpi.w #$3, d2 ; bcc $a0680 */
        goto done;

    W16(r->d[6], (uint16_t)(int16_t)(int8_t)(uint8_t)r->d[6]); /* 0x0A06A2 ext.w d6 */
    W16(r->d[6], (uint16_t)((uint16_t)r->d[6] >> 2));   /* 0x0A06A4 lsr.w #$2, d6 */
    W16(r->d[6], (uint16_t)((uint16_t)r->d[6] + (uint16_t)r->d[2])); /* 0x0A06A6 add.w d2, d6 */
    W16(r->d[6], (uint16_t)r->d[6] & 3u);               /* 0x0A06A8 andi.w #$3, d6 */
    W16(r->d[6], (uint16_t)((uint16_t)r->d[6] + (uint16_t)r->d[6])); /* 0x0A06AC add.w d6, d6 */

    ea = 0x000A071Au + (uint32_t)(uint16_t)r->d[6] * 4u; /* 0x0A06AE movem.l $a071a(pc,d6.w), d6-d7 */
    r->d[6] = rd32(m, ea);
    r->d[7] = rd32(m, ea + 4u);
    /* 0x0A06B4 nop */
    r->d[6] += 0x1000u;                                 /* 0x0A06B6 addi.l #$1000, d6 */
    r->d[7] += 0x1000u;                                 /* 0x0A06BC addi.l #$1000, d7 */

    r->d[5] = rd32(m, a4 + 0x64u) >> 2;                 /* 0x0A06C2..0x0A06C6 lsr.l #$2, d5 */
    W16(r->d[2], (uint16_t)((uint16_t)r->d[2] + 1u));   /* 0x0A06C8 addq.w #$1, d2 */
    r->d[5] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[5]
                         * (int32_t)(int16_t)(uint16_t)r->d[2]); /* 0x0A06CA muls.w d2, d5 */
    r->d[1] = rd32(m, a4 + 0xCu) + r->d[5] + r->d[7];   /* 0x0A06CC..0x0A06D2 */

    if ((rd8(m, a4 + 0x43u) & 1u) != 0u) {              /* 0x0A06D4 btst.b #$0, $43(a4) ; beq */
        r->d[5] = 0u - r->d[5];                         /* 0x0A06DC neg.l d5 */
        r->d[6] = 0u - r->d[6];                         /* 0x0A06DE neg.l d6 */
    }
    r->d[0] = rd32(m, a4 + 8u) + r->d[5] + r->d[6];     /* 0x0A06E0..0x0A06E6 */
    r->d[2] = rd32(m, a4 + 0x10u);                      /* 0x0A06E8 */
    W16(r->d[3], 0x003Eu);                              /* 0x0A06EC move.w #$3e, d3 */
    if (rd32(m, a4 + 0x10u) != 0u) {                    /* 0x0A06F0 tst.l $10(a4) ; beq */
        W16(r->d[3], 0x004Eu);                          /* 0x0A06F6 move.w #$4e, d3 */
        r->d[2] -= 0x100u;                              /* 0x0A06FA subi.l #$100, d2 */
    }
    r->d[4] = 0u;                                       /* 0x0A0700 moveq #$0, d4 */
    push_long(m, r, 0x000A0708u);                       /* 0x0A0702 jsr $3a606.l */
    if (sub_3A606(m, r) == 0)                           /* 0x0A0708 beq $a0718 */
        goto done;
    wr32(m, r->a[1] + 0x18u, 0u);                       /* 0x0A070A clr.l $18(a1) */
    wr32(m, r->a[1] + 0x1Cu, rd32(m, a5 - 0x294Cu));    /* 0x0A070E move.l -$294c(a5), $1c(a1) */
    wr32(m, r->a[1] + 0x20u, 0u);                       /* 0x0A0714 clr.l $20(a1) */

done:
    r->a[7] += 4u;                                      /* 0x0A0680 / 0x0A0718 rts */
    return 0;
}
