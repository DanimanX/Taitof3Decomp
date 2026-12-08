   /* ROM 0x01B3E4: compute an index from D0 and A5-0x42F0, then load a word from the table at 0x01B3FC */
   #include "gl_auto.h"

   int Gl_01B3E4(const f3mem_t *m, f3regs_t *r)
   {
       uint32_t a5 = r->a[5];
       uint32_t sp = r->a[7];
       uint32_t d0 = r->d[0];
       uint16_t v;

       v = (uint16_t)(d0 + 0xA0u);
       d0 = (d0 & 0xFFFF0000u) | v;                     /* 0x01B3E4 addi.w #$a0, d0 */

       v = (uint16_t)((int16_t)v >> 1);
       d0 = (d0 & 0xFFFF0000u) | v;                     /* 0x01B3E8 asr.w #$1, d0 */

       v = (uint16_t)(v + rd16(m, a5 - 0x42F0u));
       d0 = (d0 & 0xFFFF0000u) | v;                     /* 0x01B3EA add.w -$42f0(a5), d0 */

       v = (uint16_t)(v & 0x78u);
       d0 = (d0 & 0xFFFF0000u) | v;                     /* 0x01B3EE andi.w #$78, d0 */

       v = (uint16_t)(v >> 3);
       d0 = (d0 & 0xFFFF0000u) | v;                     /* 0x01B3F2 lsr.w #$3, d0 */

       v = rd16(m, 0x01B3FCu + v * 2u);                 /* 0x01B3F4 move.w $1b3fc(pc, d0.w), d0 */
       d0 = (d0 & 0xFFFF0000u) | v;

       r->d[0] = d0;
       r->a[7] = sp + 4u;                               /* 0x01B3FA rts */
       return 0;
   }
   