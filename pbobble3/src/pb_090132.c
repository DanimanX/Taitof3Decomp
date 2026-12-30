/* ROM 0x090132: start palette fade-in from black for stage sprite/BG palettes pointed to by table A4. */
#include "pb_auto.h"

/* ROM 0x002FF4: allocate a palette-fade slot to fade from black (ROM 0x31FA) to arg0 over 2^arg2 steps for arg3 colors at palette index arg1. */
static int sub_002FF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint16_t d0w;

    wr32(m, a6_frame, r->a[6]);                         /* 0x002FF4 link.w a6, #$0 */
    r->a[6] = a6_frame;

    r->a[7] = a6_frame - 16u;                           /* 0x002FF8 movem.l d1-d2/a0-a1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);

    r->a[1] = rd32(m, a6_frame + 8u);                   /* 0x002FFC movea.l $8(a6), a1 */
    d0w = rd16(m, a6_frame + 12u);                      /* 0x003000 move.w $c(a6), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a6_frame + 14u)); /* 0x003004 move.w $e(a6), d1 */
    r->d[2] = set_word(r->d[2], rd16(m, a6_frame + 16u)); /* 0x003008 move.w $10(a6), d2 */
    r->a[0] = 0x000031FAu;                              /* 0x00300C lea.l $31fa(pc), a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(d0w << 6));  /* 0x003010 lsl.w #$6, d0 */

    push_long(m, r, 0x003016u);                         /* 0x003012 jsr $2f00(pc) */
    Pb_002F00(m, r);

    r->d[0] = r->a[0];                                  /* 0x003016 move.l a0, d0 */

    r->d[1] = rd32(m, r->a[7] + 0u);                    /* 0x003018 movem.l (a7)+, d1-d2/a0-a1 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);

    r->a[6] = rd32(m, a6_frame);                        /* 0x00301C unlk a6 */
    r->a[7] = sp + 4u;                                  /* 0x00301E rts */
    return 0;
}

/* partial 0x0901C0: queue four consecutive 16-color palette fade-in slots starting at palette index D1 over 2^D2 steps to A0. */
static int sub_0901C0(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t ret_pcs[4] = {
        0x000901D0u, 0x000901EAu, 0x00090204u, 0x0009021Eu
    };
    int i;

    for (i = 0; i < 4; i++) {
        push_word(m, r, 0x0010u);                       /* 0x0901C0/DA/F4/0E */
        push_word(m, r, (uint16_t)r->d[2]);
        push_word(m, r, (uint16_t)r->d[1]);
        push_long(m, r, r->a[0]);
        push_long(m, r, ret_pcs[i]);
        sub_002FF4(m, r);
        r->a[7] += 0x0Au;
        if (i < 3) {
            r->a[0] += 0x40u;
            r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 1u));
        }
    }

    r->a[7] += 4u;                                      /* 0x090222 rts */
    return 0;
}

int Pb_090132(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t ret_2ff4[3] = { 0x00090146u, 0x00090160u, 0x0009017Au };
    static const uint16_t idx_2ff4[3] = { 0x01A0u, 0x01A1u, 0x01A2u };
    static const uint32_t ret_901c0[4] = { 0x0009018Eu, 0x0009019Eu, 0x000901AEu, 0x000901BEu };
    static const uint16_t idx_901c0[4] = { 0x0020u, 0x0024u, 0x0028u, 0x002Cu };
    uint32_t a4 = r->a[4];
    int i;

    for (i = 0; i < 3; i++) {                           /* 0x090132..0x09017A */
        push_word(m, r, 0x0010u);
        push_word(m, r, 0x0005u);
        push_word(m, r, idx_2ff4[i]);
        push_long(m, r, rd32(m, a4 + (uint32_t)(i * 4)));
        push_long(m, r, ret_2ff4[i]);
        sub_002FF4(m, r);
        r->a[7] += 0x0Au;
    }

    for (i = 0; i < 4; i++) {                           /* 0x09017E..0x0901BA */
        r->a[0] = rd32(m, a4 + 0x0Cu + (uint32_t)(i * 4));
        r->d[1] = set_word(r->d[1], idx_901c0[i]);
        r->d[2] = set_word(r->d[2], 0x0005u);
        push_long(m, r, ret_901c0[i]);
        sub_0901C0(m, r);
    }

    r->a[7] += 4u;                                      /* 0x0901BE rts */
    return 0;
}
