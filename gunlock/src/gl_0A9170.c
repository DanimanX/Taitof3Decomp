/* ROM 0x0A9170: ending/credits screen fade-out, scrolling loop across yields, and exit transition. */
#include "gl_auto.h"

/* ROM 0x0B55EA: write staged packet to DPRAM ring buffer at 0xC00000. */
static void write_sound_packet(const f3mem_t *m, f3regs_t *r, uint32_t return_pc,
                               uint16_t *index, uint16_t header, const uint8_t *payload)
{
    uint32_t staging = r->a[5] + 0x7122u;
    unsigned count = header >> 8;

    wr16(m, staging, header);
    for (unsigned i = 0; i < count - 2u; ++i)
        wr8(m, staging + 2u + i, payload[i]);
    push_long(m, r, return_pc);
    for (unsigned i = 0; i < count; ++i) {
        wr8(m, 0xC00000u + *index, rd8(m, staging + i));
        *index = (uint16_t)((*index + 1u) & 0x03FFu);
    }
    r->a[7] += 4u;
}

/* ROM 0x0B574E: queue a replacement and two setup packets for an effect. */
static void queue_sound_effect(const f3mem_t *m, f3regs_t *r,
                               uint16_t *index, uint32_t effect)
{
    uint8_t bank = rd8(m, effect);
    uint8_t channel = rd8(m, effect + 2u);
    uint16_t slot_offset = (uint16_t)((bank - 1u) * 8u);
    slot_offset = (slot_offset & 0xFF00u) | (uint8_t)(slot_offset + channel);
    uint32_t slot = r->a[5] + 0x7075u + (uint32_t)(int16_t)slot_offset;
    push_long(m, r, slot);
    uint8_t current = rd8(m, slot);
    uint8_t replacement = rd8(m, effect + 5u);
    if (current != 0u) {
        const uint8_t payload[] = {bank, channel, current};
        write_sound_packet(m, r, 0x000B577Eu, index, 0x058Fu, payload);
    }
    const uint8_t setup[] = {bank, channel, rd8(m, effect + 3u), rd8(m, effect + 4u)};
    write_sound_packet(m, r, 0x000B5798u, index, 0x068Du, setup);
    const uint8_t start[] = {bank, channel, replacement, rd8(m, effect + 1u)};
    write_sound_packet(m, r, 0x000B57B2u, index, 0x068Eu, start);
    wr8(m, rd32(m, r->a[7]), replacement);
    r->a[7] += 8u;
}

/* ROM 0x0B562A: conditional sound command dispatch. */
static int sGl_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t entry_sp = r->a[7];

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) >= 0 &&
        (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u)) {
        r->a[7] += 4u;
        return 0;
    }
    if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {
        r->a[7] += 4u;
        return 0;
    }

    for (int i = 2; i >= 0; --i)
        push_long(m, r, r->a[i]);
    for (int i = 2; i >= 0; --i)
        push_long(m, r, r->d[i]);

    int16_t command = (int16_t)rd16(m, entry_sp + 4u);
    if (rd8(m, a5 + 0x70A0u) == 0u && command >= 0 &&
        command <= (int16_t)rd16(m, 0x000B5EB4u)) {
        uint16_t index = rd16(m, 0x00C00480u) >> 1;
        uint32_t table = rd32(m, a5 + 0x709Cu);
        uint32_t descriptor = rd32(m, table + (uint32_t)command * 4u);
        uint8_t kind = rd8(m, descriptor);
        if (kind != 2u)
            return -1;
        push_long(m, r, 0x000B5682u);
        queue_sound_effect(m, r, &index, descriptor + 1u);
        wr16(m, 0x00C00480u, (uint16_t)(index * 2u));
    }

    r->a[7] = entry_sp + 4u;
    return 0;
}

