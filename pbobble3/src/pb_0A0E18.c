/* ROM 0x0A0E18: dispatch stage init/transition or continue/exit based on flags at $40AFE4/$40AFE5/$41F76C/$40B05C. */
#include "pb_auto.h"

/* 0x003E00 (no capture reaches it yet, not counted): stop/release sound entry arg0(SP+4) on C00480 ring. */
static int sub_003E00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t save_sp = sp - 24u;
    uint16_t idx = rd16(m, sp + 4u);
    uint32_t a1 = 0x00C00000u;
    uint16_t d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);
    uint32_t a0 = rd32(m, rd32(m, a5 - 0x1B5Cu) + (uint32_t)((int32_t)(int16_t)idx * 4));
    uint8_t cmd = rd8(m, a0);
    int16_t disp = (int16_t)rd16(m, 0x00003E38u + (uint32_t)cmd * 2u);
    uint32_t target = (uint32_t)((int32_t)0x00003E38u + (int32_t)disp);

    r->a[7] = save_sp;                                         /* 0x003E00 movem.l d0-d2/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[1]);
    wr32(m, save_sp + 20u, r->a[2]);

    a0 += 1u;
    r->d[0] = (uint16_t)disp;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[0] = a0;
    r->a[1] = a1;
    push_long(m, r, 0x00003E2Cu);                              /* 0x003E28 jsr $3e38(pc, d0.w) */
    if (target == 0x00003E42u) {
        uint8_t ch = rd8(m, a0) & 0x7Fu;
        uint8_t d2b = rd8(m, a5 - 0x1B54u + ch);
        r->d[0] = ch;
        if (d2b != 0u) {
            uint32_t a2;
            r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
            wr8(m, a5 - 0x1B54u + ch, 0u);
            a2 = a5 - 0x1AD4u;
            wr16(m, a2, 0x0486u);
            wr8(m, a2 + 2u, d2b);
            wr8(m, a2 + 3u, 0u);
            r->a[2] = a2 + 4u;
            push_long(m, r, 0x00003E6Au);
            Pb_003C32(m, r);
            a2 = a5 - 0x1AD4u;
            wr16(m, a2, 0x0382u);
            wr8(m, a2 + 2u, d2b);
            r->a[2] = a2 + 3u;
            push_long(m, r, 0x00003E78u);
            Pb_003C32(m, r);
        }
        r->a[7] += 4u;
    } else if (target == 0x00003E7Au) {
        uint16_t slot = (uint16_t)(((uint16_t)(rd8(m, a0) - 1u)) << 3);
        uint32_t ea;
        uint8_t v;
        slot = (uint16_t)((slot & 0xFF00u) | (uint8_t)((uint8_t)slot + rd8(m, a0 + 2u)));
        ea = a5 + (uint32_t)(int32_t)(int16_t)0xFB5Fu + (uint32_t)(int32_t)(int16_t)slot;
        v = rd8(m, ea);
        r->d[0] = v;
        if (v != 0u) {
            uint32_t a2 = a5 - 0x1AD4u;
            wr8(m, ea, 0u);
            wr16(m, a2, 0x058Fu);
            wr8(m, a2 + 2u, rd8(m, a0));
            wr8(m, a2 + 3u, rd8(m, a0 + 2u));
            wr8(m, a2 + 4u, v);
            r->a[2] = a2 + 5u;
            push_long(m, r, 0x00003EA8u);
            Pb_003C32(m, r);
        }
        r->a[7] += 4u;
    } else if (target == 0x00003EAAu) {
        r->a[7] += 4u;
    } else {
        return -1;
    }

    wr16(m, a1 + 0x480u, (uint16_t)((r->d[1] & 0xFFFFu) << 1)); /* 0x003E2C..0x003E2E */
    r->d[0] = rd32(m, save_sp + 0u);                           /* 0x003E32 movem.l (a7)+, d0-d2/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[2] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                                         /* 0x003E36 rts */
    return 0;
}

