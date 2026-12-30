/* ROM 0x04A97A: iterate null-terminated {long, word, word} entries at A0 and call 0x003090 for each. */
#include "pb_auto.h"

/* ROM 0x003090: mid-function entry of 0x003078; set target to white table 0x32FA, shift D0.w, call Pb_002F00, and unwind A6 frame. */
static int fn_003090(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d0w = (uint16_t)((uint16_t)r->d[0] << 6);

    r->a[1] = 0x000032FAu;                          /* 0x003090 lea.l $32fa(pc), a1 */
    r->d[0] = set_word(r->d[0], d0w);               /* 0x003094 lsl.w #$6, d0 */
    push_long(m, r, 0x0000309Au);                   /* 0x003096 jsr $2f00(pc) */
    if (Pb_002F00(m, r) < 0) {
        return -1;
    }

    r->d[0] = r->a[0];                              /* 0x00309A move.l a0, d0 */
    r->d[1] = rd32(m, r->a[7] + 0u);                /* 0x00309C movem.l (a7)+, d1-d2/a0-a1 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;

    r->a[7] = a6;                                   /* 0x0030A0 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0030A2 rts */
    return 0;
}

int Pb_04A97A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;

    r->a[7] = save_sp;                              /* 0x04A97A movem.l d0-d4/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);

    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]); /* 0x04A97E move.w d0, d4 */

    for (;;) {
        uint32_t d3 = rd32(m, r->a[0]);             /* 0x04A980 move.l (a0)+, d3 */
        r->a[0] += 4u;
        r->d[3] = d3;
        if (d3 == 0u) {                             /* 0x04A982 beq.b $4a9a0 */
            break;
        }
        r->d[1] = rd16(m, r->a[0]);                 /* 0x04A984,0x04A988 moveq #0,d1 ; move.w (a0)+,d1 */
        r->a[0] += 2u;
        r->d[2] = rd16(m, r->a[0]);                 /* 0x04A986,0x04A98A moveq #0,d2 ; move.w (a0)+,d2 */
        r->a[0] += 2u;

        push_word(m, r, (uint16_t)r->d[2]);         /* 0x04A98C move.w d2, -(a7) */
        push_word(m, r, (uint16_t)r->d[4]);         /* 0x04A98E move.w d4, -(a7) */
        push_word(m, r, (uint16_t)r->d[1]);         /* 0x04A990 move.w d1, -(a7) */
        push_long(m, r, r->d[3]);                   /* 0x04A992 move.l d3, -(a7) */
        push_long(m, r, 0x0004A99Au);               /* 0x04A994 jsr $3090.l */
        if (fn_003090(m, r) < 0) {
            return -1;
        }
        r->a[7] += 10u;                             /* 0x04A99A lea.l $a(a7), a7 */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04A9A0 movem.l (a7)+, d0-d4/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x04A9A4 rts */
    return 0;
}
