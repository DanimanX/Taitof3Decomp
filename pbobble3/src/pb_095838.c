/* ROM 0x095838: countdown timer / screen animation task on mode select until timer expires or button 4 pressed (segment-verified). */
#include "pb_auto.h"

/* ROM 0x09609A: decrement A5-0x640 and A5-0x638 long counters by 0x8000. */
static int sPb_09609A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr32(m, a5 - 0x0640u, rd32(m, a5 - 0x0640u) - 0x00008000u); /* 0x09609A subi.l #$8000, -$640(a5) */
    wr32(m, a5 - 0x0638u, rd32(m, a5 - 0x0638u) - 0x00008000u); /* 0x0960A2 subi.l #$8000, -$638(a5) */
    r->a[7] += 4u;                                  /* 0x0960AA rts */
    return 0;
}

int Pb_095838(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00095838u: goto L_095838;
    case 0x0009585Eu: goto L_09585E;
    default: return -1;
    }

L_095838:
    wr16(m, a5 + 0x3036u, 0x0002u);                 /* 0x095838 move.w #$2, $3036(a5) */
    wr16(m, a5 + 0x3034u, 0x0060u);                 /* 0x09583E move.w #$60, $3034(a5) */
    wr16(m, a5 + 0x3030u, 0x0014u);                 /* 0x095844 move.w #$14, $3030(a5) */
    wr16(m, a5 + 0x3032u, 0x0148u);                 /* 0x09584A move.w #$148, $3032(a5) */
    wr16(m, a5 + 0x3038u, 0x0001u);                 /* 0x095850 move.w #$1, $3038(a5) */
    wr16(m, a5 - 0x03F4u, 0x0293u);                 /* 0x095856 move.w #$293, -$3f4(a5) */
    r->pc = 0x0009585Cu;                            /* 0x09585C trap #$5 */
    return 0;

L_09585E:
    push_long(m, r, 0x00095862u);                   /* 0x09585E bsr.w $9609a */
    if (sPb_09609A(m, r) < 0) return -1;

    push_long(m, r, 0x00095866u);                   /* 0x095862 bsr.w $95988 */
    if (Pb_095988(m, r) < 0) return -1;

    push_long(m, r, 0x0009586Au);                   /* 0x095866 bsr.w $95aa4 */
    if (Pb_095AA4(m, r) < 0) return -1;

    push_long(m, r, 0x0009586Eu);                   /* 0x09586A bsr.w $95cb0 */
    if (Pb_095CB0(m, r) < 0) return -1;

    r->d[0] = 0u;                                   /* 0x09586E moveq #$0, d0 */
    push_long(m, r, 0x00095874u);                   /* 0x095870 bsr.w $959c6 */
    if (Pb_0959C6(m, r) < 0) return -1;

    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x03F4u)); /* 0x095874 move.w -$3f4(a5), d0 */
    r->d[1] = set_word(r->d[1], 0x0090u);           /* 0x095878 move.w #$90, d1 */
    r->d[2] = set_word(r->d[2], 0x00C0u);           /* 0x09587C move.w #$c0, d2 */
    push_long(m, r, 0x00095884u);                   /* 0x095880 bsr.w $960ac */
    if (Pb_0960AC(m, r) < 0) return -1;

    push_long(m, r, 0x00095888u);                   /* 0x095884 bsr.w $96154 */
    if (Pb_096154(m, r) < 0) return -1;

    {
        uint16_t d0w = (uint16_t)(rd16(m, a5 + 0x302Cu) - 1u); /* 0x095888..0x09588C */
        uint32_t ptr;
        uint8_t b;

        r->a[0] = 0x00080880u;                      /* 0x09588E lea.l $80880.l, a0 */
        ptr = rd32(m, 0x00080880u + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x095894 */
        b = rd8(m, ptr);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;

        if ((b & 0x10u) == 0u) {                    /* 0x095898..0x09589C btst.b #$4, d0 ; bne.b $958a4 */
            uint16_t cnt = (uint16_t)(rd16(m, a5 - 0x03F4u) - 1u); /* 0x09589E subq.w #$1, -$3f4(a5) */
            wr16(m, a5 - 0x03F4u, cnt);
            if ((cnt & 0x8000u) == 0u) {            /* 0x0958A2 bpl.b $9585c */
                r->pc = 0x0009585Cu;                /* 0x09585C trap #$5 */
                return 0;
            }
        }
    }

    push_word(m, r, 0x0014u);                       /* 0x0958A4 move.w #$14, -(a7) */
    push_long(m, r, 0x000958AEu);                   /* 0x0958A8 jsr $3c72.l */
    if (Pb_003C72(m, r) < 0) return -1;
    r->a[7] += 2u;                                  /* 0x0958AE lea.l $2(a7), a7 */
    r->pc = 0x000958B2u;                            /* 0x0958B2 rts */
    return 0;
}
