   /* ROM 0x034232: build a 0x100-byte command block at A0 by copying words from A4 and inserting fixed opcodes, then append D1, D4, and a final word from A4 */
   #include "gl_auto.h"

   int Gl_034232(const f3mem_t *m, f3regs_t *r)
   {
       uint32_t a0 = r->a[0];
       uint32_t a4 = r->a[4];
       uint32_t d1 = r->d[1];
       uint32_t d4 = r->d[4];
       uint32_t d5 = r->d[5];

       a4 -= 4;                                      /* 0x034232 subq.l #$4, a4 */
       a0 -= 8;                                      /* 0x034234 subq.l #$8, a0 */
       wr16(m, a0, 0x7600u);                         /* 0x034236 move.w #$7600, (a0) */
       a0 -= 8;                                      /* 0x03423A subq.l #$8, a0 */
       wr16(m, a0, rd16(m, a4)); a4 += 2;            /* 0x03423C move.w (a4)+, (a0) */
       a0 -= 8;                                      /* 0x03423E subq.l #$8, a0 */
       wr16(m, a0, 0xce00u);                         /* 0x034240 move.w #$ce00, (a0) */
       a0 -= 8;                                      /* 0x034244 subq.l #$8, a0 */
       wr16(m, a0, rd16(m, a4)); a4 += 2;            /* 0x034246 move.w (a4)+, (a0) */
       a4 -= 8;                                      /* 0x034248 subq.l #$8, a4 */
       a0 -= 8;                                      /* 0x03424A subq.l #$8, a0 */
       wr16(m, a0, 0x7e00u);                         /* 0x03424C move.w #$7e00, (a0) */
       a0 -= 8;                                      /* 0x034250 subq.l #$8, a0 */
       wr16(m, a0, rd16(m, a4)); a4 += 2;            /* 0x034252 move.w (a4)+, (a0) */
       a0 -= 8;                                      /* 0x034254 subq.l #$8, a0 */
       wr16(m, a0, 0xce00u);                         /* 0x034256 move.w #$ce00, (a0) */
       a0 -= 8;                                      /* 0x03425A subq.l #$8, a0 */
       wr16(m, a0, rd16(m, a4)); a4 += 2;            /* 0x03425C move.w (a4)+, (a0) */
       a4 -= 8;                                      /* 0x03425E subq.l #$8, a4 */
       a0 -= 8;                                      /* 0x034260 subq.l #$8, a0 */
       wr16(m, a0, 0x7e00u);                         /* 0x034262 move.w #$7e00, (a0) */
       a0 -= 8;                                      /* 0x034266 subq.l #$8, a0 */
       wr16(m, a0, rd16(m, a4)); a4 += 2;            /* 0x034268 move.w (a4)+, (a0) */
       a0 -= 8;                                      /* 0x03426A subq.l #$8, a0 */
       wr16(m, a0, 0xce00u);                         /* 0x03426C move.w #$ce00, (a0) */
       a0 -= 8;                                      /* 0x034270 subq.l #$8, a0 */
       wr16(m, a0, rd16(m, a4)); a4 += 2;            /* 0x034272 move.w (a4)+, (a0) */
       a4 -= 8;                                      /* 0x034274 subq.l #$8, a4 */
       a0 -= 8;                                      /* 0x034276 subq.l #$8, a0 */
       wr16(m, a0, 0x7e00u);                         /* 0x034278 move.w #$7e00, (a0) */
       a0 -= 8;                                      /* 0x03427C subq.l #$8, a0 */
       wr16(m, a0, rd16(m, a4)); a4 += 2;            /* 0x03427E move.w (a4)+, (a0) */
       a0 -= 8;                                      /* 0x034280 subq.l #$8, a0 */
       d5 |= 0x0a00u;                                /* 0x034282 ori.w #$a00, d5 */
       wr16(m, a0, (uint16_t)d5);                    /* 0x034286 move.w d5, (a0) */
       a0 -= 4;                                      /* 0x034288 move.l d1, -(a0) */
       wr32(m, a0, d1);
       a0 -= 2;                                      /* 0x03428A move.w d4, -(a0) */
       wr16(m, a0, (uint16_t)d4);
       a0 -= 2;                                      /* 0x03428C move.w (a4), -(a0) */
       wr16(m, a0, rd16(m, a4));

       r->a[0] = a0;
       r->a[4] = a4;
       r->d[1] = d1;
       r->d[4] = d4;
       r->d[5] = d5;
       r->a[7] = r->a[7] + 4u;                       /* 0x03428E rts */
       return 0;
   }
   