/* ROM 0x08E628: wait for D7 frames, then set A5+0x2FD4, start palette fades from 0x08F584, and advance state to 0x08E64E. */
#include "pb_auto.h"

/* 0x08ABE0 (no capture reaches it yet, not counted): start palette fades for each non-null entry in (A0) with step shift D0.w. */
static int sub_08ABE0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    uint32_t a0 = r->a[0];
    uint32_t d3, d4 = r->d[4];

    r->a[7] = save_sp;                              /* 0x08ABE0 movem.l d0-d4/a0,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, d4);
    wr32(m, save_sp + 20u, a0);

    d4 = set_word(d4, (uint16_t)r->d[0]);           /* 0x08ABE4 move.w d0,d4 */
    r->d[4] = d4;

    for (;;) {
        uint32_t d1, d2;
        d3 = rd32(m, a0);                           /* 0x08ABE6 move.l (a0)+,d3 */
        a0 += 4u;
        if (d3 == 0u) {                             /* 0x08ABE8 beq.b $8ac06 */
            break;
        }
        d1 = rd16(m, a0);                           /* 0x08ABEA..0x08ABEE moveq #0,d1 ; moveq #0,d2 ; move.w (a0)+,d1 */
        a0 += 2u;
        d2 = rd16(m, a0);                           /* 0x08ABF0 move.w (a0)+,d2 */
        a0 += 2u;
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;
        r->a[0] = a0;

        push_word(m, r, (uint16_t)d2);              /* 0x08ABF2 move.w d2,-(a7) */
        push_word(m, r, (uint16_t)d4);              /* 0x08ABF4 move.w d4,-(a7) */
        push_word(m, r, (uint16_t)d1);              /* 0x08ABF6 move.w d1,-(a7) */
        push_long(m, r, d3);                        /* 0x08ABF8 move.l d3,-(a7) */
        push_long(m, r, 0x0008AC00u);               /* 0x08ABFA jsr $3020.l */
        if (Pb_003020(m, r) < 0) {
            return -1;
        }
        r->a[7] += 10u;                             /* 0x08AC00 lea.l $a(a7),a7 */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08AC06 movem.l (a7)+,d0-d4/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x08AC0A rts */
    return 0;
}

int Pb_08E628(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t cnt = (uint16_t)(r->d[7] - 1u);        /* 0x08E628 dbra d7,$8e61e */

    r->d[7] = set_word(r->d[7], cnt);
    if (cnt != 0xFFFFu) {
        wr32(m, a5 - 0x03DAu, 0x0008E628u);         /* 0x08E61E move.l #$8e628,-$3da(a5) */
        r->a[7] += 4u;                              /* 0x08E626 rts */
        return 0;
    }

    /* 0x08E62C (no capture reaches it yet, not counted) */
    wr8(m, a5 + 0x2FD4u, 0xFFu);                    /* 0x08E62C st.b $2fd4(a5) */
    r->a[0] = 0x0008F584u;                          /* 0x08E630 lea.l $8f584.l,a0 */
    r->d[0] = set_word(r->d[0], 0x0006u);           /* 0x08E636 move.w #$6,d0 */
    push_long(m, r, 0x0008E640u);                   /* 0x08E63A jsr $8abe0.l */
    if (sub_08ABE0(m, r) < 0) {
        return -1;
    }
    r->d[7] = set_word(r->d[7], 0x003Fu);           /* 0x08E640 move.w #$3f,d7 */
    wr32(m, a5 - 0x03DAu, 0x0008E64Eu);             /* 0x08E644 move.l #$8e64e,-$3da(a5) */
    r->a[7] += 4u;                                  /* 0x08E64C rts */
    return 0;
}
