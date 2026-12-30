/* ROM 0x08CCC8: load and fade palette setup from 0x0BA306 using A5+0x2FD0/0x305C/0x2FE4 and D0/D1/D2 via 0x08CCDC. */
#include "pb_auto.h"

/* ROM 0x002FF4: start a palette fade from black table 0x0031FA to target A1 (stack args: ptr A1, word slot, word count, word shift). */
static int sub_002FF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6_frame = r->a[7] - 4u;               /* 0x002FF4 link.w a6, #$0 */
    uint32_t save_sp = a6_frame - 16u;
    uint32_t a1;
    uint16_t d0w, d1w, d2w;

    wr32(m, a6_frame, r->a[6]);
    r->a[6] = a6_frame;

    r->a[7] = save_sp;                              /* 0x002FF8 movem.l d1-d2/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);

    a1 = rd32(m, a6_frame + 8u);                    /* 0x002FFC movea.l $8(a6), a1 */
    d0w = rd16(m, a6_frame + 12u);                  /* 0x003000 move.w $c(a6), d0 */
    d1w = rd16(m, a6_frame + 14u);                  /* 0x003004 move.w $e(a6), d1 */
    d2w = rd16(m, a6_frame + 16u);                  /* 0x003008 move.w $10(a6), d2 */

    r->a[0] = 0x000031FAu;                          /* 0x00300C lea.l $31fa(pc), a0 */
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], (uint16_t)(d0w << 6)); /* 0x003010 lsl.w #$6, d0 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);

    push_long(m, r, 0x00003016u);                   /* 0x003012 jsr $2f00(pc) */
    if (Pb_002F00(m, r) < 0) {
        return -1;
    }

    r->d[0] = r->a[0];                              /* 0x003016 move.l a0, d0 */
    r->d[1] = rd32(m, save_sp + 0u);                /* 0x003018 movem.l (a7)+, d1-d2/a0-a1 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);

    r->a[7] = a6_frame;                             /* 0x00301C unlk a6 */
    r->a[6] = rd32(m, a6_frame);
    r->a[7] = a6_frame + 4u;
    r->a[7] += 4u;                                  /* 0x00301E rts */
    return 0;
}

/* ROM 0x08ABB4: iterate null-terminated {long src, word slot, word count} entries at A0 and start fade from black with shift D0.w via 0x002FF4. */
static int sub_08ABB4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;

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
        r->d[1] = rd16(m, r->a[0]);                 /* 0x08ABBE,0x08ABC2 moveq #$0, d1 ; move.w (a0)+, d1 */
        r->a[0] += 2u;
        r->d[2] = rd16(m, r->a[0]);                 /* 0x08ABC0,0x08ABC4 moveq #$0, d2 ; move.w (a0)+, d2 */
        r->a[0] += 2u;

        push_word(m, r, (uint16_t)r->d[2]);         /* 0x08ABC6 move.w d2, -(a7) */
        push_word(m, r, (uint16_t)r->d[4]);         /* 0x08ABC8 move.w d4, -(a7) */
        push_word(m, r, (uint16_t)r->d[1]);         /* 0x08ABCA move.w d1, -(a7) */
        push_long(m, r, r->d[3]);                   /* 0x08ABCC move.l d3, -(a7) */
        push_long(m, r, 0x0008ABD4u);               /* 0x08ABCE jsr $2ff4.l */
        if (sub_002FF4(m, r) < 0) {
            return -1;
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

/* ROM 0x08CCDC: select palette setup from A0 via A5+0x2FD0/0x305C/0x2FE4 and D0/D1, init cycling (Pb_08CB44), and start fade with shift D2.w (0x08ABB4). */
static int sub_08CCDC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0], d1 = r->d[1], d3;

    r->a[7] = save_sp;                              /* 0x08CCDC movem.l d0-d1/a0, -(a7) */
    wr32(m, save_sp + 0u, d0);
    wr32(m, save_sp + 4u, d1);
    wr32(m, save_sp + 8u, a0);

    push_long(m, r, r->d[3]);                       /* 0x08CCE0 movem.l d3, -(a7) */
    d3 = (rd8(m, a5 + 0x2FD0u) != 0u) ? 4u : 0u;    /* 0x08CCE4..0x08CCEC */
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d3); /* 0x08CCEE movea.l (a0, d3.w), a0 */
    d3 = rd16(m, a5 + 0x305Cu);                     /* 0x08CCF2 move.w $305c(a5), d3 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d3 * 4)); /* 0x08CCF6 movea.l (a0, d3.w * 4), a0 */
    r->d[3] = rd32(m, r->a[7]);                     /* 0x08CCFA movem.l (a7)+, d3 */
    r->a[7] += 4u;

    if (rd8(m, a5 + 0x2FE4u) != 0u) {               /* 0x08CCFE..0x08CD02 tst.b $2fe4(a5) ; beq.b $8cd08 */
        d0 = 0xFFFFFFFFu;                           /* 0x08CD04 moveq #$ff, d0 */
        d1 = 3u;                                    /* 0x08CD06 moveq #$3, d1 */
    }
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d1 * 4)); /* 0x08CD08 movea.l (a0, d1.w * 4), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4)); /* 0x08CD0C movea.l (a0, d0.w * 4), a0 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    push_long(m, r, 0x0008CD14u);                   /* 0x08CD10 bsr.w $8cb44 */
    if (Pb_08CB44(m, r) < 0) {
        return -1;
    }

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]); /* 0x08CD14 move.w d2, d0 */
    push_long(m, r, 0x0008CD1Cu);                   /* 0x08CD16 jsr $8abb4.l */
    if (sub_08ABB4(m, r) < 0) {
        return -1;
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08CD1C movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[7] = sp + 4u;                              /* 0x08CD20 rts */
    return 0;
}

int Pb_08CCC8(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[0]);                       /* 0x08CCC8 movem.l a0, -(a7) */
    r->a[0] = 0x000BA306u;                          /* 0x08CCCC lea.l $ba306.l, a0 */
    push_long(m, r, 0x0008CCD6u);                   /* 0x08CCD2 bsr.w $8ccdc */
    if (sub_08CCDC(m, r) < 0) {
        return -1;
    }
    r->a[0] = rd32(m, r->a[7]);                     /* 0x08CCD6 movem.l (a7)+, a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x08CCDA rts */
    return 0;
}
