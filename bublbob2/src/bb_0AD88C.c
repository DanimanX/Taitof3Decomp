/* ROM 0x0AD88C: per-tick handler of a sprite object (A4): first 0x0AF680
 * animates it from the 0x0AF6C6 table (a queued 4x4 copy through $A01F when
 * the frame counter at A5-0x7FFE allows it), then, if bit 7 of +2 is clear,
 * the object is only stepped through 0x0431AE (0x0AD91E). With bit 7 set the
 * handler instead builds an effect command from the (D2 = +0x29 bit 0)
 * pointed word table of 0x0AD934/0x0AD954 indexed by bits 12-15 of +0x26,
 * dispatches it through the kernel dispatcher 0x042694 and rewrites +0x24/
 * +0x26; that branch's handlers are not translated yet, so it is marked
 * with `return -1` (no capture reaches it yet, not counted). */
#include "bb_auto.h"

/* Queue one copy job through Line-A 0xA01F (0x0EA2BC -> 0x0ED85C); the 16
 * argument bytes (src, dst, count, src step, dst step, mode) are already
 * pushed. 0x0ED85C stores its result at A6-8, which is exactly the handler's
 * own D0 save slot, so the restored D0 is that result. */
static void queue_copy(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], frame, sp0 = r->a[7];

    r->a[7] -= 8u;                             /* 0x0EA2BC the Line-A frame */
    wr16(m, r->a[7] + 0u, (uint16_t)r->sr);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, r->a[6]);                  /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                             /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = 0x0000001Fu;                     /* 0x0EA2D0 andi.w #$7f,d0 */
    push_long(m, r, 0x000EA2DAu);              /* 0x0EA2D4 jsr 0x0ED85C */
    Bb_0ED85C(m, r);
    r->d[0] = rd32(m, frame - 8u);             /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                  /* 0x0EA2E0 unlk a6 ; rte */
    r->a[7] = sp0;
}

/* ROM 0x0AF680: every 4th frame (word at A5-0x7FFE) advance the 0..3 sprite
 * cycle byte A5+0x6CDF and queue one 4x4 copy from the long table at
 * 0x0AF6C6+4*cycle to 0x4461E0 through $A01F. For the other frames it only
 * leaves D0 = (word & 3). */
static void h_0AF680(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)(rd16(m, a5 - 0x7FFEu) & 3u);

    r->d[0] = set_word(r->d[0], d0);           /* 0x0AF680-0x0AF684 */
    if (d0 != 0u) {                            /* 0x0AF688 bne.b -> 0x0AF6C4 rts */
        r->a[7] += 4u;
        return;
    }
    wr8(m, a5 + 0x6CDFu, (uint8_t)(rd8(m, a5 + 0x6CDFu) + 1u)); /* 0x0AF68A addq.b */
    if ((int8_t)rd8(m, a5 + 0x6CDFu) > 3)      /* 0x0AF68E cmpi.b #3 ; ble.b */
        wr8(m, a5 + 0x6CDFu, 0u);              /* 0x0AF696 clr.b */
    r->d[0] = set_word(r->d[0], (uint16_t)rd8(m, a5 + 0x6CDFu)); /* 0x0AF69A */
    r->a[1] = rd32(m, 0x000AF6C6u + (uint32_t)((uint16_t)r->d[0]) * 4u); /* 0x0AF69E */
    push_long(m, r, r->a[1]);                  /* 0x0AF6A4 pea.l (a1) */
    push_long(m, r, 0x004461E0u);              /* 0x0AF6A6 move.l #$4461e0,-(a7) */
    push_word(m, r, 4u);                       /* 0x0AF6AC */
    push_word(m, r, 4u);                       /* 0x0AF6B0 */
    push_word(m, r, 4u);                       /* 0x0AF6B4 */
    push_word(m, r, 4u);                       /* 0x0AF6B8 */
    queue_copy(m, r, 0x000AF6BEu);             /* 0x0AF6BC dc.w $a01f ; 0x0AF6BE nop */
    r->a[7] += 0x10u;                          /* 0x0AF6C0 lea.l $10(a7),a7 */
    r->a[7] += 4u;                             /* 0x0AF6C4 rts */
}

int Bb_0AD88C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x0000AD890u);             /* 0x0AD88C bsr.w $af680 */
    h_0AF680(m, r);
    if (rd8(m, a4 + 2u) & 0x80u) {             /* 0x0AD890 btst.b #7,$2(a4) */
        /* 0x0AD89A..0x0AD91C (no capture reaches it yet, not counted): the
         * effect command path through 0x042694. */
        return -1;
    }
    push_long(m, r, a4);                       /* 0x0AD91E pea.l (a4) */
    push_long(m, r, 0x0000AD926u);             /* 0x0AD920 jsr 0x0431AE */
    Bb_0431AE(m, r);
    r->a[7] += 4u;                             /* 0x0AD926 lea.l $4(a7),a7 */
    r->a[7] += 4u;                             /* 0x0AD92A rts */
    return 0;
}