/* ROM 0x0A923A: rebuild ending/credits sprite lists (wide 0x4E0+ path reached here). */
static int sGl_0A923A(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0u;                                            /* 0x0A923A */
    r->d[1] = 0u;                                            /* 0x0A923C */
    r->d[2] = set_word(r->d[2], 0x0113u);                    /* 0x0A923E */
    r->d[3] = set_word(r->d[3], 0x012Au);                    /* 0x0A9242 */
    r->a[0] = 0x000C65C2u;                                   /* 0x0A9246 */
    push_long(m, r, 0x000A9252u);                            /* 0x0A924C */
    if (Gl_02EA7C(m, r) < 0)
        return -1;

    if (rd8(m, 0x0040F04Du) & 1u) {                          /* 0x0A9252..0x0A925A */
        r->a[0] = 0x000C6574u;
        r->d[5] = set_word(r->d[5], 1u);
        push_long(m, r, 0x000A926Eu);
        if (Gl_02ED76(m, r) < 0)
            return -1;
    }

    r->a[0] = 0x000C65B0u;                                   /* 0x0A926E */
    if (rd16(m, 0x0040F04Cu) < 0x04E0u) {                    /* 0x0A9274..0x0A927C */
        return -1;                                           /* 0x0A9280.. (no capture reaches it yet, not counted) */
    }

    push_word(m, r, 0x001Bu);                                /* 0x0A92B4 */
    push_long(m, r, 0x000A92BEu);                            /* 0x0A92B8 jsr $b562a.l */
    if (sGl_0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                           /* 0x0A92BE */

    r->d[5] = 3u;                                            /* 0x0A92C0 */
    push_long(m, r, 0x000A92C8u);                            /* 0x0A92C2 */
    if (Gl_02EC78(m, r) < 0)
        return -1;
    r->d[5] = 2u;                                            /* 0x0A92C8 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u));   /* 0x0A92CA */
    push_long(m, r, 0x000A92D2u);                            /* 0x0A92CC */
    if (Gl_02EC78(m, r) < 0)
        return -1;
    r->d[5] = 1u;                                            /* 0x0A92D2 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u));   /* 0x0A92D4 */
    push_long(m, r, 0x000A92DCu);                            /* 0x0A92D6 */
    if (Gl_02EC78(m, r) < 0)
        return -1;
    r->d[5] = 0u;                                            /* 0x0A92DC */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u));   /* 0x0A92DE */
    push_long(m, r, 0x000A92E6u);                            /* 0x0A92E0 */
    if (Gl_02EC78(m, r) < 0)
        return -1;

    r->a[0] = 0x000C656Eu;                                   /* 0x0A92E6 */
    r->d[2] = set_word(r->d[2], 0x0113u);                    /* 0x0A92EC */
    push_long(m, r, 0x000A92F6u);                            /* 0x0A92F0 */
    if (Gl_02EA7C(m, r) < 0)
        return -1;

    r->a[0] = 0x000C6592u;                                   /* 0x0A92F6 */
    r->d[2] = set_word(r->d[2], 0x0113u);                    /* 0x0A92FC */
    wr16(m, r->a[2] + 0x08u, (uint16_t)(rd16(m, r->a[2] + 0x08u) + 1u));
    wr16(m, r->a[2] + 0x0Au, (uint16_t)(rd16(m, r->a[2] + 0x0Au) + 1u));
    wr16(m, r->a[2] + 0x0Cu, (uint16_t)(rd16(m, r->a[2] + 0x0Cu) + 1u));
    wr16(m, r->a[2] + 0x0Eu, (uint16_t)(rd16(m, r->a[2] + 0x0Eu) + 1u));

    r->d[5] = set_word(r->d[5], rd16(m, r->a[2] + 0x08u));   /* 0x0A9310 */
    if ((int16_t)(uint16_t)r->d[5] >= 0) {
        r->d[5] = set_word(r->d[5], 0u);
        push_long(m, r, 0x000A9322u);
        if (Gl_02ED76(m, r) < 0)
            return -1;
    }
    r->d[5] = set_word(r->d[5], rd16(m, r->a[2] + 0x0Au));   /* 0x0A9322 */
    if ((int16_t)(uint16_t)r->d[5] >= 0) {
        r->d[5] = set_word(r->d[5], 1u);
        push_long(m, r, 0x000A9334u);
        if (Gl_02ED76(m, r) < 0)
            return -1;
    }
    r->d[5] = set_word(r->d[5], rd16(m, r->a[2] + 0x0Cu));   /* 0x0A9334 */
    if ((int16_t)(uint16_t)r->d[5] >= 0) {
        r->d[5] = set_word(r->d[5], 2u);
        push_long(m, r, 0x000A9346u);
        if (Gl_02ED76(m, r) < 0)
            return -1;
    }
    r->d[5] = set_word(r->d[5], rd16(m, r->a[2] + 0x0Eu));   /* 0x0A9346 */
    if ((int16_t)(uint16_t)r->d[5] >= 0) {
        r->d[5] = set_word(r->d[5], 3u);
        push_long(m, r, 0x000A9358u);
        if (Gl_02ED76(m, r) < 0)
            return -1;
    }

    r->d[0] = 0u;                                            /* 0x0A9358 */
    r->d[1] = 0u;                                            /* 0x0A935A */
    r->a[0] = 0x000C65C8u;                                   /* 0x0A935C */
    push_long(m, r, 0x000A9368u);                            /* 0x0A9362 */
    if (Gl_02EA7C(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                           /* 0x0A9368 rts */
    return 0;
}

int Gl_0A9170(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a2;

    wr16(m, a5 - 0x292Eu, 0x0300u);                          /* 0x0A9170 move.w #$300, -$292e(a5) */
    wr16(m, a5 - 0x292Au, 0x0000u);                          /* 0x0A9176 move.w #$0, -$292a(a5) */
    push_long(m, r, 0x000A9182u);                            /* 0x0A917C jsr $2e3ac.l */
    if (Gl_02E3AC(m, r) < 0)
        return -1;
    wr32(m, 0x004000B4u, 0x00000000u);                       /* 0x0A9182 move.l #$0, $4000b4.l */

    /* 0x0A918C link.w a2, #$fff0 */
    push_long(m, r, r->a[2]);
    a2 = r->a[7];
    r->a[7] -= 0x10u;
    r->a[2] = a2;

    /* 0x0A9190 movem.l a2, -(a7) */
    push_long(m, r, a2);

    r->d[0] = 0u;                                            /* 0x0A9194 moveq #$0, d0 */
    for (int i = 0; i < 4; ++i) {                            /* 0x0A9196..0x0A919C move.l d0, -(a2) */
        a2 -= 4u;
        wr32(m, a2, 0u);
    }
    r->a[2] = a2;

    wr16(m, a2 + 0x04u, 0x0018u);                            /* 0x0A919E move.w #$18, $4(a2) */
    wr16(m, a2 + 0x06u, 0xFFE8u);                            /* 0x0A91A4 move.w #$ffe8, $6(a2) */
    wr16(m, a2 + 0x08u, 0xFFF0u);                            /* 0x0A91AA move.w #$fff0, $8(a2) */
    wr16(m, a2 + 0x0Au, 0xFFFBu);                            /* 0x0A91B0 move.w #$fffb, $a(a2) */
    wr16(m, a2 + 0x0Cu, 0xFFF3u);                            /* 0x0A91B6 move.w #$fff3, $c(a2) */
    wr16(m, a2 + 0x0Eu, 0xFFF6u);                            /* 0x0A91BC move.w #$fff6, $e(a2) */

    do {
        push_long(m, r, 0x000A91C8u);                        /* 0x0A91C2 jsr $a8ff6.l */
        if (Gl_0A8FF6(m, r) < 0)
            return -1;
        push_long(m, r, 0x000A91CEu);                        /* 0x0A91C8 jsr $a923a.l */
        if (sGl_0A923A(m, r) < 0)
            return -1;
        push_long(m, r, 0x000A91D4u);                        /* 0x0A91CE jsr $a9790.l */
        if (Gl_0A9790(m, r) < 0)
            return -1;
        push_word(m, r, 1u);                                 /* 0x0A91D4 move.w #$1, -(a7) */
        push_long(m, r, 0x000A91DEu);                        /* 0x0A91D8 jsr $14f2.l */
        if (Gl_0014F2(m, r) < 0 || r->pc != 0x000A91DEu)
            return -1;
        r->a[7] += 2u;                                       /* 0x0A91DE addq.l #$2, a7 */
    } while (rd16(m, 0x0040F04Cu) < 0x050Au);                /* 0x0A91E0..0x0A91E8 */

    /* 0x0A91EA movem.l (a7)+, a2 */
    a2 = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x0A91EE unlk a2 */
    r->a[7] = a2;
    r->a[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    wr32(m, 0x004000C0u, 0x00000000u);                       /* 0x0A91F0 move.l #$0, $4000c0.l */
    wr32(m, 0x004000C4u, 0x02800000u);                       /* 0x0A91FA move.l #$2800000, $4000c4.l */
    wr32(m, 0x004000B4u, 0x01400000u);                       /* 0x0A9204 move.l #$1400000, $4000b4.l */
    wr16(m, a5 - 0x292Eu, 0x0120u);                          /* 0x0A920E move.w #$120, -$292e(a5) */
    wr16(m, a5 - 0x292Au, 0x03D0u);                          /* 0x0A9214 move.w #$3d0, -$292a(a5) */
    push_long(m, r, 0x000A9220u);                            /* 0x0A921A jsr $2e3ac.l */
    if (Gl_02E3AC(m, r) < 0)
        return -1;
    push_word(m, r, 0x001Bu);                                /* 0x0A9220 move.w #$1b, -(a7) */
    push_long(m, r, 0x000A922Au);                            /* 0x0A9224 jsr $b57d2.l */
    if (Gl_0B57D2(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                           /* 0x0A922A addq.l #$2, a7 */

    push_word(m, r, 1u);                                     /* 0x0A922C move.w #$1, -(a7) */
    push_long(m, r, 0x000A9236u);                            /* 0x0A9230 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0 || r->pc != 0x000A9236u)
        return -1;
    r->a[7] += 2u;                                           /* 0x0A9236 addq.l #$2, a7 */
    r->a[7] += 4u;                                           /* 0x0A9238 rts */
    return 0;
}
