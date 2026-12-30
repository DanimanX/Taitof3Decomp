/* ROM 0x08E506: wait D7+1 frames (re-arming A5-0x3DA to 0x08E506), then start
 * two 16-entry palette fades from ROM tables 0x0894B4 and 0x0894F4 via 0x002FF4,
 * set D7 = 3, A5+0x2FD2 = 0x1A4, and advance coroutine pointer to 0x08E562. */
#include "pb_auto.h"

/* ROM 0x002FF4: start a palette fade from ROM table 0x0031FA to stack-arg
 * target pointer (SP+4: long target, word base, word shift, word count),
 * delegating to Pb_002F00 and returning the allocated fade slot in D0. */
static int sub_002FF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp;

    wr32(m, a6_frame, r->a[6]);                     /* 0x002FF4 link.w a6, #$0 */
    r->a[6] = a6_frame;

    save_sp = a6_frame - 16u;                       /* 0x002FF8 movem.l d1-d2/a0-a1, -(a7) */
    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);

    r->a[1] = rd32(m, a6_frame + 8u);               /* 0x002FFC movea.l $8(a6), a1 */
    r->d[0] = set_word(r->d[0], rd16(m, a6_frame + 12u)); /* 0x003000 move.w $c(a6), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a6_frame + 14u)); /* 0x003004 move.w $e(a6), d1 */
    r->d[2] = set_word(r->d[2], rd16(m, a6_frame + 16u)); /* 0x003008 move.w $10(a6), d2 */
    r->a[0] = 0x000031FAu;                          /* 0x00300C lea.l $31fa(pc), a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 6)); /* 0x003010 lsl.w #$6, d0 */

    push_long(m, r, 0x00003016u);                   /* 0x003012 jsr $2f00(pc) */
    if (Pb_002F00(m, r) != 0)
        return -1;

    r->d[0] = r->a[0];                              /* 0x003016 move.l a0, d0 */

    r->d[1] = rd32(m, save_sp + 0u);                /* 0x003018 movem.l (a7)+, d1-d2/a0-a1 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);

    r->a[6] = rd32(m, a6_frame);                    /* 0x00301C unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x00301E rts */
    return 0;
}

int Pb_08E506(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7w = (uint16_t)(r->d[7] - 1u);       /* 0x08E506 dbra d7, $8e4fc */

    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {
        wr32(m, a5 - 0x03DAu, 0x0008E506u);         /* 0x08E4FC move.l #$8e506, -$3da(a5) */
        r->a[7] += 4u;                              /* 0x08E504 rts */
        return 0;
    }

    push_word(m, r, 0x0010u);                       /* 0x08E50A move.w #$10, -(a7) */
    push_word(m, r, 0x0005u);                       /* 0x08E50E move.w #$5, -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x08E512 move.w #$20, -(a7) */
    push_long(m, r, 0x000894B4u);                   /* 0x08E516 move.l #$894b4, -(a7) */
    push_long(m, r, 0x0008E522u);                   /* 0x08E51C jsr $2ff4.l */
    if (sub_002FF4(m, r) != 0)
        return -1;
    r->a[7] += 10u;                                 /* 0x08E522 lea.l $a(a7), a7 */

    push_word(m, r, 0x0010u);                       /* 0x08E526 move.w #$10, -(a7) */
    push_word(m, r, 0x0005u);                       /* 0x08E52A move.w #$5, -(a7) */
    push_word(m, r, 0x0021u);                       /* 0x08E52E move.w #$21, -(a7) */
    push_long(m, r, 0x000894F4u);                   /* 0x08E532 move.l #$894f4, -(a7) */
    push_long(m, r, 0x0008E53Eu);                   /* 0x08E538 jsr $2ff4.l */
    if (sub_002FF4(m, r) != 0)
        return -1;
    r->a[7] += 10u;                                 /* 0x08E53E lea.l $a(a7), a7 */

    r->d[7] = set_word(r->d[7], 0x0003u);           /* 0x08E542 move.w #$3, d7 */
    wr16(m, a5 + 0x2FD2u, 0x014Fu);                 /* 0x08E546 move.w #$14f, $2fd2(a5) */
    if ((r->d[7] & 2u) != 0u) {                     /* 0x08E54C-0x08E550 btst.b #$1, d7 ; beq.b $8e558 */
        wr16(m, a5 + 0x2FD2u, 0x01A4u);             /* 0x08E552 move.w #$1a4, $2fd2(a5) */
    }
    wr32(m, a5 - 0x03DAu, 0x0008E562u);             /* 0x08E558 move.l #$8e562, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x08E560 rts */
    return 0;
}
