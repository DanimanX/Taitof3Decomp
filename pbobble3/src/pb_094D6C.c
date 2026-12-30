/* ROM 0x094D6C: initialize character select bitmask and timer A5-0x3F4, advance state A5-0x3F8, and run 0x094D7A tick. */
#include "pb_auto.h"

/* ROM 0x09609A: decrement scroll offsets A5-0x640 and A5-0x638 by 0x8000. */
static int sub_09609A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr32(m, a5 - 0x0640u, rd32(m, a5 - 0x0640u) - 0x8000u); /* 0x09609A subi.l #$8000, -$640(a5) */
    wr32(m, a5 - 0x0638u, rd32(m, a5 - 0x0638u) - 0x8000u); /* 0x0960A2 subi.l #$8000, -$638(a5) */
    r->a[7] += 4u;                                          /* 0x0960AA rts */
    return 0;
}

/* ROM 0x094D7A: update character select scroll, redraw UI via Pb_094F10, and tick timer A5-0x3F4. */
static int sub_094D7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t timer;
    int rc;

    push_long(m, r, 0x00094D7Eu);                   /* 0x094D7A bsr.w $9609a */
    if ((rc = sub_09609A(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x00094D82u);                   /* 0x094D7E bsr.w $94f10 */
    if ((rc = Pb_094F10(m, r)) < 0) {
        return rc;
    }
    timer = (int16_t)(rd16(m, a5 - 0x03F4u) - 1u);  /* 0x094D82 subq.w #$1, -$3f4(a5) */
    wr16(m, a5 - 0x03F4u, (uint16_t)timer);
    if (timer < 0) {                                /* 0x094D86 bpl.b $94d8c (no capture reaches it yet, not counted) */
        wr16(m, a5 - 0x03F8u, (uint16_t)(rd16(m, a5 - 0x03F8u) + 1u)); /* 0x094D88 addq.w #$1, -$3f8(a5) (no capture reaches it yet, not counted) */
    }
    r->a[7] += 4u;                                  /* 0x094D8C rts */
    return 0;
}

int Pb_094D6C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    push_long(m, r, 0x00094D70u);                   /* 0x094D6C bsr.w $94eec */
    if ((rc = Pb_094EEC(m, r)) < 0) {
        return rc;
    }
    wr16(m, a5 - 0x03F4u, 0x003Bu);                 /* 0x094D70 move.w #$3b, -$3f4(a5) */
    wr16(m, a5 - 0x03F8u, (uint16_t)(rd16(m, a5 - 0x03F8u) + 1u)); /* 0x094D76 addq.w #$1, -$3f8(a5) */
    return sub_094D7A(m, r);                        /* fall through to 0x094D7A */
}
