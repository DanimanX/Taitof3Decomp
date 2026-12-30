/* ROM 0x08AC7A: load palette-fade table pointer from 0x08AC90[D0.w*4] and enqueue fade-from-black via 0x08ABB4. */
#include "pb_auto.h"

/* ROM 0x08ABB4: enqueue a NUL-terminated table of palette-fade-from-black entries at A0 via 0x002FF4 with speed/shift D0.w. */
static int sub_08ABB4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    int rc;

    r->a[7] = save_sp;                              /* 0x08ABB4 movem.l d0-d4/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);

    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]); /* 0x08ABB8 move.w d0, d4 */

    for (;;) {
        uint32_t d3 = rd32(m, r->a[0]);             /* 0x08ABBA move.l (a0)+, d3 */
        r->a[0] += 4u;
        r->d[3] = d3;
        if (d3 == 0u) {                             /* 0x08ABBC beq.b $8abda */
            break;
        }
        uint16_t d1 = rd16(m, r->a[0]);             /* 0x08ABBE..0x08ABC2 moveq #0, d1 ; move.w (a0)+, d1 */
        r->a[0] += 2u;
        r->d[1] = d1;
        uint16_t d2 = rd16(m, r->a[0]);             /* 0x08ABC0..0x08ABC4 moveq #0, d2 ; move.w (a0)+, d2 */
        r->a[0] += 2u;
        r->d[2] = d2;

        push_word(m, r, d2);                        /* 0x08ABC6 move.w d2, -(a7) */
        push_word(m, r, (uint16_t)r->d[4]);         /* 0x08ABC8 move.w d4, -(a7) */
        push_word(m, r, d1);                        /* 0x08ABCA move.w d1, -(a7) */
        push_long(m, r, d3);                        /* 0x08ABCC move.l d3, -(a7) */
        push_long(m, r, 0x0008ABD4u);               /* 0x08ABCE jsr $2ff4.l */
        push_long(m, r, r->a[6]);                   /* 0x002FF4 link.w a6, #$0 */
        r->a[6] = r->a[7];
        if ((rc = Pb_002FF8(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 10u;                             /* 0x08ABD4 lea.l $a(a7), a7 */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08ABDA movem.l (a7)+, d0-d4/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x08ABDE rts */
    return 0;
}

int Pb_08AC7A(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, r->a[0]);                       /* 0x08AC7A movem.l a0, -(a7) */
    r->a[0] = rd32(m, (uint32_t)(0x0008AC90 + (int32_t)(int16_t)r->d[0] * 4)); /* 0x08AC7E movea.l $8ac90(pc, d0.w*4), a0 */
    push_long(m, r, 0x0008AC8Au);                   /* 0x08AC86 bsr.w $8abb4 */
    if ((rc = sub_08ABB4(m, r)) < 0) {
        return rc;
    }
    r->a[0] = rd32(m, r->a[7]);                     /* 0x08AC8A movem.l (a7)+, a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x08AC8E rts */
    return 0;
}
