/* ROM 0x05B950: draw bordered playfield frame tiles using 0x1671DE/0x1671E4/0x1671D8 descriptors via 0x12BD1E (dead code; callee 0x12BD1E holds ROM data, captured segment-by-segment by mid-routine injection). */
#include "pb_auto.h"

static int call_12BD1E(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc,
                       uint32_t desc, uint16_t x, uint16_t y,
                       uint16_t a2, uint16_t a3, uint16_t a4, uint16_t a5)
{
    push_word(m, r, a5);
    push_word(m, r, a4);
    push_word(m, r, a3);
    push_word(m, r, a2);
    push_word(m, r, y);
    push_word(m, r, x);
    push_long(m, r, desc);
    push_long(m, r, ret_pc);                        /* jsr $12bd1e.l (ROM data at 0x12BD1E, not code) */
    r->pc = 0x0012BD1Eu;
    return 0;
}

int Pb_05B950(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d7w = (uint16_t)r->d[7];

    /* Game never reaches 0x05B950 or resumes past 0x12BD1E; segment entries are for capture coverage. */
    switch (r->pc) {
    case 0x0005B978u: goto L_05B978;
    case 0x0005B99Eu: goto L_05B99E;
    case 0x0005B9D2u: goto L_05B9D2;
    case 0x0005B9F8u: goto L_05B9F8;
    case 0x0005BA28u: goto L_05BA28;
    case 0x0005BA4Eu: goto L_05BA4E;
    case 0x0005BA76u: goto L_05BA76;
    case 0x0005BA9Eu: goto L_05BA9E;
    case 0x0005BAC6u: goto L_05BAC6;
    case 0x0005BAEEu: goto L_05BAEE;
    default: break;
    }

    d0w = 0x0058u;                                  /* 0x05B950 move.w #$58, d0 */
    d7w = 0x0008u;                                  /* 0x05B954 moveq #$8, d7 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[7] = (uint32_t)d7w;

L_05B956:
    /* 0x05B956..0x05B972: push 5, $1a1, 2, 0, $38, d0, $1671de ; jsr $12bd1e.l */
    return call_12BD1E(m, r, 0x0005B978u, 0x001671DEu, d0w, 0x0038u, 0x0000u, 0x0002u, 0x01A1u, 0x0005u);

L_05B978:
    r->a[7] += 16u;                                 /* 0x05B978 lea.l $10(a7), a7 */
    /* 0x05B97C..0x05B998: push 5, $1a1, 0, 0, $98, d0, $1671de ; jsr $12bd1e.l */
    return call_12BD1E(m, r, 0x0005B99Eu, 0x001671DEu, d0w, 0x0098u, 0x0000u, 0x0000u, 0x01A1u, 0x0005u);

L_05B99E:
    r->a[7] += 16u;                                 /* 0x05B99E lea.l $10(a7), a7 */
    d0w = (uint16_t)(d0w + 0x0010u);                /* 0x05B9A2 addi.w #$10, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    d7w = (uint16_t)(d7w - 1u);                     /* 0x05B9A6 dbra d7, $5b956 */
    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {
        goto L_05B956;
    }

    d0w = 0x0040u;                                  /* 0x05B9AA move.w #$40, d0 */
    d7w = 0x0004u;                                  /* 0x05B9AE moveq #$4, d7 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[7] = (uint32_t)d7w;

L_05B9B0:
    /* 0x05B9B0..0x05B9CC: push 5, $1a1, 0, 0, d0, $48, $1671e4 ; jsr $12bd1e.l */
    return call_12BD1E(m, r, 0x0005B9D2u, 0x001671E4u, 0x0048u, d0w, 0x0000u, 0x0000u, 0x01A1u, 0x0005u);

L_05B9D2:
    r->a[7] += 16u;                                 /* 0x05B9D2 lea.l $10(a7), a7 */
    /* 0x05B9D6..0x05B9F2: push 5, $1a1, 1, 0, d0, $e8, $1671e4 ; jsr $12bd1e.l */
    return call_12BD1E(m, r, 0x0005B9F8u, 0x001671E4u, 0x00E8u, d0w, 0x0000u, 0x0001u, 0x01A1u, 0x0005u);

L_05B9F8:
    r->a[7] += 16u;                                 /* 0x05B9F8 lea.l $10(a7), a7 */
    d0w = (uint16_t)(d0w + 0x0010u);                /* 0x05B9FC addi.w #$10, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    d7w = (uint16_t)(d7w - 1u);                     /* 0x05BA00 dbra d7, $5b9b0 */
    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {
        goto L_05B9B0;
    }

    d0w = (uint16_t)(d0w - 8u);                     /* 0x05BA04 subq.w #$8, d0 */
    r->d[0] = set_word(r->d[0], d0w);

    /* 0x05BA06..0x05BA22: push 5, $1a1, 0, 0, d0, $48, $1671e4 ; jsr $12bd1e.l */
    return call_12BD1E(m, r, 0x0005BA28u, 0x001671E4u, 0x0048u, d0w, 0x0000u, 0x0000u, 0x01A1u, 0x0005u);

L_05BA28:
    r->a[7] += 16u;                                 /* 0x05BA28 lea.l $10(a7), a7 */
    /* 0x05BA2C..0x05BA48: push 5, $1a1, 1, 0, d0, $e8, $1671e4 ; jsr $12bd1e.l */
    return call_12BD1E(m, r, 0x0005BA4Eu, 0x001671E4u, 0x00E8u, d0w, 0x0000u, 0x0001u, 0x01A1u, 0x0005u);

L_05BA4E:
    r->a[7] += 16u;                                 /* 0x05BA4E lea.l $10(a7), a7 */
    /* 0x05BA52..0x05BA70: push 5, $1a1, 2, 0, $38, $48, $1671d8 ; jsr $12bd1e.l */
    return call_12BD1E(m, r, 0x0005BA76u, 0x001671D8u, 0x0048u, 0x0038u, 0x0000u, 0x0002u, 0x01A1u, 0x0005u);

L_05BA76:
    r->a[7] += 16u;                                 /* 0x05BA76 lea.l $10(a7), a7 */
    /* 0x05BA7A..0x05BA98: push 5, $1a1, 0, 0, $98, $48, $1671d8 ; jsr $12bd1e.l */
    return call_12BD1E(m, r, 0x0005BA9Eu, 0x001671D8u, 0x0048u, 0x0098u, 0x0000u, 0x0000u, 0x01A1u, 0x0005u);

L_05BA9E:
    r->a[7] += 16u;                                 /* 0x05BA9E lea.l $10(a7), a7 */
    /* 0x05BAA2..0x05BAC0: push 5, $1a1, 3, 0, $38, $e8, $1671d8 ; jsr $12bd1e.l */
    return call_12BD1E(m, r, 0x0005BAC6u, 0x001671D8u, 0x00E8u, 0x0038u, 0x0000u, 0x0003u, 0x01A1u, 0x0005u);

L_05BAC6:
    r->a[7] += 16u;                                 /* 0x05BAC6 lea.l $10(a7), a7 */
    /* 0x05BACA..0x05BAE8: push 5, $1a1, 1, 0, $98, $e8, $1671d8 ; jsr $12bd1e.l */
    return call_12BD1E(m, r, 0x0005BAEEu, 0x001671D8u, 0x00E8u, 0x0098u, 0x0000u, 0x0001u, 0x01A1u, 0x0005u);

L_05BAEE:
    r->a[7] += 16u;                                 /* 0x05BAEE lea.l $10(a7), a7 */
    r->pc = rd32(m, r->a[7]);                       /* 0x05BAF2 rts */
    r->a[7] += 4u;
    return 0;
}
