/* ROM 0x0BE090: claim the next free slot in the 16-entry block at 0x41D964
 * (32 bytes each). Starting at (word 0x41D922 + 1) & 0xF it steps the index up
 * to 16 times looking for a slot whose first byte is zero; when one is found it
 * stores the index at 0x41D922 and the slot pointer at 0x41D924 + ++word[0x41D920]*4.
 * The chosen slot pointer (or 0 when all 16 slots are busy) is written to the
 * caller's stack argument at entry SP+4. Every register is preserved.
 *
 *   0BE090  movem.l  d0-d2/a0-a1, -(a7)
 *   0BE094  lea.l    $41d964.l, a0
 *   0BE09A  move.w   $41d922.l, d0 ; moveq #$f, d1
 *   0BE0A2  addq.w   #1, d0 ; andi.w #$f, d0 ; move.w d0, d2 ; lsl.w #$5, d2
 *   0BE0AC  tst.b    (a0, d2.w) ; beq $be0c0 ; dbra d1, $be0a2
 *   0BE0B6  clr.l    $18(a7) ; movem.l (a7)+, d0-d2/a0-a1 ; rts
 *   0BE0C0  adda.w   d2, a0 ; move.w d0, $41d922.l ; addq.w #1, $41d920.l
 *   0BE0CE  lea.l    $41d924.l, a1 ; move.w $41d920.l, d0
 *   0BE0DA  move.l   a0, (a1, d0.w * 4) ; move.l a0, $18(a7) ; restore ; rts
 *
 * Only Work RAM at 0x41D920/0x41D922/0x41D924.. and the stack arg change. */
#include "ea_auto.h"

int Ea_0BE090(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint16_t d0w, d2w, cnt, idx;

    r->a[7] = sp - 20u;                            /* 0x0BE090 movem.l d0-d2/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, a0);
    wr32(m, r->a[7] + 16u, a1);

    a0 = 0x0041D964u;                              /* 0x0BE094 lea.l $41d964.l,a0 */
    d0w = rd16(m, 0x0041D922u);                    /* 0x0BE09A move.w $41d922.l,d0 */
    d1 = 0x0000000Fu;                              /* 0x0BE0A0 moveq #$f,d1 */
    cnt = 0x000Fu;

    for (;;) {                                     /* dbra d1,$be0a2 loop head */
        d0w = (uint16_t)((d0w + 1u) & 0x000Fu);    /* 0x0BE0A2 addq.w #1,d0 */
                                                   /* 0x0BE0A4 andi.w #$f,d0 */
        d2w = (uint16_t)(d0w << 5);                /* 0x0BE0A8 move.w d0,d2 ; 0x0BE0AA lsl.w #$5,d2 */
        if (rd8(m, a0 + (uint32_t)d2w) == 0)       /* 0x0BE0AC tst.b (a0,d2.w) ; 0x0BE0B0 beq */
            break;

        cnt = (uint16_t)(cnt - 1u);                /* 0x0BE0B2 dbra d1 */
        if (cnt == 0xFFFFu)
            goto all_busy;
    }

    a0 = a0 + (uint32_t)d2w;                       /* 0x0BE0C0 adda.w d2,a0 */
    wr16(m, 0x0041D922u, d0w);                     /* 0x0BE0C2 move.w d0,$41d922.l */
    wr16(m, 0x0041D920u,                          /* 0x0BE0C8 addq.w #1,$41d920.l */
         (uint16_t)(rd16(m, 0x0041D920u) + 1u));
    a1 = 0x0041D924u;                              /* 0x0BE0CE lea.l $41d924.l,a1 */
    idx = rd16(m, 0x0041D920u);                    /* 0x0BE0D4 move.w $41d920.l,d0 */
    wr32(m, a1 + (uint32_t)((int32_t)(int16_t)idx * 4), a0); /* 0x0BE0DA move.l a0,(a1,d0.w*4) */
    wr32(m, r->a[7] + 0x18u, a0);                  /* 0x0BE0DE move.l a0,$18(a7) */
    goto restore;

all_busy:
    wr32(m, r->a[7] + 0x18u, 0u);                  /* 0x0BE0B6 clr.l $18(a7) */

restore:
    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x0BE0E2 movem.l (a7)+,d0-d2/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                             /* the rts pops the return address */
    return 0;
}
