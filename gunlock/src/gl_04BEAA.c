   /* ROM 0x04BEAA: add 0x1000 to D0.w and mask to 14 bits (atan2 octant 6 adjustment) */
   #include "gl_auto.h"

   int Gl_04BEAA(const f3mem_t *m, f3regs_t *r)
   {
       uint16_t d0 = (uint16_t)r->d[0];

       (void)m;
       /* 0x04BEAA  addi.w #$1000, d0 */
       d0 = (uint16_t)(d0 + 0x1000u);
       /* 0x04BEAE  bra.b $4beb6 */
       goto label_04BEB6;
       /* 0x04BEB0  neg.w d0 */
       d0 = (uint16_t)(-d0);
       /* 0x04BEB2  subi.w #$1000, d0 */
       d0 = (uint16_t)(d0 - 0x1000u);
   label_04BEB6:
       /* 0x04BEB6  andi.w #$3fff, d0 */
       d0 &= 0x3FFFu;
       r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;

       /* 0x04BEBA  rts */
       r->a[7] += 4u;
       return 0;
   }
   