/* 0x003EAC (no capture reaches it yet, not counted): stop all active sound channels in A5-0x1B54. */
static int sub_003EAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t save_sp = sp - 32u;
    uint32_t a1 = 0x00C00000u;
    uint16_t d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);
    uint16_t d3 = 0u;
    uint16_t d2 = 0x7Fu;

    r->a[7] = save_sp;                                         /* 0x003EAC movem.l d0-d4/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);
    wr32(m, save_sp + 24u, r->a[1]);
    wr32(m, save_sp + 28u, r->a[2]);

    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[1] = a1;
    for (;;) {
        uint8_t ch = rd8(m, a5 - 0x1B54u + d3);
        if (ch != 0u) {
            uint32_t a2 = a5 - 0x1AD4u;
            wr8(m, a5 - 0x1B54u + d3, 0u);
            wr16(m, a2, 0x0486u);
            wr8(m, a2 + 2u, ch);
            wr8(m, a2 + 3u, 0u);
            r->a[2] = a2 + 4u;
            push_long(m, r, 0x00003EE2u);
            Pb_003C32(m, r);
            a2 = a5 - 0x1AD4u;
            wr16(m, a2, 0x0382u);
            wr8(m, a2 + 2u, ch);
            r->a[2] = a2 + 3u;
            push_long(m, r, 0x00003EF0u);
            Pb_003C32(m, r);
        }
        d3++;
        d2--;
        if (d2 == 0xFFFFu) {
            break;
        }
    }

    wr16(m, a1 + 0x480u, (uint16_t)((r->d[1] & 0xFFFFu) << 1));
    r->d[0] = rd32(m, save_sp + 0u);
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[2] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;
    return 0;
}

/* 0x0A3122 (no capture reaches it yet, not counted): stop pending music at $41F7F2 (or all sound). */
static int sub_0A3122(const f3mem_t *m, f3regs_t *r)
{
    int16_t track = (int16_t)rd16(m, 0x0041F7F2u);

    if (track <= 0) {                                          /* 0x0A3122..0x0A312A */
        push_long(m, r, 0x000A3120u);                          /* 0x0A311A jsr $3eac.l */
        sub_003EAC(m, r);
    } else {
        push_word(m, r, (uint16_t)track);                      /* 0x0A312C move.w $41f7f2.l, -(a7) */
        push_long(m, r, 0x000A3138u);                          /* 0x0A3132 jsr $3e00.l */
        if (sub_003E00(m, r) < 0) {
            return -1;
        }
        r->a[7] += 2u;                                         /* 0x0A3138 lea.l $2(a7), a7 */
    }
    r->a[7] += 4u;                                             /* 0x0A3120 rts */
    return 0;
}

int Pb_0A0E18(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    if (rd8(m, 0x0040AFE5u) != 0u || rd8(m, 0x0040AFE4u) != 0u) { /* 0x0A0E18..0x0A0E26 */
        /* 0x0A0E3E (no capture reaches it yet, not counted) */
        push_long(m, r, 0x000A0E42u);                          /* 0x0A0E3E bsr.w $a3122 */
        if ((rc = sub_0A3122(m, r)) < 0) {
            return rc;
        }
        wr16(m, 0x0041F772u, 0u);                              /* 0x0A0E42 move.w #$0, $41f772.l */
        return -1;                                             /* 0x0A0E4A jmp $a6ba0.l (not translated) */
    }

    if (rd16(m, 0x0041F76Cu) == 1u && rd16(m, 0x0040B05Cu) == 0u) { /* 0x0A0E28..0x0A0E38 */
        /* 0x0A0E82 (no capture reaches it yet, not counted) */
        wr16(m, 0x0041F780u, 0u);                              /* 0x0A0E82 clr.w $41f780.l */
        wr16(m, 0x0041F77Eu, (uint16_t)(rd16(m, 0x0041F77Eu) + 1u)); /* 0x0A0E88 addi.w #$1, $41f77e.l */
        push_long(m, r, 0x000A0E94u);                          /* 0x0A0E90 bsr.w $a3122 */
        if ((rc = sub_0A3122(m, r)) < 0) {
            return rc;
        }
        wr16(m, 0x0041F772u, 0u);                              /* 0x0A0E94 move.w #$0, $41f772.l */
        r->a[7] += 4u;                                         /* 0x0A0E9C rts */
        return 0;
    }

    push_long(m, r, 0x000A0E56u);                              /* 0x0A0E50 jsr $9672c.l */
    if ((rc = Pb_09672C(m, r)) < 0) {
        return rc;
    }
    wr16(m, 0x0041F772u, 0x000Fu);                             /* 0x0A0E56 move.w #$f, $41f772.l */
    r->a[7] += 4u;                                             /* 0x0A0E5E rts */
    return 0;
}
